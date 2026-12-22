// 0x020b1070..0x020b1454 (.text), 0x020e2ec0..0x020e2f00 (.data): one translation unit, ARM.
//
// PuzzleTestDrive, on overlay 2's EditorTestDrive (src/overlay2/ov002_editor_test_drive.h): one of the two kinds of the track
// editor's testDrive (0x0209c474 creates it). update counts finishDelayFrames down like QuickRace's (src/race/quick_race.cpp) and
// fades the screens out (fadingOut) before going to state 0x2c; leave deletes two of overlay 2's singletons. The
// first two functions are the base's empty inline enter and vf7. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>

#include "game_state.h"
#include "race_state.h"
#include "state_machine.h"
#include "input.h"
#include "brightness_fade.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"

#include <nitro/code32.h>

// Included in ARM mode: the ROM's copies of the base's inline vf3 and vf7 are this file's (ARM).
#include "overlay2/ov002_editor_test_drive.h"

// ---- what the unit uses from elsewhere ----

// Overlay 2's object at raceTrack; only what this file reads.
struct RaceTrack {
    u8 unk_0000[0x24a4];
    s32 replayMode;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24A4.
};

// src/race/recording_manager.cpp.
struct RecordingManager {
    void startRecordingIn(int buffer, int size);
};

struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// Overlay 2's grid of pieces (0x02126548 is its destructor) and the object at editorUi (0x02106604).
struct EditorGrid {
    ~EditorGrid();
};

struct EditorUi {
    ~EditorUi();
};

extern "C" {
extern RecordingManager* recordingManager;
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern EditorGrid* editorGrid;
extern EditorUi* editorUi;
extern void* cameraManager;

void updateRace(RaceTrack* self, int frames);
void raceHudHideBottom(RaceHud* self);
void raceHudHideTop(RaceHud* race);
void cameraManagerSetSwitchEnabled(void* self, int allow);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
void carAudioFadeOut(CarAudio* self, int frames);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// ---- the unit ----

// EVIDENCE: the test drive of a puzzle: TrackEditor::enter makes it when isPuzzle (raceSetup->mode 7, "puz/%s/%d")
//   and EditorTestDrive otherwise; at the finish (or key 8 while raceTrack->replayMode is 2) it fades out and goes to
//   PuzzleResultScreen (0x2c), where EditorTestDrive goes to EditorTestResultScreen (0x2d). Was Unk_020b1410.
struct PuzzleTestDrive : EditorTestDrive {
    u8 finishHandled;  // EVIDENCE: update stops the player and the camera once at the finish. Was unk_5A.
    u8 fadingOut;      // EVIDENCE: set with the fade (brightnessFadeToWhite); update goes to 0x2c when it is done. Was unk_5B.

    PuzzleTestDrive();
    virtual ~PuzzleTestDrive();
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void restart(BOOL toStart);
    virtual void onFinishLine(int unused);
    virtual void onCheckpoint(int pieceIndex, int checkpointNumber);
    virtual void startTestDrive();
};

PuzzleTestDrive::PuzzleTestDrive() {
    RaceHud* race = raceHud;
    raceHudHideTop(race);
    raceHudHideBottom(race);
}

PuzzleTestDrive::~PuzzleTestDrive() {
}

void PuzzleTestDrive::restart(BOOL toStart) {
    RaceState::restart(toStart);
}

// EVIDENCE: see EditorTestDrive::startTestDrive (src/overlay2/ov002_puzzle_test_drive.cpp); also clears this class's flags. Was
//   vf13.
void PuzzleTestDrive::startTestDrive() {
    finishDelayFrames = 100;
    backToEditor = 0;
    finishHandled = 0;
    fadingOut = 0;
    countdownRunning = 1;
    finished = 0;
    fullRun = 0;
    EditorTestDrive::startTestDrive();
    if (raceTrack->replayMode == 0) {
        recordingManager->startRecordingIn(0, 0);
    }
}

void PuzzleTestDrive::leave(int nextState) {
    delete editorGrid;
    editorGrid = 0;
    delete editorUi;
    editorUi = 0;
}

void PuzzleTestDrive::update(int frames) {
    if (fadingOut) {
        if (!brightnessFade->fading) {
            fadingOut = 0;
            RaceHud* race = raceHud;
            raceHudHideTop(race);
            raceHudHideBottom(race);
            stateMachine->setNextState(0x2c);
        }
        return;
    }
    if (raceTrack->replayMode == 1) {
        return;
    }
    if (raceTrack->replayMode == 2 && inputDevice->isPressed(8)) {
        fadingOut = 1;
        brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
        finished = 0;
        return;
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        RaceHud* race = raceHud;
        if (!finishHandled) {
            PlayerView* localPlayer = playerManagerGetLocalPlayer(playerManager);
            localPlayer->vf6();
            localPlayer->setFinishTime(race->raceTime);
            finishHandled = 1;
            void* cameraManager_ = cameraManager;
            cameraManagerSetSwitchEnabled(cameraManager_, 0);
            cameraManagerSwitchTo(cameraManager_, 4, 0);
            carAudioFadeOut(carAudioGetInstance(), 0x1e);
        }
        restartAllowed = 0;
        finishDelayFrames -= frames;
        if (finishDelayFrames <= 0 && stateMachine->current->index == 0x56) {
            fadingOut = 1;
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            finished = 0;
        }
    }
    RaceState::update(frames);
    updateRace(raceTrack, frames);
}

void PuzzleTestDrive::onCheckpoint(int pieceIndex, int checkpointNumber) {
    RaceState::onCheckpoint(pieceIndex, checkpointNumber);
}

void PuzzleTestDrive::onFinishLine(int unused) {
    RaceState::onFinishLine(unused);
}
