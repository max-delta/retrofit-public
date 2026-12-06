#pragma once
#include "cc3o3/overworld/OverworldFwd.h"

#include "GamePixelPhysics/PhysicsFwd.h"

#include "rftl/string"
#include "rftl/vector"


namespace RF::cc::overworld {
///////////////////////////////////////////////////////////////////////////////

struct AreaDesc
{
	rftl::string mIdentifier;
	rftl::string mType;
	phys::CoordElem mX = 0;
	phys::CoordElem mY = 0;
	phys::CoordElem mWidth = 0;
	phys::CoordElem mHeight = 0;
	phys::CoordElem mFocusX = 0;
	phys::CoordElem mFocusY = 0;
};

///////////////////////////////////////////////////////////////////////////////

struct OverworldDesc
{
	rftl::string mCollisionMapPath;
	rftl::string mScenePath;
	rftl::vector<AreaDesc> mAreas;
};

///////////////////////////////////////////////////////////////////////////////
}
