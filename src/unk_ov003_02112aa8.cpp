// Overlay 3, 0x02112aa8..0x02112d68 (.text), 0x02124c28..0x02124c4c (.data): one translation unit, Thumb code but
// the copies of the inline destructor and vf4 (ARM).
//
// StartRaceState, the screen 0x5b that 0x02042b70 creates (src/unk_02042a10.cpp): its vf3 starts what the menus
// chose (data_027e0c00, src/unk_ov003_0211bc88.cpp): a single player race of the mode in the menu state (1: a
// challenge, or a saved one; 3, 7, 8), a network race (3: the chosen tracks into data_020f3618, then mode 2 or 4/5)
// or a race of mode 6 (2), and goes to the next screen. The object starts with the ARM copies (D1, vf4, D0), then
// the Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02112aa8_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02042600.h"
#include "unk_020ffc58.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_020935ac.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_027e0c00;
extern "C" {
extern Unk_027e0c00* data_027e0c00;

void raceSetupSetRace(RaceSetup* p, s32 mode, s32 a, s32 b, s32 c, s32 d);
void raceSetupShuffleTracks(RaceSetup* p);

s32 func_ov003_0211bc88(Unk_027e0c00* o);
s32 func_ov003_0211bc98(Unk_027e0c00* o);
s32 func_ov003_0211bcb4(Unk_027e0c00* o, int i);
s32 func_ov003_0211bcc8(Unk_027e0c00* o);
s32 func_ov003_0211bcd0(Unk_027e0c00* o);
s32 func_ov003_0211bce0(Unk_027e0c00* o);
s32 func_ov003_0211bcf0(Unk_027e0c00* o);
s32 func_ov003_0211bd00(Unk_027e0c00* o);
s32 func_ov003_0211bd10(Unk_027e0c00* o);
s32 func_ov003_0211bd20(Unk_027e0c00* o);
s32 func_ov003_0211bd30(Unk_027e0c00* o);
}

// ---- the unit ----

#include <nitro/code32.h>
// EVIDENCE: StartRaceState: state 0x5b, where the menus' "QuickRaceButton", the challenge lists, the time of day
//   menu and the multiplayer setups lead: enter starts the race the menu state describes (single player, network or
//   mode 6) and goes on. Was Unk_ov003_02112d48.
struct StartRaceState : GameState {
    StartRaceState();
    // REVISIT: inline for the copies' place and mode (ARM, at the start of the object).
    virtual ~StartRaceState() {}
    virtual void enter(int arg);
    virtual void update(int arg) {}
};
#include <nitro/codereset.h>

StartRaceState::StartRaceState() : GameState(0x5b, 1) {}

void StartRaceState::enter(int arg) {
    Unk_027e0c00* o = data_027e0c00;
    // The order of the declarations is the order of the stack slots (the three numbers below the pointers).
    s32 env;
    s32 diff;
    s32 count;
    RaceSetup* g = raceSetup;
    SaveTables* t = saveTables;
    s32 a = func_ov003_0211bcf0(o);
    env = func_ov003_0211bd10(o);
    diff = func_ov003_0211bd00(o);
    if (func_ov003_0211bd30(o) == 1) {
        switch (func_ov003_0211bd20(o)) {
        case 1: {
            s32 next = 0x57;
            s32 mode = 1;
            s32 d = 3;
            if (diff == 6) {
                TrackInfo rec;
                data_020ffdc8->func_020d199c(a, &rec);
                env = rec.environment;
                d = rec.timeOfDay;
                if (rec.unk_01 == 1) {
                    next = 0x5a;
                    mode = 8;
                }
            }
            raceSetupSetRace(g, mode, a, diff, env, d);
            func_020935ac(1, next, 1);
            return;
        }
        case 7:
            raceSetupSetRace(g, 7, a, diff, 3, 3);
            func_020935ac(1, 0x56, 1);
            return;
        case 8:
            raceSetupSetRace(g, 8, a, diff, 3, 3);
            func_020935ac(1, 0x5a, 1);
            return;
        case 3:
            g->mode = 3;
            raceSetupShuffleTracks(g);
            func_020935ac(1, 0x59, 1);
            return;
        }
    } else if (func_ov003_0211bd30(o) == 3) {
        Unk_020f3618* n = data_020f3618;
        count = func_ov003_0211bcc8(o);
        for (int i = 0; i < 5; i++) {
            if (i < count) {
                n->unk_914[i] = func_ov003_0211bcb4(o, i);
            } else {
                n->unk_914[i] = -1;
            }
        }
        n->unk_928 = 0;
        switch (func_ov003_0211bd20(o)) {
        case 4:
        case 5: {
            Unk_020b00a4* rec = (Unk_020b00a4*)t->tables[t->profile * 3].table;
            s32 k = rec->unk_A4++;
            if ((u32)rec->unk_A4 > 2) {
                rec->unk_A4 = 0;
            }
            raceSetupSetRace(g, func_ov003_0211bd20(o), func_ov003_0211bcb4(o, 0), diff, env, k);
            g->unk_38 = func_ov003_0211bc98(o);
            g->unk_30 = func_ov003_0211bce0(o);
            g->unk_34 = func_ov003_0211bcd0(o);
            n->func_0204037c();
            func_020935ac(1, 0x29, 1);
            break;
        }
        case 2:
            n->func_020404ac(data_020ffc5c->func_02095580());
            break;
        }
    } else if (func_ov003_0211bd30(o) == 2) {
        raceSetupSetRace(g, 6, func_ov003_0211bcf0(o), 6, env, func_ov003_0211bc88(o));
        func_020935ac(1, 0x56, 1);
    }
}
