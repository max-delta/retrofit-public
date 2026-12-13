#pragma once
#include "GameScene/SceneFwd.h"

#include "rftl/string"
#include "rftl/vector"


namespace RF::scene {
///////////////////////////////////////////////////////////////////////////////

struct GAMESCENE_API LayerDesc
{
	rftl::string mTileset;
	rftl::string mTileLayer;
	rftl::string mRole;
	rftl::string mMode;
	int8_t mDepth = 0;
	uint8_t mParallax = 0;
};

///////////////////////////////////////////////////////////////////////////////

struct GAMESCENE_API SceneDesc
{
	rftl::vector<LayerDesc> mLayers;
};

///////////////////////////////////////////////////////////////////////////////
}
