#pragma once
#include "project.h"

#include "Communication/CommunicationFwd.h"


namespace RF::sync {
///////////////////////////////////////////////////////////////////////////////

// Used for stretch-container sizing
inline constexpr size_t kStreamCountGuess = 10;

using ConnectionIdentifier = comm::EndpointIdentifier;
inline constexpr ConnectionIdentifier kInvalidConnectionIdentifier = {};

struct RollbackInputPack;

///////////////////////////////////////////////////////////////////////////////
}
