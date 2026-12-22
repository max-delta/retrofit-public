#pragma once
#include "SegmentedIdentifier.h"

#include "core_math/Hash.h"
#include "core_math/math_casts.h"

#include "rftl/sstream"


namespace RF::id {
///////////////////////////////////////////////////////////////////////////////

template<typename ElementT>
inline SegmentedIdentifier<ElementT>::SegmentedIdentifier()
{
	//
}



template<typename ElementT>
template<typename... Nodes>
inline SegmentedIdentifier<ElementT>::SegmentedIdentifier( Element element, Nodes... elements )
{
	AppendUnroll( element, elements... );
}



template<typename ElementT>
inline bool SegmentedIdentifier<ElementT>::operator==( SegmentedIdentifier const& rhs ) const
{
	size_t const numElements = this->NumElements();
	if( numElements != rhs.NumElements() )
	{
		return false;
	}

	for( size_t i = 0; i < numElements; i++ )
	{
		if( this->GetElement( i ) != rhs.GetElement( i ) )
		{
			return false;
		}
	}

	return true;
}



template<typename ElementT>
inline bool SegmentedIdentifier<ElementT>::operator<( SegmentedIdentifier const& rhs ) const
{
	size_t const numLhs = this->NumElements();
	size_t const numRhs = rhs.NumElements();
	for( size_t i = 0; i < numLhs && i < numRhs; i++ )
	{
		Element const& elemLhs = this->GetElement( i );
		Element const& elemRhs = rhs.GetElement( i );

		if( elemLhs < elemRhs )
		{
			return true;
		}

		if( elemLhs > elemRhs )
		{
			return false;
		}

		// Equivalent, keep iterating deeper
		RF_ASSERT( elemLhs == elemRhs );
		continue;
	}

	// At this point, all common elements are considered equal

	// The shorter is considered lesser
	if( numLhs < numRhs )
	{
		return true;
	}
	if( numLhs > numRhs )
	{
		return false;
	}

	// Equal
	RF_ASSERT( numLhs == numRhs );
	RF_ASSERT( *this == rhs );
	return false;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT> SegmentedIdentifier<ElementT>::GetParent() const
{
	// Copy
	SegmentedIdentifier retVal = *this;
	return retVal.GoUp();
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT> SegmentedIdentifier<ElementT>::GetChild( SegmentedIdentifier const& identifier ) const
{
	// Copy
	SegmentedIdentifier retVal = *this;
	return retVal.AppendUnroll( identifier );
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT> SegmentedIdentifier<ElementT>::GetChild( Element const& element ) const
{
	// Copy
	SegmentedIdentifier retVal = *this;
	return retVal.AppendUnroll( element );
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT> SegmentedIdentifier<ElementT>::GetChild( Element&& element ) const
{
	// Copy
	SegmentedIdentifier retVal = *this;
	return retVal.AppendUnroll( element );
}



template<typename ElementT>
template<typename... IdentifiersOrElements>
inline SegmentedIdentifier<ElementT> SegmentedIdentifier<ElementT>::GetChild( IdentifiersOrElements... identifiersOrElements ) const
{
	// Copy
	SegmentedIdentifier retVal = *this;
	return retVal.AppendUnroll( identifiersOrElements... );
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT> SegmentedIdentifier<ElementT>::GetAsBranchOf( SegmentedIdentifier const& parent, bool& isBranch ) const
{
	if( IsDescendantOf( parent ) == false )
	{
		isBranch = false;
		return *this;
	}

	// Descendant, trim off parent
	SegmentedIdentifier retVal;
	size_t const parentNumElements = parent.NumElements();
	size_t const numElements = mElementList.size();
	RF_ASSERT( parentNumElements < numElements );
	for( size_t i = parentNumElements; i < numElements; i++ )
	{
		retVal.Append( mElementList[i] );
	}
	isBranch = true;
	return retVal;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::GoUp()
{
	mElementList.pop_back();
	return *this;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::GoUp( size_t count )
{
	for( size_t i = 0; i < count; i++ )
	{
		GoUp();
	}
	return *this;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::Append( SegmentedIdentifier const& identifier )
{
	return AppendUnroll( identifier );
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::Append( Element const& element )
{
	return AppendUnroll( element );
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::Append( Element&& element )
{
	return AppendUnroll( rftl::move( element ) );
}



template<typename ElementT>
template<typename... IdentifiersOrElements>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::Append( IdentifiersOrElements... identifiersOrElements )
{
	return AppendUnroll( identifiersOrElements... );
}



template<typename ElementT>
inline void SegmentedIdentifier<ElementT>::clear()
{
	mElementList.clear();
}



template<typename ElementT>
inline bool SegmentedIdentifier<ElementT>::IsDescendantOf( SegmentedIdentifier const& closerToRoot ) const
{
	size_t const childNumNodes = NumElements();
	if( childNumNodes == 0 )
	{
		RF_DBGFAIL_MSG( "Cannot compare using an empty identifier" );
		return false;
	}

	size_t const parentNumNodes = closerToRoot.NumElements();
	if( parentNumNodes == 0 )
	{
		RF_DBGFAIL_MSG( "Cannot compare using an empty identifier" );
		return false;
	}

	if( childNumNodes <= parentNumNodes )
	{
		// Child must have more nodes, as it must branch from end of parent
		return false;
	}

	for( size_t i = 0; i < parentNumNodes; i++ )
	{
		if( mElementList[i] != closerToRoot.mElementList[i] )
		{
			// Diverges too early
			return false;
		}
	}

	// Parent identifier is fully part of the child identifier
	return true;
}



template<typename ElementT>
inline bool SegmentedIdentifier<ElementT>::IsImmediateDescendantOf( SegmentedIdentifier const& immediateParent ) const
{
	// Must be descendant, but only by 1 level
	bool const isOnlyOneDeeper = NumElements() == immediateParent.NumElements() + 1;
	if( isOnlyOneDeeper == false )
	{
		return false;
	}

	if( IsDescendantOf( immediateParent ) == false )
	{
		return false;
	}

	return true;
}



template<typename ElementT>
inline bool SegmentedIdentifier<ElementT>::Empty() const
{
	return mElementList.empty();
}



template<typename ElementT>
inline size_t SegmentedIdentifier<ElementT>::NumElements() const
{
	return mElementList.size();
}



template<typename ElementT>
inline typename SegmentedIdentifier<ElementT>::Element const& SegmentedIdentifier<ElementT>::GetElement( size_t index ) const
{
	return mElementList[index];
}



template<typename ElementT>
inline typename SegmentedIdentifier<ElementT>::Element const& SegmentedIdentifier<ElementT>::GetLastElement() const
{
	return mElementList.back();
}



template<typename ElementT>
inline typename SegmentedIdentifier<ElementT>::const_iterator SegmentedIdentifier<ElementT>::begin() const
{
	return mElementList.cbegin();
}



template<typename ElementT>
inline typename SegmentedIdentifier<ElementT>::const_iterator SegmentedIdentifier<ElementT>::end() const
{
	return mElementList.cend();
}

///////////////////////////////////////////////////////////////////////////////

template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::AppendUnroll()
{
	// Null case
	return *this;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::AppendUnroll( SegmentedIdentifier const& identifier )
{
	for( Element const& element : identifier.mElementList )
	{
		mElementList.emplace_back( element );
	}
	return *this;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::AppendUnroll( Element const& element )
{
	mElementList.emplace_back( element );
	return *this;
}



template<typename ElementT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::AppendUnroll( Element&& element )
{
	mElementList.emplace_back( rftl::move( element ) );
	return *this;
}



template<typename ElementT>
template<typename ConvertibleT>
	requires rftl::constructible_from<ElementT, ConvertibleT>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::AppendUnroll( ConvertibleT convertible )
{
	mElementList.emplace_back( rftl::move( convertible ) );
	return *this;
}



template<typename ElementT>
template<typename IdentifierOrElement1, typename IdentifierOrElement2, typename... IdentifiersOrElements>
inline SegmentedIdentifier<ElementT>& SegmentedIdentifier<ElementT>::AppendUnroll( IdentifierOrElement1 identifierOrElement1, IdentifierOrElement2 identifierOrElement2, IdentifiersOrElements... identifiersOrElements )
{
	AppendUnroll( identifierOrElement1 );
	AppendUnroll( identifierOrElement2 );
	return AppendUnroll( identifiersOrElements... );
}

///////////////////////////////////////////////////////////////////////////////

template<typename CharT, CharT DelimiterT>
SegmentedIdentifier<rftl::basic_string<CharT>> CreateIdentifierFromString( rftl::basic_string_view<CharT> identifier )
{
	SegmentedIdentifier<rftl::basic_string<CharT>> retVal;

	rftl::basic_string<CharT> elementBuilder;
	elementBuilder.reserve( identifier.size() );

	for( CharT const& ch : identifier )
	{
		if( ch == DelimiterT )
		{
			retVal.Append( elementBuilder );
			elementBuilder.clear();
			continue;
		}

		elementBuilder.push_back( ch );
	}
	if( elementBuilder.empty() == false )
	{
		retVal.Append( elementBuilder );
	}

	return retVal;
}



template<typename CharT, CharT DelimiterT>
rftl::basic_string<CharT> CreateStringFromIdentifer( SegmentedIdentifier<rftl::basic_string<CharT>> const& identifier )
{
	rftl::basic_stringstream<CharT> ss;

	size_t const numElements = identifier.NumElements();
	for( size_t i = 0; i < numElements; i++ )
	{
		rftl::basic_string<CharT> const& element = identifier.GetElement( i );

		if( i != 0 )
		{
			ss << DelimiterT;
		}
		ss << element;
	}

	return ss.str();
}

///////////////////////////////////////////////////////////////////////////////
}

template<typename ElementT>
inline size_t rftl::hash<RF::id::SegmentedIdentifier<ElementT>>::operator()( RF::id::SegmentedIdentifier<ElementT> const& identifier ) const
{
	RF::math::HashVal64 const hashed = RF::math::SequenceHash<
		RF::id::SegmentedIdentifier<ElementT>,
		rftl::hash<typename RF::id::SegmentedIdentifier<ElementT>::Element>>()( identifier );
	RF_TODO_ANNOTATION( "Hash gets clobbered on 32-bit builds, maybe make a 32-bit sequence hasher?" );
	return RF::math::integer_truncast<size_t>( hashed );
}
