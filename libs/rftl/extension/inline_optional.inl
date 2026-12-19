#pragma once
#include "inline_optional.h"

#include "core/todo.h"

RF_CPP23_TODO( "Make asserts work using if-consteval" );
#include "core/meta/FailConsteval.h"


namespace rftl {
///////////////////////////////////////////////////////////////////////////////
namespace details {

RF_CPP23_TODO( "Make asserts work using if-consteval" );
inline constexpr void inline_optional_constexpr_assert( bool val )
{
	if consteval
	{
		if( val == false )
		{
			RF::FailConsteval( "Inline optional assert failed" );
		}
	}
	else
	{
		static constexpr auto assertion = []( bool val ) -> void
		{
			RF_ASSERT( val );
		};
		assertion( val );
	}
}

}
///////////////////////////////////////////////////////////////////////////////

template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::inline_optional( nullopt_t )
	: inline_optional()
{
	//
}



template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::inline_optional( value_type&& value )
	: mVal( rftl::move( value ) )
{
	details::inline_optional_constexpr_assert( has_value() );
}



template<typename T, T InvalidVal>
template<typename... ArgsT>
inline constexpr inline_optional<T, InvalidVal>::inline_optional( in_place_t, ArgsT&&... args )
	: mVal( rftl::forward<ArgsT>( args )... )
{
	details::inline_optional_constexpr_assert( has_value() );
}



template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type const* inline_optional<T, InvalidVal>::operator->() const
{
	details::inline_optional_constexpr_assert( has_value() );
	return &mVal;
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type* inline_optional<T, InvalidVal>::operator->()
{
	details::inline_optional_constexpr_assert( has_value() );
	return &mVal;
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type const& inline_optional<T, InvalidVal>::operator*() const&
{
	return value();
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type& inline_optional<T, InvalidVal>::operator*() &
{
	return value();
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type const&& inline_optional<T, InvalidVal>::operator*() const&&
{
	return rftl::move( value() );
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type&& inline_optional<T, InvalidVal>::operator*() &&
{
	return rftl::move( value() );
}



template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::operator bool() const
{
	return has_value();
}
template<typename T, T InvalidVal>
inline constexpr bool inline_optional<T, InvalidVal>::has_value() const
{
	return mVal != kInvalid;
}



template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type const& inline_optional<T, InvalidVal>::value() const&
{
	details::inline_optional_constexpr_assert( has_value() );
	return mVal;
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type& inline_optional<T, InvalidVal>::value() &
{
	details::inline_optional_constexpr_assert( has_value() );
	return mVal;
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type const&& inline_optional<T, InvalidVal>::value() const&&
{
	details::inline_optional_constexpr_assert( has_value() );
	return rftl::move( mVal );
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type&& inline_optional<T, InvalidVal>::value() &&
{
	details::inline_optional_constexpr_assert( has_value() );
	return rftl::move( mVal );
}



template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type inline_optional<T, InvalidVal>::value_or( value_type&& fallback ) const&
{
	return has_value() ? value() : fallback;
}
template<typename T, T InvalidVal>
inline constexpr inline_optional<T, InvalidVal>::value_type inline_optional<T, InvalidVal>::value_or( value_type&& fallback ) &&
{
	return has_value() ? value() : fallback;
}

///////////////////////////////////////////////////////////////////////////////

inline constexpr inline_optional_bool::inline_optional_bool( nullopt_t )
	: inline_optional_bool()
{
	//
}



inline constexpr inline_optional_bool::inline_optional_bool( value_type&& value )
	: mVal( rftl::move( value ) )
{
	details::inline_optional_constexpr_assert( has_value() );
}



inline constexpr inline_optional_bool::inline_optional_bool( in_place_t, value_type value )
	: inline_optional_bool( rftl::move( value ) )
{
	//
}



inline inline_optional_bool::value_type const* inline_optional_bool::operator->() const
{
	details::inline_optional_constexpr_assert( has_value() );
	return reinterpret_cast<value_type const*>( &mVal );
}
inline inline_optional_bool::value_type* inline_optional_bool::operator->()
{
	details::inline_optional_constexpr_assert( has_value() );
	return reinterpret_cast<value_type*>( &mVal );
}
inline inline_optional_bool::value_type const& inline_optional_bool::operator*() const&
{
	return value();
}
inline inline_optional_bool::value_type& inline_optional_bool::operator*() &
{
	return value();
}
inline inline_optional_bool::value_type const&& inline_optional_bool::operator*() const&&
{
	return rftl::move( value() );
}
inline inline_optional_bool::value_type&& inline_optional_bool::operator*() &&
{
	return rftl::move( value() );
}



inline constexpr bool inline_optional_bool::has_value() const
{
	return mVal != kInvalid;
}



inline inline_optional_bool::value_type const& inline_optional_bool::value() const&
{
	details::inline_optional_constexpr_assert( has_value() );
	return *reinterpret_cast<value_type const*>( &mVal );
}
inline inline_optional_bool::value_type& inline_optional_bool::value() &
{
	details::inline_optional_constexpr_assert( has_value() );
	return *reinterpret_cast<value_type*>( &mVal );
}
inline inline_optional_bool::value_type const&& inline_optional_bool::value() const&&
{
	details::inline_optional_constexpr_assert( has_value() );
	return rftl::move( *reinterpret_cast<value_type const*>( &mVal ) );
}
inline inline_optional_bool::value_type&& inline_optional_bool::value() &&
{
	details::inline_optional_constexpr_assert( has_value() );
	return rftl::move( *reinterpret_cast<value_type*>( &mVal ) );
}



inline inline_optional_bool::value_type inline_optional_bool::value_or( value_type&& fallback ) const&
{
	return has_value() ? value() : fallback;
}
inline inline_optional_bool::value_type inline_optional_bool::value_or( value_type&& fallback ) &&
{
	return has_value() ? value() : fallback;
}

///////////////////////////////////////////////////////////////////////////////

template<typename T, T InvalidVal>
inline constexpr bool operator==( inline_optional<T, InvalidVal> const& lhs, inline_optional<T, InvalidVal> const& rhs )
{
	return //
		( lhs.has_value() == false && rhs.has_value() == false ) ||
		( lhs.has_value() && rhs.has_value() && *lhs == *rhs );
}

inline bool rftl::operator==( inline_optional_bool const& lhs, inline_optional_bool const& rhs )
{
	return //
		( lhs.has_value() == false && rhs.has_value() == false ) ||
		( lhs.has_value() && rhs.has_value() && *lhs == *rhs );
}

///////////////////////////////////////////////////////////////////////////////
}
