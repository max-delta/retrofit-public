#pragma once
#include "project.h"

#include "PPU/PPUTimer.h"

#include "core/todo.h"

#include "rftl/extension/simple_vector.h"


namespace RF::gfx::ppu {
///////////////////////////////////////////////////////////////////////////////

class PPU_API TileLayer
{
	RF_PRIVATE_CONSTRUCT_VIA_COPY( TileLayer );
	RF_NO_ASSIGN_VIA_COPY( TileLayer );
	RF_DEFAULT_MOVE( TileLayer );

	//
	// Types and constants
public:
	using TileLimitBehavior = uint8_t;
	static constexpr TileLimitBehavior kTileLimitBehavior_Truncate = 0; // 1,2,3]
	static constexpr TileLimitBehavior kTileLimitBehavior_Wrap = 1; // 1,2,3],1,2,3
	static constexpr TileLimitBehavior kTileLimitBehavior_TODOExtend = 2; // 1,2,3],3,3,3
	static constexpr TileLimitBehavior kTileLimitBehavior_Reserved = 3;

	using TileZoomFactor = uint8_t;
	static constexpr TileZoomFactor kTileZoomFactor_Quarter = 1; // 2^(N-3)=1/4
	static constexpr TileZoomFactor kTileZoomFactor_Half = 2; // 2^(N-3)=1/2
	static constexpr TileZoomFactor kTileZoomFactor_Normal = 3; // 2^(N-3)=1
	static constexpr TileZoomFactor kTileZoomFactor_Double = 4; // 2^(N-3)=2
	static constexpr TileZoomFactor kTileZoomFactor_Quadruple = 5; // 2^(N-3)=4
	static constexpr TileZoomFactor kTileZoomFactor_8x = 6; // 2^(N-3)=8
	static constexpr TileZoomFactor kTileZoomFactor_16x = 7; // 2^(N-3)=16
	static constexpr TileZoomFactor kMaxTileZoomFactor = kTileZoomFactor_16x;
	static_assert( kMaxTileZoomFactor == 0b111 );


	//
	// Structs
public:
	// For reference, the SNES layout is as follows:
	//  VHOP PPCC CCCC CCCC
	//  ^                   Vertical flip
	//   ^                  Horizontal flip
	//    ^                 Priority
	//       ^^             Palette
	//         ^^ ^^^^ ^^^^ Tile index
	struct PPU_API Tile
	{
	public:
		TileIndex GetIndex() const;
		void SetIndex( TileIndex index );

	private:
		[[maybe_unused]] uint16_t mReserved : 6;
		TileIndex mIndex : 10 = kEmptyTileIndex;
		static_assert( kMaxTileIndex == 0b11'1111'1111 );
	};


	//
	// Public methods
public:
	TileLayer() = default;

	TileLayer Clone() const;

	void Animate();

	size_t NumColumns() const;
	size_t NumRows() const;
	size_t NumTiles() const;

	Tile const& GetTile( size_t column, size_t row ) const;
	Tile const& GetTile( size_t index ) const;
	Tile& GetMutableTile( size_t column, size_t row );
	Tile& GetMutableTile( size_t index );

	void GetTileZoomFactor( uint8_t& numer, uint8_t& denom ) const;

	Tile const* Data() const;
	Tile* MutableData();

	void Clear();
	void ClearAndResize( size_t columns, size_t rows );


	//
	// Public data
public:
	ManagedTilesetID mTilesetReference;
	uint16_t mNumColumns;

	CoordElem mXCoord;
	CoordElem mYCoord;
	DepthLayer mZLayer;

	uint8_t mGFXModifier;
	PPUTimer mTimer;

	bool mLooping : 1;
	bool mPaused : 1;
	bool mHorizontalFlip : 1;
	bool mVerticalFlip : 1;
	bool mUseTransform : 1;
	uint8_t reserved1 : 3;
	uint8_t reserved2 : 1;
	TileLimitBehavior mHorizontalBehavior : 2;
	TileLimitBehavior mVerticalBehavior : 2;
	TileZoomFactor mTileZoomFactor : 3;

	float mTransform[2][2];



	//
	// Private data
private:
	// HACK: Using a vector for now, which is gross since it is off in the heap
	//  somewhere that is difficult to track or constrain
	// TODO: Maybe a TileLayerBase that forks into two different storage forms,
	//  with one heap-backed one for gameplay code, and a buffer-backed one for
	//  the PPU to use when the TileLayer is added to a render request, which
	//  would essentially be the form of a DMA transfer to the PPU at that time
	RF_TODO_ANNOTATION( "Get rid of the vector in favor of some more fixed memory" );
	rftl::simple_vector<Tile> mTiles;
};
static_assert( sizeof( TileLayer::Tile ) == 2, "Double-check Tile storage" );
static_assert( sizeof( TileLayer ) <= 48, "Double-check TileLayer storage" );
static_assert( alignof( TileLayer ) == RF::compiler::kPointerBytes, "Double-check TileLayer alignment" );

///////////////////////////////////////////////////////////////////////////////
}
