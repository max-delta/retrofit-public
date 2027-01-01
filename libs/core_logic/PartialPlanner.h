#pragma once

#include "core_logic/ActionDatabase.h"
#include "core_logic/DirectedEdgeGraph.h"

#include "rftl/deque"


namespace RF::logic {
///////////////////////////////////////////////////////////////////////////////

template<
	typename TMetaValue,
	typename TAlloc = rftl::allocator<uint64_t>>
struct PartialPlan
{
	using MetaValue = TMetaValue;
	using PlannedActionID = uint64_t;
	using Allocator = TAlloc;
	using AllocatorTraits = rftl::allocator_traits<Allocator>;
private:
	using ReboundPair1 = rftl::pair<PlannedActionID const, MetaValue>;
	using ReboundPair1Allocator = typename AllocatorTraits::template rebind_alloc<ReboundPair1>;
public:
	using PlannedActionIDMap = rftl::unordered_map<PlannedActionID, MetaValue, rftl::hash<PlannedActionID>, rftl::equal_to<PlannedActionID>, ReboundPair1Allocator>;
	using PlannedActionDependencyList = rftl::unordered_set<PlannedActionID, rftl::hash<PlannedActionID>, rftl::equal_to<PlannedActionID>, Allocator>;
private:
	using ReboundPair2 = rftl::pair<PlannedActionID const, PlannedActionDependencyList>;
	using ReboundPair2Allocator = typename AllocatorTraits::template rebind_alloc<ReboundPair2>;
public:
	using PlannedActionDependencyMap = rftl::unordered_map<PlannedActionID, PlannedActionDependencyList, rftl::hash<PlannedActionID>, rftl::equal_to<PlannedActionID>, ReboundPair2Allocator>;

	PlannedActionIDMap mPlannedActions;
	PlannedActionDependencyMap mDependencies;
};



template<
	typename TStateID,
	typename TStateValue,
	typename TMetaValue = EmptyStruct,
	typename THash = rftl::hash<TStateID>,
	typename TEquals = rftl::equal_to<TStateID>,
	typename TAlloc = rftl::allocator<TStateID>>
class PartialPlanner
{
	RF_NO_COPY( PartialPlanner );
	RF_DEFAULT_MOVE( PartialPlanner );

	//
	// Forwards
private:
	struct CausalLink;


	//
	// Types and constants
public:
	using Hash = THash;
	using Equals = TEquals;
	using Allocator = TAlloc;
	using AllocatorTraits = rftl::allocator_traits<Allocator>;
	using ActionDatabase = logic::ActionDatabase<TStateID, TStateValue, TMetaValue, Hash, Equals, Allocator>;
	using Action = typename ActionDatabase::Action;
	using ActionID = typename ActionDatabase::ActionID;
	static constexpr ActionID kInvalidActionID = ActionDatabase::kInvalidActionID;
	using Preconditions = typename Action::Preconditions;
	using Postconditions = typename Action::Postconditions;
	using State = typename Preconditions::State;
	using MetaValue = typename Action::MetaValue;
private:
	using ActionIDCollection = typename ActionDatabase::ActionIDCollection;
	using PlannedActionInstanceID = uint64_t;
	using PlannedActionInstanceMapAllocator = typename AllocatorTraits::template rebind_alloc<rftl::pair<PlannedActionInstanceID const, ActionID>>;
	using PlannedActionInstanceMap = rftl::unordered_map<PlannedActionInstanceID, ActionID, rftl::hash<PlannedActionInstanceID>, rftl::equal_to<PlannedActionInstanceID>, PlannedActionInstanceMapAllocator>;
	using PlannedActionInstanceListAllocator = typename AllocatorTraits::template rebind_alloc<PlannedActionInstanceID>;
	using PlannedActionInstanceList = rftl::deque<PlannedActionInstanceID, PlannedActionInstanceListAllocator>;
	static constexpr PlannedActionInstanceID kInvalidPlannedActionInstanceID = 0;
	static constexpr PlannedActionInstanceID kReservedInitialPlannedActionInstanceID = 1;
	static constexpr PlannedActionInstanceID kReservedFinalPlannedActionInstanceID = 2;
	static constexpr PlannedActionInstanceID kFirstGeneratablePlannedActionInstanceID = 3;
	using UnmetPlannedActionNeed = rftl::pair<PlannedActionInstanceID, State>;
	using UnmetPlannedActionNeedsAllocator = typename AllocatorTraits::template rebind_alloc<UnmetPlannedActionNeed>;
	using UnmetPlannedActionNeeds = rftl::unordered_set<UnmetPlannedActionNeed, math::RawBytesHash<UnmetPlannedActionNeed>, rftl::equal_to<UnmetPlannedActionNeed>, UnmetPlannedActionNeedsAllocator>;
	using CausalLinksAllocator = typename AllocatorTraits::template rebind_alloc<CausalLink>;
	using CausalLinks = rftl::deque<CausalLink, CausalLinksAllocator>;
	using OrderingConstraintsAllocator = typename AllocatorTraits::template rebind_alloc<PlannedActionInstanceID>;
	using OrderingConstraints = logic::DirectedEdgeGraph<PlannedActionInstanceID, EmptyStruct, rftl::hash<PlannedActionInstanceID>, rftl::equal_to<PlannedActionInstanceID>, OrderingConstraintsAllocator>;
	using PlanAllocator = typename AllocatorTraits::template rebind_alloc<uint64_t>;
public:
	using PartialPlan = PartialPlan<typename Action::MetaValue, PlanAllocator>;


	//
	// Structs
private:
	struct CausalLink
	{
		PlannedActionInstanceID mFulfillingInstanceID;
		State mNeedMet;
		PlannedActionInstanceID mNeedyInstanceID;
	};


	//
	// Public methods
public:
	PartialPlanner() = default;

	ActionID AddActionToDatabase( Action&& action );
	ActionDatabase const& GetActionDatabase() const;

	bool Run( MetaValue const& initial, Preconditions const& initialConditions, MetaValue const& final, Postconditions const& desiredFinalConditions );

	PartialPlan FetchPlan() const;


	//
	// Private methods
private:
	PlannedActionInstanceID PlanActionInstance( ActionID actionID );
	void PlanReservedActionInstance( ActionID actionID, PlannedActionInstanceID reservedInstanceID );
	PlannedActionInstanceMap const& GetPlannedActionInstances();
	ActionID const& LookupPlannedActionByInstanceID( PlannedActionInstanceID instanceID );
	PlannedActionInstanceList FindPlannedActionInstancesWithPostCondition( State const& desiredPostCondition );

	void AddNeedForUnmetPlannedAction( PlannedActionInstanceID actionID, State reason );
	bool HasUnmetNeeds();
	UnmetPlannedActionNeed PopUnmetNeed();

	CausalLink const& AddCausalLink( PlannedActionInstanceID fulfillingInstanceID, State const& needMet, PlannedActionInstanceID needyInstanceID );
	CausalLinks const& GetCasualLinks();

	bool AddOrderingConstraint( PlannedActionInstanceID former, PlannedActionInstanceID latter );
	bool IsOrderingViable();
	bool AddConstraintToProtectNeedLoss( CausalLink const& causalLink, PlannedActionInstanceID potentialStompingActionInstanceID );


	//
	// Private data
private:
	ActionDatabase mActionDatabase;

	PlannedActionInstanceMap mPlannedActionInstances;
	PlannedActionInstanceID mPlannedActionInstanceIDGenerator = kFirstGeneratablePlannedActionInstanceID;

	UnmetPlannedActionNeeds mUnmetPlannedActionNeeds;

	CausalLinks mCausalLinks;
	OrderingConstraints mOrderingConstraints;
};

///////////////////////////////////////////////////////////////////////////////
}

#include "PartialPlanner.inl"
