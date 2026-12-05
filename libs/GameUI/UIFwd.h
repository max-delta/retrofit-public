#pragma once
#include "project.h"

#include "core/macros.h"

#include "rftl/extension/stretch_set.h"
#include "rftl/unordered_set"
#include "rftl/vector"


namespace RF::ui {
///////////////////////////////////////////////////////////////////////////////

enum class Orientation : uint8_t
{
	Horizontal = 0,
	Vertical
};

namespace Justification {
enum Value : uint8_t
{
	Invalid = 0,

	Top = 1 << 3,
	Middle = 1 << 4,
	Bottom = 1 << 5,

	Left = 1 << 0,
	Center = 1 << 1,
	Right = 1 << 2,

	TopLeft = Top | Left,
	TopCenter = Top | Center,
	TopRight = Top | Right,
	MiddleLeft = Middle | Left,
	MiddleCenter = Middle | Center,
	MiddleRight = Middle | Right,
	BottomLeft = Bottom | Left,
	BottomCenter = Bottom | Center,
	BottomRight = Bottom | Right
};
}

using FocusEventType = uint8_t;
namespace focusevent {
enum : FocusEventType
{
	Invalid = 0,

	Notification_FocusLost,
	Notification_FocusGained,

	Command_NavigateUp,
	Command_NavigateDown,
	Command_NavigateLeft,
	Command_NavigateRight,

	Command_NavigateToPreviousGroup,
	Command_NavigateToNextGroup,
	Command_NavigateToFirst,
	Command_NavigateToLast,

	// Custom types should start at this value
	BEGIN_CUSTOM_TYPES
};
}

// Used for stretch-container sizing
inline constexpr size_t kFocusDepthGuess = 10;
inline constexpr size_t kContainerCountGuess = 20;

using ContainerID = uint64_t;
inline constexpr ContainerID kInvalidContainerID = 0;
inline constexpr ContainerID kRootContainerID = 1;
using ContainerIDList = rftl::vector<ContainerID>;
using ContainerIDSet = rftl::stretch_set<ContainerID, kContainerCountGuess>;

using AnchorID = uint64_t;
inline constexpr AnchorID kInvalidAnchorID = 0;
using AnchorIDList = rftl::vector<AnchorID>;
using AnchorIDSet = rftl::unordered_set<AnchorID>;

using FontPurposeID = uint16_t;
inline constexpr FontPurposeID kInvalidFontPurposeID = 0;

class ContainerManager;
class Controller;
class FontRegistry;
class FocusTree;
class FocusManager;

struct Container;
struct Anchor;
struct FocusKey;
struct FocusEvent;
struct FocusTarget;
struct FocusTreeNode;
struct Font;
struct UIContext;
struct UIConstContext;

struct BorderFrameShape;

// NOTE: Need to declare namespace before aliasing or wrapping
namespace controller {
};

///////////////////////////////////////////////////////////////////////////////
}
