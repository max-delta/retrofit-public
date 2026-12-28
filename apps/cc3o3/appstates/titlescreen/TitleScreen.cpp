#include "stdafx.h"
#include "TitleScreen.h"

#include "cc3o3/appstates/titlescreen/TitleScreen_MainMenu.h"
#include "cc3o3/appstates/titlescreen/TitleScreen_CharCreate.h"
#include "cc3o3/appstates/titlescreen/TitleScreen_Options.h"
#include "cc3o3/appstates/AppStateRoute.h"
#include "cc3o3/scene/SceneLoader.h"
#include "cc3o3/CommonPaths.h"

#include "AppCommon_GraphicalClient/Common.h"

#include "GameAppState/AppStateManager.h"
#include "GameAppState/AppStateTickContext.h"

#include "GameScene/Scene.h"
#include "GameScene/SceneDriver.h"

#include "core/ptr/default_creator.h"


namespace RF::cc::appstate {
///////////////////////////////////////////////////////////////////////////////

struct TitleScreen::InternalState
{
	RF_NO_COPY( InternalState );
	InternalState() = default;

	scene::Scene mScene = {};
	scene::SceneDriver mSceneDriver = {};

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

		internalState.mSceneDriver.ConfigureFromScene( scene );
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
	internalState.mSceneDriver.AnimateAndRender(
		scene::SceneDriver::RenderContext{
			.mPpu = ppu,
			.mScene = internalState.mScene,
		} );

	// Tick sub-states
	AppStateManager& appStateMan = internalState.mAppStateManager;
	appStateMan.Tick( context.mCurrentTime, context.mElapsedTimeSinceLastTick );
	appStateMan.ApplyDeferredStateChange();
}

///////////////////////////////////////////////////////////////////////////////
}
