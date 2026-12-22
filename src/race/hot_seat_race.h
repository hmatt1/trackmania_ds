// HotSeatRace (state 0x29, 0x94 bytes, a RaceState): the hot seat race, its players' records and the time entries it
// sorts. src/race/hot_seat_race.cpp has its functions and says what it is; it includes this header in ARM (after
// nitro/code32.h), as the class's inline functions are ARM in the ROM.
#ifndef HOT_SEAT_RACE_H
#define HOT_SEAT_RACE_H

#include <nitro/types.h>
#include <vector>

#include "race_state.h"
#include "menus/ui_ptr.h"
#include "car_recording.h"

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

#endif
