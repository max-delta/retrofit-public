#include "stdafx.h"
#include "AppStateRoute.h"

#include "cc3o3/Common.h"
#include "cc3o3/campaign/CampaignManager.h"


namespace RF::cc::appstate {
///////////////////////////////////////////////////////////////////////////////
namespace fasttrack {

enum class Mode : uint8_t
{
	// If invalid, FastTrack is not in use
	Invalid = 0,

	// Various developer tests
	DevTestCombatCharts,
	DevTestElementLab,
	DevTestFileExplorer,
	DevTestGridCharts,
	DevTestLobby,
	DevTestRollback,

	// Directly to options menu on the title screen
	TitleScreenOptions,

	// Directly to character creation on the title screen
	TitleScreenCharCreate,

	// Directly to gameplay
	GameplayOverworld,
	GameplaySite,
	GameplayMenus,
	GameplayBattle,
	GameplayCutscene,
};

static Mode sMode = Mode::Invalid;

static rftl::string sOverworld = "island1";
static rftl::string sSite = "temp";
static rftl::string sEncounter = "temp";
static rftl::string sCutscene = "mock";

}
///////////////////////////////////////////////////////////////////////////////

AppStateID GetBootState()
{
	return id::Boot;
}



AppStateID GetStateAfterBoot()
{
	return id::InitialLoading;
}



AppStateID GetStateAfterInitialLoad()
{
	if( fasttrack::sMode == fasttrack::Mode::DevTestCombatCharts )
	{
		return id::DevTestCombatCharts;
	}
	if( fasttrack::sMode == fasttrack::Mode::DevTestElementLab )
	{
		return id::DevTestElementLab;
	}
	if( fasttrack::sMode == fasttrack::Mode::DevTestFileExplorer )
	{
		return id::DevTestFileExplorer;
	}
	if( fasttrack::sMode == fasttrack::Mode::DevTestGridCharts )
	{
		return id::DevTestGridCharts;
	}
	if( fasttrack::sMode == fasttrack::Mode::DevTestLobby )
	{
		return id::DevTestLobby;
	}
	if( fasttrack::sMode == fasttrack::Mode::DevTestRollback )
	{
		return id::DevTestRollback;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayOverworld )
	{
		return id::Gameplay;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplaySite )
	{
		return id::Gameplay;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayMenus )
	{
		return id::Gameplay;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayBattle )
	{
		return id::Gameplay;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayCutscene )
	{
		return id::Gameplay;
	}


	return id::TitleScreen;
}



AppStateID GetFirstTitleScreenState()
{
	if( fasttrack::sMode == fasttrack::Mode::TitleScreenOptions )
	{
		return id::TitleScreen_Options;
	}
	if( fasttrack::sMode == fasttrack::Mode::TitleScreenCharCreate )
	{
		return id::TitleScreen_CharCreate;
	}

	return id::TitleScreen_MainMenu;
}



AppStateID GetFirstGameplayState()
{
	if( fasttrack::sMode == fasttrack::Mode::GameplayOverworld )
	{
		gCampaignManager->PrepareFastTrackOverworld();
		return id::Gameplay_Overworld;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplaySite )
	{
		gCampaignManager->PrepareFastTrackSite();
		return id::Gameplay_Site;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayMenus )
	{
		gCampaignManager->PrepareFastTrackMenus();
		return id::Gameplay_Menus;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayBattle )
	{
		gCampaignManager->PrepareFastTrackBattle();
		return id::Gameplay_Battle;
	}
	if( fasttrack::sMode == fasttrack::Mode::GameplayCutscene )
	{
		gCampaignManager->PrepareFastTrackCutscene();
		return id::Gameplay_Cutscene;
	}

	return gCampaignManager->PrepareInitialGameplayState();
}



AppStateID GetStateAfterExitingDevTest()
{
	// Route to options, which is currently where you can normally enter the
	//  dev tests from
	fasttrack::sMode = fasttrack::Mode::TitleScreenOptions;
	return GetStateAfterInitialLoad();
}



rftl::string GetFallbackOverworldIdentifier()
{
	return fasttrack::sOverworld;
}



rftl::string GetFallbackSiteIdentifier()
{
	return fasttrack::sSite;
}



rftl::string GetFallbackEncounterIdentifier()
{
	return fasttrack::sEncounter;
}



rftl::string GetFallbackCutsceneIdentifier()
{
	return fasttrack::sCutscene;
}

///////////////////////////////////////////////////////////////////////////////
}
