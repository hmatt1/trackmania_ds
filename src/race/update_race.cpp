// 0x01fffa74..0x01ffff04 (ITCM): one function, updateRace, the only part of its translation unit in the arm9
// binary. All ARM code.
//
// updateRace is a function of overlay 2's race object (raceTrack; the main code's callers
// src/network/network_race.cpp, src/race/quick_race.cpp, src/race/puzzle_test_drive.cpp, src/race/hot_seat_race.cpp, src/race/platform_race.cpp
// declare it as `updateRace(RaceTrack* p, int arg)`): a frame of the race (pause, restart and the
// third button, then the players, the camera, the HUD). It calls that object's 0x021144d8 and 0x021150e4; the rest
// of the object's code is overlay 2's (not delinked), so this file has only the ITCM part.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "save_tables.h"
#include "state_machine.h"
#include "audio_manager.h"
#include "brightness_fade.h"
#include "race_setup.h"
#include "camera_controller.h"
#include "input.h"
#include "ov002_race_track.h"
#include "recording_manager.h"
// The object has no -1 temporaries (src/resources/name_table.h, read through vehicle_config.h).
#define UNK_020069B8_NO_FUNC_02044DB4
#include "vehicle_config.h"
#include "player_car_list.h"
#include "ov002_camera_manager_decls.h"
#include "ov002_car_audio_decls.h"
#include "ov002_track_scene_decls.h"
#include "ov002_trigger_list.h"
#include "ov002_track_piece_decls.h"
#include "ov002_particle_manager.h"
#include "pad_input.h"
#include "audio_manager_decls.h"
#include "race_state.h"
#include "ov002_track_piece.h"
#include "overlay2/ov002_race_hud.h"
#include "player_manager.h"

#include <nitro/code32.h>

// RaceState (the race object's state, src/race/race_state.h; was RaceStateView, Unk_01fffa74_58, here), TrackPiece
// (its pieces, src/overlay2/ov002_track_piece.h; was TrackPieceView, Unk_01fffa74_60) and RaceHud
// (src/overlay2/ov002_race_hud.h; was RaceHudView, Unk_01fffa74_Hud) in place of views.
// NOTE: the call to RaceState's inline canRestart puts a weak copy of it (_ZN9RaceState10canRestartEv) in this object;
//   the link keeps src/race/race_state.cpp's (the ROM is the same).

// The players: PlayerManager and PlayerView (src/race/player_manager.h; this file had its own PlayerView,
// Unk_01fffa74_Player, and PlayerManagerView, Unk_01fffa74_Players).

// Input (src/core/input.h) in place of a view; Input was Unk_01fffa74_Keys (a view) here.

// CameraTarget (src/race/camera_controller.h) in place of a view; CameraTarget was Unk_01fffa74_Target (a view) here.


#include "ov002_car_audio.h"

struct PadInput;

#include "menus/save_screen_show_result.h"
extern "C" {
// REVISIT: kept local (not src/overlay2/ov002_player_decls.h): the players are PlayerView here, and the matrix a
//   CameraTarget.
CameraTarget* getPlayerCarMatrix(PlayerView* self);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// The five pieces of nearPieces (0x23a0) let go.
static inline void clearNearPieces(RaceTrack* self) {
    for (u8 i = 0; i < 5; i++) {
        if (self->nearPieces[i] != 0) {
            trackPieceSetCollision(self->nearPieces[i], 0);
            self->nearPieces[i] = 0;
        }
    }
}

// REVISIT: only for the ROM's registers (the player read straight from the vector takes r9, the ROM has it in r8);
// what the original called is not known (overlay 2's 0x02120068 is the out-of-line getter).
static inline PlayerView* getPlayer(PlayerManager* players, s32 playerIndex) {
    return players->players[playerIndex];
}

#include <nitro/itcm_begin.h>

// 0x01fffa74: the race's frame. REVISIT: a member function of the race object, written on a pointer because only
// the fields used are known.
// EVIDENCE: the race states' update calls it once a frame (NetworkRace, HotSeatRace, src/race/quick_race.cpp,
//   src/race/puzzle_test_drive.cpp, src/race/platform_race.cpp, overlay 2's 0x0210a260 and 0x02123a88 states; also
//   src/menus/race_result_screens.cpp, src/menus/ghost_select_screen.cpp, src/menus/insufficient_space_screen.cpp); it handles the restart keys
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
    Input* keys = inputDevice;
    PlayerManager* players = playerManager;
    if (idx < 0) {
        idx = players->localPlayerIndex;
    }
    // REVISIT: the HUD read after the player and stateMachine only for the ROM's registers.
    PlayerView* pl = getPlayer(players, idx);
    StateMachine* st = stateMachine;
    RaceHud* hud = raceHud;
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
                    if ((u8)self->pieces[self->lastCheckpointPiece]->id == 0x81 ||
                        (u8)self->pieces[self->lastCheckpointPiece]->id == 0x80) {
                        toStart = TRUE;
                    }
                    if (toStart) {
                        self->respawnCount = 0;
                    }
                }
                hud->retriesPanel.setRetries(self->respawnCount);
                clearNearPieces(self);
                raceTrackRestart(self, toStart);
            }
            if (keys->isPressed(self->restartKey)) {
                self->respawnCount = 0;
                hud->retriesPanel.setRetries(self->respawnCount);
                clearNearPieces(self);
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
    CameraManager* items = cameraManager;
    cameraManagerUpdate(items, getPlayerCarMatrix(pl), &pl->velocity, pl->isInAir());
    trackSceneUpdate(trackScene);
    particleManagerUpdate(particleManager);
    audioManagerUpdate(audioManager);
    playerCarList->update();
    raceHudUpdate(hud, frames);
}

#include <nitro/itcm_end.h>
