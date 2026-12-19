#include "stdafx.h"

#include "rftl/extension/inline_optional.h"


namespace RF {
///////////////////////////////////////////////////////////////////////////////

TEST( InlineOptional, Basics )
{
	using Opt = rftl::inline_optional<uint8_t, 255>;

	static_assert( Opt().has_value() == false );
	static_assert( Opt( 0 ).has_value() );
	static_assert( Opt( rftl::in_place, static_cast<uint8_t>( 0u ) ).has_value() );

	// SUBTLE: There's an x-value version and a reference version that can be
	//  different in theory
	static constexpr Opt kZero = Opt( 0 );
	static constexpr Opt kNull = Opt();
	static_assert( Opt( 0 ).value() == 0 );
	static_assert( kZero.value() == 0 );
	static_assert( *Opt( 0 ) == 0 );
	static_assert( *kZero == 0 );
	static_assert( Opt( 0 ).value_or( 5 ) == 0 );
	static_assert( kZero.value_or( 5 ) == 0 );
	static_assert( Opt().value_or( 5 ) == 5 );
	static_assert( kNull.value_or( 5 ) == 5 );

	static_assert( kZero == kZero );
	static_assert( kNull == kNull );
	static_assert( kNull != kZero );
	static_assert( kZero != Opt( 5 ) );
}



TEST( InlineOptional, Bool )
{
	using Opt = rftl::inline_optional_bool;

	static_assert( Opt().has_value() == false );
	static_assert( Opt( false ).has_value() );
	static_assert( Opt( true ).has_value() );
	static_assert( Opt( rftl::in_place, false ).has_value() );
	static_assert( Opt( rftl::in_place, true ).has_value() );

	// SUBTLE: There's an x-value version and a reference version that can be
	//  different in theory
	static constexpr Opt kFalse = Opt( false );
	static constexpr Opt kTrue = Opt( true );
	static constexpr Opt kNull = Opt();
	ASSERT_EQ( Opt( false ).value(), false );
	ASSERT_EQ( Opt( true ).value(), true );
	ASSERT_EQ( kFalse.value(), false );
	ASSERT_EQ( kTrue.value(), true );
	ASSERT_EQ( kNull.has_value(), false );
	ASSERT_EQ( *Opt( false ), false );
	ASSERT_EQ( *kFalse, false );
	ASSERT_EQ( Opt( false ).value_or( true ), false );
	ASSERT_EQ( kFalse.value_or( true ), false );
	ASSERT_EQ( Opt().value_or( true ), true );
	ASSERT_EQ( kNull.value_or( true ), true );

	ASSERT_EQ( kTrue, kTrue );
	ASSERT_EQ( kFalse, kFalse );
	ASSERT_EQ( kNull, kNull );
	ASSERT_NE( kNull, kTrue );
	ASSERT_NE( kTrue, kFalse );
}

///////////////////////////////////////////////////////////////////////////////
}
