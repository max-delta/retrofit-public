#include "stdafx.h"
#include "DevTestFileExplorer.h"

#include "cc3o3/Common.h"
#include "cc3o3/appstates/InputHelpers.h"
#include "cc3o3/dev/DevDrawHelpers.h"
#include "cc3o3/dev/DevTestHelpers.h"
#include "cc3o3/ui/UIFwd.h"

#include "AppCommon_GraphicalClient/Common.h"

#include "GameUI/FontRegistry.h"

#include "PPU/PPUController.h"

#include "PlatformFilesystem/VFS.h"

#include "core/ptr/default_creator.h"

#include "rftl/extension/algorithms.h"


namespace RF::cc::appstate {
///////////////////////////////////////////////////////////////////////////////

struct DevTestFileExplorer::InternalState
{
	RF_NO_COPY( InternalState );
	InternalState() = default;

	enum class PathType : uint8_t
	{
		Invalid = 0,
		Current,
		Parent,
		Mount,
		Folder,
		File,
	};

	struct PathEntry
	{
		RF_DEFAULT_EQUALS( PathEntry );

		file::VFSPath mPath;
		PathType mType = PathType::Invalid;

		bool operator<( PathEntry const& rhs ) const
		{
			if( this->mType == rhs.mType )
			{
				return this->mPath < rhs.mPath;
			}
			return this->mType < rhs.mType;
		}
	};

	using PathCache = rftl::vector<PathEntry>;
	PathCache mPathCache;

	file::VFSPath mCurrentDirectory;

	size_t mIndex = 0;
};

///////////////////////////////////////////////////////////////////////////////

void DevTestFileExplorer::OnEnter( AppStateChangeContext& context )
{
	mInternalState = DefaultCreator<InternalState>::Create();
	InternalState& internalState = *mInternalState;
	gfx::ppu::PPUController& ppu = *app::gGraphics;

	ppu.DebugSetBackgroundColor( developer::kDevTestBackgroundColor );

	internalState.mCurrentDirectory = file::VFS::kRoot;
}



void DevTestFileExplorer::OnExit( AppStateChangeContext& context )
{
	app::gGraphics->DebugClearBackgroundColor();

	mInternalState = nullptr;
}



void DevTestFileExplorer::OnTick( AppStateTickContext& context )
{
	InternalState& internalState = *mInternalState;

	gfx::ppu::PPUController& ppu = *app::gGraphics;
	file::VFS const& vfs = *app::gVfs;

	ui::Font const font = app::gFontRegistry->SelectBestFont( ui::font::NarrowQuarterTileMono, ppu.GetCurrentZoomFactor() );
	RF_DEV_DRAWTEXT_HELPERS( ppu, font, false );

	drawText( 1, 1, "DEV TEST - FILESYSTEM" );

	using PathType = InternalState::PathType;
	using PathEntry = InternalState::PathEntry;
	using PathCache = InternalState::PathCache;
	static constexpr file::VFSMount::Permissions kPermissions = file::VFSMount::Permissions::ReadOnly;
	PathCache& pathCache = internalState.mPathCache;
	file::VFSPath& curDir = internalState.mCurrentDirectory;

	// Make sure we're always at or within the root
	if( curDir.IsDescendantOf( file::VFS::kRoot ) == false && curDir != file::VFS::kRoot )
	{
		RFLOG_ERROR( curDir, RFCAT_CC3O3, "File explorer attempted to escape chroot!" );
		curDir = file::VFS::kRoot;
	}

	// Ensure cache is built
	if( pathCache.empty() )
	{
		// Wipe the cache
		pathCache = {};

		// Rebuild the mounts
		rftl::vector<file::VFSPath> const mounts = vfs.DebugGetMountPoints( kPermissions );

		// Check if we're at or in a mount
		bool isMounted = false;
		for( file::VFSPath const& mount : mounts )
		{
			if( curDir == mount || curDir.IsDescendantOf( mount ) )
			{
				isMounted = true;
				break;
			}
		}

		// If the current directory isn't mounted, don't try to enumerate it
		rftl::vector<file::VFSPath> files;
		rftl::vector<file::VFSPath> folders;
		if( isMounted )
		{
			vfs.EnumerateDirectory(
				curDir,
				kPermissions,
				files,
				folders );
		}

		// Rebuild the cache
		pathCache.emplace_back( file::VFSPath( "." ), PathType::Current );
		pathCache.emplace_back( file::VFSPath( ".." ), PathType::Parent );
		for( file::VFSPath const& mount : mounts )
		{
			if( mount.IsImmediateDescendantOf( curDir ) == false )
			{
				continue;
			}
			pathCache.emplace_back( mount, PathType::Mount );
		}
		for( file::VFSPath const& folder : folders )
		{
			RF_ASSERT( folder.IsImmediateDescendantOf( curDir ) );
			pathCache.emplace_back( folder, PathType::Folder );
		}
		for( file::VFSPath const& file : files )
		{
			RF_ASSERT( file.IsImmediateDescendantOf( curDir ) );
			pathCache.emplace_back( file, PathType::File );
		}
		rftl::sort_and_unique( pathCache );
	}

	size_t& index = internalState.mIndex;
	bool shouldExecuteEntry = false;

	// NOTE: Clamping index here AND after navigation, since changing
	//  directories might shrink the list, and we want that to have a
	//  clamp-like behavior instead of a rollover-like behavior
	index = math::Clamp<size_t>( 0, index, pathCache.size() - 1 );

	rftl::vector<ui::FocusEventType> const focusEvents = InputHelpers::GetMainMenuInputToProcess();
	for( ui::FocusEventType const& focusEvent : focusEvents )
	{
		switch( focusEvent )
		{
			case ui::focusevent::Command_NavigateToNextGroup:
				index += 10;
				break;
			case ui::focusevent::Command_NavigateToPreviousGroup:
				index -= 10;
				break;
			case ui::focusevent::Command_NavigateToFirst:
				index = 0;
				break;
			case ui::focusevent::Command_NavigateToLast:
				index = pathCache.size() - 1;
				break;
			case ui::focusevent::Command_ActivateCurrentFocus:
				shouldExecuteEntry = true;
				break;
			case ui::focusevent::Command_CancelCurrentFocus:
				developer::LeaveDevTest( context );
				break;
			default:
				break;
		}

		bool increase = focusEvent == ui::focusevent::Command_NavigateUp;
		bool decrease = focusEvent == ui::focusevent::Command_NavigateDown;
		if( increase || decrease )
		{
			RF_ASSERT( increase != decrease );
			// NOTE: Inverted list, down increases
			int64_t const tentative = math::integer_cast<int64_t>( index ) + ( increase ? -1 : 1 );
			index =
				tentative >= 0 ?
				math::integer_cast<size_t>( tentative ) :
				rftl::numeric_limits<size_t>::max();
		}
	}

	// Select the entry from the list of all available
	if( index == pathCache.size() )
	{
		// At end of list, rollover by only one (assume forward past end)
		index = 0;
	}
	else if( index > pathCache.size() )
	{
		// Rollover by a lot (assume backwards past front)
		index = pathCache.size() - 1;
	}
	index = math::Clamp<size_t>( 0, index, pathCache.size() - 1 );
	PathEntry const& currentSelection = pathCache.at( index );

	uint8_t x = 0;
	uint8_t y = 0;

	auto const drawPaths = [&x, &y, &drawColorText, &pathCache, index]() -> void
	{
		static constexpr size_t kSpread = 8;
		bool const upperFit = index >= kSpread;
		bool const LowerFit = index + kSpread < pathCache.size();
		size_t const upper = upperFit ? index - kSpread : 0;
		size_t const upperPad = upperFit ? 0 : kSpread - ( index - upper );
		size_t const lower = LowerFit ? index + kSpread : pathCache.size() - 1;
		size_t const lowerPad = LowerFit ? 0 : kSpread - ( lower - index );
		for( size_t i = 0; i < upperPad; i++ )
		{
			drawColorText( x, y, math::Color3u8::kGray75, " . . ." );
			y++;
		}
		for( size_t i = upper; i <= lower; i++ )
		{
			PathEntry const& entry = pathCache.at( i );

			// Color based on type
			math::Color3u8 color;
			switch( entry.mType )
			{
				case PathType::Current:
				case PathType::Parent:
					color = developer::kDevTestForegroundColor;
					break;
				case PathType::Mount:
					color = math::Color3u8::kOrange;
					break;
				case PathType::Folder:
					color = math::Color3u8::kYellow;
					break;
				case PathType::File:
					color = math::Color3u8::kCyan;
					break;
				case PathType::Invalid:
				default:
					RF_DBGFAIL();
					color = math::Color3u8::kRed;
					break;
			}

			drawColorText( x, y, color, "{}{}",
				i == index ? '*' : ' ',
				entry.mPath );
			y++;
		}
		for( size_t i = 0; i < lowerPad; i++ )
		{
			drawColorText( x, y, math::Color3u8::kGray75, " . . ." );
			y++;
		}
	};

	x = 2;
	y = 2;
	drawPaths();

	if( shouldExecuteEntry )
	{
		switch( currentSelection.mType )
		{
			case PathType::Current:
				// Just do a rebuild
				break;
			case PathType::Parent:
				curDir.GoUp();
				break;
			case PathType::Mount:
			case PathType::Folder:
				curDir = currentSelection.mPath;
				break;
			case PathType::File:
				RF_TODO_BREAK();
				break;
			case PathType::Invalid:
			default:
				RF_DBGFAIL();
				break;
		}

		// Wipe out the path cache after any execution, to trigger a rebuild
		pathCache = {};
	}
}

///////////////////////////////////////////////////////////////////////////////
}
