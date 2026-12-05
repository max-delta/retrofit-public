#pragma once
#include "rftl/extension/stretch_vector.h"
#include "rftl/flat_set"
#include "rftl/functional"


namespace rftl {
///////////////////////////////////////////////////////////////////////////////

template<typename Element, size_t ElementCapacity>
using stretch_set = flat_set<Element, less<Element>, stretch_vector<Element, ElementCapacity>>;

///////////////////////////////////////////////////////////////////////////////
}
