#include "stdafx.h"
#include "BorderFrame.h"

#include "GameUI/ContainerManager.h"
#include "GameUI/Container.h"
#include "GameUI/UIContext.h"
#include "GameUI/AlignmentHelpers.h"

#include "PPU/PPUController.h"

#include "RFType/CreateClassInfoDefinition.h"

#include "core/meta/IntegerPromotion.h"


RFTYPE_CREATE_META( RF::ui::controller::BorderFrame )
{
	RFTYPE_META().BaseClass<RF::ui::controller::InstancedController>();
	RFTYPE_REGISTER_BY_QUALIFIED_NAME( RF::ui::controller::BorderFrame );
}

namespace RF::ui::controller {
///////////////////////////////////////////////////////////////////////////////
namespace details {

static constexpr uint8_t kRenderPopFrames = 3;

}
///////////////////////////////////////////////////////////////////////////////

void BorderFrame::SetTileset(
	ui::UIContext& context,
	gfx::ManagedTilesetID tileset,
	BorderFrameShape const& shape )
{
	mTileLayer.mTilesetReference = tileset;
	mShape = shape;

	// Invalidate tilemap and wait for recalc
	mTileLayer.Clear();
	RequestHardRecalc( context );
}



void BorderFrame::SetJustification( Justification::Value justification )
{
	mJustification = justification;
}



void BorderFrame::SwapPeerTileset( gfx::ManagedTilesetID tileset )
{
	mTileLayer.mTilesetReference = tileset;
}



void BorderFrame::RenderPop()
{
	mRemainingRenderPopFrames = details::kRenderPopFrames;
	RF_ASSERT_MSG( mRemainingRenderPopFrames == details::kRenderPopFrames, "Bad bit packing?" );
}



void BorderFrame::SetAutoPopOnUnhide( bool enabled )
{
	mAutoPopOnUnhide = enabled;
}



ContainerID BorderFrame::GetChildContainerID() const
{
	return mChildContainerID;
}



void BorderFrame::OnInstanceAssign( UIContext& context, Container& container )
{
	ContainerManager& uiManager = context.GetMutableContainerManager();

	mTopLeftAnchor = CreateAnchor( uiManager, container );
	mBottomRightAnchor = CreateAnchor( uiManager, container );

	AnchorID const top = mTopLeftAnchor;
	AnchorID const bottom = mBottomRightAnchor;
	AnchorID const left = mTopLeftAnchor;
	AnchorID const right = mBottomRightAnchor;
	mChildContainerID = Controller::CreateChildContainer( uiManager, container, left, right, top, bottom );
}



void BorderFrame::OnRender( UIConstContext const& context, Container const& container, bool& blockChildRendering )
{
	RF_ASSERT( mTileLayer.NumTiles() > 0 );

	ContainerManager const& containerManager = context.GetContainerManager();
	gfx::ppu::PPUController& renderer = GetRenderer( containerManager );
	gfx::ppu::AABB bounds = container.mAABB;

	// Check for if we were recently unhidden and want to perform a render pop
	if( mAutoPopOnUnhide && mRemainingRenderPopFrames == 0 )
	{
		bool const isRecentlyUnhidden =
			containerManager.WasRenderedLastFrame( container.mContainerID ) == false;
		if( isRecentlyUnhidden )
		{
			RenderPop();
		}
	}

	// If the frame is in the middle of 'popping', it'll recalc the tilemap and
	//  grow before it displays child content
	if( mRemainingRenderPopFrames > 0 )
	{
		// Will reserve the last frame to recalc the tile map properly
		RF_ASSERT( mRemainingRenderPopFrames <= details::kRenderPopFrames );
		gfx::ppu::CoordElem const reductionFactor =
			math::integer_cast<gfx::ppu::CoordElem>( mRemainingRenderPopFrames - 1u );
		RF_ASSERT( 0 <= reductionFactor );
		RF_ASSERT( reductionFactor <= details::kRenderPopFrames - 1 );
		mRemainingRenderPopFrames--;

		// Reduce size
		if( reductionFactor > 0 )
		{
			gfx::ppu::CoordElem const reduction =
				rftl::min(
					bounds.ShortestDimension(),
					angry_cast<gfx::ppu::CoordElem>( reductionFactor *
						math::integer_cast<gfx::ppu::CoordElem>( gfx::ppu::kTileSize / 4u ) ) );
			bounds = bounds.Grown( -reduction );
		}

		// Block child rendering on all frames, including the last one where
		//  the size is fully expanded, just for an extra visual pop
		blockChildRendering = true;

		// Recalc even if size isn't reduced so on the last frame we can ensure
		//  we won't need to recalc again later (this is why we reserve that
		//  one frame for the true size)
		RecalcTilemap( bounds );
	}

	gfx::ppu::Coord const pos = AlignToJustify( mExpectedDimensions, bounds, mJustification );

	mTileLayer.mXCoord = pos.x;
	mTileLayer.mYCoord = pos.y;
	mTileLayer.mZLayer = context.GetContainerManager().GetRecommendedRenderDepth( container );
	mTileLayer.mLooping = true;
	mTileLayer.Animate();

	renderer.DrawTileLayer( mTileLayer );
}



void BorderFrame::OnAABBRecalc( UIContext& context, Container& container )
{
	RecalcTilemap( container.mAABB );

	gfx::ppu::Coord const topLeft = container.mAABB.mTopLeft + ( mShape.mExpectedTileDimensions + mShape.mPaddingDimensions );
	gfx::ppu::Coord const bottomRight = container.mAABB.mBottomRight - ( mShape.mExpectedTileDimensions + mShape.mPaddingDimensions );
	MoveAnchor( context.GetMutableContainerManager(), mTopLeftAnchor, topLeft );
	MoveAnchor( context.GetMutableContainerManager(), mBottomRightAnchor, bottomRight );
}

///////////////////////////////////////////////////////////////////////////////

void BorderFrame::RecalcTilemap( gfx::ppu::AABB const& bounds )
{
	using gfx::TileIndex;

	if(
		mShape.mExpectedTileDimensions.x == 0 ||
		mShape.mExpectedTileDimensions.y == 0 )
	{
		// No tileset
		mTileLayer.Clear();
		return;
	}

	gfx::ppu::CoordElem const availableWidth = bounds.Width();
	gfx::ppu::CoordElem const availableHeight = bounds.Height();
	size_t const numAvailableColumns = math::integer_cast<size_t>( availableWidth / mShape.mExpectedTileDimensions.x );
	size_t const numAvailableRows = math::integer_cast<size_t>( availableHeight / mShape.mExpectedTileDimensions.y );

	TileIndex const numInputColumns =
		math::integer_cast<TileIndex>(
			mShape.mExpectedPatternDimensions.x / mShape.mExpectedTileDimensions.x );
	TileIndex const numInputRows =
		math::integer_cast<TileIndex>(
			mShape.mExpectedPatternDimensions.y / mShape.mExpectedTileDimensions.y );

	// Needs to be atleast 2x2, even if the AABB isn't big enough to fit it
	size_t const numOutputColumns = math::Max<size_t>( numAvailableColumns, 2 );
	size_t const numOutputRows = math::Max<size_t>( numAvailableRows, 2 );

	mExpectedDimensions.x = mShape.mExpectedTileDimensions.x * math::integer_cast<gfx::ppu::CoordElem>( numOutputColumns );
	mExpectedDimensions.y = mShape.mExpectedTileDimensions.y * math::integer_cast<gfx::ppu::CoordElem>( numOutputRows );

	mTileLayer.ClearAndResize( numOutputColumns, numOutputRows );

	// Frame tilesets are laid out in varying sizes with this pattern:
	// / - \
	// | # |
	// \ - /
	// The interior space '#' and edges '|' or '-' may be multiple tiles
	RF_ASSERT( numInputColumns >= 2 );
	RF_ASSERT( numInputRows >= 2 );
	const TileIndex patternCountX = numInputColumns - 2u;
	const TileIndex patternCountY = numInputRows - 2u;
	TileIndex patternX;
	TileIndex patternY;

	// Fill in corners
	// NOTE: In 2x2 case, this is the only thing that will actually get run
	const TileIndex corner0 = 0;
	const TileIndex corner1 = numInputColumns - 1u;
	const TileIndex corner2 = numInputColumns * ( numInputRows - 1u );
	const TileIndex corner3 = ( numInputColumns * numInputRows ) - 1u;
	mTileLayer.GetMutableTile( 0, 0 ).SetIndex( corner0 );
	mTileLayer.GetMutableTile( numOutputColumns - 1, 0 ).SetIndex( corner1 );
	mTileLayer.GetMutableTile( 0, numOutputRows - 1 ).SetIndex( corner2 );
	mTileLayer.GetMutableTile( numOutputColumns - 1, numOutputRows - 1 ).SetIndex( corner3 );

	// Fill in horizontal sides
	const TileIndex topStart = corner0 + 1u;
	const TileIndex bottomStart = corner2 + 1u;
	patternX = 0;
	for( size_t x = 1; x < numOutputColumns - 1; x++ )
	{
		if( patternX >= patternCountX )
		{
			patternX = 0;
		}

		mTileLayer.GetMutableTile( x, 0 ).SetIndex( // Clang-format is trash garbage
			angry_cast<TileIndex>( // Clang-format is trash garbage
				topStart + patternX ) );
		mTileLayer.GetMutableTile( x, numOutputRows - 1 ).SetIndex( // Clang-format is trash garbage
			angry_cast<TileIndex>( // Clang-format is trash garbage
				bottomStart + patternX ) );

		patternX++;
	}

	// Fill in vertical sides
	const TileIndex leftStart =
		angry_cast<TileIndex>(
			corner0 + numInputColumns );
	const TileIndex rightStart =
		angry_cast<TileIndex>(
			corner1 + numInputColumns );
	patternY = 0;
	for( size_t y = 1; y < numOutputRows - 1; y++ )
	{
		if( patternY >= patternCountY )
		{
			patternY = 0;
		}

		mTileLayer.GetMutableTile( 0, y ).SetIndex( // Clang-format is trash garbage
			angry_cast<TileIndex>( // Clang-format is trash garbage
				leftStart + patternY * numInputColumns ) );
		mTileLayer.GetMutableTile( numOutputColumns - 1, y ).SetIndex( // Clang-format is trash garbage
			angry_cast<TileIndex>( // Clang-format is trash garbage
				rightStart + patternY * numInputColumns ) );

		patternY++;
	}

	// Fill in center
	const TileIndex centerStart = leftStart + 1u;
	patternX = 0;
	for( size_t x = 1; x < numOutputColumns - 1; x++ )
	{
		if( patternX >= patternCountX )
		{
			patternX = 0;
		}

		patternY = 0;
		for( size_t y = 1; y < numOutputRows - 1; y++ )
		{
			if( patternY >= patternCountY )
			{
				patternY = 0;
			}

			mTileLayer.GetMutableTile( x, y ).SetIndex(
				angry_cast<TileIndex>(
					centerStart + patternX + patternY * numInputColumns ) );

			patternY++;
		}

		patternX++;
	}
}

///////////////////////////////////////////////////////////////////////////////
}
