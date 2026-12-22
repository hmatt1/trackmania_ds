// 0x020052cc..0x02006600 (.text), 0x020db6a0..0x020db6f4 (.data), 0x020e54c0..0x020e54cc (.bss): one translation unit.
//
// RaceState is a base class: the classes with vtables at 0x020e2088, 0x020e2e88, ... reuse its functions and
// their constructors call its constructor. All of the unit is ARM code. The object's functions come in the reverse of
// their order here, after the copies of the inline virtual functions its vtable needs (0x020052cc..0x020052e0).
// The angles are radians in fx32 (0x6488 is 2 pi); the sine table is read as NitroSDK's SDK_FX_DYNAMIC_TABLE declares
// it (not const, so each value is loaded before the next call).
// Names here are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
// REVISIT: <algorithm> first only for the order of its two nibble tables (count_trailing_zero's, then
// count_leading_zero's, .rodata 0x020d8490): this object is the first in link order with them, so its copies are the
// ones the ROM keeps, and with <algorithm> read later they come the other way round. What the original included is
// not known.
#include <algorithm>
#include <nitro.h>

#include "save_tables.h"

#include <nitro/code32.h>

#include "race_state.h"
#include "ref_counted.h"
#include "input.h"
#include "audio_manager.h"
#include "state_machine.h"
#include "brightness_fade.h"
#include "race_setup.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"

#include <stdio.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// EVIDENCE: a view of TrackPieceInfo (overlay 2's 0x02126ee4 gives it; offsets as TrackPieceInfo's). Was Unk_02126ee4_Entry.
struct TrackPieceInfoView {
    u8 unk_00[0xc];
    VecFx32 groundOffset;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo groundOffsetX..Z). Was unk_0C.
    VecFx32 raisedOffset;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo raisedOffsetX..Z). Was unk_18.
    VecFx32 direction;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp (TrackPieceInfo directionX..Z). Was unk_24.
};

// EVIDENCE: overlay 2's TrackPiece (src/overlay2/ov002_track_editor_pieces.cpp), as far as this file reads it: raceTrack's pieces,
//   trackPieceIsMultilap and raceTrackGetStart take and give it. Was Unk_ov002_0212e598_Elem.
struct TrackPiece {
    u32 id;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_00.
    u8 unk_04[0x24];
    VecFx32 position;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_28.
    u8 unk_34[0x68];
    u8 rotation;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9C.
    u8 collisionEnabled;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9D.
    u8 raised;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9E.
};

struct RaceState;

struct RaceTrack {
    u8 unk_0000[0x58];
    RaceState* state;  // See src/overlay2/ov002_track_editor.cpp. Was unk_0058.
    u8 unk_005C[4];
    TrackPiece* pieces[(0x2498 - 0x60) / 4];  // See src/overlay2/ov002_track_editor.cpp. Was unk_0060.
    u8 checkpointCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_2498.
    u8 unk_2499[7];
    u8 pauseAllowed;
    u8 unk_24A1[3];
    s32 replayMode;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24A4.
    u8 unk_24A8[4];
    s32 lapCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24AC.
};

// EVIDENCE: a view of a Trigger (what triggerListFind returns). Was Unk_ov002_0211015c_Obj.
struct TriggerView {
    u8 unk_00[0xf8];
    // EVIDENCE: a "cp%d" CheckpointTrigger's part.armed (part at 0xf4, src/overlay2/ov002_track_editor.cpp; armed at its 4):
    //   onEnter clears it when the checkpoint is passed; onFinishLine counts no lap while one is still set and sets
    //   them all again after a lap. Was unk_F8.
    u8 checkpointArmed;
};

// See src/overlay2/ov002_track_scene_manager_data.cpp. Was Unk_027e0bb8_9C_18.
struct VisualShader {
    u8 unk_00[4];
    u8 lampAlpha0;  // See src/overlay2/ov002_track_scene_manager_data.cpp. Was unk_04.
    u8 lampAlpha1;  // See src/overlay2/ov002_track_scene_manager_data.cpp. Was unk_05.
    u8 lampAlpha2;  // See src/overlay2/ov002_track_scene_manager_data.cpp. Was unk_06.
};

// EVIDENCE: a partial view of Visual3d (src/graphics/visual3d.h). Was Unk_027e0bb8_9C.
struct Visual3dView : virtual RefCounted {
    u8 unk_04[0x14];
    VisualShader* shader;  // See src/graphics/visual3d.h (Visual3d). Was unk_18.
};

// EVIDENCE: a counted pointer to a Visual3d (its copy adds a reference, its destructor 0x02005a3c releases one); PlayerCar's wheels/hubs and TrackScene's backdrop hold them. Was Unk_02005a3c.
struct Visual3dRef {
    Visual3dView* ptr;
    Visual3dRef(const Visual3dRef& other) : ptr(other.ptr) {
        if (ptr != 0) {
            ptr->refCount++;
        }
    }
    ~Visual3dRef() {
        if (ptr != 0) {
            RefCounted& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
};

struct TrackScene {
    u8 unk_00[0x9c];
    Visual3dRef startModel;  // See src/overlay2/ov002_track_scene_manager_data.cpp. Was unk_9C.
};

struct SoundEffectNames {
    u8 unk_00[4];
    u8 unk_04[0x64];
    SoundEffectNames();
};

struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

struct GraphicsManagerBase;

extern "C" {
extern RaceTrack* raceTrack;
extern void* trackPieceCatalog;
extern void* triggerList;
extern CarAudio* carAudio;
extern void* cameraManager;
extern TrackScene* trackScene;
extern SoundEffectNames* soundEffectNames;
extern CarRumble* carRumble;

// The object's .bss has these at 0x020e54c0, 0x020e54c4, 0x020e54c8. The compiler's order for them depends on
// every name the file declares (not only on this order); with the headers included above, this order gives it.
// REVISIT: why these three come out in this order is not understood (with <algorithm> included first they had to
// be reversed). If a header change moves them in .bss, reorder these three definitions first.
// EVIDENCE: holds the VehicleAndTrackNames src/core/front_end_mode.cpp news (and deletes); a word here. Was data_020e54c8.
u32 vehicleAndTrackNames;
// EVIDENCE: set to the GraphicsManager by its root's constructor (src/graphics/graphics_manager.cpp); every caller of the
//   manager's slots reads it. Was data_020e54c4.
GraphicsManagerBase* graphicsManager;
// EVIDENCE: the one Input (InputHolder's constructor sets it to the PadTouchInput NitroMain makes); read for every
//   key and touch test. Was data_020e54c0.
Input* inputDevice;
}

struct TrackPieceCatalog {
    TrackPieceInfoView* getPiece(s32 pieceId);
};
static inline TrackPieceInfoView* getPiece(void* table, u32 id) {
    return ((TrackPieceCatalog*)table)->getPiece((s32)id);
}
extern "C" {
s32 raceTrackIndexOf(RaceTrack* self, TrackPiece* elem);
void trackSceneSetStartPoint(TrackScene* p, VecFx32* startPos, VecFx32* startDir);
void hudTimerStart(void* self);
void hudTimerSetCountUp(void* self);
void hudTimerReset(void* self);
void playerManagerStartAll(PlayerManager* self);
void playerManagerResetAll(PlayerManager* self);
void localPlayerPassCheckpoint(PlayerView* self, int pieceIndex, int checkpointNumber);
TrackPiece* raceTrackGetStart(RaceTrack* self);
void raceTrackMakeFinishLines(RaceTrack* self);
void raceTrackMakeCheckpoints(RaceTrack* self);
BOOL trackPieceIsMultilap(TrackPiece* elem);
void raceHudOnFinish(RaceHud* self);
TriggerView* triggerListFind(void* self, const char* str);
void raceTrackOnCheckpoint(RaceTrack* self, s32 pieceIndex);
void raceTrackSetCurrentPiece(RaceTrack* self, s32 pieceIndex, int unused, int cell);
void raceHudRestart(RaceHud* self, u8 withCountdown);
void cameraManagerSetSwitchEnabled(void* self, int allow);
int cameraManagerGetChosenKind(void* self);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
void triggerListClear(void* self);
void raceHudShowTop(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void carAudioFadeIn(CarAudio* self, int frames);
void audioManagerFadeIn(AudioManager* p, void* a, int b);
void carRumbleApplyOption(CarRumble* self);
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

static inline CarRumble* carRumbleGetInstance() {  // Was Unk_020a79ac_getInstance.
    if (carRumble == 0) {
        carRumble = new CarRumble();
    }
    return carRumble;
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// An angle in radians (fx32) to sine and cosine by NitroSDK's table.
static inline int RAD_TO_IDX(fx32 rad) {
    s32 r = FX_ModS32(rad, 0x6488);
    return r * 0xffff / 0x6488;
}

#define RotY(m, rad) MTX_RotY43((m), FX_SinIdx(RAD_TO_IDX(rad)), FX_CosIdx(RAD_TO_IDX(rad)))

// ---- RaceState ----

RaceState::RaceState(u32 index_) : GameState(index_, 2) {
    finishDelayFrames = 100;
    countdownRunning = 1;
    countdownStep = -1;
    lapsLeft = 2;
    skipFinishLine = 1;
    finished = 0;
    respawnCheckpoint = 0;
    checkpointsPassed = 0;
    unk_44 = 0;
    unk_45 = 0;
}

RaceState::~RaceState() {
}

void RaceState::enter(int prevState) {
    if (prevState == 0x23) {
        lapsLeft = 2;
        skipFinishLine = 1;
        finished = 0;
        respawnCheckpoint = 0;
        checkpointsPassed = 0;
        unk_44 = 0;
        unk_45 = 0;
        respawnPosition.x = 0;
        respawnPosition.y = 0;
        respawnPosition.z = 0;
        respawnDirection.x = 0;
        respawnDirection.y = 0;
        respawnDirection.z = 0;
        unk_22 = 1;
        restart(TRUE);
        RaceHud* raceHud_ = raceHud;
        raceHudShowTop(raceHud_);
        raceHudShowBottom(raceHud_);
        countdownRunning = 1;
        countdownStep = -1;
        AudioManager* audioManager_ = audioManager;
        audioManagerFadeIn(audioManager_, audioManager_->sfxFade, 0xc00);
        audioManagerFadeIn(audioManager_, audioManager_->musicFade, 0xc00);
        carAudioFadeIn(carAudioGetInstance(), 0xf);
    }
}

void RaceState::restart(BOOL toStart) {
    RaceTrack* track = raceTrack;
    PlayerManager* playerManager_ = playerManager;
    track->state = this;
    RaceSetup* raceSetup_ = raceSetup;
    if (finished) {
        toStart = TRUE;
    }
    if (!toStart && checkpointsPassed == 0) {
        toStart = TRUE;
    }
    if (raceSetup_->mode != 2 && raceSetup_->mode != 4 && raceSetup_->mode != 5) {
        RaceHud* hud = raceHud;
        if (toStart) {
            playerManagerResetAll(playerManager_);
            countdownRunning = track->replayMode == 0;
            countdownStep = -1;
            raceHudRestart(hud, countdownRunning);
        } else {
            playerManagerStartAll(playerManager_);
        }
    }
    if (raceSetup_->mode != 6 && raceSetup_->mode != 7) {
        cameraManagerSetSwitchEnabled(cameraManager, 1);
        void* camera = cameraManager;
        cameraManagerSwitchTo(camera, cameraManagerGetChosenKind(camera), 1);
    }
    TrackPiece* elem = 0;
    finished = 0;
    if (toStart) {
        checkpointsPassed = 0;
        lapsLeft = track->lapCount;
        triggerListClear(triggerList);
        elem = raceTrackGetStart(track);
        raceTrackMakeFinishLines(track);
        raceTrackMakeCheckpoints(track);
    }
    if (toStart || checkpointsPassed == 0) {
        skipFinishLine = 1;
        if (elem != 0) {
            raceTrackSetCurrentPiece(track, raceTrackIndexOf(track, elem), 0, 0);
            setRespawnPoint(&elem->position, elem->rotation, elem);
        }
        if (track->replayMode == 2) {
            countdownRunning = 0;
            playerManagerGetLocalPlayer(playerManager_)->reset();
            playerManagerStartAll(playerManager_);
        } else {
            playerManagerGetLocalPlayer(playerManager_)->reset();
        }
    } else {
        raceTrackSetCurrentPiece(track, respawnCheckpoint, 0, 0);
        trackSceneSetStartPoint(trackScene, &respawnPosition, &respawnDirection);
        playerManagerGetLocalPlayer(playerManager_)->reset();
        playerManagerStartAll(playerManager_);
    }
    if (track->replayMode == 0) {
        carRumbleApplyOption(carRumbleGetInstance());
    }
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0xf6);
}

void RaceState::update(int frames) {
    RaceTrack* raceTrack_ = raceTrack;
    Input* inputDevice_ = inputDevice;
    if (finished) {
        return;
    }
    if (!raceTrack_->pauseAllowed) {
        return;
    }
    if (inputDevice_->isHeld(0x100)) {
        return;
    }
    if (!inputDevice_->isPressed(8)) {
        return;
    }
    if (raceTrack_->replayMode == 0) {
        stateMachine->setNextState(0x50);
    }
}

// Workbench sessions (R2): 20261217-133725 (StadiumB1, 3 laps): called by raceTrackOnFinishLine at each crossing;
// with laps left (f12372, f13589) it calls raceTrackOnCheckpoint for the start piece, on the last (f14873)
// raceHudOnFinish, once; the first crossing after the restart (raceTrackRestart f15150) only clears skipFinishLine
// (f15157), the next (f15230) stops at "cp0", armed again by the restart. 20261217-132307
// (DesertF2, a checkpoint missed): at f13321 it looked up "cp0" and "cp1" (two triggerListFind calls), stopped at cp1
// (still armed: the missed one) and returned with no lap counted (no raceTrackOnCheckpoint, no raceHudOnFinish).
// The argument is not read (the only caller, finishLinePartOnEnter through raceTrackOnFinishLine, passes 1).
void RaceState::onFinishLine(int unused) {
    TrackPiece* elem = raceTrackGetStart(raceTrack);
    if (elem != 0 && !trackPieceIsMultilap(elem)) {
        if (checkpointsPassed == raceTrack->checkpointCount) {
            finished = 1;
            raceHudOnFinish(raceHud);
        }
        return;
    }
    if (skipFinishLine) {
        skipFinishLine = 0;
        return;
    }
    TrackPiece* elem2 = raceTrackGetStart(raceTrack);
    BOOL result = elem2 != 0 ? trackPieceIsMultilap(elem2) : FALSE;
    if (!result) {
        return;
    }
    BOOL flag = TRUE;
    RaceTrack* raceTrack_ = raceTrack;
    for (u32 i = 0; i < raceTrack_->checkpointCount - 1; i++) {
        char buf[20];
        snprintf(buf, sizeof(buf), "cp%d", i);
        TriggerView* obj = triggerListFind(triggerList, buf);
        if (obj == 0) {
            return;
        }
        if (obj->checkpointArmed) {
            flag = FALSE;
            break;
        }
    }
    if (!flag) {
        return;
    }
    lapsLeft--;
    if (lapsLeft == 0) {
        finished = 1;
        raceHudOnFinish(raceHud);
    } else {
        RaceTrack* track = raceTrack;
        raceTrackOnCheckpoint(track, raceTrackIndexOf(track, elem));
    }
    for (u32 i = 0; i < raceTrack_->checkpointCount - 1; i++) {
        char buf[20];
        snprintf(buf, sizeof(buf), "cp%d", i);
        TriggerView* obj = triggerListFind(triggerList, buf);
        if (obj == 0) {
            return;
        }
        obj->checkpointArmed = 1;
    }
}

void RaceState::onCheckpoint(int pieceIndex, int checkpointNumber) {
    RaceTrack* raceTrack_ = raceTrack;
    u32 unk;
    TrackPiece* elem = raceTrack_->pieces[pieceIndex];
    unk = elem->id & 0xff;
    TrackPieceInfoView* entry = getPiece(trackPieceCatalog, unk);
    checkpointsPassed++;
    if (raceSetup->environment != 0 || (unk != 0x81 && unk != 0x80)) {
        respawnCheckpoint = pieceIndex;
        const VecFx32* src = &elem->position;
        respawnPosition.x = src->x;
        respawnPosition.y = src->y;
        respawnPosition.z = src->z;
        respawnDirection = entry->direction;
        const VecFx32* offset = elem->raised ? &entry->raisedOffset : &entry->groundOffset;
        VecFx32 vAdd;
        vAdd.x = offset->x;
        vAdd.y = offset->y;
        vAdd.z = offset->z;
        MtxFx43 rotation;
        switch (elem->rotation) {
        case 0:
            RotY(&rotation, 0);
            break;
        case 1:
            RotY(&rotation, 0x1922);
            break;
        case 2:
            RotY(&rotation, 0x3244);
            break;
        case 3:
            RotY(&rotation, 0x4b66);
            break;
        }
        MTX_MultVec33(&respawnDirection, (MtxFx33*)&rotation, &respawnDirection);
        MTX_MultVec33(&vAdd, (MtxFx33*)&rotation, &vAdd);
        respawnPosition.x += vAdd.x;
        respawnPosition.y += vAdd.y;
        respawnPosition.z += vAdd.z;
    }
    if (raceTrack_->replayMode == 0) {
        localPlayerPassCheckpoint(playerManagerGetLocalPlayer(playerManager), pieceIndex, checkpointNumber);
    }
}

void RaceState::updateCountdown() {
    RaceHud* raceHud_ = raceHud;
    if (!raceHud_->clockRunning) {
        hudTimerStart(raceHud_->unk_128);
    }
    s32 raceTime = raceHud_->raceTime;
    Visual3dRef ref(trackScene->startModel);
    if (raceTime > 0x2000) {
        if (ref.ptr != 0) {
            ref.ptr->shader->lampAlpha0 = 13;
            ref.ptr->shader->lampAlpha1 = 0;
            ref.ptr->shader->lampAlpha2 = 0;
        }
        if (countdownStep != 0) {
            AudioManager* audio = audioManager;
            audio->playSound(soundEffectNamesGetInstance());
            countdownStep = 0;
        }
    } else if (raceTime > 0x1000) {
        if (ref.ptr != 0) {
            ref.ptr->shader->lampAlpha0 = 13;
            ref.ptr->shader->lampAlpha1 = 0;
            ref.ptr->shader->lampAlpha2 = 0;
        }
        if (countdownStep != 1) {
            AudioManager* audio = audioManager;
            audio->playSound(soundEffectNamesGetInstance());
            countdownStep = 1;
        }
    } else if (raceTime > 0) {
        if (ref.ptr != 0) {
            ref.ptr->shader->lampAlpha0 = 0;
            ref.ptr->shader->lampAlpha1 = 13;
            ref.ptr->shader->lampAlpha2 = 0;
        }
        if (countdownStep != 2) {
            AudioManager* audio = audioManager;
            audio->playSound(soundEffectNamesGetInstance());
            countdownStep = 2;
        }
    } else if (raceTime == 0) {
        if (ref.ptr != 0) {
            ref.ptr->shader->lampAlpha0 = 0;
            ref.ptr->shader->lampAlpha1 = 0;
            ref.ptr->shader->lampAlpha2 = 13;
        }
        countdownRunning = 0;
        hudTimerSetCountUp(raceHud_->unk_128);
        hudTimerReset(raceHud_->unk_128);
        hudTimerStart(raceHud_->unk_128);
        playerManagerStartAll(playerManager);
        SaveTables* saveTables_ = saveTables;
        ((ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table)->countChallenge(raceSetup->mode);
        if (countdownStep != 3) {
            AudioManager* audioManager_ = audioManager;
            audioManager_->playSound(soundEffectNamesGetInstance()->unk_04);
            countdownStep = 3;
        }
    }
}

void RaceState::setRespawnPoint(const VecFx32* src, int rot, TrackPiece* elem) {
    VecFx32 direction;
    VecFx32 vAdd;
    VecFx32 position;
    direction.x = 0;
    direction.y = 0;
    direction.z = -0xfff;
    vAdd.x = 0;
    vAdd.y = 0;
    vAdd.z = 0;
    position.x = src->x;
    position.y = src->y;
    position.z = src->z;
    if (elem != 0) {
        TrackPieceInfoView* entry = getPiece(trackPieceCatalog, elem->id);
        direction = entry->direction;
        vAdd = elem->raised ? entry->raisedOffset : entry->groundOffset;
    }
    MtxFx43 rotation;
    switch (rot) {
    case 0:
        RotY(&rotation, 0);
        break;
    case 1:
        RotY(&rotation, 0x1922);
        break;
    case 2:
        RotY(&rotation, 0x3244);
        break;
    case 3:
        RotY(&rotation, 0x4b66);
        break;
    }
    MTX_MultVec33(&direction, (MtxFx33*)&rotation, &direction);
    MTX_MultVec33(&vAdd, (MtxFx33*)&rotation, &vAdd);
    position.x += vAdd.x;
    position.y += vAdd.y;
    position.z += vAdd.z;
    respawnPosition = position;
    respawnDirection = direction;
    respawnCheckpoint = raceTrackIndexOf(raceTrack, elem);
    trackSceneSetStartPoint(trackScene, &position, &direction);
}

