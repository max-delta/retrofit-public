#pragma once
#include "algorithms.h"

#include "rftl/algorithm"
#include "rftl/concepts"

namespace rftl {
///////////////////////////////////////////////////////////////////////////////
namespace details {

template<typename Container>
inline size_t erase_sorted_duplicates( Container& container )
{
	size_t const originalSize = container.size();
	typename Container::const_iterator const newEnd = rftl::unique( container.begin(), container.end() );
	container.erase( newEnd, container.end() );
	return container.size() - originalSize;
}

}
///////////////////////////////////////////////////////////////////////////////

template<typename Container, typename Comparable>
bool contains( Container const& container, Comparable const& value )
{
	static_assert(
		rftl::equality_comparable_with<
			typename Container::value_type,
			Comparable>,
		"Types are not comparable" );

	return find( container.begin(), container.end(), value ) != container.end();
}

template<typename T, size_t N>
inline bool contains( T const ( &container )[N], T const& value )
{
	for( T const& entry : container )
	{
		if( entry == value )
		{
			return true;
		}
	}
	return false;
}



template<typename Container>
void sort( Container& container )
{
	sort( container.begin(), container.end() );
}

template<typename Container, typename Compare>
void sort( Container& container, Compare const& compare )
{
	sort( container.begin(), container.end(), compare );
}



template<typename Container>
size_t sort_and_unique( Container& container )
{
	sort( container );
	return details::erase_sorted_duplicates( container );
}

template<typename Container, typename Compare>
size_t sort_and_unique( Container& container, Compare const& compare )
{
	sort( container, compare );
	return details::erase_sorted_duplicates( container );
}



template<typename Container>
void pop_front_via_erase( Container& container )
{
	container.erase( container.begin() );
}



template<typename Container>
inline auto erase_all( Container& container, typename Container::value_type const& value ) -> typename Container::iterator
{
	return erase_if(
		container,
		[&value]( typename Container::value_type const& entry ) //
		{
			return entry == value;
		} );
}



template<typename Container, typename UnaryPredicate>
inline auto erase_if( Container& container, UnaryPredicate const& condition ) -> typename Container::iterator
{
	return container.erase(
		rftl::remove_if( container.begin(), container.end(), condition ),
		container.end() );
}



template<typename Container>
inline auto replace( Container& container, typename Container::value_type const& oldVal, typename Container::value_type const& newVal ) -> Container&
{
	rftl::replace( container.begin(), container.end(), oldVal, newVal );
	return container;
}



template<typename Container>
inline auto replace_copy( Container const& container, typename Container::value_type const& oldVal, typename Container::value_type const& newVal ) -> Container
{
	Container retVal( container );
	replace( retVal, oldVal, newVal );
	return retVal;
}



template<typename DestContainer, typename SourceContainer>
inline constexpr auto append_back( DestContainer& dest, SourceContainer&& source ) -> typename DestContainer::iterator
{
	dest.reserve( source.size() );
	for( auto& item : source )
	{
		dest.emplace_back( move( item ) );
	}
	return dest.end();
}



template<typename Container>
inline auto concatenate( Container const& container, typename Container::value_type const& value ) -> Container
{
	Container retVal = container;
	retVal.emplace_back( value );
	return retVal;
}



template<typename DestContainer, typename SourceContainer>
inline constexpr auto copy_overwrite_clamped( DestContainer& dest, SourceContainer const& source ) -> typename DestContainer::iterator
{
	typename DestContainer::iterator destIter = dest.begin();
	typename SourceContainer::const_iterator sourceIter = source.begin();
	while( destIter != dest.end() && sourceIter != source.end() )
	{
		*destIter = *sourceIter;
		destIter++;
		sourceIter++;
	}

	return destIter;
}



template<class Iter, class Unary>
constexpr Iter partition_point_iter( Iter first, Iter last, Unary predicate )
{
	ptrdiff_t length = last - first;
	while( 0 < length )
	{
		ptrdiff_t const half = length / 2;
		Iter const middle = first + half;
		if( predicate( middle ) )
		{
			first = middle + 1;
			length -= ( half + 1 );
		}
		else
		{
			length = half;
		}
	}

	return first;
}

///////////////////////////////////////////////////////////////////////////////
}
