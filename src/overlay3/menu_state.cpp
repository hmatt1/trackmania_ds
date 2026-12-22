// Overlay 3, 0x0211bc88..0x0211bd7c (.text), DTCM .bss 0x027e0c00 (menuState; the block's ALIGN(32) pads it
// to 0x027e0c20): one translation unit, ARM code.
//
// The menu state MenuState (0x44 bytes, in DTCM: menuState, which the main module's 0x02092e38 creates): what
// the front end's screens remember between them (the main menu's item, the race mode, the environment, the
// difficulty, the track, the multiplayer setups' limits and players, the time of day, the chosen tracks), its
// constructor and its getters and setters. The screens call the accessors (src/menus/load_challenge_screen.cpp,
// src/overlay3/multiplayer_challenge_select.cpp, ...) and StartRaceState (src/overlay3/race_starter.cpp) starts the race they describe; the
// functions come in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211bc88_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>

#include <nitro/code32.h>

// ---- the unit ----

// EVIDENCE: MenuState: what the front-end menus chose, read back by StartRaceState::enter (state 0x5b) to set the
//   race up: raceSetupSetRace(raceMode, track, difficulty, environment, timeOfDay), networkGame's tracks from
//   tracks[0..trackCount), raceSetup's timeLimit/tries/playerCount from MenuState's. Was Unk_027e0c00.
struct MenuState {
    // EVIDENCE: MainMenuScreen::onItemChosen stores item i + 1 (1 "SoloButton", 2 "EditorButton", 3 "NetworkButton",
    //   4 shop, 5 profile, 6 options); StartRaceState: 1 a single player race, 2 the editor's (mode 6), 3 a network or
    //   hot seat race; ShareMenuScreen goes back to the editor menu (0x67) on 2. Was unk_00.
    s32 mainMenuItem;
    s32 unk_04;  // NOTE: no accessor; only the constructor writes it.
    // EVIDENCE: the race mode (raceSetupSetRace's mode: 1 race, 7 puzzle, 8 platform, 3, 2 network, 4/5 hot seat
    //   tries/time attack), set by the mode menus and HotSeatSetupScreen. Was unk_08.
    s32 raceMode;
    s32 environment;  // EVIDENCE: the environment menus store 0..2; raceSetupSetRace's c. Was unk_0C.
    s32 difficulty;   // EVIDENCE: the difficulty menus; raceSetupSetRace's b (6 custom). Was unk_10.
    // EVIDENCE: the chosen challenge (ChallengeSelectScreen), saved track (LoadChallengeScreen) or, in the multiplayer
    //   setups, the order of the tracks (0 sorted, 1 random, 2 select); raceSetupSetRace's a. Was unk_14.
    s32 track;
    s32 timeLimit;  // EVIDENCE: HotSeatSetupScreen stores 60..360 s (fx32); raceSetup->timeLimit. Was unk_18.
    s32 tries;      // EVIDENCE: HotSeatSetupScreen stores 1..10 ("tries"); raceSetup->tries. Was unk_1C.
    s32 unk_20;     // NOTE: no accessor; only the constructor writes it.
    s32 playerCount;  // EVIDENCE: HotSeatPlayersScreen stores 2..8; raceSetup->playerCount. Was unk_24.
    // EVIDENCE: TimeOfDayMenuScreen stores 0..2 (sunrise, day, sunset; the constructor 2), LoadChallengeScreen the
    //   saved track's timeOfDay; raceSetupSetRace's d. Was unk_28.
    s32 timeOfDay;
    s32 trackCount;  // EVIDENCE: how many of tracks are set (the network/hot seat setups). Was unk_2C.
    s32 tracks[5];   // EVIDENCE: the chosen tracks, copied to networkGame->tracks by StartRaceState. Was unk_30.

    MenuState();
};

// The one MenuState (the main module's src/core/front_end_mode.cpp makes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown: backgroundFader's object (src/overlay3/background_crossfader.cpp; one object holding
// both, such as their creator src/core/front_end_mode.cpp, would give the ROM's order only by the size sort's chance) or
// any later one could hold it, among them the overlay 3 screens that use it. Each choice links to the same bytes;
// only the original's source or map would decide.
// EVIDENCE: menuState: the one MenuState. Was data_027e0c00.
#include <nitro/dtcm_begin.h>
MenuState* menuState;
#include <nitro/dtcm_end.h>

MenuState::MenuState() {
    mainMenuItem = 0;
    unk_04 = 0;
    raceMode = 0;
    environment = 0;
    difficulty = 0;
    track = 0;
    timeLimit = 0;
    tries = 0;
    unk_20 = 0;
    playerCount = 0;
    timeOfDay = 2;
    trackCount = 0;
}

// REVISIT: probably the class's member functions; C functions here because the units that call them declare them so
// (each with the types it uses).
// EVIDENCE: each reads or writes the field it is named after (see the fields above). Were func_ov003_0211bd38
//   (SetMainMenuItem), bd30, bd28 (SetRaceMode), bd20, bd18 (SetEnvironment), bd10, bd08 (SetDifficulty), bd00, bcf8
//   (SetTrack), bcf0, bce8 (SetTimeLimit), bce0, bcd8 (SetTries), bcd0, bcc8 (GetTrackCount), bcc0, bcb4
//   (GetListTrack), bca8, bca0 (SetPlayerCount), bc98, bc90 (SetTimeOfDay), bc88.
extern "C" {
void menuStateSetMainMenuItem(MenuState* self, s32 mainMenuItem) { self->mainMenuItem = mainMenuItem; }
s32 menuStateGetMainMenuItem(MenuState* self) { return self->mainMenuItem; }
void menuStateSetRaceMode(MenuState* self, s32 raceMode) { self->raceMode = raceMode; }
s32 menuStateGetRaceMode(MenuState* self) { return self->raceMode; }
void menuStateSetEnvironment(MenuState* self, s32 environment) { self->environment = environment; }
s32 menuStateGetEnvironment(MenuState* self) { return self->environment; }
void menuStateSetDifficulty(MenuState* self, s32 difficulty) { self->difficulty = difficulty; }
s32 menuStateGetDifficulty(MenuState* self) { return self->difficulty; }
void menuStateSetTrack(MenuState* self, s32 track) { self->track = track; }
s32 menuStateGetTrack(MenuState* self) { return self->track; }
void menuStateSetTimeLimit(MenuState* self, s32 timeLimit) { self->timeLimit = timeLimit; }
s32 menuStateGetTimeLimit(MenuState* self) { return self->timeLimit; }
void menuStateSetTries(MenuState* self, s32 tries) { self->tries = tries; }
s32 menuStateGetTries(MenuState* self) { return self->tries; }
s32 menuStateGetTrackCount(MenuState* self) { return self->trackCount; }
void menuStateSetTrackCount(MenuState* self, s32 trackCount) { self->trackCount = trackCount; }
s32 menuStateGetListTrack(MenuState* self, int trackIndex) { return self->tracks[trackIndex]; }
void menuStateSetListTrack(MenuState* self, int trackIndex, s32 track) { self->tracks[trackIndex] = track; }
void menuStateSetPlayerCount(MenuState* self, s32 playerCount) { self->playerCount = playerCount; }
s32 menuStateGetPlayerCount(MenuState* self) { return self->playerCount; }
void menuStateSetTimeOfDay(MenuState* self, s32 timeOfDay) { self->timeOfDay = timeOfDay; }
s32 menuStateGetTimeOfDay(MenuState* self) { return self->timeOfDay; }
}
