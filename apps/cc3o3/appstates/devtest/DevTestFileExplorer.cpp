#include "stdafx.h"
#include "DevTestFileExplorer.h"

#include "cc3o3/Common.h"
#include "cc3o3/dev/DevTestHelpers.h"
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


	ui::Font const font = app::gFontRegistry->SelectBestFont( ui::font::NarrowQuarterTileMono, app::gGraphics->GetCurrentZoomFactor() );
	auto const drawVaColorText = [&ppu, &font]<typename... TArgs>( uint8_t x, uint8_t y, math::Color3u8 const& color, rftl::format_string<TArgs...> fmt, TArgs... args ) -> bool //
	{
		gfx::ppu::Coord const pos = gfx::ppu::Coord( x * font.mFontHeight / 2, y * ( font.mBaselineOffset + font.mFontHeight ) );
		return ppu.DebugDrawAuxTextVA( pos, -1, font.mFontHeight, font.mManagedFontID, false, color, fmt.get(), rftl::make_format_args( args... ) );
	};
	auto const drawColorText = [&drawVaColorText]<typename... TArgs>( uint8_t x, uint8_t y, math::Color3u8 const& color, rftl::format_string<TArgs...> fmt, TArgs... args ) -> bool //
	{
		bool const retVal = drawVaColorText( x, y, color, fmt, args... );
		return retVal;
	};
	auto const drawText = [&drawVaColorText]<typename... TArgs>( uint8_t x, uint8_t y, rftl::format_string<TArgs...> fmt, TArgs... args ) -> bool //
	{
		bool const retVal = drawVaColorText( x, y, math::Color3u8::kWhite, fmt, args... );
		return retVal;
	};

	drawText( 1, 1, "DEV TEST - FILESYSTEM" );
}

///////////////////////////////////////////////////////////////////////////////
}
