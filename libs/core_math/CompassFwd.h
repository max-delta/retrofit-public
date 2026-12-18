#pragma once
#include "core/meta/BitwiseEnums.h"

#include "rftl/cstdint"


namespace RF::math::compass {
///////////////////////////////////////////////////////////////////////////////

// Expected usage is like 'Direction::North' or simply 'North' if in a scope
//  that has 'using namespace Direction'
namespace Direction {

// Secondary intercardinals (called fine cardinals for brevity) are merely
//  additive adjustments to normal intercardinals, which are themselves just
//  combinations of cardinals
inline constexpr uint8_t kFineCardinalAdjustmentShift = 4;

enum Value : uint8_t
{
	Invalid = 0,

	North = 1 << 0,
	East = 1 << 1,
	South = 1 << 2,
	West = 1 << 3,

	NE = North | East,
	SE = South | East,
	NW = North | West,
	SW = South | West,

	NNE = NE | ( North << kFineCardinalAdjustmentShift ),
	ENE = NE | ( East << kFineCardinalAdjustmentShift ),
	SSE = SE | ( South << kFineCardinalAdjustmentShift ),
	ESE = SE | ( East << kFineCardinalAdjustmentShift ),
	NNW = NW | ( North << kFineCardinalAdjustmentShift ),
	WNW = NW | ( West << kFineCardinalAdjustmentShift ),
	SSW = SW | ( South << kFineCardinalAdjustmentShift ),
	WSW = SW | ( West << kFineCardinalAdjustmentShift ),
};

using namespace enable_bitwise_enums;

namespace details {
inline constexpr Value kCardinals[4] = { North, East, South, West };
inline constexpr Value kInterCardinals[4] = { NE, SE, NW, SW };
inline constexpr Value kFineCardinals[8] = { NNE, ENE, SSE, ESE, NNW, WNW, SSW, WSW };
inline constexpr Value kValidDirections[16] = {
	North, East, South, West,
	NE, SE, NW, SW,
	NNE, ENE, SSE, ESE, NNW, WNW, SSW, WSW };
inline constexpr Value kCardinalConflicts[2] = { North | South, East | West };
}

}

// Pull the useful lists out of details, they're only in there to make them
//  easier to author and maintain without leaking cruft into the namespace
using Direction::details::kCardinals;
using Direction::details::kInterCardinals;
using Direction::details::kFineCardinals;
using Direction::details::kValidDirections;
using Direction::details::kCardinalConflicts;

// Switch statements warn if you don't handle all cases
// USAGE: 'case RF_FINE_CARDINAL_SWITCH_SUPPRESSION:'
// NOTE: While you can easily target and suppress warnings with MSVC, since
//  Clang is a bargain bin compiler it provides no good option for narrow
//  suppression, hence this macro
// clang-format off
#define RF_FINE_CARDINAL_SWITCH_SUPPRESSION \
	/*case*/ ::RF::math::compass::Direction::NNE: \
	case ::RF::math::compass::Direction::ENE: \
	case ::RF::math::compass::Direction::SSE: \
	case ::RF::math::compass::Direction::ESE: \
	case ::RF::math::compass::Direction::NNW: \
	case ::RF::math::compass::Direction::WNW: \
	case ::RF::math::compass::Direction::SSW: \
	case ::RF::math::compass::Direction::WSW /*:*/
// clang-format on

///////////////////////////////////////////////////////////////////////////////
}
