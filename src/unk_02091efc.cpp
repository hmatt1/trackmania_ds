// 0x02091efc..0x02092e38 (.text), 0x020e13c0..0x020e1450 (.data): one translation unit. All of it is ARM code. Its
// .bss is empty in the ROM (0x020ffc54): its copies of three tag tables' s_instance are dropped by the link.
//
// InGameMode, one of the three objects behind GameModes's interface (src/unk_02091d48.cpp). Its enter creates
// the singletons of a mode (most of them overlay 2's objects), sets them up from raceSetup's list and the save
// tables' record, and starts the screen fade; its leave deletes them again and clears three tag tables. The functions
// come in the reverse of their order here, then the interface's destructor copies and the list's at().
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc44.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_ov002_02110e00.h"

#include <nitro/code32.h>

#include "unk_020923ac.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// raceSetup's list (src/unk_020ffc58.h): 16-byte entries of a type (0..2), a name's number and two values.
struct RaceSetupPlayer {
    s32 kind;  // See src/unk_02093890.cpp. Was unk_00.
    s32 environment;  // See src/unk_02093890.cpp. Was unk_04.
    s32 carModel;  // See src/unk_02093890.cpp. Was unk_08.
    s32 ghostIndex;  // See src/unk_02093890.cpp. Was unk_0C.
};

struct RaceSetup {
    u8 unk_00[4];
    std::vector<RaceSetupPlayer> players;  // See src/unk_02093890.cpp. Was unk_04.
    s32 mode;  // See src/unk_02093890.cpp. Was unk_10.
    u8 unk_14[0xc];
    s32 environment;  // See src/unk_02093890.cpp. Was unk_20.
};

extern "C" RaceSetup* raceSetup;

// The save tables' record of the current profile (SaveTables::tables[profile * 3]); only what this file reads.
// It is Profile (src/unk_02042600.h: Profile is SaveTables::tables[profile * 3]); the fields are read through a cast.
// EVIDENCE: a partial view of Profile (src/unk_02042600.h), the current profile's record. Was Unk_02092458_Rec.
struct ProfileView {
    u8 unk_00[0xf];
    u8 rumble;  // See src/unk_02042600.h (Profile). Was unk_0F.
    u8 mainOnTop;  // See src/unk_02042600.h (Profile). Was unk_10.
    u8 unk_11[0x14];
    u8 raceMusic;  // See src/unk_02042600.h (Profile). Was unk_25.
    u8 raceSounds;  // See src/unk_02042600.h (Profile). Was unk_26.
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

// The collision world's interface (src/unk_0205e334.h); only its slot 15 is called here.
struct CollisionWorldBase {
    virtual ~CollisionWorldBase();
    virtual void createSphere();
    virtual void createBox();
    virtual void createPlane();
    virtual void createTrimesh();
    virtual void createTrimeshWithGrid();
    virtual void collideShapes();
    virtual void castSegment();
    virtual void setQueryMasks();
    virtual void queueSegment();
    virtual void castQueuedSegments();
    virtual void collideShape();
    virtual void addShape();
    virtual void removeShape();
    virtual void removeAllShapes();
};
template <class T>
struct CollisionWorldHolder {
    static T* s_instance;
};

struct RaceTrack {
    u8 unk_0000[0x24c4];
    RaceTrack();
    ~RaceTrack();
};

struct TriggerList {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual ~TriggerList();
    u8 unk_04[0x40];
    u8 testCameraTriggers;  // See src/unk_ov002_0210f770.cpp. Was unk_44.
    u8 unk_45[0x13];
    TriggerList();
};

struct ParticleManager {
    virtual ~ParticleManager();
    u8 unk_04[0xc];
    ParticleManager();
};

struct TrackPieceCatalog {
    u8 unk_00[0x18];
    TrackPieceCatalog();
    ~TrackPieceCatalog();
    void clearPieces();
};

struct TrackLoader {
    u8 unk_000[0x2b4];
    u32 bitCount;  // See src/unk_ov002_02128c58.cpp. Was unk_2B4.
    u32 bitPos;  // See src/unk_ov002_02128c58.cpp. Was unk_2B8.
    TrackLoader() : bitCount(0), bitPos(0) {}
    // REVISIT: declared only so that delete tests the pointer first, as the ROM does (with none, it does not).
    ~TrackLoader() {}
};

struct VehicleConfig {
    virtual ~VehicleConfig();
    u8 unk_004[0x2e8];
    VehicleConfig();
};

// src/unk_0209d598.cpp.
struct RecordingManager {
    u8 unk_00[0x18];
    RecordingManager();
    ~RecordingManager();
    void allocBuffer();
};

struct CarRumble {
    virtual ~CarRumble();
    u8 unk_04[0x44];
    CarRumble();
};

struct PadInput {
    virtual ~PadInput();
    u8 unk_04[0x30];
    s32 gearCount;  // See src/unk_020a7318.cpp. Was unk_34.
    PadInput();
};

struct PlayerCarList {
    u8 unk_00[0x10];
    PlayerCarList();
    ~PlayerCarList();
};

struct CameraManager {
    u8 unk_00[0x58];
    CameraManager();
    ~CameraManager();
};

struct TrackObjectSetup {
    u8 unk_00[0xc];
    TrackObjectSetup();
    ~TrackObjectSetup();
};

struct TrackScene {
    u8 unk_00[0x104];
    TrackScene();
    ~TrackScene();
};

// A player: one of the classes derived from the players' base class (src/unk_ov002_02110e00.h).
// EVIDENCE: a view of GhostPlayer (a Player with ghostIndex at 0xd0). Was Unk_02092458_Obj.
struct GhostPlayerView : Player {
    u8 unk_B4[0xd0 - 0xb4];
    s32 ghostIndex;  // See src/unk_ov002_02110e78.cpp (GhostPlayer; set only for ghosts here). Was unk_D0.
};

// EVIDENCE: a view of Gearbox (src/unk_020a58ac.h): the local player's CarPhysics::gearbox (the word at 0x308 of the
//   object at the player's 0xb4). Was Unk_02092458_308.
struct GearboxView {
    u8 unk_00[0x10];
    u8 automatic;  // See src/unk_020a58ac.h (Gearbox). Was unk_10.
    u8 unk_11[0xb];
    s32 gearCount;  // EVIDENCE: Gearbox::gears' size (MSL vector: data_ 0x18, size_ 0x1c, capacity_ 0x20), the car's forward gears. Was unk_1C.
};

extern "C" {
extern RaceTrack* raceTrack;
extern TriggerList* triggerList;
extern ParticleManager* particleManager;
extern TrackPieceCatalog* trackPieceCatalog;
extern TrackLoader* trackLoader;
extern VehicleConfig* vehicleConfig;
extern RecordingManager* recordingManager;
extern CarRumble* carRumble;
extern PadInput* padInput;
extern PlayerCarList* playerCarList;
extern CameraManager* cameraManager;
extern TrackObjectSetup* trackObjectSetup;
extern TrackScene* trackScene;

void audioManagerSetSoundsOn(AudioManager* self, u8 enable, fx32 fadeSeconds);
void audioManagerSetAmbientOn(AudioManager* self, u8 enable);
void audioManagerSetMusicOn(AudioManager* self, u8 enable, fx32 fadeSeconds, s32 track);
void audioManagerUnloadSounds(AudioManager* self);
void audioManagerLoadRaceSounds(AudioManager* self, s32 env, s32 horn, s32 soundMode);
// REVISIT: src/unk_0203d16c.cpp defines it with no parameter (it is empty); the ROM passes audioManager here.
void func_0203d930(AudioManager* self);
void raceSetupNextShuffledTrack(RaceSetup* self);
const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
void raceSetupReset(RaceSetup* self);
void padInputSetKeys(PadInput* self, int keyScheme, int swapHands);
void padInputReset(PadInput* self);
void carRumbleDisable(CarRumble* self);
void raceTrackSetFollowedPlayer(RaceTrack* self, s32 followedPlayer);
void raceTrackResetToStart(RaceTrack* self);
void raceTrackLoad(RaceTrack* self);
void raceHudLoadPalette(RaceHud* self);
void func_ov002_0211e7ac(TrackObjectSetup* self);
GhostPlayerView* playerManagerAddGhost(PlayerManager* self, BOOL flag);
GhostPlayerView* playerManagerAddNetworkPlayer(PlayerManager* self);
GhostPlayerView* playerManagerAddLocalPlayer(PlayerManager* self);
void playerManagerLoadAll(PlayerManager* self);
void trackSceneUnload(TrackScene* p);
void trackSceneLoad(TrackScene* p);
void func_ov002_02122338(TrackScene* p);
}
static inline void clearPieces(TrackPieceCatalog* self) {
    self->clearPieces();
}

// ---- the unit ----

// HeapControl's onModeEnter/onModeLeave (heapControl, src/unk_020771d0.cpp; empty in this build) are called while this is set.
// EVIDENCE: InGameMode::enter/leave call heapControl->onModeEnter(2)/onModeLeave only while it is set (1). Was
//   data_020e13c0.
u8 inGameModeNotifiesHeap = 1;

// The interface of GameModes's objects (src/unk_02091d48.cpp declares only its first two functions; its vtable
// 0x020e13dc and destructor copies are this object's, the first in link order).
// REVISIT: a shared header for the interface and its three classes would replace the two partial declarations.
struct GameMode {
    // EVIDENCE: the mode's number in GameModes::modes, which picks it by that number (FrontEndMode 0, this one 1,
    //   0x0209d574's 2; each constructor passes its own). Nothing reads it. Was unk_04.
    u32 index;

    GameMode(u32 index_) : index(index_) {}
    virtual void enter() = 0;
    virtual void leave() = 0;
    virtual ~GameMode() {}
};

// EVIDENCE: mode 1 of GameModes: enter loads overlay 2 (application->switchToOverlay2), the race texts
//   (textTableLoad 2), the track (trackSceneLoad, raceTrackLoad), raceSetup's players, the HUD and the race sounds,
//   and the states of overlay 2 (stateMachine->loadAll(2)); leave deletes them. The races (switchMode(1, 0x27 /
//   0x29 / 0x59 / 0x5a ...)) and the track editor (switchMode(1, 0x56, 1)) run under it, so "in game" rather than
//   "race". Was Unk_02092da0.
struct InGameMode : GameMode {
    InGameMode();
    virtual void enter();
    virtual void leave();
    // NOTE: inline only for the order of its copies (D1, D0, at the start of the object as in the ROM); defined
    // out of line it gives D0 before D1. docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline
    // functions".
    virtual ~InGameMode() {}
};

InGameMode::InGameMode() : GameMode(1) {}

void InGameMode::enter() {
    s32 last;
    ProfileView* rec;
    GraphicsManagerBase* gfx;
    u32 i;
    RaceSetup* list;
    PlayerManager* players;
    SaveTables* tables;
    application->newRandomSeeds();
    application->switchToOverlay2();
    tables = saveTables;
    rec = (ProfileView*)tables->tables[tables->profile * 3].table;
    gfx = graphicsManager;
    list = raceSetup;
    gfx->setDisplayMode(1);
    if (list->mode != 7 && list->mode != 6) {
        gfx->setMainOnBottom(rec->mainOnTop == 0);
    }
    if (list->mode == 3) {
        raceSetupReset(list);
        list->mode = 3;
        raceSetupNextShuffledTrack(list);
    }
    gfx->setAutoClearMainText(0);
    gfx->setAutoClearSubText(0);
    gfx->clearMainText(0);
    gfx->clearSubText(0);
    gfx->setManualSort(1);
    if (inGameModeNotifiesHeap) {
        heapControl->onModeEnter(2);
    }
    audioManagerSetSoundsOn(audioManager, rec->raceSounds, 0);
    audioManagerSetMusicOn(audioManager, rec->raceMusic, 0, 0);
    audioManagerSetAmbientOn(audioManager, rec->ambient);
    func_0203d930(audioManager);
    application->showLoadingScreen(TRUE, list->environment + 1, 1);
    textTableLoad(textTable, 2);
    if (trackLoader == 0) {
        trackLoader = new TrackLoader();
    }
    if (padInput == 0) {
        padInput = new PadInput();
    }
    if (particleManager == 0) {
        particleManager = new ParticleManager();
    }
    if (cameraManager == 0) {
        cameraManager = new CameraManager();
    }
    if (trackObjectSetup == 0) {
        trackObjectSetup = new TrackObjectSetup();
    }
    if (playerCarList == 0) {
        playerCarList = new PlayerCarList();
    }
    if (playerManager == 0) {
        playerManager = new PlayerManager();
    }
    if (raceHud == 0) {
        raceHud = new RaceHud();
    }
    if (vehicleConfig == 0) {
        vehicleConfig = new VehicleConfig();
    }
    if (triggerList == 0) {
        triggerList = new TriggerList();
    }
    if (trackScene == 0) {
        trackScene = new TrackScene();
    }
    if (trackPieceCatalog == 0) {
        trackPieceCatalog = new TrackPieceCatalog();
    }
    if (recordingManager == 0) {
        recordingManager = new RecordingManager();
    }
    if (list->mode != 2 && list->mode != 4 && list->mode != 5) {
        recordingManager->allocBuffer();
    }
    if (playerManager == 0) {
        playerManager = new PlayerManager();
    }
    players = playerManager;
    last = 0;
    for (i = 0; i < list->players.size(); i++) {
        RaceSetupPlayer& playerSetup = list->players.at(i);
        switch (playerSetup.kind) {
        case 0: {
            GhostPlayerView* player = playerManagerAddLocalPlayer(players);
            player->setVehicle(NameId<GeneralNames>(raceSetupGetEnvironmentName(list, playerSetup.environment)), playerSetup.carModel);
            player->func_ov002_02110d34("");
            last = playerSetup.carModel;
            break;
        }
        case 1: {
            GhostPlayerView* player = playerManagerAddGhost(players, playerSetup.ghostIndex == -1 ? TRUE : FALSE);
            player->setVehicle(NameId<GeneralNames>(raceSetupGetEnvironmentName(list, playerSetup.environment)), playerSetup.carModel);
            player->func_ov002_02110d34("");
            player->ghostIndex = playerSetup.ghostIndex;
            break;
        }
        case 2: {
            GhostPlayerView* player = playerManagerAddNetworkPlayer(players);
            player->setVehicle(NameId<GeneralNames>(raceSetupGetEnvironmentName(list, playerSetup.environment)), playerSetup.carModel);
            player->func_ov002_02110d34("");
            break;
        }
        }
    }
    s32 horn = last % 8;
    s32 env = list->environment;
    if (list->mode == 6) {
        switch (env) {
        case 0:
            env = 3;
            break;
        case 1:
            env = 4;
            break;
        case 2:
            env = 5;
            break;
        }
    }
    s32 mode = 1;
    switch (rec->soundMode) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        break;
    }
    audioManagerLoadRaceSounds(audioManager, env, horn, mode);
    triggerList->testCameraTriggers = 0;
    trackSceneLoad(trackScene);
    func_ov002_0211e7ac(trackObjectSetup);
    playerManagerLoadAll(playerManager);
    gfx->keepModel(NameId<GraphicsNames>("particles/spray"), 0);
    gfx->keepModel(NameId<GraphicsNames>("particles/finesmoke"), 0);
    gfx->keepModel(NameId<GraphicsNames>("network/font"), 0);
    gfx->keepModel(NameId<GraphicsNames>("hud/backing"), 0);
    func_ov002_02122338(trackScene);
    if (raceTrack == 0) {
        raceTrack = new RaceTrack();
    }
    raceTrackLoad(raceTrack);
    if (carRumble == 0) {
        carRumble = new CarRumble();
    }
    if (rec->rumble == 0) {
        if (carRumble == 0) {
            carRumble = new CarRumble();
        }
        carRumbleDisable(carRumble);
    }
    stateMachine->loadAll(2);
    PadInput* pad = padInput;
    GearboxView* gearbox = ((GearboxView**)playerManagerGetLocalPlayer(playerManager)->physics)[0xc2];
    padInputReset(pad);
    pad->gearCount = gearbox->gearCount;
    padInputSetKeys(pad, 0, 0);
    gearbox->automatic = 1;
    RaceHud* hud = raceHud;
    hud->load();
    raceTrackResetToStart(raceTrack);
    raceTrackSetFollowedPlayer(raceTrack, playerManager->localPlayerIndex);
    Application* app = application;
    app->newRandomSeeds();
    app->showLoadingScreen(FALSE, 0, 1);
    raceHudLoadPalette(hud);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
}

void InGameMode::leave() {
    delete raceTrack;
    raceTrack = 0;
    stateMachine->unloadAll(2);
    raceHud->unload();
    delete raceHud;
    raceHud = 0;
    delete triggerList;
    triggerList = 0;
    delete particleManager;
    particleManager = 0;
    delete vehicleConfig;
    vehicleConfig = 0;
    delete playerManager;
    playerManager = 0;
    delete playerCarList;
    playerCarList = 0;
    delete cameraManager;
    cameraManager = 0;
    delete trackObjectSetup;
    trackObjectSetup = 0;
    delete padInput;
    padInput = 0;
    delete recordingManager;
    recordingManager = 0;
    clearPieces(trackPieceCatalog);
    delete trackPieceCatalog;
    trackPieceCatalog = 0;
    trackSceneUnload(trackScene);
    delete trackScene;
    trackScene = 0;
    delete trackLoader;
    trackLoader = 0;
    textTableUnload(textTable);
    audioManagerUnloadSounds(audioManager);
    delete playerManager;
    playerManager = 0;
    delete carRumble;
    carRumble = 0;
    application->releaseLayers();
    CollisionWorldHolder<CollisionWorldBase>::s_instance->removeAllShapes();
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->setMainOnBottom(0);
    graphicsManager_->releaseKeptModels();
    graphicsManager_->releaseAllModels();
    graphicsManager_->releaseAllAnims();
    graphicsManager_->releaseAll2d();
    graphicsManager_->releaseAllMaps();
    func_clearTable<LayerNames>();
    func_clearTable<GraphicsNames>();
    func_clearTable<AnimNames>();
    heapControl->trimHeap();
    if (inGameModeNotifiesHeap) {
        heapControl->onModeLeave();
    }
    application->setLayers(TRUE, 0, 0);
    graphicsManager_->setMainOnBottom(0);
}

