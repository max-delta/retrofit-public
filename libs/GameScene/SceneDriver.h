#pragma once
#include "GameScene/SceneFwd.h"

#include "PPU/PPUTimer.h"

#include "core_math/CompassFwd.h"
#include "core_math/Vector2.h"

#include "rftl/vector"


namespace RF::scene {
///////////////////////////////////////////////////////////////////////////////

// Runs the scene, handling most of the common operations that scenes will
//  usually want to perform
class GAMESCENE_API SceneDriver
{
	RF_DEFAULT_COPY( SceneDriver );

	//
	// Types and constants
private:
	using Direction = math::compass::Direction::Value;


	//
	// Public methods
public:
	SceneDriver();
	~SceneDriver();

	static Direction GetScrollDirection( Layer const& layer );
	static bool NeedsTimer( Layer const& layer );
	static bool NeedsTimers( Scene const& scene );
	static void ApplyParallax(
		gfx::ppu::TileLayer& tileLayer,
		gfx::ppu::Coord const& layerSize,
		gfx::PPUTimer& timer,
		Direction const& dir );

	void ConfigureFromScene( gfx::ppu::PPUController const& ppu, Scene& scene );
	void AnimateAndRender( gfx::ppu::PPUController& ppu, Scene& scene );
	void Clear();


	//
	// Private data
private:
	rftl::vector<gfx::PPUTimer> mParallaxTimers;
	rftl::vector<gfx::ppu::Coord> mLayerSizes;
	rftl::vector<Direction> mScrollDirections;
};

///////////////////////////////////////////////////////////////////////////////
}
