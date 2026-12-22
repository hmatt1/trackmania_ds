// Overlay 2, 0x02123a88..0x02124314 (.text), 0x0212dcd0..0x0212dd28 (.data): one translation unit, all ARM code.
//
// EditorTestDrive (src/overlay2/ov002_editor_test_drive.h), one of the classes 0x02042b70 creates (index 0x98): the track
// editor's testDrive outside puzzles (src/editor/track_editor.cpp; src/race/puzzle_test_drive.cpp derives PuzzleTestDrive from it).
// startTestDrive opens it (the "HUD/cell/HUD_UI_palette" palette, the race reset); vf4 runs it: a key ends the test drive
// (state 0x50) or restarts it, and at the race's end it waits finishDelayFrames frames before state 0x2d. vf8 drops the car
// onto the track below the place editorTestDriveSetStart set. The functions come in the reverse of their order here,
// after the destructor's and constructor's copies. See docs/2026-12-10_object_ov002_02123a88_notes.md. Names are
// placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "graphics_manager.h"
// The 12th table (src/graphics/graphics_manager.h), which src/collision/collision_world.h needs, as src/collision/collision_tests.cpp has it.
#include "collision_world.h"
#include "ref_counted.h"
#include "name_table.h"
#include "race_state.h"
#include "state_machine.h"
#include "input.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"

#include <nitro/code32.h>

#include "overlay2/ov002_editor_test_drive.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's race object raceTrack; only what this file reads.
// REVISIT: trackInfo's type (TrackInfo's first two bytes) is not known; the code reaches its two bytes through its address.
// EVIDENCE: a view of TrackInfo (lapCount, isPlatform). Was Unk_ov002_0212e598_04.
struct TrackInfoView {
    u8 lapCount;  // See src/io/save_tables.h (TrackInfo). Was unk_00.
    u8 isPlatform;  // See src/io/save_tables.h (TrackInfo). Was unk_01.
};

struct RaceTrack {
    u8 unk_0000[4];
    TrackInfoView trackInfo;  // See src/overlay2/ov002_track_editor.cpp. Was unk_0004.
    u8 unk_0006[0x24a9 - 0x6];
    u8 multilap;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24A9.
    u8 unk_24AA[2];
    s32 lapCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24AC.
};

// Overlay 2's singleton carAudio (0x318 bytes, constructor 0x02119484), as src/race/puzzle_test_drive.cpp has it.
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// carRumble (0x48 bytes, constructor 0x020a79ac), as src/overlay2/ov002_pause_screen.cpp has it.
struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};

// What TrackPieceView::model points to (src/editor/track_editor.cpp); only what this file writes.
// REVISIT: shader is a VisualShader (src/overlay2/ov002_track_scene_manager_data.cpp; bytes 4..6 its lampAlpha0..2), written here as bytes.
// EVIDENCE: a partial view of Visual3d (src/graphics/visual3d.h). Was Unk_0209d25c_94.
struct Visual3dView : virtual RefCounted {
    u8 unk_04[0x14];
    u8* shader;  // See src/graphics/visual3d.h (Visual3d). Was unk_18.
};

// An element of overlay 2's 0x0212e598 list; its counted getter is main's (src/editor/track_editor.cpp).
// (TrackPieceView; was Unk_0209d25c_e598Elem.)
struct TrackPieceView {
    RefPtr<Visual3dView> getModel();
};

// The race's RetriesPanel at 0x264 (src/hud/retries_panel.h); only the function called here.
struct RetriesPanel {
    void setRetries(s32 retries_);
};

struct EditorGrid;
struct TrackScene;

extern "C" {
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern EditorGrid* editorGrid;
extern CarRumble* carRumble;
extern void* cameraManager;
extern TrackScene* trackScene;

void updateRace(RaceTrack* self, int frames);
void carRumbleStop(CarRumble* self);
void trackPieceReloadModel(TrackPieceView* piece);
TrackPieceView* raceTrackGetStart(RaceTrack* self);
void raceTrackSetPieces(RaceTrack* self, EditorGrid* grid, BOOL fill);
BOOL raceTrackSetCurrentPieceAt(RaceTrack* self, VecFx32* pos);
void carAudioFadeOut(CarAudio* self, int frames);
void raceHudSetGhostChoice(RaceHud* self, int ghostChoice);
void raceHudHideBottom(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void raceHudHideTop(RaceHud* race);
void raceHudShowTop(RaceHud* self);
void raceHudReset(RaceHud* self);
void raceHudUpdateTrackName(RaceHud* self);
void raceHudShowRetries(RaceHud* self);
void raceHudShowClock(RaceHud* self);
void cameraManagerSetSwitchEnabled(void* self, int allow);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
void trackSceneSetStartModel(TrackScene* self, Visual3dView* startModel);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// ---- the unit ----

// REVISIT: main calls these two by address (src/editor/track_editor.cpp) with its view of the class; C linkage kept.
extern "C" {
void editorTestDriveSetPieces(EditorTestDrive* self);
void editorTestDriveSetStart(EditorTestDrive* self, int hasStart, VecFx32* pos, u8 rot);
}

EditorTestDrive::EditorTestDrive() : RaceState(0x98) {
    backToEditor = 0;
    fullRun = 0;
    RaceHud* race = raceHud;
    raceHudHideTop(race);
    raceHudHideBottom(race);
}

EditorTestDrive::~EditorTestDrive() {}

void EditorTestDrive::restart(BOOL toStart) {
    RaceState::restart(toStart);
    if (hasStart) {
        VecFx32 pos;
        pos.x = startPos.x;
        pos.y = startPos.y;
        pos.z = startPos.z;
        for (; pos.y >= 0; pos.y -= 0x8000) {
            if (raceTrackSetCurrentPieceAt(raceTrack, &pos)) {
                CollisionSegment seg;
                seg.start.x = pos.x;
                seg.start.y = pos.y + 0x4000;
                seg.start.z = pos.z;
                seg.dir.x = 0;
                seg.dir.y = -0xfff;
                seg.dir.z = 0;
                seg.length = 0x12000;
                std::vector<CollisionHit> hits;
                if (CollisionWorldHolder<CollisionWorldBase>::s_instance->castSegment(&seg, &hits, 1, 0) && hits.size() != 0) {
                    const FxVec3& point = hits[0].point;
                    startPos.x = point.x;
                    startPos.y = point.y;
                    startPos.z = point.z;
                    break;
                }
            }
        }
        if (pos.y < 0) {
            startPos.y = 0;
        }
        setRespawnPoint(&startPos, startDir, 0);
        playerManagerGetLocalPlayer(playerManager)->reset();
        countdownRunning = 0;
        TrackPieceView* start = raceTrackGetStart(raceTrack);
        if (start != 0) {
            Visual3dView* model = start->getModel();
            if (model != 0) {
                model->shader[4] = 13;
                model->shader[5] = 0;
                model->shader[6] = 0;
            }
        }
    }
    if (fullRun) {
        raceHudSetGhostChoice(raceHud, 0);
    } else {
        playerManagerGetLocalPlayer(playerManager)->start();
        // REVISIT: the race's byte at 0x54 (inside what main reads as unk_03C).
        raceHud->unk_03C[0x54 - 0x3c] = 0;
    }
    raceHudUpdateTrackName(raceHud);
}

// EVIDENCE: TrackEditor (src/editor/track_editor.cpp) calls it on testDrive when it starts a test drive: hands the editor
//   grid's pieces to raceTrack, sets the laps (the track's for a full run, else 1), the HUD (retries or clock) and
//   restarts the race. Was vf13.
void EditorTestDrive::startTestDrive() {
    raceTrackSetPieces(raceTrack, editorGrid, 1);
    TrackPieceView* start = raceTrackGetStart(raceTrack);
    if (start != 0) {
        trackPieceReloadModel(start);
        trackSceneSetStartModel(trackScene, start->getModel().ptr);
    }
    graphicsManager->setSpritePalette(NameId<SpriteNames>("HUD/cell/HUD_UI_palette"), 0);
    RaceTrack* raceTrack_ = raceTrack;
    RaceHud* race = raceHud;
    TrackInfoView* trackInfo = &raceTrack_->trackInfo;
    if (fullRun) {
        u8 lapCount = trackInfo->lapCount;
        raceTrack_->lapCount = lapCount;
        raceTrack_->multilap = lapCount != 1;
    } else {
        raceTrack_->lapCount = 1;
        raceTrack_->multilap = 0;
    }
    if (trackInfo->isPlatform) {
        raceHudShowRetries(race);
        ((RetriesPanel*)race->unk_264)->setRetries(0);
    } else {
        raceHudShowClock(race);
    }
    raceHudReset(race);
    raceHudShowTop(race);
    raceHudShowBottom(race);
    finishDelayFrames = 100;
    backToEditor = 0;
    endHandled = 0;
    restartAllowed = 1;
    restart(TRUE);
    cameraManagerSetSwitchEnabled(cameraManager, 1);
}

// EVIDENCE: stores hasStart and, when set, startPos and startDir; TrackEditor (src/editor/track_editor.cpp) passes the
//   placed piece's position or none. Was func_ov002_02123db0, then puzzleTestDriveSetStart.
void editorTestDriveSetStart(EditorTestDrive* self, int hasStart, VecFx32* pos, u8 rot) {
    self->hasStart = hasStart;
    if (self->hasStart) {
        self->startPos.x = pos->x;
        self->startPos.y = pos->y;
        self->startPos.z = pos->z;
        self->startDir = rot;
    }
}

// EVIDENCE: raceTrackSetPieces(raceTrack, editorGrid, 0): raceTrack takes the editor grid's pieces without
//   raceTrackFillGrid (fill 0), the counterpart of startTestDrive's (..., 1); TrackEditor calls it after loading a
//   track and in syncRaceTrack (src/editor/track_editor.cpp). self is not used. Was func_ov002_02123d88.
//   R2's sessions (20261217-134849, -135014, -135433): 21 calls, all from TrackEditor::syncRaceTrack (called by
//   editorUiUpdateMeter, f6527..12816), none at a test drive's start or end; what the flag 0 selects is still not shown.
void editorTestDriveSetPieces(EditorTestDrive* self) {
    raceTrackSetPieces(raceTrack, editorGrid, 0);
}

void EditorTestDrive::update(int frames) {
    updateRace(raceTrack, frames);
    if (fullRun && countdownRunning) {
        updateCountdown();
    }
    PlayerView* local = playerManagerGetLocalPlayer(playerManager);
    Input* in = inputDevice;
    if (restartAllowed && in->isPressed(8) && !in->isHeld(0x100)) {
        if (fullRun) {
            if (!finished) {
                stateMachine->setNextState(0x50);
            }
            return;
        }
        local->reset();
        local->setActive(0);
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        carAudioFadeOut(carAudioGetInstance(), 0);
        RaceHud* race = raceHud;
        raceHudHideTop(race);
        raceHudHideBottom(race);
        backToEditor = 1;
        return;
    }
    if (fullRun && finished) {
        RaceHud* race = raceHud;
        if (!endHandled) {
            PlayerView* localPlayer = playerManagerGetLocalPlayer(playerManager);
            localPlayer->vf6();
            localPlayer->setFinishTime(race->raceTime);
            endHandled = 1;
            void* cameraManager_ = cameraManager;
            cameraManagerSetSwitchEnabled(cameraManager_, 0);
            cameraManagerSwitchTo(cameraManager_, 4, 0);
        }
        restartAllowed = 0;
        finishDelayFrames -= frames;
        if (finishDelayFrames <= 0 && stateMachine->current->index == 0x56) {
            if (carRumble == 0) {
                carRumble = new CarRumble();
            }
            carRumbleStop(carRumble);
            stateMachine->setNextState(0x2d);
        }
    }
    RaceState::update(frames);
}

void EditorTestDrive::onCheckpoint(int pieceIndex, int checkpointNumber) {
    if (fullRun) {
        RaceState::onCheckpoint(pieceIndex, checkpointNumber);
    }
}

void EditorTestDrive::onFinishLine(int unused) {
    if (fullRun) {
        RaceState::onFinishLine(unused);
    }
}

void EditorTestDrive::leave(int nextState) {}
