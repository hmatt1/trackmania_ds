// 0x020b2570..0x020b5208 (.text), 0x020e2f78..0x020e3004 (.data): one translation unit, ARM.
//
// HotSeatRace, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x29), on RaceState
// (src/race/race_state.cpp): the hot seat race. records keeps a record per player (a ghost, the best time, the time
// used, the last time, the tries); vf3 sets them up (states 0x23 and 0x30) and, in state 0x29, picks the next player
// who still has time or tries left and gives the other players' ghosts to the race's three ghost cars; vf4 runs a
// turn and the hot seat panel at raceHud + 0x298 (src/hud/hot_seat_panel.cpp) shows them. The std::vector and
// std::sort copies come after the constructor. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "game_state.h"
#include "race_state.h"
#include "state_machine.h"
#include "ref_counted.h"
#include "menus/ui_nodes.h"
#include "car_recording.h"
#include "input.h"
#include "race_setup.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"

#include <algorithm>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// src/race/recording_manager.cpp.
struct RecordingManager {
    std::vector<Ptr<CarRecording> > recordings;
    u8* sharedBuffer;
    Ptr<CarRecording> currentRecording;
    Ptr<CarRecording> lastRecording;

    void startRecordingIn(int buffer, int size);
    void stopRecording(BOOL keep, BOOL b);
};

// A counter of overlay 2's (as in src/hud/hot_seat_panel.cpp).
struct HudTimer {
    u8 unk_00[0x54];

    void setTime(s32 seconds);
    void setShown(u8 show);
};

// The hot seat panel (src/hud/hot_seat_panel.cpp); only what this file calls.
struct HotSeatPanel {
    void setTriesLimit(s32 triesLimit_);
    void setTimeLimit(s32 timeLimit_);
    void hideMessage();
    void showNoTries(int playerIndex);
    void showOutOfTime(int playerIndex);
    void showStart(int playerIndex);
    void hide();
    void show();
    void setTries(int player, s32 count);
    void setTimeUsed(int player, s32 time);
    void setBestTime(int i, s32 v);
    void showRanking(int sel);
    void resetPlayers();
    void create(s32 count);
};

// Overlay 2's object at raceTrack; only what this file uses.
struct RaceTrack {
    u8 unk_0000[0x24a0];
    u8 pauseAllowed;
};

struct TrackScene {
    u8 unk_00[0xe8];
    u8 unk_E8[4];
};

extern "C" {
extern RecordingManager* recordingManager;
extern RaceTrack* raceTrack;
extern TrackScene* trackScene;
extern void* cameraManager;

void updateRace(RaceTrack* self, int frames);
void playerCarSetSkin(PlayerCarBrakingView* car, s32 variant);
void hudTimerStop(HudTimer* self);
void hudTimerSetCountDown(HudTimer* self);
void hudTimerBlink(HudTimer* self, int blinkFrames);
void hudTimerResetCellsFor(HudTimer* self, int cellResetFrames);
void hudTimerReset(HudTimer* self);
void raceTrackUpdateDetail(RaceTrack* self, void* pos, BOOL reset);
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop);
void raceHudHideBottom(RaceHud* self);
void raceHudHideTop(RaceHud* race);
void cameraManagerSetSwitchEnabled(void* self, int allow);
void cameraManagerSwitchTo(void* self, int kind, BOOL reset);
void playerManagerResetAll(PlayerManager* self);
void playerManagerStartAll(PlayerManager* self);
}

extern fx32 frameTime;

// REVISIT: RaceHud::raceClock (unk_128) and RaceHud::hotSeatPanel (0x298; both in src/overlay2/ov002_race_hud.cpp) by
// offset, as src/overlay2/ov002_race_hud.h keeps that part as bytes.
// EVIDENCE: raceClockOf: the RaceHud's race clock (unk_128, a HudTimer; the header's note). Was Unk_020b39f4_counter.
static inline HudTimer* raceClockOf(RaceHud* race) {
    return (HudTimer*)race->unk_128;
}

// EVIDENCE: hotSeatPanelOf: RaceHud::hotSeatPanel at 0x298. Was Unk_020b39f4_panel.
static inline HotSeatPanel* hotSeatPanelOf(RaceHud* race) {
    return (HotSeatPanel*)((u8*)race + 0x298);
}

// REVISIT: a player's ghost (unk_D4) is a counted pointer; src/race/player_manager.h has it as a plain pointer. This view
// of a player has it as one.
// EVIDENCE: GhostPlayerView / ghostViewOf: a view of a ghost player (playerManagerGetGhost) for its ghost
//   recording (setGhost). Was Unk_020b39f4_Player / Unk_020b39f4_ghost.
struct GhostPlayerView {
    u8 unk_00[0xd4];
    Ptr<CarRecording> recording;

    void setGhost(CarRecording* recording_) { recording = recording_; }
};

static inline GhostPlayerView* ghostViewOf(PlayerView* player) {
    return (GhostPlayerView*)player;
}

// ---- the unit ----

// A player's record.
// EVIDENCE: HotSeatPlayerRecord: HotSeatRace::records, one per player (resized to raceSetup->playerCount): the
//   best ghost and time, the time used, the tries; handed to the panel's setBestTime/setTimeUsed/setTries. Was
//   Unk_020b39f4_Rec.
struct HotSeatPlayerRecord {
    Ptr<CarRecording> bestGhost;  // EVIDENCE: the recording of the best time (recordingManager's on a new best). Was unk_00.
    s32 bestTime;                     // EVIDENCE: the best time (0x7fffffff: none); setBestTime, getWinner. Was unk_04.
    s32 timeUsed;                     // EVIDENCE: grows by the frame time while driving; setTimeUsed, compared with timeLimit. Was unk_08.
    s32 lastTime;                     // EVIDENCE: the last finish time. Was unk_0C.
    s32 tries;                        // EVIDENCE: counted per finish and restart; setTries, compared with triesLimit. Was unk_10.
    // NOTE: 1 at first, cleared by restart; while set the restart does not count a try (the turn's first start).
    u8 freshStart;

    HotSeatPlayerRecord() : bestTime(0x7fffffff), timeUsed(0), lastTime(0), tries(0), freshStart(1) {}
};

// A player and their best time, sorted by the time.
// EVIDENCE: HotSeatTimeEntry: (player, best time) pairs std::sort orders by the time (enter, bestOtherGhost,
//   getWinner). Was Unk_020b39f4_Entry.
struct HotSeatTimeEntry {
    u32 player;  // EVIDENCE: the record's index. Was unk_00.
    s32 time;    // EVIDENCE: the record's bestTime, the sort key. Was unk_04.

    HotSeatTimeEntry(u32 player_, s32 time_) : player(player_), time(time_) {}
    bool operator<(const HotSeatTimeEntry& o) const { return time < o.time; }
};

// EVIDENCE: the hot seat race (state 0x29): a record per player (a ghost, the best time, the time used, the tries);
//   the panel it drives (src/hud/hot_seat_panel.cpp) shows the texts "HotSeatPlayer", "HotSeatStart", "HotSeatTime" and
//   "HotSeatNoTries", and the result screen (src/menus/race_result_screens.cpp, "HotSeatWinner") asks it for the winner.
//   Was Unk_020b39f4.
struct HotSeatRace : RaceState {
    // NOTE: enter sets it at every turn's start, then calls restart(TRUE), which clears it again; nothing reads it.
    //   Workbench session 20261217-143328 f14438/f14439 and f15873/f15874: enter's 1, then restart's 0.
    u8 unk_46;
    s32 waitFrames;  // EVIDENCE: frames since the turn finished; past 0x78 update goes on to the next player (0x29). Was unk_48.
    s32 currentPlayer;  // EVIDENCE: the player whose turn it is (panel showRanking/showStart, the records' index). Was unk_4C.
    s32 timeLimit;  // EVIDENCE: the time each player has: raceSetup's timeLimit, HotSeatPanel::setTimeLimit; a turn ends when the time used reaches it. Was unk_50.
    // EVIDENCE: the lowest bestTime among the players still in (time or tries left) after a turn (enter 0x29); enter's
    //   new match sets it to 0 and it only takes a lower best time, so with best times >= 0 it stays 0; nothing
    //   reads it. Was unk_54.
    s32 lowestActiveBestTime;
    s32 triesLimit;  // EVIDENCE: the tries each player has: raceSetup's tries, HotSeatPanel::setTriesLimit; a turn ends past it. Was unk_58.
    u8 byTime;   // EVIDENCE: by time (raceSetup->mode 4), else by tries; chooses timeLimit or triesLimit. Was unk_5C.
    u8 reopenMenuAfterPause;  // EVIDENCE: endTurn sets it (tries mode, the "HotSeatNoTries" message up, also when the pause menu ends the turn); enter(0x50), back from PauseScreen, then calls raceHudSetMenuOpen(1, 0, 1) again (leaving the pause screen closed it) and clears it. Was unk_5D.
    u8 turnOver;  // EVIDENCE: set once update handled the finish (time, records, camera); restart does nothing while set. Was unk_5E.
    u8 waitingForKey;  // EVIDENCE: a panel message is up (start, out of time, no tries); a key press (isPressed(1)) goes on. Was unk_5F.
    u8 turnFinished;  // EVIDENCE: set on the finish line; then waitFrames counts to the next player. Was unk_60.
    u8 turnRestartAllowed;  // EVIDENCE: canRestart returns it (cleared during the countdown and at the end of a turn; HotSeatRace's own byte, not RaceState::restartAllowed at 0x23). Was unk_61, then restartAllowed.
    u8 roundOver;  // EVIDENCE: no player has time or tries left: the HUD is hidden and the race goes to 0x30. Was unk_62.
    u8 newBest;  // EVIDENCE: the finish beat the player's bestTime; its recording becomes bestGhost. Was unk_63.
    std::vector<HotSeatPlayerRecord> records;  // EVIDENCE: one per player (resize(playerCount)). Was unk_64.
    s32 ghostBufferSize;  // EVIDENCE: 0x19000 less 0x4000/0x8000 for 4+/6+ players; recordingManager records into the buffer. Was unk_70.
    u8* ghostBuffers[8];  // EVIDENCE: each player's recording buffer (new u8[ghostBufferSize], given to recordingManager per turn). Was unk_74.

    HotSeatRace();
    virtual ~HotSeatRace() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void unload(u32 flags);
    virtual void restart(BOOL toStart);
    virtual BOOL canRestart() { return turnRestartAllowed; }

    // A player's best ghost and best time. 0x020b273c reads the ghost twice and forms the record's address for
    // the time on its own; only the two reads through separate inline accessors give that.
    CarRecording* ghostOf(int playerIndex) const { return records[playerIndex].bestGhost.ptr; }
    s32 bestOf(int playerIndex) const { return records[playerIndex].bestTime; }

    // EVIDENCE: endTurn: uses up the player's time or tries ("HotSeatNoTries" with the camera switched); the pause
    //   menu calls it from 0x29. Was func_020b28b8.
    void endTurn();
    // EVIDENCE: bestOtherGhost: the fastest other player's best ghost; raceHudShowSplitHotSeat compares with it.
    //   Was func_020b273c.
    CarRecording* bestOtherGhost();
    // EVIDENCE: getWinner: the player with the best time, -1 for none; the result screen ("HotSeatWinner") asks.
    //   Was func_020b25d8.
    s32 getWinner();
};

HotSeatRace::HotSeatRace()
    : RaceState(0x29), waitFrames(0), currentPlayer(0), timeLimit(0), triesLimit(0), byTime(1), reopenMenuAfterPause(0), turnOver(0), waitingForKey(0),
      turnRestartAllowed(1), roundOver(0), ghostBufferSize(0) {
    for (int i = 0; i < 8; i++) {
        ghostBuffers[i] = 0;
    }
}

void HotSeatRace::enter(int prevState) {
    // The buffers' loop index is declared here, before setup: as a local of the loop the settings take r4 and prevState r5,
    // the other way round from the ROM (docs/2026-11-30_mwcc_compiler_behaviour.md, "Found finishing the hot seat race").
    int i;
    RaceSetup* setup;
    if (prevState == 0x50 && reopenMenuAfterPause) {
        raceHudSetMenuOpen(raceHud, 1, 0, 1);
        reopenMenuAfterPause = 0;
    }
    if (prevState == 0x50 || prevState == 0x51) {
        return;
    }
    playerManagerResetAll(playerManager);
    for (int i = 0; i < 3; i++) {
        playerManagerGetGhost(playerManager, i)->setActive(0);
    }
    RaceState::enter(prevState);
    u32 fastest;
    RecordingManager* ghosts = recordingManager;
    if (prevState == 0x23 || prevState == 0x30) {
        setup = raceSetup;
        if (prevState == 0x23) {
            ghostBufferSize = 0x19000;
            if (setup->playerCount >= 6) {
                ghostBufferSize -= 0x8000;
            } else if (setup->playerCount >= 4) {
                ghostBufferSize -= 0x4000;
            }
            for (i = 0; i < setup->playerCount; i++) {
                ghostBuffers[i] = new u8[ghostBufferSize];
            }
        }
        waitFrames = 0;
        roundOver = 0;
        unk_46 = 1;
        currentPlayer = 0;
        waitingForKey = 1;
        turnRestartAllowed = 1;
        turnOver = 0;
        turnFinished = 0;
        newBest = 0;
        reopenMenuAfterPause = 0;
        records.clear();
        records.resize(setup->playerCount);
        ghosts->startRecordingIn((int)ghostBuffers[currentPlayer], ghostBufferSize);
        ghosts->currentRecording.ptr->recordDetail = 0;
        timeLimit = setup->timeLimit;
        triesLimit = setup->tries;
        byTime = setup->mode == 4;
        lowestActiveBestTime = 0;
        restart(TRUE);
        HotSeatPanel* panel = hotSeatPanelOf(raceHud);
        if (prevState == 0x23) {
            panel->create(records.size());
            if (byTime) {
                panel->setTimeLimit(timeLimit);
            } else {
                panel->setTriesLimit(triesLimit);
            }
        } else {
            panel->resetPlayers();
            panel->show();
        }
        panel->showRanking(currentPlayer);
        panel->showStart(currentPlayer);
        raceHudSetMenuOpen(raceHud, 1, 0, 1);
        return;
    }
    if (prevState != 0x29) {
        return;
    }
    u32 next = (u32)-1;
    s32 left = 0;
    fastest = (u32)-1;
    s32 worst = 0;
    s32 best = 0x7ffffffe;
    for (int i = 0; i < records.size(); i++) {
        bool on;
        if (byTime) {
            on = records[i].timeUsed < timeLimit;
        } else {
            on = records[i].tries < triesLimit ? true : false;
        }
        if (on) {
            left++;
        }
        if (on && records[i].bestTime > worst) {
            worst = records[i].bestTime;
            next = i;
        }
        if (on && records[i].bestTime < lowestActiveBestTime) {
            lowestActiveBestTime = records[i].bestTime;
        }
        if (records[i].bestTime < best) {
            best = records[i].bestTime;
            fastest = i;
        }
    }
    if (!(next != (u32)-1 && (!byTime || left != 1 || records[next].bestTime == 0x7fffffff) &&
          (byTime || left != 1 || next != fastest))) {
        RaceHud* race = raceHud;
        raceHudHideTop(race);
        raceHudHideBottom(race);
        hotSeatPanelOf(raceHud)->hide();
        turnRestartAllowed = 0;
        roundOver = 1;
        stateMachine->setNextState(0x30);
    } else {
        waitFrames = 0;
        unk_46 = 1;
        currentPlayer = next;
        waitingForKey = 1;
        turnOver = 0;
        turnFinished = 0;
        newBest = 0;
        reopenMenuAfterPause = 0;
        // REVISIT: the loop stand-in (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object") keeps
        // the name's load before the call, as in the ROM.
        s32 name;
        for (int i = 0; i < 1; i++) {
            name = playerManager->players[currentPlayer % 4]->carModel;
        }
        playerCarSetSkin(playerManagerGetLocalPlayer(playerManager)->car, name);
        ghosts->startRecordingIn((int)ghostBuffers[currentPlayer], ghostBufferSize);
        int k = 0;
        ghosts->currentRecording.ptr->recordDetail = 0;
        std::vector<HotSeatTimeEntry> order;
        for (int i = 0; i < records.size(); i++) {
            order.push_back(HotSeatTimeEntry(i, records[i].bestTime));
        }
        std::sort(order.begin(), order.end());
        for (int i = 0; i < records.size(); i++) {
            s32 j = order[i].player;
            if (j != currentPlayer && records[j].bestGhost.ptr != 0 && k < 3) {
                PlayerView* ghost = playerManagerGetGhost(playerManager, k);
                ghostViewOf(ghost)->setGhost(records[j].bestGhost.ptr);
                ghost->setActive(1);
                playerCarSetSkin(ghost->car, playerManager->players[j % 4]->carModel);
                k++;
            }
        }
        for (int i = 0; i < 3; i++) {
            playerManagerGetGhost(playerManager, i)->reset();
        }
        restart(TRUE);
        HotSeatPanel* panel = hotSeatPanelOf(raceHud);
        panel->showRanking(currentPlayer);
        panel->showStart(currentPlayer);
        raceHudSetMenuOpen(raceHud, 1, 0, 1);
    }
}

void HotSeatRace::unload(u32 flags) {
    for (int i = 0; i < 8; i++) {
        delete[] ghostBuffers[i];
        ghostBuffers[i] = 0;
    }
    std::vector<HotSeatPlayerRecord> none;
    none.swap(records);
    currentPlayer = 0;
}

void HotSeatRace::restart(BOOL toStart) {
    int i;
    if (turnOver) {
        return;
    }
    if (toStart == FALSE && checkpointsPassed == 0) {
        toStart = TRUE;
    }
    RaceState::restart(toStart);
    RaceHud* race = raceHud;
    if (toStart != FALSE) {
    turnOver = 0;
    unk_46 = 0;
    countdownRunning = 1;
    turnRestartAllowed = 0;
    countdownStep = -1;
    hudTimerReset(raceClockOf(race));
    raceClockOf(race)->setShown(1);
    raceClockOf(race)->setTime(0x3000);
    hudTimerSetCountDown(raceClockOf(race));
    hudTimerResetCellsFor(raceClockOf(race), 0xb4);
    u8* buf = ghostBuffers[currentPlayer];
    if (buf != 0) {
        recordingManager->startRecordingIn((int)buf, ghostBufferSize);
        for (i = 0; i < 3; i++) {
            PlayerView* ghost = playerManagerGetGhost(playerManager, i);
            if (ghost->active && ghost->recording != 0) {
                CarRecording* recording = ghostViewOf(ghost)->recording.ptr;
                recording->rewind();
                ghostViewOf(ghost)->recording.ptr->begin(1, 0, 0);
                ghostViewOf(ghost)->recording.ptr->pause();
            }
        }
    }
    if (!roundOver && !byTime && currentPlayer >= 0 && (u32)currentPlayer < records.size()) {
        HotSeatPlayerRecord& record = records[currentPlayer];
        if (!record.freshStart) {
            record.tries++;
        }
        records[currentPlayer].freshStart = 0;
        if (records[currentPlayer].tries > triesLimit) {
            endTurn();
        }
        hotSeatPanelOf(race)->setTries(currentPlayer, records[currentPlayer].tries);
    }
    raceTrackUpdateDetail(raceTrack, trackScene->unk_E8, 1);
    } else {
        playerManagerStartAll(playerManager);
    }
}

void HotSeatRace::update(int frames) {
    PlayerView* me = playerManagerGetLocalPlayer(playerManager);
    RaceHud* race = raceHud;
    updateRace(raceTrack, frames);
    if (roundOver) {
        return;
    }
    if (countdownRunning && !waitingForKey) {
        updateCountdown();
        if (!countdownRunning) {
            turnRestartAllowed = 1;
            for (int i = 0; i < 3; i++) {
                PlayerView* ghost = playerManagerGetGhost(playerManager, i);
                if (ghost->active && ghost->recording != 0) {
                    ghostViewOf(ghost)->recording.ptr->resume();
                }
            }
        }
    }
    if (!waitingForKey && !turnFinished && !countdownRunning) {
        HotSeatPlayerRecord& record = records[currentPlayer];
        fx32 step = (u32)(frames << 12) + 0.5;
        record.timeUsed += FX_MUL(step, frameTime);
    }
    hotSeatPanelOf(race)->setTimeUsed(currentPlayer, records[currentPlayer].timeUsed);
    if (finished) {
        void* camera = cameraManager;
        if (!turnOver) {
            s32 raceTime = race->raceTime;
            me->vf6();
            me->setFinishTime(raceTime);
            records[currentPlayer].lastTime = raceTime;
            HotSeatPlayerRecord& record = records[currentPlayer];
            if (raceTime < record.bestTime || record.bestTime == 0) {
                record.bestTime = raceTime;
                newBest = 1;
            } else {
                newBest = 0;
            }
            records[currentPlayer].tries++;
            hudTimerStop(raceClockOf(race));
            hudTimerBlink(raceClockOf(race), 1000);
            hotSeatPanelOf(race)->setBestTime(currentPlayer, records[currentPlayer].bestTime);
            hotSeatPanelOf(race)->setTries(currentPlayer, records[currentPlayer].tries);
            cameraManagerSetSwitchEnabled(camera, 0);
            cameraManagerSwitchTo(camera, 4, 0);
            turnOver = 1;
            turnFinished = 1;
            waitFrames = 0;
        }
    }
    if (byTime && !waitingForKey && !turnFinished && records[currentPlayer].timeUsed >= timeLimit) {
        raceHudSetMenuOpen(race, 1, 0, 1);
        hudTimerStop(raceClockOf(race));
        hudTimerBlink(raceClockOf(race), 1000);
        hotSeatPanelOf(race)->showOutOfTime(currentPlayer);
        me->vf6();
        me->setFinishTime(timeLimit);
        records[currentPlayer].timeUsed = timeLimit;
        turnRestartAllowed = 0;
        recordingManager->stopRecording(FALSE, FALSE);
        void* camera = cameraManager;
        cameraManagerSetSwitchEnabled(camera, 0);
        cameraManagerSwitchTo(camera, 4, 0);
        waitingForKey = 1;
        waitFrames = 0;
    }
    Input* in = inputDevice;
    if (waitingForKey && in->isPressed(1)) {
        if (countdownRunning) {
            raceHudSetMenuOpen(race, 0, 0, 1);
            hotSeatPanelOf(race)->hideMessage();
            waitingForKey = 0;
        } else {
            recordingManager->stopRecording(FALSE, FALSE);
            stateMachine->setNextState(0x29);
            waitingForKey = 0;
            turnFinished = 0;
            reopenMenuAfterPause = 0;
        }
    }
    if (turnFinished) {
        waitFrames++;
        if (!((u8*)race)[0xa8] && waitFrames > 0x78) {
            if (newBest) {
                records[currentPlayer].bestGhost = recordingManager->currentRecording.ptr;
            }
            CarRecording* bestGhost = records[currentPlayer].bestGhost.ptr;
            if (bestGhost != 0) {
                bestGhost->dataSize = bestGhost->position;
                bestGhost->fromFile = 1;
            }
            recordingManager->stopRecording(FALSE, FALSE);
            stateMachine->setNextState(0x29);
            waitingForKey = 0;
            turnFinished = 0;
            newBest = 0;
            return;
        }
    }
    raceTrack->pauseAllowed = !waitingForKey;
    RaceState::update(frames);
}

void HotSeatRace::endTurn() {
    if (byTime) {
        records[currentPlayer].timeUsed = timeLimit;
    } else {
        records[currentPlayer].tries = triesLimit;
        finished = 0;
        turnRestartAllowed = 0;
        turnOver = 0;
        countdownRunning = 0;
        reopenMenuAfterPause = 1;
        RaceHud* race = raceHud;
        raceClockOf(race)->setTime(0);
        raceHudSetMenuOpen(race, 1, 0, 1);
        hudTimerStop(raceClockOf(race));
        hudTimerBlink(raceClockOf(race), 1000);
        hotSeatPanelOf(race)->showNoTries(currentPlayer);
        hotSeatPanelOf(race)->setTries(currentPlayer, records[currentPlayer].tries);
        void* cameraManager_ = cameraManager;
        cameraManagerSetSwitchEnabled(cameraManager_, 0);
        cameraManagerSwitchTo(cameraManager_, 4, 0);
        waitingForKey = 1;
        waitFrames = 0;
    }
    turnRestartAllowed = 0;
    countdownRunning = 0;
}

CarRecording* HotSeatRace::bestOtherGhost() {
    std::vector<HotSeatTimeEntry> order;
    for (int i = 0; i < records.size(); i++) {
        order.push_back(HotSeatTimeEntry(i, records[i].bestTime));
    }
    std::sort(order.begin(), order.end());
    for (int i = 0; i < records.size(); i++) {
        s32 j = order[i].player;
        if (j != currentPlayer) {
            if (ghostOf(j) && bestOf(j)) {
                return ghostOf(j);
            }
        }
    }
    return 0;
}

// The winner: the player with the best time (-1: nobody has one). The result screen (src/menus/race_result_screens.cpp) calls it.
s32 HotSeatRace::getWinner() {
    std::vector<HotSeatTimeEntry> order;
    for (int i = 0; i < records.size(); i++) {
        order.push_back(HotSeatTimeEntry(i, records[i].bestTime));
    }
    std::sort(order.begin(), order.end());
    for (int i = 0; i < records.size(); i++) {
        s32 time = order[i].time;
        if (time != 0 && time != 0x7fffffff) {
            return order[i].player;
        }
    }
    return -1;
}

