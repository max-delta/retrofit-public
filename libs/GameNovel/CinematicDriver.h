#pragma once
#include "project.h"

#include "GameNovel/NovelFwd.h"
#include "GameNovel/ui/UIFwd.h"

#include "GameScene/Scene.h"
#include "GameScene/SceneDriver.h"

#include "GameDialogue/DialogueFwd.h"

#include "PPU/FramePackRef.h"
#include "PPU/TileLayer.h"

#include "core/ptr/weak_ptr.h"
#include "core/macros.h"

#include "rftl/extension/string_hash.h"
#include "rftl/functional"
#include "rftl/unordered_map"
#include "rftl/string_view"


namespace RF::novel::ui::controller {
class DialogueBox;
class SceneCanvas;
}

namespace RF::novel {
///////////////////////////////////////////////////////////////////////////////

// Uses a dialogue sequence to drive UI elements that are normally associated
//  with cutscenes, cinematics, and visual novels
class GAMENOVEL_API CinematicDriver
{
	RF_NO_COPY( CinematicDriver );

	//
	// Types and constants
public:
	struct LocalizedText
	{
		rftl::string mText;
		bool mIsRightToLeft = false;
	};

	using OnEntrySig = void( dialogue::DialogueEntry const& entry );
	using OnEntryFunc = rftl::function<OnEntrySig>;
	using LocalizeSig = LocalizedText( dialogue::DialogueEntry const& entry );
	using LocalizeFunc = rftl::function<LocalizeSig>;

	// NOTE: These are pointer-hashed string views, because they are expected
	//  to be backed by the strings in the sequence, and thus do not need an
	//  extra allocation
	using SceneData =
		rftl::unordered_map<
			rftl::string_view,
			scene::Scene,
			rftl::string_ptr_only_hash_equals,
			rftl::string_ptr_only_hash_equals>;
	using FramePackByExpression =
		rftl::unordered_map<
			rftl::string_view,
			gfx::ppu::FramePackRef,
			rftl::string_ptr_only_hash_equals,
			rftl::string_ptr_only_hash_equals>;
	using FramePacksByCharacter =
		rftl::unordered_map<
			rftl::string_view,
			FramePackByExpression,
			rftl::string_ptr_only_hash_equals,
			rftl::string_ptr_only_hash_equals>;

	struct SequenceParams
	{
		WeakPtr<dialogue::DialogueSequence const> mSequence = nullptr;
		SceneData mSceneData = {};
		FramePacksByCharacter mFramePacksByCharacter = {};
	};

	struct TickParams
	{
		OnEntryFunc mOnCommand = nullptr;
		OnEntryFunc mOnScene = nullptr;
		OnEntryFunc mOnSpeech = nullptr;

		LocalizeFunc mLocalizeSpeech = nullptr;
	};

	struct Context
	{
		RF_NO_COPY( Context );
		explicit Context( ui::UIContext& uiContext );

		ui::UIContext& mUIContext;
	};

	//
	// Public methods
public:
	CinematicDriver() = delete;
	explicit CinematicDriver( SequenceParams&& sequenceParams );

	// Examines the current state of the cinematic
	CinematicState EvaluateCurrentState() const;

	// Queue up actions to take on the next tick
	void QueueActions( CinematicActions::Value actions );

	// Ticks the cinematic, performing any operations that are queued up or
	//  take multiple frames to progress through
	void TickCinematic( Context const& context, TickParams& params );
	void TickCinematic( ui::UIContext& uiContext, TickParams& params );
	void TickCinematic( ui::UIContext& uiContext );

	// Change the sequence and cause a harsh reset, as it is impractical to try
	//  and collision-resolve an incoming sequence with the state and
	//  progression of the current sequence
	void ChangeSequence( SequenceParams&& sequenceParams );

	// Essentially performs a complete rewind back to the head of the sequence
	void ResetProgression();

	// This scene canvas will be driven to show the various backgrounds
	// NOTE: After setting, the scene will not automatically update to the
	//  most recent data, that will require an advance, so it is expected
	//  that this is set before the cinematic really begins
	void SetSceneCanvas( WeakPtr<ui::controller::SceneCanvas> sceneCanvas );
	void UnsetSceneCanvas();

	// This dialogue box will be driven to emit the text and portraiture
	// NOTE: After setting, the dialogue box will not automatically update
	//  to the most recent text, that will require an advance, so it is
	//  expected that this is set before the cinematic really begins
	void SetDialogueBox( WeakPtr<ui::controller::DialogueBox> dialogueBox );
	void UnsetDialogueBox();


	//
	// Private methods
private:
	// Returns true if can be sub-ticked again
	bool SubTickCinematic( Context const& context, TickParams& params );
	bool SubTickCinematic_Advance( Context const& context, TickParams& params );
	bool SubTickCinematic_Advance_Command( Context const& context, TickParams& params, dialogue::DialogueEntry const& entry );
	bool SubTickCinematic_Advance_Scene( Context const& context, TickParams& params, dialogue::DialogueEntry const& entry );
	bool SubTickCinematic_Advance_Speech( Context const& context, TickParams& params, dialogue::DialogueEntry const& entry );

	dialogue::DialogueEntry const& ConsumeNextEntry();


	//
	// Private data
private:
	SequenceParams mSequenceParams;
	size_t mNextEntryToProcess = 0;

	WeakPtr<ui::controller::DialogueBox> mDialogueBox;
	WeakPtr<ui::controller::SceneCanvas> mSceneCanvas;

	scene::SceneDriver mSceneDriver;
	UniquePtr<novel::ui::CanvasHook const> mCanvasHook;

	CinematicActions::Value mQueuedActions = CinematicActions::Invalid;
};

///////////////////////////////////////////////////////////////////////////////
}
