#pragma once
#include "project.h"

#include "cc3o3/appstates/AppStatesFwd.h"

#include "rftl/string"

namespace RF::cc::appstate {
///////////////////////////////////////////////////////////////////////////////

// Except under extraordinary circumstances, state should start in boot and go
//  into initial loading
AppStateID GetBootState();
AppStateID GetStateAfterBoot();

// Normal flow after initial load is to progress to the title screen
AppStateID GetStateAfterInitialLoad();
AppStateID GetFirstTitleScreenState();

// Campaign manager will have a say in this, as it's tied to the save file and
//  the logic of the campaign
AppStateID GetFirstGameplayState();

AppStateID GetStateAfterExitingDevTest();

rftl::string GetFallbackOverworldIdentifier();
rftl::string GetFallbackSiteIdentifier();
rftl::string GetFallbackEncounterIdentifier();
rftl::string GetFallbackCutsceneIdentifier();

///////////////////////////////////////////////////////////////////////////////
}
