// Overlay 3, 0x02112aa8..0x02112d68 (.text), 0x02124c28..0x02124c4c (.data): one translation unit, Thumb code but
// the copies of the inline destructor and vf4 (ARM).
//
// StartRaceState, the screen 0x5b that 0x02042b70 creates (src/unk_02042a10.cpp): its enter starts what the menus
// chose (menuState, src/unk_ov003_0211bc88.cpp): a single player race of the mode in the menu state (1: a
// challenge, or a saved one; 3, 7, 8), a network race (3: the chosen tracks into networkGame, then mode 2 or 4/5)
// or a race of mode 6 (2), and goes to the next screen. The object starts with the ARM copies (D1, vf4, D0), then
// the Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02112aa8_notes.md.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02042600.h"
#include "unk_020ffc58.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_020935ac.h"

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
    // REVISIT: inline for the copies' place and mode (ARM, at the start of the object).
    virtual ~StartRaceState() {}
    virtual void enter(int prevState);
    virtual void update(int frames) {}
};
#include <nitro/codereset.h>

StartRaceState::StartRaceState() : GameState(0x5b, 1) {}

void StartRaceState::enter(int prevState) {
    MenuState* o = menuState;
    // The order of the declarations is the order of the stack slots (the three numbers below the pointers).
    s32 env;
    s32 diff;
    s32 count;
    RaceSetup* g = raceSetup;
    SaveTables* t = saveTables;
    s32 a = menuStateGetTrack(o);
    env = menuStateGetEnvironment(o);
    diff = menuStateGetDifficulty(o);
    if (menuStateGetMainMenuItem(o) == 1) {
        switch (menuStateGetRaceMode(o)) {
        case 1: {
            s32 next = 0x57;
            s32 mode = 1;
            s32 d = 3;
            if (diff == 6) {
                TrackInfo rec;
                savedTracks->getInfo(a, &rec);
                env = rec.environment;
                d = rec.timeOfDay;
                if (rec.isPlatform == 1) {
                    next = 0x5a;
                    mode = 8;
                }
            }
            raceSetupSetRace(g, mode, a, diff, env, d);
            switchMode(1, next, 1);
            return;
        }
        case 7:
            raceSetupSetRace(g, 7, a, diff, 3, 3);
            switchMode(1, 0x56, 1);
            return;
        case 8:
            raceSetupSetRace(g, 8, a, diff, 3, 3);
            switchMode(1, 0x5a, 1);
            return;
        case 3:
            g->mode = 3;
            raceSetupShuffleTracks(g);
            switchMode(1, 0x59, 1);
            return;
        }
    } else if (menuStateGetMainMenuItem(o) == 3) {
        NetworkGame* n = networkGame;
        count = menuStateGetTrackCount(o);
        for (int i = 0; i < 5; i++) {
            if (i < count) {
                n->tracks[i] = menuStateGetListTrack(o, i);
            } else {
                n->tracks[i] = -1;
            }
        }
        n->trackIndex = 0;
        switch (menuStateGetRaceMode(o)) {
        case 4:
        case 5: {
            Profile* rec = (Profile*)t->tables[t->profile * 3].table;
            s32 k = rec->nextTimeOfDay++;
            if ((u32)rec->nextTimeOfDay > 2) {
                rec->nextTimeOfDay = 0;
            }
            raceSetupSetRace(g, menuStateGetRaceMode(o), menuStateGetListTrack(o, 0), diff, env, k);
            g->playerCount = menuStateGetPlayerCount(o);
            g->timeLimit = menuStateGetTimeLimit(o);
            g->tries = menuStateGetTries(o);
            n->setupPlayerCars();
            switchMode(1, 0x29, 1);
            break;
        }
        case 2:
            n->setupRace(networkLink->isHost());
            break;
        }
    } else if (menuStateGetMainMenuItem(o) == 2) {
        raceSetupSetRace(g, 6, menuStateGetTrack(o), 6, env, menuStateGetTimeOfDay(o));
        switchMode(1, 0x56, 1);
    }
}
