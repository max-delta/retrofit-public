#include "stdafx.h"
#include "Overworld.h"

#include "cc3o3/overworld/OverworldDesc.h"
#include "cc3o3/resource/ResourceLoad.h"
#include "cc3o3/scene/SceneLoader.h"

#include "AppCommon_GraphicalClient/Common.h"

#include "GameSprite/Bitmap.h"
#include "GameSprite/BitmapReader.h"

#include "PlatformFilesystem/VFS.h"

#include "core_vfs/FileBuffer.h"


namespace RF::cc::overworld {
///////////////////////////////////////////////////////////////////////////////

Overworld Overworld::LoadFromDesc( file::VFSPath const& descPath )
{
	Overworld retVal = {};

	UniquePtr<OverworldDesc const> descPtr = resource::LoadFromFile<OverworldDesc const>( descPath );
	RFLOG_TEST_AND_FATAL( descPtr != nullptr, descPath, RFCAT_CC3O3, "Failed to load overworld desc" );
	OverworldDesc const& desc = *descPtr;

	// Load collision map
	{
		// Load as color
		sprite::Bitmap colorBitmap( ExplicitDefaultConstruct{} );
		{
			file::VFSPath const collisionPath = file::VFSPath::CreatePathFromString( desc.mCollisionMapPath );
			file::SeekHandlePtr const handle = app::gVfs->GetFileForRead( collisionPath );
			RF_ASSERT( handle != nullptr );
			file::FileBuffer const buffer( *handle, false );
			colorBitmap = sprite::BitmapReader::ReadRGBABitmap( buffer.GetBytes() );
		}

		retVal.mCollisionMap = math::Bitmap( colorBitmap.GetWidth(), colorBitmap.GetHeight() );
		for( size_t y = 0; y < colorBitmap.GetHeight(); y++ )
		{
			for( size_t x = 0; x < colorBitmap.GetWidth(); x++ )
			{
				math::Color4u8 const& pixel = colorBitmap.GetPixel( x, y );
				if( pixel.g > 127 )
				{
					retVal.mCollisionMap.SetBit( x, y );
				}
				else
				{
					retVal.mCollisionMap.ClearBit( x, y );
				}
			}
		}
	}

	// Scene
	retVal.mScene =
		scene::SceneLoader::LoadFromDesc(
			file::VFSPath::CreatePathFromString(
				desc.mScenePath ) );

	// Areas
	retVal.mAreas.reserve( desc.mAreas.size() );
	for( AreaDesc const& areaDesc : desc.mAreas )
	{
		Area area = {};
		area.mIdentifier = areaDesc.mIdentifier;
		if( areaDesc.mType == "Campaign" )
		{
			area.mType = AreaType::Campaign;
		}
		phys::Coord const aabbStart = { areaDesc.mX, areaDesc.mY };
		phys::Vec2 const aabbSize = { areaDesc.mWidth, areaDesc.mHeight };
		area.mAABB = { aabbStart, aabbStart + aabbSize };
		area.mFocus = { areaDesc.mFocusX, areaDesc.mFocusY };
		retVal.mAreas.emplace_back( rftl::move( area ) );
	}

	return retVal;
}

///////////////////////////////////////////////////////////////////////////////
}
