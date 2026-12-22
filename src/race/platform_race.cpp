// 0x020b870c..0x020b8b00 (.text), 0x020e30e8..0x020e3124 (.data): one translation unit, ARM.
//
// PlatformRace, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x5a), on RaceState
// (src/race/race_state.cpp). Close to QuickRace (src/race/quick_race.cpp): enter takes states 46 and 35, update watches
// raceTrack's replayMode and counts finishDelayFrames down from 100, then starts a fade (brightnessFade) and goes to
// state 46 when the fade is over. vf8 counts its calls in restartCount except the first after state 35. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "game_state.h"
#include "race_state.h"
#include "state_machine.h"
#include "input.h"
#include "brightness_fade.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

struct RaceTrack {
    u8 unk_0000[0x24a4];
    s32 replayMode;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24A4.
};

// src/race/recording_manager.cpp.
struct RecordingManager {
    void startRecordingIn(int buffer, int size);
};

extern "C" {
extern RecordingManager* recordingManager;
extern RaceTrack* raceTrack;
extern void* cameraManager;

void updateRace(RaceTrack* self, int frames);
void raceHudSetGhostChoice(RaceHud* self, u32 ghostChoice);
void raceHudHideBottom(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void raceTrackResetWithHud(RaceTrack* self);
void playerManagerStartAll(PlayerManager* self);
void cameraManagerSetSwitchEnabled(void* self, int allow);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
}

// ---- the unit ----

// EVIDENCE: state 0x5a, the race of platform mode (race mode 8, "pla/" tracks): StartRaceState
//   (src/overlay3/race_starter.cpp) goes to it for mode 8 (and for a saved track made as a platform track), and its
//   end goes to 46 (0x2e, PlatformResultScreen). Was Unk_020b8ad0.
struct PlatformRace : RaceState {
    s32 restartCount;  // EVIDENCE: restart adds one, except the first restart after entering from 35. Was unk_48.
    u8 firstStart;  // EVIDENCE: set by enter from 35; the next restart clears it instead of counting. Was unk_4C.
    u8 finishHandled;  // EVIDENCE: set once the finish was handled (finish time, camera 4). Was unk_4D.
    u8 fadingOut;  // EVIDENCE: a fade to white is running; when it is over, state 46. Was unk_4E.

    PlatformRace();
    virtual ~PlatformRace() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void restart(BOOL toStart);
    virtual BOOL canRestart();
};

PlatformRace::PlatformRace() : RaceState(0x5a) {
    restartCount = 0;
    firstStart = 0;
}

void PlatformRace::enter(int prevState) {
    finishDelayFrames = 100;
    restartAllowed = 1;
    finishHandled = 0;
    fadingOut = 0;
    raceHudSetGhostChoice(raceHud, 0);
    if (prevState == 46) {
        restart(TRUE);
        raceHudShowBottom(raceHud);
    } else if (prevState == 35) {
        RaceState::enter(prevState);
        firstStart = 1;
        recordingManager->startRecordingIn(0, 0);
        u32 none = 0;  // REVISIT: a local 0 for the ROM's unsigned "> 0" (bls); a literal gives "!= 0"
        if (playerManager->ghostCount > none) {
            playerManagerGetGhost(playerManager, 0)->setActive(0);
        }
    } else {
        recordingManager->startRecordingIn(0, 0);
    }
}

void PlatformRace::update(int frames) {
    if (fadingOut) {
        if (!brightnessFade->fading) {
            fadingOut = 0;
            raceHudHideBottom(raceHud);
            stateMachine->setNextState(46);
        }
        return;
    }
    RaceTrack* raceTrack_;
    PlayerManager* players;
    players = playerManager;
    raceTrack_ = raceTrack;
    updateRace(raceTrack_, frames);
    if (raceTrack_->replayMode == 1) {
        PlayerView* ghost = playerManagerGetGhost(players, 0);
        if (ghost->recording->atEnd) {
            ghost->reset();
            raceTrackResetWithHud(raceTrack_);
            playerManagerStartAll(playerManager);
        }
        RaceState::update(frames);
        return;
    }
    if (raceTrack_->replayMode == 2 && inputDevice->isPressed(8)) {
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
            PlayerView* local = playerManagerGetLocalPlayer(playerManager);
            local->vf6();
            local->setFinishTime(race->raceTime);
            finishHandled = 1;
            void* cameraManager_ = cameraManager;
            cameraManagerSetSwitchEnabled(cameraManager_, 0);
            cameraManagerSwitchTo(cameraManager_, 4, 0);
        }
        restartAllowed = 0;
        finishDelayFrames -= frames;
        if (finishDelayFrames <= 0 && stateMachine->current == this) {
            restartAllowed = 1;
            fadingOut = 1;
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            finished = 0;
        }
    }
    RaceState::update(frames);
}

void PlatformRace::restart(BOOL toStart) {
    RaceState::restart(toStart);
    if (firstStart) {
        firstStart = 0;
    } else {
        restartCount++;
    }
}

BOOL PlatformRace::canRestart() {
    return restartAllowed;
}
