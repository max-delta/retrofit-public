#include "stdafx.h"
#include "DevTestHelpers.h"

#include "cc3o3/appstates/AppStateRoute.h"

#include "GameAppState/AppStateTickContext.h"
#include "GameAppState/AppStateManager.h"


namespace RF::cc::developer {
///////////////////////////////////////////////////////////////////////////////

void LeaveDevTest( appstate::AppStateTickContext& context )
{
	context.mManager.RequestDeferredStateChange( appstate::GetStateAfterExitingDevTest() );
}

///////////////////////////////////////////////////////////////////////////////
}
