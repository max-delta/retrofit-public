#pragma once
#include "rftl/extension/stretch_vector.h"
#include "rftl/flat_map"
#include "rftl/functional"


namespace rftl {
///////////////////////////////////////////////////////////////////////////////

template<typename Key, typename Mapped, size_t ElementCapacity>
using stretch_map = flat_map<Key, Mapped, less<Key>, stretch_vector<Key, ElementCapacity>, stretch_vector<Mapped, ElementCapacity>>;

///////////////////////////////////////////////////////////////////////////////
}
