#pragma once
#include "PartialPlanner.h"


namespace RF::logic {
///////////////////////////////////////////////////////////////////////////////

template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::ActionID
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::AddActionToDatabase( Action&& action )
{
	return mActionDatabase.AddAction( rftl::move( action ) );
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::ActionDatabase const&
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::GetActionDatabase() const
{
	return mActionDatabase;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline bool PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::Run( MetaValue const& initial, Preconditions const& initialConditions, MetaValue const& final, Postconditions const& desiredFinalConditions )
{
	mPlannedActionInstances = {};
	mUnmetPlannedActionNeeds = {};
	mCausalLinks = {};
	mOrderingConstraints = {};

	Action initialAction;
	initialAction.mMeta = initial;
	initialAction.mPostconditions = initialConditions;
	ActionID const initialActionID = mActionDatabase.AddAction( rftl::move( initialAction ) );
	PlanReservedActionInstance( initialActionID, kReservedInitialPlannedActionInstanceID );

	Action finalAction;
	finalAction.mMeta = final;
	finalAction.mPreconditions = desiredFinalConditions; // Not required except for data completeness?
	ActionID const finalActionID = mActionDatabase.AddAction( rftl::move( finalAction ) );
	PlanReservedActionInstance( finalActionID, kReservedFinalPlannedActionInstanceID );
	for( State const& condition : desiredFinalConditions.mStates )
	{
		AddNeedForUnmetPlannedAction( kReservedFinalPlannedActionInstanceID, condition );
	}

	while( HasUnmetNeeds() )
	{
		// What preconditions still need to be resolved?
		UnmetPlannedActionNeed const unmetActionNeed = PopUnmetNeed();
		PlannedActionInstanceID const& needyPlannedActionInstanceID = unmetActionNeed.first;
		State const& need = unmetActionNeed.second;

		// Do we have something planned that already solves that?
		PlannedActionInstanceList const fulfillingPlannedActionInstanceIDs = FindPlannedActionInstancesWithPostCondition( need );
		PlannedActionInstanceID fulfillingPlannedActionInstanceID = kInvalidPlannedActionInstanceID;
		if( fulfillingPlannedActionInstanceIDs.empty() == false )
		{
			// HACK: Choose just one, but it might not work
			RF_ASSERT_MSG(
				fulfillingPlannedActionInstanceIDs.size() == 1,
				"Planner found multiple ways to solve precondition. Choice resolution not yet implemented." );
			fulfillingPlannedActionInstanceID = fulfillingPlannedActionInstanceIDs.front();
		}
		if( fulfillingPlannedActionInstanceID == kInvalidPlannedActionInstanceID )
		{
			// Do we have something not yet planned that could solve that?
			ActionIDCollection const fulfillingActionIDList = mActionDatabase.FindActionsWithPostCondition( need );
			ActionID fulfillingActionID = ActionDatabase::kInvalidActionID;
			if( fulfillingActionIDList.empty() == false )
			{
				// HACK: Choose just one, but it might not work
				RF_ASSERT_MSG(
					fulfillingActionIDList.size() == 1,
					"Planner found multiple ways to solve precondition. Choice resolution not yet implemented." );
				fulfillingActionID = *fulfillingActionIDList.begin();
			}
			if( fulfillingActionID == ActionDatabase::kInvalidActionID )
			{
				// Can't possibly meet that need!
				RF_DBGFAIL_MSG( "Planner can't find action in database to fulfill post-condition" );
				return false;
			}
			fulfillingPlannedActionInstanceID = PlanActionInstance( fulfillingActionID );

			// This has to happen after start
			{
				bool const orderingViable = AddOrderingConstraint( kReservedInitialPlannedActionInstanceID, fulfillingPlannedActionInstanceID );
				if( orderingViable == false )
				{
					// Ordering not achievable
					RF_TODO_BREAK_MSG( "Planner unwind and try again" );
					return false;
				}
			}

			// Make sure any ordering constraints are added to prevent this new
			//  action from stomping over other needs being met
			for( CausalLink const& causalLink : GetCasualLinks() )
			{
				bool const constraintSuccess = AddConstraintToProtectNeedLoss( causalLink, fulfillingPlannedActionInstanceID );
				if( constraintSuccess == false )
				{
					RF_TODO_BREAK_MSG( "Planner unwind and try again" );
					return false;
				}
			}

			// Add our newly unmet needs from this new action
			Action const* newAction = mActionDatabase.LookupAction( fulfillingActionID );
			RF_ASSERT( newAction != nullptr );
			for( State const& condition : newAction->mPreconditions.mStates )
			{
				AddNeedForUnmetPlannedAction( fulfillingPlannedActionInstanceID, condition );
			}
		}

		// The fulfiller must happen before the need-er
		{
			bool const orderingViable = AddOrderingConstraint( fulfillingPlannedActionInstanceID, needyPlannedActionInstanceID );
			if( orderingViable == false )
			{
				// Ordering not achievable
				RF_TODO_BREAK_MSG( "Planner unwind and try again" );
				return false;
			}
		}

		// Add a link to indicate the need that is being met
		CausalLink const& newCausalLink = AddCausalLink( fulfillingPlannedActionInstanceID, need, needyPlannedActionInstanceID );

		// Make sure any ordering constraints are added to prevent existing
		//  actions from stomping over this need being met
		for( typename PlannedActionInstanceMap::value_type const& instancePair : GetPlannedActionInstances() )
		{
			PlannedActionInstanceID const& plannedActionInstanceID = instancePair.first;
			bool const constraintSuccess = AddConstraintToProtectNeedLoss( newCausalLink, plannedActionInstanceID );
			if( constraintSuccess == false )
			{
				RF_TODO_BREAK_MSG( "Planner unwind and try again" );
				return false;
			}
		}
	}

	return true;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PartialPlan
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::FetchPlan() const
{
	PartialPlan retVal;

	// Store planned actions
	for( typename PlannedActionInstanceMap::value_type const& planPair : mPlannedActionInstances )
	{
		PlannedActionInstanceID const& planID = planPair.first;
		ActionID const& actionID = planPair.second;
		Action const* action = mActionDatabase.LookupAction( actionID );
		RF_ASSERT( action != nullptr );
		typename Action::MetaValue const& meta = action->mMeta;

		retVal.mPlannedActions.emplace( planID, meta );
	}

	// Store dependencies
	typename PartialPlan::PlannedActionDependencyMap& dependencyMap = retVal.mDependencies;
	auto incomingLinkIter = [&dependencyMap](
								typename OrderingConstraints::ConstIterator const& iter ) -> bool
	{
		dependencyMap.at( iter.to ).emplace( iter.from );
		return true;
	};
	for( typename PartialPlan::PlannedActionIDMap::value_type const& planPair : retVal.mPlannedActions )
	{
		typename PartialPlan::PlannedActionID const& planID = planPair.first;
		dependencyMap[planID];
		mOrderingConstraints.IterateEdgesTo( planID, incomingLinkIter );
	}

	return retVal;
}

///////////////////////////////////////////////////////////////////////////////

template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PlannedActionInstanceID
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PlanActionInstance( ActionID actionID )
{
	PlannedActionInstanceID const newPlannedActionInstanceID = mPlannedActionInstanceIDGenerator++;
	mPlannedActionInstances[newPlannedActionInstanceID] = actionID;
	return newPlannedActionInstanceID;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline void PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PlanReservedActionInstance( ActionID actionID, PlannedActionInstanceID reservedInstanceID )
{
	RF_ASSERT( reservedInstanceID == kReservedInitialPlannedActionInstanceID || reservedInstanceID == kReservedFinalPlannedActionInstanceID );
	mPlannedActionInstances[reservedInstanceID] = actionID;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PlannedActionInstanceMap const&
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::GetPlannedActionInstances()
{
	return mPlannedActionInstances;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::ActionID const&
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::LookupPlannedActionByInstanceID( PlannedActionInstanceID instanceID )
{
	return mPlannedActionInstances.at( instanceID );
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PlannedActionInstanceList
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::FindPlannedActionInstancesWithPostCondition( State const& desiredPostCondition )
{
	PlannedActionInstanceList retVal;
	for( typename PlannedActionInstanceMap::value_type const& actionPair : mPlannedActionInstances )
	{
		PlannedActionInstanceID const instanceID = actionPair.first;
		ActionID const actionID = actionPair.second;
		Action const* action = mActionDatabase.LookupAction( actionID );
		RF_ASSERT( action != nullptr );
		Postconditions const& postConditions = action->mPostconditions;
		for( State const& condition : postConditions.mStates )
		{
			if( condition == desiredPostCondition )
			{
				retVal.emplace_back( instanceID );
				break;
			}
		}
	}

	return retVal;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline void PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::AddNeedForUnmetPlannedAction( PlannedActionInstanceID actionID, State reason )
{
	mUnmetPlannedActionNeeds.emplace( actionID, reason );
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline bool PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::HasUnmetNeeds()
{
	return mUnmetPlannedActionNeeds.empty() == false;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::UnmetPlannedActionNeed
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::PopUnmetNeed()
{
	typename UnmetPlannedActionNeeds::const_iterator iter = mUnmetPlannedActionNeeds.begin();
	UnmetPlannedActionNeed const retVal = *iter;
	mUnmetPlannedActionNeeds.erase( iter );
	return retVal;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::CausalLink const&
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::AddCausalLink( PlannedActionInstanceID fulfillingInstanceID, State const& needMet, PlannedActionInstanceID needyInstanceID )
{
	CausalLink newLink;
	newLink.mFulfillingInstanceID = fulfillingInstanceID;
	newLink.mNeedMet = needMet;
	newLink.mNeedyInstanceID = needyInstanceID;
	return mCausalLinks.emplace_back( newLink );
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::CausalLinks const&
PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::GetCasualLinks()
{
	return mCausalLinks;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline bool PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::AddOrderingConstraint( PlannedActionInstanceID former, PlannedActionInstanceID latter )
{
	if( mOrderingConstraints.GetEdgeIfExists( former, latter ) != nullptr )
	{
		// Redundant constraint
		return true;
	}

	if( latter == kReservedInitialPlannedActionInstanceID )
	{
		// Can't be before start
		return false;
	}
	if( former == kReservedFinalPlannedActionInstanceID )
	{
		// Can't be after end
		return false;
	}

	mOrderingConstraints.InsertEdge( former, latter );
	if( IsOrderingViable() )
	{
		return true;
	}
	else
	{
		// Revert
		mOrderingConstraints.EraseEdge( former, latter );
		return false;
	}
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline bool PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::IsOrderingViable()
{
	using Node = PlannedActionInstanceID;
	using NodeSet = rftl::unordered_set<Node>;
	using Edge = rftl::pair<Node, Node>;
	using EdgeSet = rftl::unordered_set<Edge, math::RawBytesHash<Edge>>;
	// Topological sort of graph where edges are from former->latter
	// See: Kahn's algorithm
	EdgeSet edges = {};
	auto acquireAllEdges = [&](
							   typename OrderingConstraints::ConstIterator const& iter ) -> bool
	{
		edges.emplace( iter.from, iter.to );
		return true;
	};
	mOrderingConstraints.IterateEdges( acquireAllEdges );

	NodeSet allRootIDs;
	for( Edge const& edge : edges )
	{
		allRootIDs.emplace( edge.first );
	}
	for( Edge const& edge : edges )
	{
		allRootIDs.erase( edge.second );
	}
	if( edges.empty() == false && allRootIDs.empty() )
	{
		// Trivial fail, edges without roots
		return false;
	}
	while( allRootIDs.empty() == false )
	{
		Node const n = *allRootIDs.begin();
		allRootIDs.erase( n );
		// If this was an actual sort, we'd write 'n' to tail of output now
		NodeSet affectedNodes;
		typename EdgeSet::const_iterator iter = edges.begin();
		while( iter != edges.end() )
		{
			if( iter->first != n )
			{
				iter++;
				continue;
			}
			Node const m = iter->second;
			iter = edges.erase( iter );
			affectedNodes.emplace( m );
		}
		for( Node const& m : affectedNodes )
		{
			bool isNowRoot = true;
			for( Edge const& edge : edges )
			{
				if( edge.second == m )
				{
					isNowRoot = false;
				}
			}
			if( isNowRoot )
			{
				allRootIDs.emplace( m );
			}
		}
	}

	if( edges.empty() )
	{
		// Was able to recursively remove all edges from all suspected
		//  roots with no edges remaining, so there was no backwards
		//  root we missed
		return true;
	}
	return false;
}



template<typename TStateID, typename TStateValue, typename TMetaValue, typename THash, typename TEquals, typename TAlloc>
inline bool PartialPlanner<TStateID, TStateValue, TMetaValue, THash, TEquals, TAlloc>::AddConstraintToProtectNeedLoss( CausalLink const& causalLink, PlannedActionInstanceID potentialStompingActionInstanceID )
{
	if( causalLink.mFulfillingInstanceID == potentialStompingActionInstanceID )
	{
		return true;
	}
	if( causalLink.mNeedyInstanceID == potentialStompingActionInstanceID )
	{
		return true;
	}

	ActionID const potentialStompingActionID = LookupPlannedActionByInstanceID( potentialStompingActionInstanceID );
	Action const* potentialStompingAction = mActionDatabase.LookupAction( potentialStompingActionID );
	RF_ASSERT( potentialStompingAction != nullptr );
	Postconditions const& potentialStompingPostconditions = potentialStompingAction->mPostconditions;
	for( State const& potentialStompingPostcondition : potentialStompingPostconditions.mStates )
	{
		typename State::StateID const& potentialIDMatch = potentialStompingPostcondition.mStateID;
		typename State::StateValue const& potentialStomp = potentialStompingPostcondition.mStateValue;
		if( potentialIDMatch == causalLink.mNeedMet.mStateID )
		{
			if( potentialStomp != causalLink.mNeedMet.mStateValue )
			{
				// Stomp!

				// Prevent with an ordering constraint

				// Add before it's fulfilled
				bool const success1 = AddOrderingConstraint( potentialStompingActionInstanceID, causalLink.mFulfillingInstanceID );
				if( success1 == false )
				{
					// Add after it's consumed
					bool const success2 = AddOrderingConstraint( causalLink.mNeedyInstanceID, potentialStompingActionInstanceID );
					if( success2 == false )
					{
						RF_TODO_BREAK_MSG( "Planner unwind and try again" );
						return false;
					}
				}
			}
		}
	}
	return true;
}

///////////////////////////////////////////////////////////////////////////////
}
