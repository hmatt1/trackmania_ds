// 0x02092e38..0x02093408 (.text), 0x020e1450..0x020e146c (.data): one translation unit. All of it is ARM code. Its
// .bss is empty in the ROM (0x020ffc54): its copies of three tag tables' s_instance are dropped by the link.
//
// FrontEndMode, the first of the three objects behind GameModes's interface (src/core/game_modes.cpp, its vtable in
// src/core/in_game_mode.cpp). Its enter sets the screens and the sound up from the save tables' record and creates two of
// overlay 2's singletons and VehicleAndTrackNames (vehicleAndTrackNames); its leave deletes them, releases the 11th resource table's
// entries and empties three tag tables. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "network_game.h"
#include "network_link.h"
#include "save_tables.h"
#include "state_machine.h"
#include "graphics_manager.h"
#include "sound_system.h"
#include "audio_manager.h"
#include "menus/text_table.h"
#include "heap_control.h"

#include <nitro/code32.h>

#include "clear_name_storage.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceSetup;
extern "C" RaceSetup* raceSetup;

// Profile (src/io/save_tables.h) in place of a view; Profile was Unk_02093194_Rec (a view) here.

// HeapControl (src/core/heap_control.h) in place of a view; HeapControl was Unk_020e061c_I (a view) here.

// src/resources/early_template_copies.cpp has its functions.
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
// REVISIT: src/sound/audio_manager.cpp defines it with no parameter (it is empty); the ROM passes audioManager here.
void func_0203d938(AudioManager* self);
void raceSetupReset(RaceSetup* self);
}

// ---- the unit ----

// HeapControl's onModeEnter/onModeLeave (heapControl, src/core/game_allocator.cpp; empty in this build) are called while this is set (src/core/in_game_mode.cpp has its own).
// EVIDENCE: FrontEndMode::enter/leave call heapControl->onModeEnter(1)/onModeLeave only while it is set (1). Was
//   data_020e1450.
u8 frontEndModeNotifiesHeap = 1;

// The interface of GameModes's objects.
#include "game_modes.h"

// EVIDENCE: mode 0 of GameModes: enter loads overlay 3 (application->switchToOverlay3, where the front end's screens
//   are), the front end's texts (textTableLoad 1), menu sounds and states (stateMachine->loadAll(1)) and creates
//   menuState; leave deletes them. Was Unk_02093408.
struct FrontEndMode : GameMode {
    FrontEndMode();
    virtual void enter();
    virtual void leave();
    // NOTE: inline only for the order of its copies (D1, D0, as InGameMode's in src/core/in_game_mode.cpp;
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions").
    virtual ~FrontEndMode() {}
};

FrontEndMode::FrontEndMode() : GameMode(0) {}

void FrontEndMode::enter() {
    GraphicsManagerBase* graphicsManager_;
    SaveTables* tables;
    Profile* rec;
    application->switchToOverlay3();
    application->multiUpdate = 0;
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
    if (tables->hasProfile) {
        rec = (Profile*)tables->tables[tables->profile * 3].table;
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

