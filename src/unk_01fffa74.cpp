// 0x01fffa74..0x01ffff04 (ITCM): one function, updateRace, the only part of its translation unit in the arm9
// binary. All ARM code.
//
// updateRace is a function of overlay 2's race object (raceTrack; the main code's callers
// src/unk_020a7a0c.cpp, src/unk_020b0cb0.cpp, src/unk_020b1070.cpp, src/unk_020b2570.cpp, src/unk_020b870c.cpp
// declare it as `updateRace(RaceTrack* p, int arg)`): a frame of the race (pause, restart and the
// third button, then the players, the camera, the HUD). It calls that object's 0x021144d8 and 0x021150e4; the rest
// of the object's code is overlay 2's (not delinked), so this file has only the ITCM part.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// The object at the race object's unk_58 (src/unk_02006588.h's RaceState); only what is used here.
// EVIDENCE: a view of RaceState (raceTrack->state; canRestart, checkpointsPassed). Was Unk_01fffa74_58.
struct RaceStateView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual BOOL canRestart();  // See src/unk_02006588.h (RaceState). Was vf11.
    u8 unk_04[0x40 - 0x04];
    u32 checkpointsPassed;  // See src/unk_02006588.h (RaceState). Was unk_40.
};

// One of the race object's unk_60 entries; only unk_00 is read.
// EVIDENCE: a view of TrackPiece (RaceTrack::pieces' elements). Was Unk_01fffa74_60.
struct TrackPieceView {
    u32 unk_00;
};

// The race object (raceTrack, overlay 2); only the fields used here.
struct RaceTrack {
    u8 unk_0000[0x58];
    RaceStateView* state;  // See src/unk_ov002_021134b8.cpp. Was unk_0058.
    u8 unk_005C[4];
    TrackPieceView* pieces[(0x23a0 - 0x60) / 4];  // See src/unk_ov002_021134b8.cpp. Was unk_0060.
    void* nearPieces[5];  // See src/unk_ov002_021134b8.cpp. Was unk_23A0.
    u8 unk_23B4[0x2490 - 0x23b4];
    s32 loadError;  // See src/unk_ov002_021134b8.cpp. Was unk_2490.
    u8 unk_2494[0x249c - 0x2494];
    s32 lastCheckpointPiece;  // See src/unk_ov002_021134b8.cpp. Was unk_249C.
    u8 unk_24A0[4];
    s32 replayMode;  // See src/unk_ov002_021134b8.cpp. Was unk_24A4.
    u8 unk_24A8[0x24b0 - 0x24a8];
    s32 respawnCount;
    s32 followedPlayer;  // See src/unk_ov002_021134b8.cpp. Was unk_24B4.
    s32 respawnKey;  // the buttons of the three actions (X, Y, R; session 20261217-122327); see src/unk_ov002_021134b8.cpp. Was unk_24B8.
    s32 restartKey;  // See src/unk_ov002_021134b8.cpp. Was unk_24BC.
    s32 hornKey;  // See src/unk_ov002_021134b8.cpp. Was unk_24C0.
};

// A player (src/unk_027e0bb4.h's PlayerView); only what is used here.
// EVIDENCE: a view of Player (playerManager's players; velocity at 0x94; its slot isInAir 11, the rest left as slot
//   numbers). Was Unk_01fffa74_Player.
struct PlayerView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual s32 isInAir();
    u8 unk_04[0x94 - 0x04];
    VecFx32 velocity;  // See src/unk_ov002_02110e00.h (Player::velocity). Was unk_94.
};

// The players (src/unk_027e0bb4.h's PlayerManager).
// EVIDENCE: a view of PlayerManager (playerManager). Was Unk_01fffa74_Players.
struct PlayerManagerView {
    PlayerView** unk_00;  // a std::vector's start
    u8 unk_04[0x34 - 0x04];
    s32 localPlayerIndex;  // See src/unk_ov002_0211fa40.cpp (PlayerManager). Was unk_34.
};

// The buttons (src/unk_020e54c0.h's Input); isPressed (vf4) says whether a button was pressed.
// EVIDENCE: a view of Input (inputDevice; isHeld/isPressed slots). Was Unk_01fffa74_Keys.
struct InputView {
    virtual void vf0();
    virtual void vf1();
    virtual BOOL isHeld(int arg);
    virtual void ignoreUntilReleased(int arg);
    virtual BOOL isPressed(int arg);
};

// What overlay 2's 0x021108fc returns; only its position is used.
// EVIDENCE: a view of CameraTarget (src/unk_02097eb0.h): getPlayerCarMatrix's result, position at 0x24. Was Unk_01fffa74_Target.
struct CameraTargetView {
    u8 unk_00[0x24];
    VecFx32 position;  // EVIDENCE: the matrix's row 3 (offset 0x24 of a MtxFx43), raceTrackUpdate's car position. Was unk_24.
};

struct RetriesPanel {
    u8 unk_00[0x30];
    void setRetries(s32 retries_);
};

// The HUD (src/unk_ov002_0212e5c0.h's RaceHud); retriesPanel is an RetriesPanel.
// EVIDENCE: a view of RaceHud (raceHud; retriesPanel at 0x264). Was Unk_01fffa74_Hud.
struct RaceHudView {
    u8 unk_000[0x264];
    RetriesPanel retriesPanel;  // See src/unk_ov002_0211a91c.cpp. Was unk_264.
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

struct RecordingManager {
    void stepRecording();
};
struct VehicleConfig {
    void updateCars();
};
struct PlayerCarList {
    void update();
};
struct PadInput;

extern "C" {
extern InputView* inputDevice;
extern PlayerManagerView* playerManager;
extern void* cameraManager;
extern RaceHudView* raceHud;
extern CarAudio* carAudio;
extern PadInput* padInput;
extern RecordingManager* recordingManager;
extern VehicleConfig* vehicleConfig;
extern void* triggerList;
extern void* trackScene;
extern void* particleManager;
extern PlayerCarList* playerCarList;

void saveScreenShowResult(s32 error, int b, int c, int d);
void audioManagerUpdate(AudioManager* p);
void padInputUpdate(PadInput* self);
s32 cameraManagerGetMainKind(void* self);
void trackPieceSetCollision(void* self, int collisionEnabled);
void raceTrackRestart(RaceTrack* self, BOOL toStart);
void carAudioPlayHorn(CarAudio* self);
void playerManagerUpdateAll(PlayerManagerView* self, int frames);
CameraTargetView* getPlayerCarMatrix(PlayerView* self);
void raceTrackUpdate(RaceTrack* self, VecFx32* pos, VecFx32* dir);
void triggerListUpdate(void* self);
void cameraManagerUpdate(void* self, CameraTargetView* target, VecFx32* vel, s32 flag);
void trackSceneUpdate(void* p);
void particleManagerUpdate(void* p);
void raceHudUpdate(RaceHudView* self, int frames);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// The five pieces of nearPieces (0x23a0) let go.
static inline void Unk_01fffa74_clear(RaceTrack* self) {
    for (u8 i = 0; i < 5; i++) {
        if (self->nearPieces[i] != 0) {
            trackPieceSetCollision(self->nearPieces[i], 0);
            self->nearPieces[i] = 0;
        }
    }
}

// REVISIT: only for the ROM's registers (the player read straight from the vector takes r9, the ROM has it in r8);
// what the original called is not known (overlay 2's 0x02120068 is the out-of-line getter).
static inline PlayerView* Unk_01fffa74_player(PlayerManagerView* players, s32 playerIndex) {
    return players->unk_00[playerIndex];
}

#include <nitro/itcm_begin.h>

// 0x01fffa74: the race's frame. REVISIT: a member function of the race object, written on a pointer because only
// the fields used are known.
// EVIDENCE: the race states' update calls it once a frame (NetworkRace, HotSeatRace, src/unk_020b0cb0.cpp,
//   src/unk_020b1070.cpp, src/unk_020b870c.cpp, overlay 2's 0x0210a260 and 0x02123a88 states; also
//   src/unk_020bdbf0.cpp, src/unk_020c4f64.cpp, src/unk_020cc8d8.cpp); it handles the restart keys
//   (canRestart, 0x021144d8), then updates the input, the recordings, the cars (updateCars), the players (0x02120084:
//   every player's update), the camera (cameraManagerUpdate) and the HUD. Was func_01fffa74.
//   Workbench session 20261217-122327 (StadiumA1, recording R1): X -> raceTrackRestart from 0x01fffcb0 (respawnKey,
//   f7552), Y -> from 0x01fffd3c (restartKey, f7563), R -> carAudioPlayHorn from 0x01fffde4 (hornKey, f7528); L did
//   nothing here.
extern "C" void updateRace(RaceTrack* self, int frames) {
    if (self->loadError != 0) {
        brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
        saveScreenShowResult(self->loadError, 0, 5, 0);
        stateMachine->setNextState(0x55);
        audioManager->fullUnload = 1;
        return;
    }
    s32 idx = self->followedPlayer;
    InputView* keys = inputDevice;
    PlayerManagerView* players = playerManager;
    if (idx < 0) {
        idx = players->localPlayerIndex;
    }
    // REVISIT: the HUD read after the player and stateMachine only for the ROM's registers.
    PlayerView* pl = Unk_01fffa74_player(players, idx);
    StateMachine* st = stateMachine;
    RaceHudView* hud = raceHud;
    if (cameraManagerGetMainKind(cameraManager)) {
        u32 stateIndex = st->current->index;
        if (stateIndex != 0x2b && stateIndex != 0x2f && stateIndex != 0x2e && stateIndex != 0x2c && stateIndex != 0x58 && self->replayMode != 2 && self->state != 0 &&
            self->state->canRestart()) {
            if (keys->isPressed(self->respawnKey)) {
                if (self->state->checkpointsPassed != 0) {
                    self->respawnCount++;
                } else {
                    self->respawnCount = 0;
                }
                BOOL toStart = FALSE;
                if (raceSetup->environment == 0 && self->state->checkpointsPassed == 1) {
                    // REVISIT: the entry read twice (the compiler loads it once): with a u8 local the two
                    // compares become one range check. What the original wrote is not known.
                    if ((u8)self->pieces[self->lastCheckpointPiece]->unk_00 == 0x81 ||
                        (u8)self->pieces[self->lastCheckpointPiece]->unk_00 == 0x80) {
                        toStart = TRUE;
                    }
                    if (toStart) {
                        self->respawnCount = 0;
                    }
                }
                hud->retriesPanel.setRetries(self->respawnCount);
                Unk_01fffa74_clear(self);
                raceTrackRestart(self, toStart);
            }
            if (keys->isPressed(self->restartKey)) {
                self->respawnCount = 0;
                hud->retriesPanel.setRetries(self->respawnCount);
                Unk_01fffa74_clear(self);
                raceTrackRestart(self, TRUE);
                s32 mode = raceSetup->mode;
                if (mode == 8 || mode == 7 || mode == 1 || mode == 3) {
                    SaveTables* tables = saveTables;
                    ((ProfileProgress*)tables->tables[tables->profile * 3 + 2].table)->countReset(mode);
                }
            }
            if (keys->isPressed(self->hornKey)) {
                carAudioPlayHorn(carAudioGetInstance());
            }
        }
    }
    padInputUpdate(padInput);
    recordingManager->stepRecording();
    vehicleConfig->updateCars();
    playerManagerUpdateAll(players, frames);
    raceTrackUpdate(self, &getPlayerCarMatrix(pl)->position, &pl->velocity);
    triggerListUpdate(triggerList);
    // REVISIT: in a local so that it is read before the calls in the arguments, as in the ROM.
    void* items = cameraManager;
    cameraManagerUpdate(items, getPlayerCarMatrix(pl), &pl->velocity, pl->isInAir());
    trackSceneUpdate(trackScene);
    particleManagerUpdate(particleManager);
    audioManagerUpdate(audioManager);
    playerCarList->update();
    raceHudUpdate(hud, frames);
}

#include <nitro/itcm_end.h>
