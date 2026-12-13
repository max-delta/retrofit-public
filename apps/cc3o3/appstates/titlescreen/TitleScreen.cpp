#include "stdafx.h"
#include "TitleScreen.h"

#include "cc3o3/ui/UIFwd.h"
#include "cc3o3/input/InputFwd.h"
#include "cc3o3/appstates/titlescreen/TitleScreen_MainMenu.h"
#include "cc3o3/appstates/titlescreen/TitleScreen_CharCreate.h"
#include "cc3o3/appstates/titlescreen/TitleScreen_Options.h"
#include "cc3o3/appstates/AppStateRoute.h"
#include "cc3o3/scene/SceneLoader.h"
#include "cc3o3/CommonPaths.h"

#include "AppCommon_GraphicalClient/Common.h"

#include "GameAppState/AppStateManager.h"
#include "GameAppState/AppStateTickContext.h"

#include "GameInput/ControllerManager.h"
#include "GameInput/GameController.h"

#include "GameScene/Scene.h"

#include "GameUI/FontRegistry.h"

#include "PPU/PPUController.h"
#include "PPU/TilesetManager.h"
#include "PPU/TileLayerCSVLoader.h"

#include "PlatformFilesystem/VFS.h"

#include "core/ptr/default_creator.h"


namespace RF::cc::appstate {
///////////////////////////////////////////////////////////////////////////////

struct TitleScreen::InternalState
{
	RF_NO_COPY( InternalState );
	InternalState() = default;

	scene::Scene mScene = {};
	rftl::vector<gfx::PPUTimer> mParallaxTimers;

	AppStateManager mAppStateManager;
};

///////////////////////////////////////////////////////////////////////////////

void TitleScreen::OnEnter( AppStateChangeContext& context )
{
	mInternalState = DefaultCreator<InternalState>::Create();
	InternalState& internalState = *mInternalState;

	// Setup background
	{
		scene::Scene& scene = internalState.mScene;

		file::VFSPath const& scenePath = paths::UIScenes().GetChild( "title_screen.oo" );

		scene = scene::SceneLoader::LoadFromDesc( scenePath );
		bool const loaded = scene.LoadResources( app::gGraphics, *app::gVfs, "main_menu" );
		RFLOG_TEST_AND_NOTIFY( loaded, nullptr, RFCAT_CC3O3, "Failed to load resources for title screen scene" );

		internalState.mParallaxTimers.reserve( scene.mLayers.size() );
		for( scene::Layer& sceneLayer : scene.mLayers )
		{
			gfx::ppu::TileLayer& tileLayer = sceneLayer.mResources.mTileLayer;
			tileLayer.mHorizontalWrapping = true;
			tileLayer.mVerticalWrapping = false;

			gfx::PPUTimer& timer = internalState.mParallaxTimers.emplace_back();
			timer.mMaxTimeIndex = sceneLayer.mParallax;
		}
	}

	// Start sub-states
	AppStateManager& appStateMan = internalState.mAppStateManager;
	appStateMan.AddState( appstate::id::TitleScreen_MainMenu, DefaultCreator<appstate::TitleScreen_MainMenu>::Create() );
	appStateMan.AddState( appstate::id::TitleScreen_CharCreate, DefaultCreator<appstate::TitleScreen_CharCreate>::Create() );
	appStateMan.AddState( appstate::id::TitleScreen_Options, DefaultCreator<appstate::TitleScreen_Options>::Create() );
	appStateMan.Start( appstate::GetFirstTitleScreenState() );
}



void TitleScreen::OnExit( AppStateChangeContext& context )
{
	// Stop sub-states
	InternalState& internalState = *mInternalState;
	AppStateManager& appStateMan = internalState.mAppStateManager;
	appStateMan.Stop();

	mInternalState = nullptr;
}



void TitleScreen::OnTick( AppStateTickContext& context )
{
	InternalState& internalState = *mInternalState;
	gfx::ppu::PPUController& ppu = *app::gGraphics;

	// Draw background
	size_t const numLayers = internalState.mScene.mLayers.size();
	RF_ASSERT( internalState.mParallaxTimers.size() == numLayers );
	for( size_t i = 0; i < numLayers; i++ )
	{
		scene::Layer& sceneLayer = internalState.mScene.mLayers.at( i );
		gfx::ppu::TileLayer& tileLayer = sceneLayer.mResources.mTileLayer;
		gfx::PPUTimer& timer = internalState.mParallaxTimers.at( i );

		// Apply parallax
		constexpr auto parallax =
			[](
				gfx::ppu::PPUController const& ppu,
				gfx::ppu::TileLayer& tileLayer,
				gfx::PPUTimer& timer ) -> void //
		{
			timer.Animate( true, false );
			if( timer.IsFullZero() )
			{
				tileLayer.mXCoord--;
				if( tileLayer.mXCoord <= 0 )
				{
					tileLayer.mXCoord = ppu.CalculateTileLayerSize( tileLayer ).x;
				}
			}
		};
		if( sceneLayer.mParallax != 0 )
		{
			parallax( ppu, sceneLayer.mResources.mTileLayer, timer );
		}

		// Animate the tiles
		tileLayer.Animate();

		// Render the layer
		ppu.DrawTileLayer( tileLayer );
	}

	// Tick sub-states
	AppStateManager& appStateMan = internalState.mAppStateManager;
	appStateMan.Tick( context.mCurrentTime, context.mElapsedTimeSinceLastTick );
	appStateMan.ApplyDeferredStateChange();
}

///////////////////////////////////////////////////////////////////////////////
}
