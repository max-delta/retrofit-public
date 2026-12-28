#include "stdafx.h"
#include "SceneCanvas.h"

#include "GameNovel/ui/CanvasHook.h"

#include "GameScene/SceneDriver.h"

#include "GameUI/ContainerManager.h"
#include "GameUI/Container.h"
#include "GameUI/UIContext.h"

#include "PPU/PPUController.h"

#include "RFType/CreateClassInfoDefinition.h"


RFTYPE_CREATE_META( RF::novel::ui::controller::SceneCanvas )
{
	RFTYPE_META().BaseClass<RF::ui::controller::InstancedController>();
	RFTYPE_REGISTER_BY_QUALIFIED_NAME( RF::novel::ui::controller::SceneCanvas );
}

namespace RF::novel::ui::controller {
///////////////////////////////////////////////////////////////////////////////

SceneCanvas::SceneCanvas() = default;



void SceneCanvas::OnRender( UIConstContext const& context, Container const& container, bool& blockChildRendering )
{
	if( mCanvasHook == nullptr )
	{
		blockChildRendering = true;
		return;
	}

	gfx::ppu::PPUController& renderer = GetRenderer( context.GetContainerManager() );
	gfx::ppu::DepthLayer const zLayer =
		context.GetContainerManager().GetRecommendedRenderDepth( container );

	RF_TODO_ANNOTATION( "Do something with this?" );
	( (void)zLayer );

	CanvasHook const& hook = *mCanvasHook;
	hook.mSceneDriver.AnimateAndRender(
		scene::SceneDriver::RenderContext{
			.mPpu = renderer,
			.mScene = hook.mScene,
			.mBounds = container.mAABB,
		} );
}



void SceneCanvas::ClearAll()
{
	mCanvasHook = nullptr;
}

///////////////////////////////////////////////////////////////////////////////
}
