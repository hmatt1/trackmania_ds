// Overlay 2, 0x0210a260..0x0210a6e8 (.text), 0x0212d008..0x0212d044 (.data, the vtable), 0x0212c22c..0x0212c278
// (.init, the __sinit), 0x0212e4e8..0x0212e500 (.bss): one translation unit, ARM.
//
// RaceModeRace, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x57), on
// RaceState (src/unk_020052cc.cpp): race mode's race (see the class; batch 30 replaced the earlier reading "the
// track editor's test drive", which the NOTE below already doubted), the twin of main's QuickRace
// (src/unk_020b0cb0.cpp). vf3 takes states 43 and 35 (and 88); vf4 watches raceTrack's replayMode (1 or 2):
// B leaves through a fade (fadingOut) to state 43, the end of the race waits unk_10 frames and does the same. The
// functions come in the reverse of their order here. Names are placeholders except where the code shows what a thing
// is.
// NOTE (naming batch 15): no code here or in TrackEditor (state 0x56, src/unk_020986dc.cpp) ties this state to the
// editor: it is entered from 43, 35 and 88 and goes to 43; TrackEditor's test drive is its own testDrive object.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"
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

// Three fx32s with a constructor; the __sinit (0x0212c22c) makes the two below, which no code here uses.
// REVISIT: what they are is not known (main's Unk_Vec2 is the two-value kind).
struct Unk_ov002_0210a260_Vec3 {
    s32 x;
    s32 y;
    s32 z;
    Unk_ov002_0210a260_Vec3(s32 x_, s32 y_, s32 z_) : x(x_), y(y_), z(z_) {}
};

static Unk_ov002_0210a260_Vec3 data_ov002_0212e4f4(-0x265, 0, -0x199);
static Unk_ov002_0210a260_Vec3 data_ov002_0212e4e8(0x266, 0x19a, 0x19a);

// EVIDENCE: state 0x57, the race of race mode (raceSetupSetRace mode 1, "%s/%s/%d" tracks): StartRaceState
//   (src/unk_ov003_02112aa8.cpp) does switchMode(1, 0x57, 1) for race mode 1, PauseScreen's "RestartRaceMsg"
//   leads to it on a saved track, and its end goes to 43 (0x2b, RaceModeResultScreen). Was Unk_ov002_0210a6c4.
struct RaceModeRace : RaceState {
    u8 finishHandled;  // EVIDENCE: set once the finish was handled (finish time, camera 4). Was unk_46.
    u8 fadingOut;  // EVIDENCE: set: leaving through a fade (to state 43 when it is over). Was unk_47.

    RaceModeRace();
    virtual ~RaceModeRace() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    // REVISIT: canRestart (vf11) is defined in the class only because that puts its copy between the destructor copies (D1, canRestart, D0) as in the ROM.
    virtual BOOL canRestart() { return restartAllowed; }
};

RaceModeRace::RaceModeRace() : RaceState(0x57) {
}

void RaceModeRace::enter(int prevState) {
    unk_10 = 100;
    restartAllowed = 1;
    finishHandled = 0;
    fadingOut = 0;
    if (prevState == 43) {
        restart(TRUE);
        raceHudShowBottom(raceHud);
    } else if (prevState == 35) {
        RaceState::enter(prevState);
        if (raceSetup->difficulty == 6) {
            raceHudShowBottom(raceHud);
            recordingManager->startRecordingIn(0, 0);
            for (int i = 0; i < 4; i++) {
                if ((u32)i < playerManager->ghostCount) {
                    playerManagerGetGhost(playerManager, i)->setActive(0);
                }
            }
        } else {
            raceHudHideBottom(raceHud);
            stateMachine->setNextState(88);
            u8 saved = countdownRunning;
            countdownRunning = 0;
            raceTrack->state->update(0);
            countdownRunning = saved;
        }
    } else if (prevState == 88) {
        raceHudShowBottom(raceHud);
        recordingManager->startRecordingIn(0, 0);
    }
}

void RaceModeRace::update(int frames) {
    if (fadingOut) {
        if (!brightnessFade->fading) {
            fadingOut = 0;
            raceHudHideBottom(raceHud);
            stateMachine->setNextState(43);
        }
        return;
    }
    RaceTrack* track = raceTrack;
    updateRace(track, frames);
    if (track->replayMode == 1) {
        PlayerView* ghost = playerManagerGetGhost(playerManager, 3);
        if (ghost->recording->atEnd) {
            ghost->reset();
            raceTrackResetWithHud(track);
            playerManagerStartAll(playerManager);
        }
        RaceState::update(frames);
        return;
    }
    if (track->replayMode == 2) {
        Input* in = inputDevice;
        if (in->isPressed(unk_22 ? 0x400 : 0x40)) {
            playerManagerGetGhost(playerManager, 3)->reset();
            raceTrackResetWithHud(track);
            restart(TRUE);
            return;
        }
        if (in->isPressed(8)) {
            fadingOut = 1;
            brightnessFadeToWhite(brightnessFade, 63, 63, 246);
            finished = 0;
            return;
        }
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        PlayerView* local = playerManagerGetLocalPlayer(playerManager);
        RaceHud* race = raceHud;
        if (!finishHandled) {
            local->vf6();
            local->setFinishTime(race->raceTime);
            finishHandled = 1;
            void* camera = cameraManager;
            cameraManagerSetSwitchEnabled(camera, 0);
            cameraManagerSwitchTo(camera, 4, 0);
        }
        restartAllowed = 0;
        unk_10 -= frames;
        if (unk_10 <= 0 && stateMachine->current == this) {
            restartAllowed = 1;
            fadingOut = 1;
            brightnessFadeToWhite(brightnessFade, 63, 63, 246);
            finished = 0;
        }
    }
    RaceState::update(frames);
}

