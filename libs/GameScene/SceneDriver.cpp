#include "stdafx.h"
#include "SceneDriver.h"

#include "GameScene/Scene.h"
#include "GameUI/AlignmentHelpers.h"

#include "PPU/PPUController.h"

#include "core_math/math_clamps.h"


namespace RF::scene {
///////////////////////////////////////////////////////////////////////////////

SceneDriver::SceneDriver() = default;

SceneDriver::~SceneDriver() = default;



SceneDriver::Direction SceneDriver::GetScrollDirection( Layer const& layer )
{
	using namespace math::compass::Direction;

	struct Mapping
	{
		rftl::string_view mText;
		Value mValue;
	};

	static constexpr Mapping kEligible[] = {
		{ "scroll_n", North },
		{ "scroll_e", East },
		{ "scroll_s", South },
		{ "scroll_w", West },

		{ "scroll_ne", NE },
		{ "scroll_se", SE },
		{ "scroll_nw", NW },
		{ "scroll_sw", SW },

		{ "scroll_nne", NNE },
		{ "scroll_ene", ENE },
		{ "scroll_sse", SSE },
		{ "scroll_ese", ESE },
		{ "scroll_nnw", NNW },
		{ "scroll_wnw", WNW },
		{ "scroll_ssw", SSW },
		{ "scroll_wsw", WSW },
	};

	for( Mapping const& eligible : kEligible )
	{
		if( layer.mMode == eligible.mText )
		{
			return eligible.mValue;
		}
	}

	return Invalid;
}



ui::Justification::Value SceneDriver::GetJustification( Layer const& layer )
{
	using namespace ui::Justification;

	struct Mapping
	{
		rftl::string_view mText;
		Value mValue;
	};

	static constexpr Mapping kEligible[] = {
		{ "center_extend", MiddleCenter },
	};

	for( Mapping const& eligible : kEligible )
	{
		if( layer.mMode == eligible.mText )
		{
			return eligible.mValue;
		}
	}

	return Invalid;
}



bool SceneDriver::NeedsTimer( Layer const& layer )
{
	if( layer.mParallax == 0 )
	{
		return false;
	}

	if( GetScrollDirection( layer ) != math::compass::Direction::Invalid )
	{
		return true;
	}

	return false;
}



bool SceneDriver::NeedsTimers( Scene const& scene )
{
	for( Layer const& layer : scene.mLayers )
	{
		if( NeedsTimer( layer ) )
		{
			return true;
		}
	}

	return false;
}



void SceneDriver::ApplyParallax(
	gfx::ppu::TileLayer& tileLayer,
	gfx::ppu::Coord const& layerSize,
	gfx::PPUTimer& timer,
	Direction const& dir )
{
	using namespace math::compass::Direction;
	using Coord = gfx::ppu::Coord;
	using CoordElem = gfx::ppu::CoordElem;

	// Tick the timer and see if it has rolled over yet
	timer.Animate( true, false );
	if( timer.IsFullZero() == false )
	{
		return;
	}

	// High-level flow of this function is:
	//  * Cardinal directions move by one unit
	//  * Intercardinal directions move by one unit each
	//  * Fine cardinal directions limit the minor to just every two frames

	// Alias
	CoordElem& x = tileLayer.mXCoord;
	CoordElem& y = tileLayer.mYCoord;

	// We may only move one coordinate at half the rate of the other
	auto const xSlow = [&x, &y]( CoordElem const& offset ) -> void
	{
		if( y % 2 == 0 )
		{
			x += offset;
		}
	};
	auto const ySlow = [&x, &y]( CoordElem const& offset ) -> void
	{
		if( x % 2 == 0 )
		{
			y += offset;
		}
	};

	// Do coarse movements
	Coord coarse{ 0, 0 };
	if( dir & North )
	{
		coarse.y--;
	}
	if( dir & South )
	{
		coarse.y++;
	}
	if( dir & East )
	{
		coarse.x++;
	}
	if( dir & West )
	{
		coarse.x--;
	}

	// Scale and add fine movements
	Coord scaled = coarse * 2;
	if( dir & North << kFineCardinalAdjustmentShift )
	{
		scaled.y--;
	}
	if( dir & South << kFineCardinalAdjustmentShift )
	{
		scaled.y++;
	}
	if( dir & East << kFineCardinalAdjustmentShift )
	{
		scaled.x++;
	}
	if( dir & West << kFineCardinalAdjustmentShift )
	{
		scaled.x--;
	}

	// Extract magnitude
	static constexpr auto getMag = []( CoordElem const& offset ) -> CoordElem
	{
		CoordElem const abs = math::Abs( offset );
		RF_ASSERT( abs <= 3 );
		return math::Min<CoordElem>( 3, abs );
	};
	Coord const rawMag( getMag( scaled.x ), getMag( scaled.y ) );

	// Extract sign
	static constexpr auto getSign = []( CoordElem const& offset ) -> CoordElem
	{
		return math::Clamp<CoordElem>( -1, offset, 1 );
	};
	Coord const sign( getSign( scaled.x ), getSign( scaled.y ) );

	// Tune the magnitude to keep everything in the [-2,2] range
	Coord mag = rawMag;
	RF_ASSERT( mag.x <= 3 );
	RF_ASSERT( mag.y <= 3 );
	if( mag.x == 3 )
	{
		RF_ASSERT( mag.y < 3 );
		RF_ASSERT( mag.y > 0 );
		mag.x--;
		mag.y--;
	}
	if( mag.y == 3 )
	{
		RF_ASSERT( mag.x < 3 );
		RF_ASSERT( mag.x > 0 );
		mag.x--;
		mag.y--;
	}

	// Move x
	if( mag.x == 2 )
	{
		x += sign.x;
	}
	else if( mag.x == 1 )
	{
		xSlow( sign.x );
	}

	// Move y
	if( mag.y == 2 )
	{
		y += sign.y;
	}
	else if( mag.y == 1 )
	{
		ySlow( sign.y );
	}

	// Wrap so 0 == size
	// NOTE: Assumes offset can't move faster than one unit, thus simple math
	static constexpr auto wrap = []( CoordElem& coord, CoordElem const& size ) -> void
	{
		if( coord >= size )
		{
			coord = 0;
		}
		else if( coord < 0 )
		{
			coord = size - 1;
		}
	};
	wrap( tileLayer.mXCoord, layerSize.x );
	wrap( tileLayer.mYCoord, layerSize.y );
}




void SceneDriver::ConfigureFromScene( Scene& scene )
{
	RF_ASSERT( scene.HaveResourcesBeenLoaded() );
	size_t const numLayers = scene.mLayers.size();

	Clear();

	// Layer sizes
	mLayerSizes.resize( numLayers );

	// Justifications
	mJustifications.resize( numLayers );

	// Set up basic layer logic
	for( size_t i = 0; i < numLayers; i++ )
	{
		Layer& sceneLayer = scene.mLayers.at( i );
		gfx::ppu::TileLayer& tileLayer = sceneLayer.mResources.mTileLayer;
		gfx::ppu::Coord& layerSize = mLayerSizes.at( i );
		ui::Justification::Value& justification = mJustifications.at( i );

		// Assume extend behavior by default
		tileLayer.mHorizontalBehavior = gfx::ppu::TileLayer::kTileLimitBehavior_Extend;
		tileLayer.mVerticalBehavior = gfx::ppu::TileLayer::kTileLimitBehavior_Extend;

		// We will later cache the layer size
		layerSize = {};

		// Determine justification
		justification = GetJustification( sceneLayer );
	}

	// If any timers need to be set, then we need to set up the whole structure
	if( NeedsTimers( scene ) )
	{
		// Timers
		mParallaxTimers.resize( numLayers );

		// Scrolling
		mScrollDirections.resize( numLayers );
		for( size_t i = 0; i < numLayers; i++ )
		{
			using namespace math::compass::Direction;

			Layer& sceneLayer = scene.mLayers.at( i );
			gfx::ppu::TileLayer& tileLayer = sceneLayer.mResources.mTileLayer;
			ui::Justification::Value& justification = mJustifications.at( i );
			gfx::PPUTimer& timer = mParallaxTimers.at( i );
			Direction& dir = mScrollDirections.at( i );

			// Set timer to parallax rate
			// NOTE: This means the timer ticks slower when the parallax value
			//  is higher, and the rollover point is when the coordinates get
			//  updated, so the value is basically how many frames before you
			//  see a movement occur
			RF_ASSERT( timer.mMaxTimeIndex == 0 );
			timer.mMaxTimeIndex = sceneLayer.mParallax;

			// Note the direction for later
			dir = GetScrollDirection( sceneLayer );

			// If there's a scrolling direction, disable justification so it
			//  doesn't try to compete with the scrolling
			if( dir != Invalid )
			{
				justification = ui::Justification::Invalid;
			}

			// Set wrapping for the directions that need it
			bool const hasHorizonal = ( dir & ( East | West ) ) != 0;
			bool const hasVertical = ( dir & ( North | South ) ) != 0;
			if( hasHorizonal )
			{
				tileLayer.mHorizontalBehavior = gfx::ppu::TileLayer::kTileLimitBehavior_Wrap;
			}
			if( hasVertical )
			{
				tileLayer.mVerticalBehavior = gfx::ppu::TileLayer::kTileLimitBehavior_Wrap;
			}
		}
	}
}



void SceneDriver::AnimateAndRender( RenderContext const& context )
{
	gfx::ppu::PPUController& ppu = context.mPpu;
	Scene& scene = context.mScene;
	gfx::ppu::AABB const bounds =
		context.mBounds != gfx::ppu::AABB{} ?
		context.mBounds :
		gfx::ppu::AABB( 0, 0, ppu.GetWidth(), ppu.GetHeight() );

	RF_ASSERT( scene.HaveResourcesBeenLoaded() );
	size_t const numLayers = scene.mLayers.size();

	// Check for parallax features
	bool const hasParallaxLayers = mParallaxTimers.empty() == false;
	if( hasParallaxLayers )
	{
		RF_ASSERT( mParallaxTimers.size() == numLayers );
	}
	RF_ASSERT( mLayerSizes.size() == mParallaxTimers.size() );
	RF_ASSERT( mScrollDirections.size() == mParallaxTimers.size() );

	// For each layer...
	for( size_t i = 0; i < numLayers; i++ )
	{
		Layer& sceneLayer = scene.mLayers.at( i );
		gfx::ppu::TileLayer& tileLayer = sceneLayer.mResources.mTileLayer;

		gfx::ppu::Coord& layerSize = mLayerSizes.at( i );
		if( layerSize == gfx::ppu::Coord{} )
		{
			// Cache layer size to avoid needing lookups later
			layerSize = ppu.CalculateTileLayerSize( tileLayer );
		}

		// Justify
		ui::Justification::Value const& justification = mJustifications.at( i );
		if( justification != ui::Justification::Invalid )
		{
			gfx::ppu::Coord const pos = ui::AlignToJustify( layerSize, bounds, justification );
			tileLayer.mXCoord = pos.x;
			tileLayer.mYCoord = pos.y;
		}

		// Apply parallax
		if( hasParallaxLayers )
		{
			gfx::PPUTimer& timer = mParallaxTimers.at( i );
			Direction const& dir = mScrollDirections.at( i );

			ApplyParallax( tileLayer, layerSize, timer, dir );
		}

		// Animate the tiles
		tileLayer.Animate();

		// Render the layer
		ppu.DrawTileLayer( tileLayer );
	}
}



void SceneDriver::Clear()
{
	*this = {};
}

///////////////////////////////////////////////////////////////////////////////
}
