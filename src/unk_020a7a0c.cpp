// 0x020a7a0c..0x020a863c (.text), 0x020e2084..0x020e20c0 (.data): one translation unit, ARM.
//
// NetworkRace, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x27), on RaceState
// (src/unk_020052cc.cpp): a race state with a time limit (timeLeft, counted down by data_020f3638 a frame) and a
// second countdown (endCountdown) shown by the HUD (raceHud's NetworkPanel at +0x4ec, src/unk_020c6010.cpp).
// networkGame->settings.mode (0..2) chooses the mode in vf3. Overlay 2 calls retire. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_0203ff90.h"
#include "unk_0203df5c.h"
#include "unk_020416bc.h"
#include "unk_020935ac.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_ov002_02110e00.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Overlay 2's object at raceHud + 0x128 (the race's own counter).
struct HudTimer {
    void setTime(s32 v);
    void setShown(u8 show);
};

// The HUD (src/unk_020c6010.cpp); only the functions this file calls.
struct NetworkPanel {
    void create(s32 count, u8 points, s32 limit);
    void resetBestTimes();
    s32 getBestTime(int i);
    void setBestTime(int i, s32 v);
    void setTimeLeft(s32 v);
    void setScore(s32 v);
    void hide();
    void showRetired();
    void setFinished(u8 v);
    void setEndCountdown(fx32 v);
};

struct RaceTrack {
    u8 unk_0000[0x24a0];
    u8 pauseAllowed;
};

struct CarAudio {
    u8 unk_000[0x318];
    CarAudio();
};

extern "C" {
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern void* cameraManager;
extern fx32 data_020f3638;

void updateRace(RaceTrack* p, int arg);
BOOL func_02095320(NetworkLink* p);
void raceHudHideTop(RaceHud* p);
void raceHudHideBottom(RaceHud* p);
void raceHudOnFinish(RaceHud* p);
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c);
void raceHudRestart(RaceHud* p, u8 a);
void hudTimerStop(HudTimer* p);
void func_ov002_0210e908(HudTimer* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
s32 cameraManagerGetMainKind(void* p);
void cameraManagerSwitchTo(void* p, int a, int b);
void carAudioFadeOut(CarAudio* p, int a);
void playerManagerStartAll(PlayerManager* p);
void playerManagerResetAll(PlayerManager* p);
}

// ---- the unit ----

// EVIDENCE: the network race (state 0x27): every frame update runs the network game state (networkGame,
//   NetworkGame, "the network game's state", src/unk_0203ff90.h: receiveMessages before updateRace, sendUpdate after),
//   leaves (state 80) when that state's anyPaused is set, and keeps the HUD's per-player best times from the players'
//   finishTime; its mode and time limit come from networkGame->settings. Was Unk_020a85ec.
struct NetworkRace : RaceState {
    s32 pointsLimit;  // EVIDENCE: settings.limit * 10 (0 in championship, mode 2); NetworkPanel::create's limit in a points game. Was unk_48.
    s32 timeLeft;  // EVIDENCE: the time left (fx32 seconds): settings.limit minutes, counted down while timerRunning, shown by NetworkPanel::setTimeLeft; at 0 the race ends. Was unk_4C.
    s32 endCountdown;  // EVIDENCE: in rounds mode set to ~15 s when a player's best time improves, counted down and shown by NetworkPanel::setEndCountdown; at its end an unfinished local player retires. Was unk_50.
    s32 savedCameraKind;  // EVIDENCE: cameraManagerGetMainKind at the finish; restart switches back to it. Was unk_54.
    u8 unk_58;
    u8 unk_59;
    u8 waitingForPlayers;  // EVIDENCE: set on entering; the countdown starts once networkGame->isSynced(). Was unk_5A.
    u8 unk_5B;
    u8 pointsMode;  // EVIDENCE: modes 0 (rounds) and 2 (championship): NetworkPanel::create's points flag, setScore from networkGame->points; no time limit. Was unk_5C.
    u8 timerRunning;  // EVIDENCE: set by onStart (the countdown's end); timeLeft only counts down while it is set. Was unk_5D.
    u8 connectionLost;  // EVIDENCE: set when networkLink->isConnected() fails: the car audio fades, then networkLink->end() and state 60. Was unk_5E.
    u8 unk_5F;
    u8 unk_60;
    u8 roundsMode;  // EVIDENCE: mode 0 ("NetRoundMode") only: the end countdown runs after a best time. Was unk_61.

    NetworkRace();
    virtual ~NetworkRace() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void restart(BOOL arg);
    virtual BOOL canRestart() { return unk_59; }
    virtual void onStart();

    // EVIDENCE: hides the HUD, NetworkPanel::showRetired, finish time 0x7fffffff, no more pausing; PauseScreen
    //   (its item 2), raceTime reaching maxRaceTime and the end countdown call it. Was func_020a7a5c.
    void retire();
    void func_reset();
};

// REVISIT: RaceHud (src/unk_ov002_0212e5c0.h) has bytes where the HUD and the counter are; these give them.
static inline NetworkPanel* Hud(RaceHud* p) {
    return (NetworkPanel*)((u8*)p + 0x4ec);
}

static inline HudTimer* Counter(RaceHud* p) {
    return (HudTimer*)p->unk_128;
}

static inline void HudStop() {
    Hud(raceHud)->hide();
    RaceHud* p = raceHud;
    raceHudHideTop(p);
    raceHudHideBottom(p);
}

static inline void SoundStop() {
    void* q = cameraManager;
    cameraManagerSetSwitchEnabled(q, 0);
    cameraManagerSwitchTo(q, 4, 0);
}

NetworkRace::NetworkRace() : RaceState(0x27) {
    pointsLimit = 0;
    timeLeft = 0;
    endCountdown = 0;
    unk_58 = 0;
    unk_59 = 1;
    unk_5B = 0;
    pointsMode = 0;
    connectionLost = 0;
    roundsMode = 0;
}

void NetworkRace::enter(int arg) {
    if (arg == 35) {
        unk_58 = 0;
        unk_59 = 1;
        waitingForPlayers = 1;
        timerRunning = 0;
        connectionLost = 0;
        unk_60 = 0;
        unk_5F = 0;
        unk_5B = 0;
        NetworkGameSettings* c = &networkGame->settings;
        switch (c->mode) {
        case 0:
            pointsMode = 1;
            roundsMode = 1;
            break;
        case 1:
            pointsMode = 0;
            roundsMode = 0;
            break;
        case 2:
            pointsMode = 1;
            roundsMode = 0;
            break;
        }
        pointsLimit = c->limit * 10;
        if (pointsMode && !roundsMode) {
            pointsLimit = 0;
        }
        timeLeft = c->limit * 0x3c000;
        endCountdown = 0;
        SaveTables* t = saveTables;
        ((Unk_020cc8b0*)t->tables[t->profile * 3 + 2].table)->func_020cba28(c->mode);
    }
    RaceState::enter(arg);
    if (arg == 35) {
        countdownRunning = 0;
        timerRunning = 0;
        NetworkGame* s = networkGame;
        s->reset();
        s->startSync();
        playerManagerResetAll(playerManager);
        Hud(raceHud)->create(playerManager->players.size(), pointsMode, pointsMode ? pointsLimit : timeLeft);
        if (pointsMode) {
            Unk_027e0bb4_Elem* e = playerManagerGetLocalPlayer(playerManager);
            Hud(raceHud)->setScore(s->points[e->unk_50]);
        }
    }
    data_020f35e0->unk_44 = 1;
}

void NetworkRace::restart(BOOL arg) {
    if (unk_5F) {
        return;
    }
    if (!arg && checkpointsPassed == 0) {
        arg = TRUE;
    }
    RaceState::restart(arg);
    RaceHud* race = raceHud;
    if (unk_5B || arg) {
        if (unk_5B || arg) {
            countdownRunning = 1;
        }
        countdownStep = -1;
        if (!waitingForPlayers && !unk_60 && pointsMode) {
            playerManagerStartAll(playerManager);
            countdownRunning = 0;
        } else {
            raceHudRestart(race, 1);
        }
        Counter(race)->setShown(1);
        if (waitingForPlayers) {
            hudTimerStop(Counter(race));
        } else {
            Hud(race)->setFinished(0);
        }
        func_ov002_0210e908(Counter(race));
        Counter(race)->setShown(1);
        unk_60 = 0;
        if (unk_5B) {
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 1);
            cameraManagerSwitchTo(q, savedCameraKind, 1);
            raceHudSetMenuOpen(race, 0, 0, 1);
            unk_5B = 0;
        } else if (pointsMode) {
            Hud(race)->resetBestTimes();
        }
    } else {
        playerManagerStartAll(playerManager);
    }
}

inline void NetworkRace::func_reset() {
    SoundStop();
    playerManagerGetLocalPlayer(playerManager)->vf6();
    unk_5F = 0;
    unk_5B = 0;
    timerRunning = 0;
    countdownRunning = 0;
    unk_58 = 0;
    stateMachine->setNextState(49);
    HudStop();
}

void NetworkRace::update(int arg) {
    Unk_027e0bb4_Elem* e = playerManagerGetLocalPlayer(playerManager);
    RaceHud* race = raceHud;
    NetworkGame* s = networkGame;
    s->receiveMessages(arg);
    updateRace(raceTrack, arg);
    s->sendUpdate(arg);
    if (connectionLost) {
        if (data_020ffc44->unk_1D) {
            return;
        }
        audioManager->unk_2C[1] = 1;
        networkLink->end(0);
        func_020935ac(0, 60, 1);
        return;
    }
    if (!networkLink->isConnected() || func_02095320(networkLink)) {
        connectionLost = 1;
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeOut(carAudio, 15);
        func_02091a18(data_020ffc44, 63, 63, 246);
    }
    if (!connectionLost && s->anyPaused && raceTrack->pauseAllowed) {
        stateMachine->setNextState(80);
    }
    if (waitingForPlayers && s->isSynced()) {
        countdownRunning = 1;
        waitingForPlayers = 0;
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (!pointsMode) {
        if (timerRunning) {
            timeLeft -= arg * data_020f3638;
        }
        if (timeLeft < 0) {
            timeLeft = 0;
            unk_59 = 0;
            func_reset();
        }
        Hud(race)->setTimeLeft(timeLeft);
    }
    if (finished) {
        void* q = cameraManager;
        if (!unk_60) {
            e->vf6();
            e->setFinishTime(race->raceTime & ~31);
            Counter(race)->setTime(e->unk_A8);
            raceHudOnFinish(race);
            raceHudSetMenuOpen(race, 1, 0, 1);
            Hud(race)->setFinished(1);
            savedCameraKind = cameraManagerGetMainKind(q);
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
            unk_60 = 1;
            unk_5B = 1;
            if (pointsMode) {
                e->unk_AD = 1;
                unk_5F = 1;
                unk_59 = 0;
            }
        }
    }
    BOOL changed = FALSE;
    for (int i = 0; i < (int)playerManager->players.size(); i++) {
        s32 t = playerManager->players[i]->unk_A8;
        if (t != 0 && t < s->maxRaceTime()) {
            if (t < Hud(race)->getBestTime(i) || Hud(race)->getBestTime(i) == 0) {
                changed = TRUE;
                Hud(race)->setBestTime(i, t);
            }
        }
    }
    s32 done = race->raceTime;
    if (done >= s->maxRaceTime()) {
        retire();
    }
    if (pointsMode && roundsMode && changed && endCountdown == 0) {
        endCountdown = 0xefd7;
    }
    if (roundsMode && endCountdown != 0) {
        endCountdown -= arg * data_020f3638;
        Hud(race)->setEndCountdown(endCountdown);
        if (endCountdown < 0x1000) {
            endCountdown = 0;
            if (!playerManagerGetLocalPlayer(playerManager)->unk_AD) {
                retire();
            }
        }
    }
    if (unk_5F && s->unk_B6) {
        func_reset();
    }
    RaceState::update(arg);
}

void NetworkRace::onStart() {
    timerRunning = 1;
}

// The players' base class's vf6 (src/unk_ov002_02110e00.h): its vtable and its derived classes' (overlay 2,
// 0x0212d2e8..0x0212d3cc) point here.
void Player::vf6() {
}

void NetworkRace::retire() {
    HudStop();
    Hud(raceHud)->showRetired();
    SoundStop();
    Unk_027e0bb4_Elem* e = playerManagerGetLocalPlayer(playerManager);
    e->vf6();
    e->unk_AD = 1;
    e->setFinishTime(0x7fffffff);
    raceTrack->pauseAllowed = 0;
    unk_5F = 1;
    unk_59 = 0;
}
