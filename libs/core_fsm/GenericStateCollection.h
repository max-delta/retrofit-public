#pragma once

#include "core/rf_assert.h"

#include "rftl/extension/stretch_map.h"


namespace RF::fsm {
///////////////////////////////////////////////////////////////////////////////

template<
	typename TStateID,
	typename TState,
	size_t EstimatedCount,
	typename TStorage = rftl::stretch_map<TStateID, TState, EstimatedCount>>
class GenericStateCollection
{
public:
	using State = TState;
	using StateID = TStateID;
	using Storage = TStorage;
	static constexpr size_t kEstimatedCount = EstimatedCount;


public:
	State const* LookupState( StateID const& identifier ) const
	{
		typename Storage::const_iterator const iter = mStates.find( identifier );
		if( iter == mStates.end() )
		{
			RF_DBGFAIL_MSG( "Invalid state" );
			return nullptr;
		}
		return &iter->second;
	}


	State* LookupMutableState( StateID const& identifier )
	{
		typename Storage::iterator const iter = mStates.find( identifier );
		if( iter == mStates.end() )
		{
			RF_DBGFAIL_MSG( "Invalid state" );
			return nullptr;
		}
		return &iter->second;
	}


public:
	Storage mStates;
};

///////////////////////////////////////////////////////////////////////////////
}
