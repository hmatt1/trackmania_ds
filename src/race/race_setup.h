// raceSetup: an object created by Application::start (0x98 bytes): what the next race is. src/race/race_setup.cpp has
// its functions and says what it is. environment and timeOfDay are copied from the save tables' TrackInfo (see
// src/io/save_tables.h).
#ifndef UNK_020FFC58_H
#define UNK_020FFC58_H

#include <nitro/types.h>

#include <vector>

// 16-byte entries: a type (0 or 1), the environment, a value, and -1 or a number.
// EVIDENCE: one player of the race: InGameMode::enter (src/core/in_game_mode.cpp) walks the list and adds, by kind, a
//   local player (0), a ghost (1) or a network player (2) to the PlayerManager with the entry's car. Was
//   Unk_020ffc58_Entry.
struct RaceSetupPlayer {
    s32 kind;  // EVIDENCE: 0 local player, 1 ghost, 2 network player (InGameMode::enter's switch). Was unk_00.
    s32 environment;  // EVIDENCE: index of the car's name, raceSetupGetEnvironmentName ("stadium"..). Was unk_04.
    s32 carModel;  // EVIDENCE: the %d of "graphics/cars/%s/%d/lod1.nsbmd" (src/network/network_file_transfer.cpp), setVehicle's 2nd arg. Was unk_08.
    s32 ghostIndex;  // EVIDENCE: given to the ghost's ghostIndex (-1: the last race's recording); 0..2 from raceSetupSetRace. Was unk_0C.
};

// EVIDENCE: what the next race is: the game mode, the environment, time of day, difficulty and track number its
//   getters turn into the file names of the track ("%s/%s/%d", "scenes/%s/%s/%d.dcsc"), and the list of its players
//   (raceSetupAddPlayer). Every race state and the race's loaders read it. Was Unk_020ffc58.
struct RaceSetup {
    u8 unk_00[4];
    // EVIDENCE: see RaceSetupPlayer. Was unk_04. Its size word (0x08) was playersSize in this header's view:
    //   NetworkGame's setup loop calls raceSetupSetPlayerCar for i below it; Workbench sessions 20261217-142025
    //   f11487 / -143041 f10791..f11387: raceSetupNextShuffledTrack (Quick Race) 1, 2, .. 5 as raceSetupAddPlayer adds
    //   players, raceSetupReset's players.clear() 0. Was unk_08.
    std::vector<RaceSetupPlayer> players;
    s32 mode;  // EVIDENCE: the game mode raceSetupSetRace is given (1 "%s/%s/%d" race, 7 "puz/", 8 "pla/", 6 the editor). Was unk_10.
    s32 unk_14;  // NOTE: 1 from the constructor and raceSetupReset; nothing in src/ reads it; no write in the R3 sessions; R4 did not record raceSetup's memory
    // EVIDENCE: the editor test drive's author time: TrackEditor copies TrackInfo::authorTime into it at a full run; the
    //   result screen (mode 6) keeps a better time in it and in the track's setAuthorTime; TrackEditor sets the track's
    //   authorTime from it after the drive; RaceHud's target panel shows it as the time to beat in mode 6. 0x1fe000 by
    //   default. Was unk_18.
    s32 authorTime;
    u8 unk_1C;
    u8 unk_1D;
    s32 environment;  // EVIDENCE: index into "sta"/"stadium"/"stadiumGrass"; the Lua "Environment" key. Was unk_20.
    s32 timeOfDay;  // EVIDENCE: index into "rise"/"day"/"set"; the Lua "TimeOfDay" key. Was unk_24.
    s32 difficulty;  // EVIDENCE: index into "practice".."custom" (the 2nd %s of a track's path). Was unk_28.
    s32 trackNumber;  // EVIDENCE: the %d of a track's path "%s/%s/%d". Was unk_2C.
    s32 timeLimit;  // EVIDENCE: the hot seat's time limit (menuStateGetTimeLimit, src/overlay3/race_starter.cpp); HotSeatRace's timeLimit. Was unk_30.
    s32 tries;  // EVIDENCE: the hot seat's tries (menuStateGetTries); HotSeatRace's triesLimit. Was unk_34.
    s32 playerCount;  // EVIDENCE: the hot seat's players (menuStateGetPlayerCount); HotSeatRace makes a recording per player. Was unk_38.
    u8 trackOrder[90];  // EVIDENCE: 0..89 shuffled by raceSetupShuffleTracks (difficulty * 15 + environment * 5 + number), 0xff where taken. Was unk_3C.

    RaceSetup();
};

// EVIDENCE: the one RaceSetup (src/race/race_setup.cpp). Was data_020ffc58.
extern "C" RaceSetup* raceSetup;

#endif
