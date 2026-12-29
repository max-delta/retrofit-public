#pragma once
#include "core_math/Vector2.h"

namespace RF::math {
///////////////////////////////////////////////////////////////////////////////

// NOTE: Does not assume +/- behavior of X and Y w.r.t. directions
template<typename T>
class AABB4 final
{
	static_assert( rftl::is_signed<T>::value, "AABB4 must be signed" );
	static_assert( rftl::is_arithmetic<T>::value, "AABB4 must support arithmetic operations" );

public:
	using ElementType = T;


public:
	constexpr AABB4();
	constexpr AABB4( Vector2<T> topLeft, Vector2<T> bottomRight );
	constexpr AABB4( T left, T top, T right, T bottom );

	constexpr bool operator==( AABB4 const& rhs ) const;
	constexpr bool operator!=( AABB4 const& rhs ) const;

	constexpr AABB4 operator+( Vector2<T> const& rhs ) const;
	constexpr AABB4 operator-( Vector2<T> const& rhs ) const;
	AABB4& operator+=( Vector2<T> const& rhs );
	AABB4& operator-=( Vector2<T> const& rhs );

	template<typename OtherT>
	operator AABB4<OtherT>() const;

	constexpr T const& Left() const;
	constexpr T const& Right() const;
	constexpr T const& Top() const;
	constexpr T const& Bottom() const;

	T& Left();
	T& Right();
	T& Top();
	T& Bottom();

	constexpr T Width() const;
	constexpr T Height() const;
	constexpr T ShortestDimension() const;
	constexpr Vector2<T> Dimensions() const;

	// NOTE: Growing by a negative distance causes a shrink
	// WARNING: Infers the coordinate system, so an inside-out AABB will
	//  presume an inverted coordinate system, which may not be desirable
	[[nodiscard]] constexpr AABB4 Grown( Vector2<T> const& dimensions ) const;
	[[nodiscard]] constexpr AABB4 Grown( T const& distance ) const;


public:
	Vector2<T> mTopLeft = {};
	Vector2<T> mBottomRight = {};
};

///////////////////////////////////////////////////////////////////////////////
}

// Explicitly instantiate and alias common types
namespace RF::math {
using AABB4f = AABB4<float>;
using AABB4d = AABB4<double>;
using AABB4i8 = AABB4<int8_t>;
using AABB4i16 = AABB4<int16_t>;
using AABB4i32 = AABB4<int32_t>;
using AABB4i64 = AABB4<int64_t>;
}
extern template class RF::math::AABB4<float>;
extern template class RF::math::AABB4<double>;
extern template class RF::math::AABB4<int8_t>;
extern template class RF::math::AABB4<int16_t>;
extern template class RF::math::AABB4<int32_t>;
extern template class RF::math::AABB4<int64_t>;

#include "AABB4.inl"
