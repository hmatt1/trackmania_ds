// 0x0209d39c..0x0209d598 (.text), 0x020e1c24..0x020e1c40 (.data): one translation unit, all ARM code.
//
// Unk_0209d574, the third of the objects behind GameModes's interface (src/unk_02091d48.cpp; its number 2).
// Its enter sets up the graphics manager (two modes, three colours through slot 48) and the fade; its leave stops the
// fade and goes on through application. The functions come in the reverse of their order here, after the class's
// destructor copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// HeapControl's interface (heapControl), as src/unk_02091efc.cpp declares it.
// EVIDENCE: a view of HeapControl (heapControl, src/unk_020771d0.cpp). Was Unk_020e061c_I.
struct HeapControlView {
    virtual void onModeEnter(int mode);
    virtual void onModeLeave();
    virtual void vf2();
    virtual void trimHeap();
};
extern "C" HeapControlView* heapControl;

extern "C" {
void audioManagerUnloadSounds(AudioManager* self);
// REVISIT: src/unk_0203d16c.cpp defines these two with no parameter (func_0203d934 is empty); the ROM passes
// audioManager.
void func_0203d934(AudioManager* self);
void audioManagerLoadEditorSounds(AudioManager* self);
}

// ---- the unit ----

// HeapControl's onModeEnter/onModeLeave (heapControl, src/unk_020771d0.cpp; empty in this build) are called while this is set (as inGameModeNotifiesHeap in src/unk_02091efc.cpp).
// EVIDENCE: GameMode 2's (Unk_0209d574) enter/leave call heapControl->onModeEnter(3)/onModeLeave only while it is set
//   (1). Was data_020e1c24.
u8 gameMode2NotifiesHeap = 1;

// The interface of GameModes's objects, as src/unk_02091efc.cpp declares it (its vtable and destructor copies
// are that object's, the first in link order).
// REVISIT: a shared header for the interface and its three classes would replace the partial declarations.
struct GameMode {
    u32 index;  // See src/unk_02091efc.cpp. Was unk_04.

    GameMode(u32 index_) : index(index_) {}
    virtual void enter() = 0;
    virtual void leave() = 0;
    virtual ~GameMode() {}
};

// NOTE: mode 2 of GameModes; enter loads the editor's sounds (audioManagerLoadEditorSounds) and sets the graphics
//   manager up, loading no overlay; but no switchMode / saveScreenStart call found passes mode 2 (the track editor,
//   state 0x56, is entered with mode 1), so what it is for is not shown. Placeholder kept.
struct Unk_0209d574 : GameMode {
    Unk_0209d574();
    virtual void enter();
    virtual void leave();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~Unk_0209d574() {}
};

Unk_0209d574::Unk_0209d574() : GameMode(2) {}

void Unk_0209d574::enter() {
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

void Unk_0209d574::leave() {
    audioManagerUnloadSounds(audioManager);
    if (gameMode2NotifiesHeap) {
        heapControl->onModeLeave();
    }
    application->setLayers(TRUE, 0, 0);
}
