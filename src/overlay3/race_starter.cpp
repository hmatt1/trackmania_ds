// Overlay 3, 0x02112aa8..0x02112d68 (.text), 0x02124c28..0x02124c4c (.data): one translation unit, Thumb code but
// the copies of the inline destructor and vf4 (ARM).
//
// StartRaceState, the screen 0x5b that 0x02042b70 creates (src/core/state_machine_states.cpp): its enter starts what the menus
// chose (menuState, src/overlay3/menu_state.cpp): a single player race of the mode in the menu state (1: a
// challenge, or a saved one; 3, 7, 8), a network race (3: the chosen tracks into networkGame, then mode 2 or 4/5)
// or a race of mode 6 (2), and goes to the next screen. The object starts with the ARM copies (D1, vf4, D0), then
// the Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02112aa8_notes.md.
#include <nitro/types.h>

#include "game_state.h"
#include "save_tables.h"
#include "race_setup.h"
#include "network_game.h"
#include "network_link.h"
#include "race_state_machine.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct MenuState;
extern "C" {
extern MenuState* menuState;

void raceSetupSetRace(RaceSetup* self, s32 mode, s32 trackNumber, s32 difficulty, s32 environment, s32 timeOfDay);
void raceSetupShuffleTracks(RaceSetup* self);

s32 menuStateGetTimeOfDay(MenuState* self);
s32 menuStateGetPlayerCount(MenuState* self);
s32 menuStateGetListTrack(MenuState* self, int trackIndex);
s32 menuStateGetTrackCount(MenuState* self);
s32 menuStateGetTries(MenuState* self);
s32 menuStateGetTimeLimit(MenuState* self);
s32 menuStateGetTrack(MenuState* self);
s32 menuStateGetDifficulty(MenuState* self);
s32 menuStateGetEnvironment(MenuState* self);
s32 menuStateGetRaceMode(MenuState* self);
s32 menuStateGetMainMenuItem(MenuState* self);
}

// ---- the unit ----

#include <nitro/code32.h>
// EVIDENCE: StartRaceState: state 0x5b, where the menus' "QuickRaceButton", the challenge lists, the time of day
//   menu and the multiplayer setups lead: enter starts the race the menu state describes (single player, network or
//   mode 6) and goes on. Was Unk_ov003_02112d48.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: entered once just before each race or editor load
//   (f2516, f5024); it read the menu state (menuStateGetMainMenuItem/Track/Difficulty/Environment, RaceMode or
//   TimeOfDay), called raceSetupSetRace and switchMode, and the front end was torn down and overlay 2 loaded next.
struct StartRaceState : GameState {
    StartRaceState();
    // NOTE: inline for the copies' place and mode (ARM, at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~StartRaceState() {}
    virtual void enter(int prevState);
    virtual void update(int frames) {}
};
#include <nitro/codereset.h>

StartRaceState::StartRaceState() : GameState(0x5b, 1) {}

void StartRaceState::enter(int prevState) {
    MenuState* state = menuState;
    // The order of the declarations is the order of the stack slots (the three numbers below the pointers).
    s32 env;
    s32 diff;
    s32 count;
    RaceSetup* setup = raceSetup;
    SaveTables* tables = saveTables;
    s32 track = menuStateGetTrack(state);
    env = menuStateGetEnvironment(state);
    diff = menuStateGetDifficulty(state);
    if (menuStateGetMainMenuItem(state) == 1) {
        switch (menuStateGetRaceMode(state)) {
        case 1: {
            s32 next = 0x57;
            s32 mode = 1;
            s32 timeOfDay = 3;
            if (diff == 6) {
                TrackInfo rec;
                savedTracks->getInfo(track, &rec);
                env = rec.environment;
                timeOfDay = rec.timeOfDay;
                if (rec.isPlatform == 1) {
                    next = 0x5a;
                    mode = 8;
                }
            }
            raceSetupSetRace(setup, mode, track, diff, env, timeOfDay);
            switchMode(1, next, 1);
            return;
        }
        case 7:
            raceSetupSetRace(setup, 7, track, diff, 3, 3);
            switchMode(1, 0x56, 1);
            return;
        case 8:
            raceSetupSetRace(setup, 8, track, diff, 3, 3);
            switchMode(1, 0x5a, 1);
            return;
        case 3:
            setup->mode = 3;
            raceSetupShuffleTracks(setup);
            switchMode(1, 0x59, 1);
            return;
        }
    } else if (menuStateGetMainMenuItem(state) == 3) {
        NetworkGame* n = networkGame;
        count = menuStateGetTrackCount(state);
        for (int i = 0; i < 5; i++) {
            if (i < count) {
                n->tracks[i] = menuStateGetListTrack(state, i);
            } else {
                n->tracks[i] = -1;
            }
        }
        n->trackIndex = 0;
        switch (menuStateGetRaceMode(state)) {
        case 4:
        case 5: {
            Profile* rec = (Profile*)tables->tables[tables->profile * 3].table;
            s32 k = rec->nextTimeOfDay++;
            if (rec->nextTimeOfDay > 2) {
                rec->nextTimeOfDay = 0;
            }
            raceSetupSetRace(setup, menuStateGetRaceMode(state), menuStateGetListTrack(state, 0), diff, env, k);
            setup->playerCount = menuStateGetPlayerCount(state);
            setup->timeLimit = menuStateGetTimeLimit(state);
            setup->tries = menuStateGetTries(state);
            n->setupPlayerCars();
            switchMode(1, 0x29, 1);
            break;
        }
        case 2:
            n->setupRace(networkLink->isHost());
            break;
        }
    } else if (menuStateGetMainMenuItem(state) == 2) {
        raceSetupSetRace(setup, 6, menuStateGetTrack(state), 6, env, menuStateGetTimeOfDay(state));
        switchMode(1, 0x56, 1);
    }
}
