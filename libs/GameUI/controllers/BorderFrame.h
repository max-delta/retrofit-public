#pragma once
#include "project.h"

#include "GameUI/controllers/InstancedController.h"
#include "GameUI/BorderFrameShape.h"

#include "PPU/TileLayer.h"

#include "core_math/Vector2.h"


namespace RF::ui::controller {
///////////////////////////////////////////////////////////////////////////////

// Creates a background and border using specialized 'frame tilesets' that
//  have special rules, see internal code for details on their requirements
class GAMEUI_API BorderFrame final : public InstancedController
{
	RFTYPE_ENABLE_VIRTUAL_LOOKUP();
	RF_NO_COPY( BorderFrame );

	//
	// Public methods
public:
	BorderFrame() = default;

	void SetTileset(
		ui::UIContext& context,
		gfx::ManagedTilesetID tileset,
		BorderFrameShape const& shape );
	void SetJustification( Justification::Value justification );

	// NOTE: Must have the same dimensions, will not perform a recalc
	void SwapPeerTileset( gfx::ManagedTilesetID tileset );

	// Give a visual pop to the display
	void RenderPop();
	void SetAutoPopOnUnhide( bool enabled );


	ContainerID GetChildContainerID() const;

	virtual void OnInstanceAssign( UIContext& context, Container& container ) override;
	virtual void OnRender( UIConstContext const& context, Container const& container, bool& blockChildRendering ) override;
	virtual void OnAABBRecalc( UIContext& context, Container& container ) override;


	//
	// Private methods
private:
	void RecalcTilemap( gfx::ppu::AABB const& bounds );


	//
	// Private data
private:
	AnchorID mTopLeftAnchor = kInvalidAnchorID;
	AnchorID mBottomRightAnchor = kInvalidAnchorID;
	ContainerID mChildContainerID = kInvalidContainerID;
	BorderFrameShape mShape = {};
	gfx::ppu::Coord mExpectedDimensions = {};
	Justification::Value mJustification = Justification::MiddleCenter;
	uint8_t mRemainingRenderPopFrames : 2 = 0;
	bool mAutoPopOnUnhide : 1 = false;
	gfx::ppu::TileLayer mTileLayer = {};
};

///////////////////////////////////////////////////////////////////////////////
}
