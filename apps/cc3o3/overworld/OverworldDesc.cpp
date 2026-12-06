#include "stdafx.h"
#include "OverworldDesc.h"

#include "RFType/CreateClassInfoDefinition.h"

#include "core_rftype/stl_extensions/string.h"
#include "core_rftype/stl_extensions/vector.h"


RFTYPE_CREATE_META( RF::cc::overworld::AreaDesc )
{
	using RF::cc::overworld::AreaDesc;
	RFTYPE_META().ExtensionProperty( "mIdentifier", &AreaDesc::mIdentifier );
	RFTYPE_META().ExtensionProperty( "mType", &AreaDesc::mType );
	RFTYPE_META().RawProperty( "mX", &AreaDesc::mX );
	RFTYPE_META().RawProperty( "mY", &AreaDesc::mY );
	RFTYPE_META().RawProperty( "mWidth", &AreaDesc::mWidth );
	RFTYPE_META().RawProperty( "mHeight", &AreaDesc::mHeight );
	RFTYPE_META().RawProperty( "mFocusX", &AreaDesc::mFocusX );
	RFTYPE_META().RawProperty( "mFocusY", &AreaDesc::mFocusY );
	RFTYPE_REGISTER_BY_NAME( "AreaDesc" );
}

RFTYPE_CREATE_META( RF::cc::overworld::OverworldDesc )
{
	using RF::cc::overworld::OverworldDesc;
	RFTYPE_META().ExtensionProperty( "mCollisionMapPath", &OverworldDesc::mCollisionMapPath );
	RFTYPE_META().ExtensionProperty( "mScenePath", &OverworldDesc::mScenePath );
	RFTYPE_META().ExtensionProperty( "mAreas", &OverworldDesc::mAreas );
	RFTYPE_REGISTER_BY_NAME( "OverworldDesc" );
}

namespace RF::cc::overworld {
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
}
