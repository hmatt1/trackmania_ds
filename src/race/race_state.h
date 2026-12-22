// RaceState: derived from GameState; src/race/race_state.cpp has its functions and vtable. Classes that
// 0x02042b70 creates derive from it (src/core/state_machine_states.cpp). No instruction-mode pragmas: the including file chooses.
#ifndef UNK_02006588_H
#define UNK_02006588_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "game_state.h"

struct TrackPiece;

// EVIDENCE: the base of the game states that run a race (NetworkRace 0x27, HotSeatRace 0x29, TrackEditor 0x56, the
//   states 0x57, 0x59, 0x5a, 0x98): the race object raceTrack keeps it (RaceTrack::state, set by restart) and calls
//   onFinishLine when the finish line is crossed (0x02115b14) and onCheckpoint when a checkpoint is passed
//   (0x02115b54); it counts the laps and checkpoints, keeps the respawn point and runs the start countdown. Was
//   Unk_02006588.
// EVIDENCE (slots): restart(toStart) (8): overlay 2's race restart 0x021144d8 calls it (the restart keys in
//   updateRace); from the start it resets the players and laps, else it respawns at the last checkpoint.
//   onFinishLine (9): once every "cp%d" checkpoint was passed, a lap is done; the last lap ends the race.
//   onCheckpoint(pieceIndex, checkpointNumber) (10): counts it, keeps the respawn point, gives the local player the time
//   (localPlayerPassCheckpoint). canRestart (11): 0x021144d8 and updateRace do not restart unless it returns TRUE.
//   onStart (12): the players manager's 0x021201e0 (the players' start) calls it. Were vf8, vf9, vf10, vf11, vf12.
struct RaceState : GameState {
    RaceState(u32 index_);
    virtual ~RaceState();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void vf7() {}
    virtual void restart(BOOL toStart);
    virtual void onFinishLine(int unused);
    virtual void onCheckpoint(int pieceIndex, int checkpointNumber);
    virtual BOOL canRestart() { return TRUE; }
    virtual void onStart() {}

    // EVIDENCE: sets respawnPosition, respawnDirection (from elem's piece, turned by rot) and respawnCheckpoint and
    //   gives them to trackScene (0x02120bf4), as restart(FALSE) does with the last checkpoint's; restart(TRUE)
    //   calls it with the race's start piece. Was func_020052e0.
    void setRespawnPoint(const VecFx32* src, int rot, TrackPiece* elem);
    // EVIDENCE: the start countdown: by the race clock (raceHud->raceTime) above 2.0, above 1.0, above 0
    //   and at 0 it sets byte 4, 4, 5, then 6 of trackScene->startModel's shader to 13 (the others 0) with a sound
    //   each step, and at 0 starts the players (0x021201e0) and the race counter. The derived states' update
    //   calls it while countdownRunning (RaceState::update does not). Was func_020056b0.
    void updateCountdown();

    // EVIDENCE: 100 from the constructor; the derived races set it to 100 again (QuickRace/PlatformRace/RaceModeRace::
    //   enter, PuzzleTestDrive/EditorTestDrive::startTestDrive) and, once finished, count it down by the frames each
    //   update; at <= 0 they go to their next state. Was unk_10.
    s32 finishDelayFrames;
    u8 countdownRunning;  // EVIDENCE: the derived states' update (QuickRace, PlatformRace, RaceModeRace, PuzzleTestDrive, EditorTestDrive, HotSeatRace, NetworkRace) calls updateCountdown while it is set (RaceState::update does not); the countdown clears it at 0. Was unk_14.
    s32 countdownStep;  // EVIDENCE: the countdown's last light (-1 none, 0..3), so each sound plays once. Was unk_18.
    // EVIDENCE: restart sets it to the race's lap count (RaceTrack::lapCount); onFinishLine counts it down, 0 ends the race. Was
    //   unk_1C. Session 20261217-133725 (StadiumB1, 3 laps; the driver's watch of RaceState+0x1c): 3, then 2 at f12373,
    //   1 at f13591, 0 at f14875 (raceHudOnFinish f14873); 3 again after the restart (f15153).
    s32 lapsLeft;
    // EVIDENCE: on a multilap track onFinishLine ignores the first finish-line crossing while it is set (clears it and
    //   returns): the car starts on the start/finish piece. Set by the constructor, enter and a restart from the start
    //   (or with no checkpoint passed). Session 20261217-133725 (the driver's watch of RaceState+0x20): 1 after the
    //   restart (raceTrackRestart f15150, seen f15153), cleared at f15157 by the first crossing. Was unk_20.
    u8 skipFinishLine;
    u8 finished;  // EVIDENCE: set when the last lap or checkpoint is done (with 0x0211d078 on the HUD); update stops. Was unk_21.
    // NOTE: set by enter(0x23) only (no code clears it; the constructor leaves it); in replay mode 2 the two result
    //   replays (src/race/quick_race.cpp, src/overlay2/ov002_track_object_handler.cpp) restart on key 0x400 (X) while it is set, else 0x40
    //   (Up). Workbench session 20261217-143041 f10959: QuickRace's enter writes 1.
    u8 unk_22;
    // EVIDENCE: the subclasses' canRestart returns it (QuickRace, PlatformRace, RaceModeRace, EditorTestDrive): they
    //   set it on enter and clear it from the finish until the next state; RaceState's own code never writes it.
    //   NetworkRace and HotSeatRace keep their own bytes (networkRestartAllowed 0x59, turnRestartAllowed 0x61).
    //   Was unk_23.
    u8 restartAllowed;
    VecFx32 respawnPosition;  // EVIDENCE: onCheckpoint: the checkpoint piece's place; restart(FALSE) puts the car there. Was unk_24.
    VecFx32 respawnDirection;  // EVIDENCE: onCheckpoint: the piece's direction turned by its rotation; passed with respawnPosition. Was unk_30.
    s32 respawnCheckpoint;  // EVIDENCE: onCheckpoint's piece index; restart(FALSE) passes it to 0x02115730. Was unk_3C.
    u32 checkpointsPassed;  // EVIDENCE: onCheckpoint counts it; restart from the start clears it; 0 means restart from the start. Was unk_40.
    u8 unk_44;
    u8 unk_45;
};

#endif
