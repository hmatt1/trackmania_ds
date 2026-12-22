// 0x0209d39c..0x0209d598 (.text), 0x020e1c24..0x020e1c40 (.data): one translation unit, all ARM code.
//
// EditorMode, the third of the objects behind GameModes's interface (src/core/game_modes.cpp; its number 2).
// Its enter sets up the graphics manager (two modes, three colours through slot 48) and the fade; its leave stops the
// fade and goes on through application. The functions come in the reverse of their order here, after the class's
// destructor copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "graphics_manager.h"
#include "audio_manager.h"
#include "heap_control.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// HeapControl (src/core/heap_control.h) in place of a view; HeapControl was Unk_020e061c_I (a view) here.

extern "C" {
void audioManagerUnloadSounds(AudioManager* self);
// REVISIT: src/sound/audio_manager.cpp defines these two with no parameter (func_0203d934 is empty); the ROM passes
// audioManager.
void func_0203d934(AudioManager* self);
void audioManagerLoadEditorSounds(AudioManager* self);
}

// ---- the unit ----

// HeapControl's onModeEnter/onModeLeave (heapControl, src/core/game_allocator.cpp; empty in this build) are called while this is set (as inGameModeNotifiesHeap in src/core/in_game_mode.cpp).
// EVIDENCE: GameMode 2's (Unk_0209d574, now EditorMode) enter/leave call heapControl->onModeEnter(3)/onModeLeave only while it is set
//   (1). Was data_020e1c24.
u8 gameMode2NotifiesHeap = 1;

// The interface of GameModes's objects.
#include "game_modes.h"

// NOTE: mode 2 of GameModes; enter loads the editor's sounds (audioManagerLoadEditorSounds) and sets the graphics
//   manager up, loading no overlay; but no switchMode / saveScreenStart call found passes mode 2 (the track editor,
//   state 0x56, is entered with mode 1), so what it is for is not shown. Placeholder kept.
// Was Unk_0209d574.
struct EditorMode : GameMode {
    EditorMode();
    virtual void enter();
    virtual void leave();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~EditorMode() {}
};

EditorMode::EditorMode() : GameMode(2) {}

void EditorMode::enter() {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->setDisplayMode(1);
    graphicsManager_->setMainOnBottom(1);
    if (gameMode2NotifiesHeap) {
        heapControl->onModeEnter(3);
    }
    FxColor ambient(0xf6, 0xf6, 0xf6, 0x1000);
    FxColor diffuse(0xa14, 0xa14, 0xa14, 0x1000);
    FxColor specular;
    graphicsManager_->setMaterialColors(0, 15, ambient, diffuse, specular);
    func_0203d934(audioManager);
    audioManagerLoadEditorSounds(audioManager);
}

void EditorMode::leave() {
    audioManagerUnloadSounds(audioManager);
    if (gameMode2NotifiesHeap) {
        heapControl->onModeLeave();
    }
    application->setLayers(TRUE, 0, 0);
}
