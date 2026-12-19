#include "stdafx.h"

#include "core/rf_assert.h"


namespace RF::assert {
///////////////////////////////////////////////////////////////////////////////
namespace details {

static constexpr bool test( bool condition )
{
	RF_ASSERT( condition );
	RF_ASSERT_MSG( condition, "Message" );
	RF_ASSERT_ASSUME( condition );
	if( condition == false )
	{
		RF_DBGFAIL();
		RF_DBGFAIL_MSG( "Message" );
	}
	return condition;
}

}
///////////////////////////////////////////////////////////////////////////////

TEST( Assert, Context )
{
	// Should be able to use the assert in runtime contexts as well as
	//  compile-time contexts
	static constexpr bool kCond = true;
	details::test( kCond );
	static_assert( details::test( kCond ) );
}

///////////////////////////////////////////////////////////////////////////////
}
