#include "stdafx.h"
#include "DevTestFileExplorer.h"

#include "cc3o3/Common.h"
#include "cc3o3/dev/DevDrawHelpers.h"
#include "cc3o3/ui/UIFwd.h"

#include "AppCommon_GraphicalClient/Common.h"

#include "GameUI/FontRegistry.h"

#include "PPU/PPUController.h"

#include "core/ptr/default_creator.h"


namespace RF::cc::appstate {
///////////////////////////////////////////////////////////////////////////////

struct DevTestFileExplorer::InternalState
{
	RF_NO_COPY( InternalState );
	InternalState() = default;

	// TODO
};

///////////////////////////////////////////////////////////////////////////////

void DevTestFileExplorer::OnEnter( AppStateChangeContext& context )
{
	mInternalState = DefaultCreator<InternalState>::Create();
	//InternalState& internalState = *mInternalState;
	gfx::ppu::PPUController& ppu = *app::gGraphics;

	ppu.DebugSetBackgroundColor( developer::kDevTestBackgroundColor );
}



void DevTestFileExplorer::OnExit( AppStateChangeContext& context )
{
	mInternalState = nullptr;
}



void DevTestFileExplorer::OnTick( AppStateTickContext& context )
{
	//InternalState& internalState = *mInternalState;

	gfx::ppu::PPUController& ppu = *app::gGraphics;

	ui::Font const font = app::gFontRegistry->SelectBestFont( ui::font::NarrowQuarterTileMono, ppu.GetCurrentZoomFactor() );
	RF_DEV_DRAWTEXT_HELPERS( ppu, font, false );

	drawText( 1, 1, "DEV TEST - FILESYSTEM" );
}

///////////////////////////////////////////////////////////////////////////////
}
