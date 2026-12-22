// 0x020a7a0c..0x020a863c (.text), 0x020e2084..0x020e20c0 (.data): one translation unit, ARM.
//
// NetworkRace, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x27), on RaceState
// (src/race/race_state.cpp): a race state with a time limit (timeLeft, counted down by frameTime a frame) and a
// second countdown (endCountdown) shown by the HUD (raceHud's NetworkPanel at +0x4ec, src/hud/network_panel.cpp).
// networkGame->settings.mode (0..2) chooses the mode in vf3. Overlay 2 calls retire. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "game_state.h"
#include "race_state.h"
#include "state_machine.h"
#include "save_tables.h"
#include "network_game.h"
#include "application.h"
#include "network_link.h"
#include "race_state_machine.h"
#include "audio_manager.h"
#include "brightness_fade.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"
#include "overlay2/ov002_player.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Overlay 2's object at raceHud + 0x128 (the race's own counter).
struct HudTimer {
    void setTime(s32 seconds);
    void setShown(u8 show);
};

// The HUD (src/hud/network_panel.cpp); only the functions this file calls.
struct NetworkPanel {
    void create(s32 count, u8 points, s32 limit);
    void resetBestTimes();
    s32 getBestTime(int player);
    void setBestTime(int player, s32 time);
    void setTimeLeft(s32 limitValue_);
    void setScore(s32 score_);
    void hide();
    void showRetired();
    void setFinished(u8 finished_);
    void setEndCountdown(fx32 time);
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
extern fx32 frameTime;

void updateRace(RaceTrack* self, int frames);
BOOL isLinkLost(NetworkLink* p);
void raceHudHideTop(RaceHud* race);
void raceHudHideBottom(RaceHud* self);
void raceHudOnFinish(RaceHud* self);
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop);
void raceHudRestart(RaceHud* self, u8 withCountdown);
void hudTimerStop(HudTimer* self);
void hudTimerClearBlinkAndHold(HudTimer* self);
void cameraManagerSetSwitchEnabled(void* self, int allow);
s32 cameraManagerGetMainKind(void* self);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
void carAudioFadeOut(CarAudio* self, int frames);
void playerManagerStartAll(PlayerManager* self);
void playerManagerResetAll(PlayerManager* self);
}

// ---- the unit ----

// EVIDENCE: the network race (state 0x27): every frame update runs the network game state (networkGame,
//   NetworkGame, "the network game's state", src/network/network_game.h: receiveMessages before updateRace, sendUpdate after),
//   leaves (state 80) when that state's anyPaused is set, and keeps the HUD's per-player best times from the players'
//   finishTime; its mode and time limit come from networkGame->settings. Was Unk_020a85ec.
struct NetworkRace : RaceState {
    s32 pointsLimit;  // EVIDENCE: settings.limit * 10 (0 in championship, mode 2); NetworkPanel::create's limit in a points game. Was unk_48.
    s32 timeLeft;  // EVIDENCE: the time left (fx32 seconds): settings.limit minutes, counted down while timerRunning, shown by NetworkPanel::setTimeLeft; at 0 the race ends. Was unk_4C.
    s32 endCountdown;  // EVIDENCE: in rounds mode set to ~15 s when a player's best time improves, counted down and shown by NetworkPanel::setEndCountdown; at its end an unfinished local player retires (session 20261217-181510: 0xefd7 at f78444 when the other player finished, down to the retire at f79286). Was unk_50.
    s32 savedCameraKind;  // EVIDENCE: cameraManagerGetMainKind at the finish; restart switches back to it. Was unk_54.
    u8 unk_58;  // NOTE: only cleared (constructor, enter, endRace); nothing reads it; never changed in the R4 sessions 20261217-180351..182354 (their write history keeps value changes only).
    u8 networkRestartAllowed;  // EVIDENCE: canRestart returns it (as HotSeatRace's turnRestartAllowed; NetworkRace's own byte, not RaceState::restartAllowed at 0x23): set on enter, cleared when the time runs out, the local player retires or finishes a points game (sessions 20261217-180352 f17312 retire, -181510 f79286 end countdown, -181512 f9036 finish). Was unk_59, then restartAllowed.
    u8 waitingForPlayers;  // EVIDENCE: set on entering; the countdown starts once networkGame->isSynced(). Was unk_5A.
    u8 inFinishView;  // EVIDENCE: set at the finish with the finish camera (4, switching disabled) and the menu open; restart then switches back to savedCameraKind, closes the menu and clears it (sessions 20261217-181512 f9036, -181510 f84828). Was unk_5B.
    u8 pointsMode;  // EVIDENCE: modes 0 (rounds) and 2 (championship): NetworkPanel::create's points flag, setScore from networkGame->points; no time limit. Was unk_5C.
    u8 timerRunning;  // EVIDENCE: set by onStart (the countdown's end); timeLeft only counts down while it is set. Was unk_5D.
    u8 connectionLost;  // EVIDENCE: set when networkLink->isConnected() fails: the car audio fades, then networkLink->end() and state 60. Was unk_5E.
    u8 localPlayerDone;  // EVIDENCE: set when the local player is done (retire; the finish in a points game); update then ends the race once networkGame's allDone; restart does nothing while it is set (sessions 20261217-180352 f17312 Retire, -181510 f79286, -181512 f9036). Was unk_5F.
    u8 finishHandled;  // EVIDENCE: set when update handled the local player's finish (finish time, HUD, camera) so it runs once; restart clears it (sessions 20261217-181512 f9036, -181510 f84828). Was unk_60.
    u8 roundsMode;  // EVIDENCE: mode 0 ("NetRoundMode") only: the end countdown runs after a best time. Was unk_61.

    NetworkRace();
    virtual ~NetworkRace() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void restart(BOOL toStart);
    virtual BOOL canRestart() { return networkRestartAllowed; }
    virtual void onStart();

    // EVIDENCE: hides the HUD, NetworkPanel::showRetired, finish time 0x7fffffff, no more pausing; PauseScreen
    //   (its item 2), raceTime reaching maxRaceTime and the end countdown call it. Sessions: 20261217-180352 f17312 from
    //   PauseScreen::changeTrack (0x020fff34, item 2 "Retire" then Yes); in -181510 at f79286 the end countdown's
    //   call is inlined in update (showRetired from 0x020a8110). raceTime reaching maxRaceTime was not seen. Was
    //   func_020a7a5c.
    void retire();
    // EVIDENCE: ends the race: the finish camera (showFinishCamera), the local player's vf6, clears localPlayerDone,
    //   inFinishView, timerRunning and the countdown, next state 49 (0x31, NetworkRaceResultScreen), hides the HUD;
    //   update calls it when timeLeft runs out (no points mode) or once localPlayerDone and networkGame's allDone. Was func_reset.
    void endRace();
};

// NOTE: they are RaceHud::networkPanel (0x4ec) and RaceHud::raceClock (0x128, a HudTimer), src/overlay2/ov002_race_hud.cpp.
// REVISIT: RaceHud (src/overlay2/ov002_race_hud.h) has bytes where those two are; these give them.
static inline NetworkPanel* Hud(RaceHud* self) {
    return (NetworkPanel*)((u8*)self + 0x4ec);
}

static inline HudTimer* Counter(RaceHud* self) {
    return (HudTimer*)self->unk_128;
}

// EVIDENCE: hides NetworkPanel and RaceHud's top and bottom (raceHudHideTop/raceHudHideBottom). Was HudStop.
static inline void hideHud() {
    Hud(raceHud)->hide();
    RaceHud* raceHud_ = raceHud;
    raceHudHideTop(raceHud_);
    raceHudHideBottom(raceHud_);
}

// EVIDENCE: turns camera switching off (cameraManagerSetSwitchEnabled 0) and switches to kind 4, PullBackCamera, the race-end
//   camera (as inFinishView's finish). Was SoundStop.
static inline void showFinishCamera() {
    void* cameraManager_ = cameraManager;
    cameraManagerSetSwitchEnabled(cameraManager_, 0);
    cameraManagerSwitchTo(cameraManager_, 4, 0);
}

NetworkRace::NetworkRace() : RaceState(0x27) {
    pointsLimit = 0;
    timeLeft = 0;
    endCountdown = 0;
    unk_58 = 0;
    networkRestartAllowed = 1;
    inFinishView = 0;
    pointsMode = 0;
    connectionLost = 0;
    roundsMode = 0;
}

void NetworkRace::enter(int prevState) {
    if (prevState == 35) {
        unk_58 = 0;
        networkRestartAllowed = 1;
        waitingForPlayers = 1;
        timerRunning = 0;
        connectionLost = 0;
        finishHandled = 0;
        localPlayerDone = 0;
        inFinishView = 0;
        NetworkGameSettings* settings = &networkGame->settings;
        switch (settings->mode) {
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
        pointsLimit = settings->limit * 10;
        if (pointsMode && !roundsMode) {
            pointsLimit = 0;
        }
        timeLeft = settings->limit * 0x3c000;
        endCountdown = 0;
        SaveTables* saveTables_ = saveTables;
        ((ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table)->countNetworkMode(settings->mode);
    }
    RaceState::enter(prevState);
    if (prevState == 35) {
        countdownRunning = 0;
        timerRunning = 0;
        NetworkGame* networkGame_ = networkGame;
        networkGame_->reset();
        networkGame_->startSync();
        playerManagerResetAll(playerManager);
        Hud(raceHud)->create(playerManager->players.size(), pointsMode, pointsMode ? pointsLimit : timeLeft);
        if (pointsMode) {
            PlayerView* localPlayer = playerManagerGetLocalPlayer(playerManager);
            Hud(raceHud)->setScore(networkGame_->points[localPlayer->index]);
        }
    }
    application->multiUpdate = 1;
}

void NetworkRace::restart(BOOL toStart) {
    if (localPlayerDone) {
        return;
    }
    if (!toStart && checkpointsPassed == 0) {
        toStart = TRUE;
    }
    RaceState::restart(toStart);
    RaceHud* race = raceHud;
    if (inFinishView || toStart) {
        if (inFinishView || toStart) {
            countdownRunning = 1;
        }
        countdownStep = -1;
        if (!waitingForPlayers && !finishHandled && pointsMode) {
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
        hudTimerClearBlinkAndHold(Counter(race));
        Counter(race)->setShown(1);
        finishHandled = 0;
        if (inFinishView) {
            void* cameraManager_ = cameraManager;
            cameraManagerSetSwitchEnabled(cameraManager_, 1);
            cameraManagerSwitchTo(cameraManager_, savedCameraKind, 1);
            raceHudSetMenuOpen(race, 0, 0, 1);
            inFinishView = 0;
        } else if (pointsMode) {
            Hud(race)->resetBestTimes();
        }
    } else {
        playerManagerStartAll(playerManager);
    }
}

inline void NetworkRace::endRace() {
    showFinishCamera();
    playerManagerGetLocalPlayer(playerManager)->vf6();
    localPlayerDone = 0;
    inFinishView = 0;
    timerRunning = 0;
    countdownRunning = 0;
    unk_58 = 0;
    stateMachine->setNextState(49);
    hideHud();
}

void NetworkRace::update(int frames) {
    PlayerView* local = playerManagerGetLocalPlayer(playerManager);
    RaceHud* race = raceHud;
    NetworkGame* game = networkGame;
    game->receiveMessages(frames);
    updateRace(raceTrack, frames);
    game->sendUpdate(frames);
    if (connectionLost) {
        if (brightnessFade->fading) {
            return;
        }
        audioManager->fullUnload = 1;
        networkLink->end(0);
        switchMode(0, 60, 1);
        return;
    }
    if (!networkLink->isConnected() || isLinkLost(networkLink)) {
        connectionLost = 1;
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeOut(carAudio, 15);
        brightnessFadeToWhite(brightnessFade, 63, 63, 246);
    }
    if (!connectionLost && game->anyPaused && raceTrack->pauseAllowed) {
        stateMachine->setNextState(80);
    }
    if (waitingForPlayers && game->isSynced()) {
        countdownRunning = 1;
        waitingForPlayers = 0;
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (!pointsMode) {
        if (timerRunning) {
            timeLeft -= frames * frameTime;
        }
        if (timeLeft < 0) {
            timeLeft = 0;
            networkRestartAllowed = 0;
            endRace();
        }
        Hud(race)->setTimeLeft(timeLeft);
    }
    if (finished) {
        void* camera = cameraManager;
        if (!finishHandled) {
            local->vf6();
            local->setFinishTime(race->raceTime & ~31);
            Counter(race)->setTime(local->finishTime);
            raceHudOnFinish(race);
            raceHudSetMenuOpen(race, 1, 0, 1);
            Hud(race)->setFinished(1);
            savedCameraKind = cameraManagerGetMainKind(camera);
            cameraManagerSetSwitchEnabled(camera, 0);
            cameraManagerSwitchTo(camera, 4, 0);
            finishHandled = 1;
            inFinishView = 1;
            if (pointsMode) {
                local->done = 1;
                localPlayerDone = 1;
                networkRestartAllowed = 0;
            }
        }
    }
    BOOL changed = FALSE;
    for (int i = 0; i < (int)playerManager->players.size(); i++) {
        s32 finishTime = playerManager->players[i]->finishTime;
        if (finishTime != 0 && finishTime < game->maxRaceTime()) {
            if (finishTime < Hud(race)->getBestTime(i) || Hud(race)->getBestTime(i) == 0) {
                changed = TRUE;
                Hud(race)->setBestTime(i, finishTime);
            }
        }
    }
    s32 done = race->raceTime;
    if (done >= game->maxRaceTime()) {
        retire();
    }
    if (pointsMode && roundsMode && changed && endCountdown == 0) {
        endCountdown = 0xefd7;
    }
    if (roundsMode && endCountdown != 0) {
        endCountdown -= frames * frameTime;
        Hud(race)->setEndCountdown(endCountdown);
        if (endCountdown < 0x1000) {
            endCountdown = 0;
            if (!playerManagerGetLocalPlayer(playerManager)->done) {
                retire();
            }
        }
    }
    if (localPlayerDone && game->allDone) {
        endRace();
    }
    RaceState::update(frames);
}

void NetworkRace::onStart() {
    timerRunning = 1;
}

// The players' base class's vf6 (src/overlay2/ov002_player.h): its vtable and its derived classes' (overlay 2,
// 0x0212d2e8..0x0212d3cc) point here.
void Player::vf6() {
}

void NetworkRace::retire() {
    hideHud();
    Hud(raceHud)->showRetired();
    showFinishCamera();
    PlayerView* localPlayer = playerManagerGetLocalPlayer(playerManager);
    localPlayer->vf6();
    localPlayer->done = 1;
    localPlayer->setFinishTime(0x7fffffff);
    raceTrack->pauseAllowed = 0;
    localPlayerDone = 1;
    networkRestartAllowed = 0;
}
