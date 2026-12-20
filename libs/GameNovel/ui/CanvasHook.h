#pragma once
#include "project.h"

#include "GameNovel/ui/UIFwd.h"
#include "GameNovel/NovelFwd.h"

#include "GameScene/SceneFwd.h"

#include "core/macros.h"


namespace RF::novel::ui {
///////////////////////////////////////////////////////////////////////////////

// Used to connect the cinematic driver to the scene canvas
struct GAMENOVEL_API CanvasHook
{
	RF_NO_COPY( CanvasHook );

	CanvasHook( scene::SceneDriver& sceneDriver, scene::Scene& scene );

	scene::SceneDriver& mSceneDriver;
	scene::Scene& mScene;
};

///////////////////////////////////////////////////////////////////////////////
}
