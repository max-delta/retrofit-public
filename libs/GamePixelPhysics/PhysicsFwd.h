#pragma once
#include "project.h"

#include "core/meta/BitwiseEnums.h"

#include "core_math/CompassFwd.h"
#include "core_math/MathFwd.h"


namespace RF::phys {
///////////////////////////////////////////////////////////////////////////////

namespace Direction {
// TODO: Remove this alias and fix usages
using math::compass::Direction::Value;
}


// Coordinates are +X=right, +Y=down (scanlines)
using CoordElem = int16_t;
using Coord = math::Vector2<CoordElem>;
using Vec2 = math::Vector2<CoordElem>;
using AABB = math::AABB4<CoordElem>;

///////////////////////////////////////////////////////////////////////////////
}
