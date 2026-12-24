#pragma once
#include "project.h"

#include "PPU/PPUController.h"

#include "GameUI/Font.h"

#include "core_math/Color3u8.h"


namespace RF::cc::developer {
///////////////////////////////////////////////////////////////////////////////

inline constexpr math::Color3u8 kDevTestBackgroundColor( 0, 72, 248 );
inline constexpr math::Color3u8 kDevTestForegroundColor( 232, 228, 224 );

template<typename... TArgs>
inline bool drawVaColorText(
	gfx::ppu::PPUController& ppu, ui::Font const& font,
	uint8_t x, uint8_t y, bool border, math::Color3u8 const& color,
	rftl::format_string<TArgs...> fmt, TArgs... args )
{
	gfx::ppu::Coord const pos = gfx::ppu::Coord( x * font.mFontHeight / 2, y * ( font.mBaselineOffset + font.mFontHeight ) );
	return ppu.DebugDrawAuxTextVA( pos, -1, font.mFontHeight, font.mManagedFontID, border, color, fmt.get(), rftl::make_format_args( args... ) );
};

template<typename... TArgs>
inline bool drawColorText(
	gfx::ppu::PPUController& ppu, ui::Font const& font,
	uint8_t x, uint8_t y, bool border, math::Color3u8 const& color,
	rftl::format_string<TArgs...> fmt, TArgs... args )
{
	bool const retVal = drawVaColorText( ppu, font, x, y, border, color, fmt, args... );
	return retVal;
};

template<typename... TArgs>
inline bool drawText(
	gfx::ppu::PPUController& ppu, ui::Font const& font,
	uint8_t x, uint8_t y, bool border,
	rftl::format_string<TArgs...> fmt, TArgs... args )
{
	bool const retVal = drawVaColorText( ppu, font, x, y, border, kDevTestForegroundColor, fmt, args... );
	return retVal;
};

#define RF_DEV_DRAWTEXT_HELPERS( PPU, FONT, BORDER ) \
	[[maybe_unused]] auto const drawVaColorText = [&PPU, &FONT]<typename... TArgs>( uint8_t x, uint8_t y, math::Color3u8 const& color, rftl::format_string<TArgs...> fmt, TArgs... args ) -> bool \
	{ \
		return ::RF::cc::developer::drawVaColorText( PPU, FONT, x, y, BORDER, color, fmt, args... ); \
	}; \
	[[maybe_unused]] auto const drawColorText = [&PPU, &FONT]<typename... TArgs>( uint8_t x, uint8_t y, math::Color3u8 const& color, rftl::format_string<TArgs...> fmt, TArgs... args ) -> bool \
	{ \
		return ::RF::cc::developer::drawColorText( PPU, FONT, x, y, BORDER, color, fmt, args... ); \
	}; \
	[[maybe_unused]] auto const drawText = [&PPU, &FONT]<typename... TArgs>( uint8_t x, uint8_t y, rftl::format_string<TArgs...> fmt, TArgs... args ) -> bool \
	{ \
		return ::RF::cc::developer::drawText( PPU, FONT, x, y, BORDER, fmt, args... ); \
	};

///////////////////////////////////////////////////////////////////////////////
}
