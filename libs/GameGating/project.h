#pragma once
#include "Logging/Constants.h"

#ifndef RF_NO_SHARED_EXPORTS
	#ifdef GAMEGATING_EXPORTS
		#define GAMEGATING_API __declspec( dllexport )
	#else
		#define GAMEGATING_API __declspec( dllimport )
	#endif
#else
	#define GAMEGATING_API
#endif

inline constexpr char const RFCAT_GAMEGATING[] = "Gating";
inline constexpr uint64_t RFCAT_GAMEGATING_SEV_WHITELIST = RF::logging::kDefaultSeverityMask;
