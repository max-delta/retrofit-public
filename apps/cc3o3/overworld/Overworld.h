#pragma once
#include "cc3o3/overworld/Area.h"

#include "GameScene/Scene.h"

#include "PlatformFilesystem/VFSPath.h"

#include "core_math/Bitmap.h"


namespace RF::cc::overworld {
///////////////////////////////////////////////////////////////////////////////

class Overworld
{
	RF_NO_COPY( Overworld );
	RF_DEFAULT_MOVE( Overworld );

	//
	// Types and constants
public:
	using Areas = rftl::vector<Area>;


	//
	// Public methods
public:
	Overworld() = default;

	static Overworld LoadFromDesc( file::VFSPath const& descPath );


	//
	// Public data
public:
	math::Bitmap mCollisionMap{ ExplicitDefaultConstruct{} };
	scene::Scene mScene;
	Areas mAreas;
};

///////////////////////////////////////////////////////////////////////////////
}
