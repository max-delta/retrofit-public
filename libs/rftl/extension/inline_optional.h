#pragma once
#include "rftl/optional"
#include "rftl/type_traits"


namespace rftl {
///////////////////////////////////////////////////////////////////////////////

// Like a optional<...>, but instead of a bool it uses an invalid value and
//  constructs the object even when invalid, and thus requires relatively
//  simple types
template<typename T, T InvalidVal>
class inline_optional
{
	//
	// Types
public:
	using value_type = T;
	static_assert( is_trivially_constructible<value_type>::value );
	static_assert( is_trivially_destructible<value_type>::value );
private:
	static constexpr value_type kInvalid = InvalidVal;


	//
	// Public methods
public:
	constexpr inline_optional() = default;
	constexpr inline_optional( nullopt_t );
	constexpr inline_optional( value_type&& value );

	template<typename... ArgsT>
	constexpr inline_optional( in_place_t, ArgsT&&... args );

	constexpr value_type const* operator->() const;
	constexpr value_type* operator->();
	constexpr value_type const& operator*() const&;
	constexpr value_type& operator*() &;
	constexpr value_type const&& operator*() const&&;
	constexpr value_type&& operator*() &&;

	constexpr explicit operator bool() const;
	constexpr bool has_value() const;

	constexpr value_type const& value() const&;
	constexpr value_type& value() &;
	constexpr value_type const&& value() const&&;
	constexpr value_type&& value() &&;

	constexpr value_type value_or( value_type&& fallback ) const&;
	constexpr value_type value_or( value_type&& fallback ) &&;


	//
	// Private data
private:
	value_type mVal = kInvalid;
};

///////////////////////////////////////////////////////////////////////////////

// Inline optional for a bool that uses an integer under the hood
// NOTE: Cannot extract the value during constexpr, due to the use of
//  reinterpret cast, which isn't permitted in constexpr at time of writing
class inline_optional_bool
{
	//
	// Types
public:
	using value_type = bool;
private:
	using rep_type = uint8_t;
	static constexpr rep_type kInvalid = 0xAA;
	static_assert( sizeof( rep_type ) == sizeof( value_type ) );


	//
	// Public methods
public:
	constexpr inline_optional_bool() = default;
	constexpr inline_optional_bool( nullopt_t );
	constexpr inline_optional_bool( value_type&& value );
	constexpr inline_optional_bool( in_place_t, value_type value );

	value_type const* operator->() const;
	value_type* operator->();
	value_type const& operator*() const&;
	value_type& operator*() &;
	value_type const&& operator*() const&&;
	value_type&& operator*() &&;

	// NOTE: Intentionally not exposing the bool operator to avoid confusion
	constexpr bool has_value() const;

	value_type const& value() const&;
	value_type& value() &;
	value_type const&& value() const&&;
	value_type&& value() &&;

	value_type value_or( value_type&& fallback ) const&;
	value_type value_or( value_type&& fallback ) &&;


	//
	// Private data
private:
	rep_type mVal = kInvalid;
};
static_assert( sizeof( inline_optional_bool ) == sizeof( bool ) );

///////////////////////////////////////////////////////////////////////////////

template<typename T, T InvalidVal>
constexpr bool operator==( inline_optional<T, InvalidVal> const& lhs, inline_optional<T, InvalidVal> const& rhs );

bool operator==( inline_optional_bool const& lhs, inline_optional_bool const& rhs );

///////////////////////////////////////////////////////////////////////////////
}

#include "inline_optional.inl"
