// 0x02092e38..0x02093408 (.text), 0x020e1450..0x020e146c (.data): one translation unit. All of it is ARM code. Its
// .bss is empty in the ROM (0x020ffc54): its copies of three tag tables' s_instance are dropped by the link.
//
// FrontEndMode, the first of the three objects behind GameModes's interface (src/unk_02091d48.cpp, its vtable in
// src/unk_02091efc.cpp). Its enter sets the screens and the sound up from the save tables' record and creates two of
// overlay 2's singletons and VehicleAndTrackNames (vehicleAndTrackNames); its leave deletes them, releases the 11th resource table's
// entries and empties three tag tables. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020ded30.h"
#include "unk_020f35d0.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>

#include "unk_020923ac.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceSetup;
extern "C" RaceSetup* raceSetup;

// The save tables' record of the current profile (SaveTables::tables[profile * 3]); only what this file reads.
// It is Profile (src/unk_02042600.h: Profile is SaveTables::tables[profile * 3]); the fields are read through a cast
// (as in src/unk_02091efc.cpp).
// EVIDENCE: a partial view of Profile (src/unk_02042600.h), the current profile's record. Was Unk_02093194_Rec.
struct ProfileView {
    u8 unk_00[0x23];
    u8 menuMusic;  // See src/unk_02042600.h (Profile). Was unk_23.
    u8 menuSounds;  // See src/unk_02042600.h (Profile). Was unk_24.
    u8 unk_25[2];
    u8 ambient;  // See src/unk_02042600.h (Profile). Was unk_27.
    s32 soundMode;  // See src/unk_02042600.h (Profile). Was unk_28.
};

// EVIDENCE: a view of HeapControl (heapControl, src/unk_020771d0.cpp). Was Unk_020e061c_I.
struct HeapControlView {
    virtual void onModeEnter(int mode);
    virtual void onModeLeave();
    virtual void vf2();
    virtual void trimHeap();
};
extern "C" HeapControlView* heapControl;

// src/unk_02006600.cpp has its functions.
struct VehicleAndTrackNames {
    u8 unk_00[0x18];
    VehicleAndTrackNames();
    ~VehicleAndTrackNames();
};

struct BackgroundFader {
    virtual ~BackgroundFader();
    u8 unk_04[0x34];
    BackgroundFader();
};

struct MenuState {
    u8 unk_00[0x44];
    MenuState();
    // REVISIT: declared only so that delete tests the pointer first, as the ROM does (with none, it does not).
    ~MenuState() {}
};

extern "C" {
extern VehicleAndTrackNames* vehicleAndTrackNames;
extern BackgroundFader* backgroundFader;
extern MenuState* menuState;

void audioManagerSetSoundsOn(AudioManager* self, u8 enable, fx32 fadeSeconds);
void audioManagerSetAmbientOn(AudioManager* self, u8 enable);
void audioManagerSetMusicOn(AudioManager* self, u8 enable, fx32 fadeSeconds, s32 track);
void audioManagerUnloadSounds(AudioManager* self);
void audioManagerLoadMenuSounds(AudioManager* self);
// REVISIT: src/unk_0203d16c.cpp defines it with no parameter (it is empty); the ROM passes audioManager here.
void func_0203d938(AudioManager* self);
void raceSetupReset(RaceSetup* self);
}

// ---- the unit ----

// HeapControl's onModeEnter/onModeLeave (heapControl, src/unk_020771d0.cpp; empty in this build) are called while this is set (src/unk_02091efc.cpp has its own).
// EVIDENCE: FrontEndMode::enter/leave call heapControl->onModeEnter(1)/onModeLeave only while it is set (1). Was
//   data_020e1450.
u8 frontEndModeNotifiesHeap = 1;

// The interface of GameModes's objects (src/unk_02091efc.cpp).
struct GameMode {
    u32 index;  // See src/unk_02091efc.cpp. Was unk_04.

    GameMode(u32 index_) : index(index_) {}
    virtual void enter() = 0;
    virtual void leave() = 0;
    virtual ~GameMode() {}
};

// EVIDENCE: mode 0 of GameModes: enter loads overlay 3 (application->switchToOverlay3, where the front end's screens
//   are), the front end's texts (textTableLoad 1), menu sounds and states (stateMachine->loadAll(1)) and creates
//   menuState; leave deletes them. Was Unk_02093408.
struct FrontEndMode : GameMode {
    FrontEndMode();
    virtual void enter();
    virtual void leave();
    // NOTE: inline only for the order of its copies (D1, D0, as InGameMode's in src/unk_02091efc.cpp;
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions").
    virtual ~FrontEndMode() {}
};

FrontEndMode::FrontEndMode() : GameMode(0) {}

void FrontEndMode::enter() {
    GraphicsManagerBase* graphicsManager_;
    SaveTables* tables;
    ProfileView* rec;
    application->switchToOverlay3();
    application->unk_44 = 0;
    graphicsManager_ = graphicsManager;
    graphicsManager_->setDisplayMode(4);
    graphicsManager_->setAutoClearMainText(0);
    graphicsManager_->setAutoClearSubText(0);
    graphicsManager_->clearMainText(0);
    graphicsManager_->clearSubText(0);
    if (frontEndModeNotifiesHeap) {
        heapControl->onModeEnter(1);
    }
    func_0203d938(audioManager);
    textTableLoad(textTable, 1);
    if (menuState == 0) {
        menuState = new MenuState();
    }
    if (backgroundFader == 0) {
        backgroundFader = new BackgroundFader();
    }
    stateMachine->loadAll(1);
    audioManagerLoadMenuSounds(audioManager);
    tables = saveTables;
    if (tables->unk_01) {
        rec = (ProfileView*)tables->tables[tables->profile * 3].table;
        audioManagerSetSoundsOn(audioManager, rec->menuSounds, 0);
        audioManagerSetMusicOn(audioManager, rec->menuMusic, 0, 1);
        audioManagerSetAmbientOn(audioManager, rec->ambient);
        s32 mode = 1;
        switch (rec->soundMode) {
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        }
        soundSystem->setSoundMode(mode);
    }
    raceSetupReset(raceSetup);
    if (vehicleAndTrackNames == 0) {
        vehicleAndTrackNames = new VehicleAndTrackNames();
    }
    networkLink->end(0);
    networkGame->inNetworkGame = 0;
}

void FrontEndMode::leave() {
    delete backgroundFader;
    backgroundFader = 0;
    delete vehicleAndTrackNames;
    vehicleAndTrackNames = 0;
    stateMachine->unloadAll(1);
    delete menuState;
    menuState = 0;
    textTableUnload(textTable);
    audioManagerUnloadSounds(audioManager);
    application->releaseLayers();
    ResourceTable<ScriptTable>::func_releaseAll_b();
    graphicsManager->releaseAllModels();
    graphicsManager->releaseAllAnims();
    graphicsManager->releaseAll2d();
    func_clearTable<LayerNames>();
    func_clearTable<GraphicsNames>();
    func_clearTable<AnimNames>();
    heapControl->trimHeap();
    if (frontEndModeNotifiesHeap) {
        heapControl->onModeLeave();
    }
    application->setLayers(TRUE, 0, 0);
}
