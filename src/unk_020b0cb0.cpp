// 0x020b0cb0..0x020b1070 (.text), 0x020e2e8c..0x020e2ec0 (.data): one translation unit, ARM.
//
// QuickRace, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x59), on RaceState
// (src/unk_020052cc.cpp). enter takes states 47, 35 and 88; update watches raceTrack's replayMode (1 or 2) and
// counts unk_10 down from 100 before going to state 47. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// EVIDENCE: a view of RaceState (raceTrack->state; slot 4 is GameState::update). Was Unk_ov002_0212e598_58.
struct RaceStateView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void update(int arg);  // See src/unk_02042750.h (GameState::update). Was vf4.
};

// Overlay 2's object at raceTrack; only what this file reads.
struct RaceTrack {
    u8 unk_0000[0x58];
    RaceStateView* state;  // See src/unk_ov002_021134b8.cpp. Was unk_0058.
    u8 unk_005C[0x24a4 - 0x5c];
    s32 replayMode;  // See src/unk_ov002_021134b8.cpp. Was unk_24A4.
};

// src/unk_0209d598.cpp.
struct RecordingManager {
    void startRecordingIn(int buffer, int size);
};

extern "C" {
extern RecordingManager* recordingManager;
extern RaceTrack* raceTrack;
extern void* cameraManager;

void updateRace(RaceTrack* self, int frames);
void raceHudHideBottom(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void raceTrackResetWithHud(RaceTrack* self);
void playerManagerStartAll(PlayerManager* self);
void cameraManagerSetSwitchEnabled(void* self, int allow);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
}

// ---- the unit ----

// EVIDENCE: state 0x59, the race of the quick race: StartRaceState (src/unk_ov003_02112aa8.cpp) shuffles the
//   tracks for race mode 3 and does switchMode(1, 0x59, 1), QuickRaceDoneScreen's "YesButtonText" and the
//   result screen's "RetryButton" lead to 0x59, and its end goes to 47 (0x2f, QuickRaceResultScreen).
//   Was Unk_020b104c.
struct QuickRace : RaceState {
    u8 finishHandled;  // EVIDENCE: set once the finish was handled (finish time, camera 4); cleared by enter. Was unk_46.

    QuickRace();
    virtual ~QuickRace() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual BOOL canRestart();
};

QuickRace::QuickRace() : RaceState(0x59) {
}

void QuickRace::enter(int prevState) {
    unk_10 = 100;
    restartAllowed = 1;
    finishHandled = 0;
    if (prevState == 47) {
        restart(TRUE);
        raceHudShowBottom(raceHud);
    } else if (prevState == 35) {
        RaceState::enter(prevState);
        raceHudHideBottom(raceHud);
        stateMachine->setNextState(88);
        u8 saved = countdownRunning;
        countdownRunning = 0;
        raceTrack->state->update(0);
        countdownRunning = saved;
    } else if (prevState == 88) {
        raceHudShowBottom(raceHud);
        recordingManager->startRecordingIn(0, 0);
    }
}

void QuickRace::update(int frames) {
    RaceTrack* raceTrack_ = raceTrack;
    updateRace(raceTrack_, frames);
    if (raceTrack_->replayMode == 1) {
        PlayerView* ghost = playerManagerGetGhost(playerManager, 3);
        if (ghost->recording->atEnd) {
            ghost->reset();
            raceTrackResetWithHud(raceTrack_);
            playerManagerStartAll(playerManager);
        }
        RaceState::update(frames);
        return;
    }
    if (raceTrack_->replayMode == 2) {
        Input* in = inputDevice;
        if (in->isPressed(unk_22 ? 0x400 : 0x40)) {
            playerManagerGetGhost(playerManager, 3)->reset();
            raceTrackResetWithHud(raceTrack_);
            restart(TRUE);
            return;
        }
        if (in->isPressed(8)) {
            finished = 0;
            raceHudHideBottom(raceHud);
            stateMachine->setNextState(47);
            return;
        }
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        RaceHud* race = raceHud;
        if (!finishHandled) {
            PlayerView* local = playerManagerGetLocalPlayer(playerManager);
            local->vf6();
            local->setFinishTime(race->raceTime);
            finishHandled = 1;
            void* cameraManager_ = cameraManager;
            cameraManagerSetSwitchEnabled(cameraManager_, 0);
            cameraManagerSwitchTo(cameraManager_, 4, 0);
        }
        restartAllowed = 0;
        unk_10 -= frames;
        if (unk_10 <= 0 && stateMachine->current == this) {
            restartAllowed = 1;
            raceHudHideBottom(raceHud);
            stateMachine->setNextState(47);
            finished = 0;
        }
    }
    RaceState::update(frames);
}

BOOL QuickRace::canRestart() {
    return restartAllowed;
}
