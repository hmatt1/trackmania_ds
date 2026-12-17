// 0x020b2570..0x020b5208 (.text), 0x020e2f78..0x020e3004 (.data): one translation unit, ARM.
//
// HotSeatRace, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x29), on RaceState
// (src/unk_020052cc.cpp): the hot seat race. unk_64 keeps a record per player (a ghost, the best time, the time
// used, the last time, the tries); vf3 sets them up (states 0x23 and 0x30) and, in state 0x29, picks the next player
// who still has time or tries left and gives the other players' ghosts to the race's three ghost cars; vf4 runs a
// turn and the hot seat panel at data_ov002_0212e5c0 + 0x298 (src/unk_020b536c.cpp) shows them. The std::vector and
// std::sort copies come after the constructor. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020065f0.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020e54c0.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <algorithm>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// src/unk_0209d598.cpp.
struct RecordingManager {
    std::vector<Unk_Ptr<CarRecording> > unk_00;
    u8* unk_0C;
    Unk_Ptr<CarRecording> unk_10;
    Unk_Ptr<CarRecording> unk_14;

    void func_0209d79c(int a, int b);
    void func_0209d690(BOOL keep, BOOL b);
};

// A counter of overlay 2's (as in src/unk_020b536c.cpp).
struct Unk_ov002_0210f04c {
    u8 unk_00[0x54];

    void func_0210e8e0(s32 v);
    void func_0210eb34(u8 show);
};

// The hot seat panel (src/unk_020b536c.cpp); only what this file calls.
struct Unk_020b7068 {
    void func_020b554c(s32 v);
    void func_020b55a4(s32 v);
    void func_020b55cc();
    void func_020b561c(int i);
    void func_020b5774(int i);
    void func_020b58cc(int i);
    void func_020b5a10();
    void func_020b5b00();
    void func_020b5b30(int i, s32 v);
    void func_020b5b3c(int i, s32 v);
    void func_020b5b48(int i, s32 v);
    void func_020b5b8c(int sel);
    void func_020b5ffc();
    void func_020b6408(s32 count);
};

// Overlay 2's object at data_ov002_0212e598; only what this file uses.
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x24a0];
    u8 unk_24A0;
};

struct Unk_027e0bb8 {
    u8 unk_00[0xe8];
    u8 unk_E8[4];
};

extern "C" {
extern RecordingManager* recordingManager;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_027e0bb8* data_027e0bb8;
extern void* cameraManager;

void updateRace(Unk_ov002_0212e598* p, int arg);
void func_ov002_0210bdfc(Unk_027e0bb4_4C* p, s32 v);
void func_ov002_0210e894(Unk_ov002_0210f04c* p);
void func_ov002_0210e8ac(Unk_ov002_0210f04c* p);
void func_ov002_0210e930(Unk_ov002_0210f04c* p, int v);
void func_ov002_0210e974(Unk_ov002_0210f04c* p, int v);
void func_ov002_0210eb60(Unk_ov002_0210f04c* p);
void func_ov002_021149b8(Unk_ov002_0212e598* p, void* q, int a);
void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
void func_ov002_021200f8(Unk_027e0bb4* p);
void func_ov002_021201e0(Unk_027e0bb4* p);
}

extern fx32 data_020f3638;

// REVISIT: the race object's counter (unk_128) and hot seat panel (unk_298) by offset; src/unk_ov002_0212e5c0.h
// keeps that part as bytes.
static inline Unk_ov002_0210f04c* Unk_020b39f4_counter(Unk_0212e5c0* race) {
    return (Unk_ov002_0210f04c*)race->unk_128;
}

static inline Unk_020b7068* Unk_020b39f4_panel(Unk_0212e5c0* race) {
    return (Unk_020b7068*)((u8*)race + 0x298);
}

// REVISIT: a player's ghost (unk_D4) is a counted pointer; src/unk_027e0bb4.h has it as a plain pointer. This view
// of a player has it as one.
struct Unk_020b39f4_Player {
    u8 unk_00[0xd4];
    Unk_Ptr<CarRecording> unk_D4;

    void setGhost(CarRecording* g) { unk_D4 = g; }
};

static inline Unk_020b39f4_Player* Unk_020b39f4_ghost(Unk_027e0bb4_Elem* e) {
    return (Unk_020b39f4_Player*)e;
}

// ---- the unit ----

// A player's record.
struct Unk_020b39f4_Rec {
    Unk_Ptr<CarRecording> unk_00;  // the ghost of the best time
    s32 unk_04;                    // the best time (0x7fffffff: none)
    s32 unk_08;                    // the time used
    s32 unk_0C;                    // the last time
    s32 unk_10;                    // the tries
    u8 unk_14;

    Unk_020b39f4_Rec() : unk_04(0x7fffffff), unk_08(0), unk_0C(0), unk_10(0), unk_14(1) {}
};

// A player and their best time, sorted by the time.
struct Unk_020b39f4_Entry {
    u32 unk_00;
    s32 unk_04;

    Unk_020b39f4_Entry(u32 i, s32 t) : unk_00(i), unk_04(t) {}
    bool operator<(const Unk_020b39f4_Entry& o) const { return unk_04 < o.unk_04; }
};

// EVIDENCE: the hot seat race (state 0x29): a record per player (a ghost, the best time, the time used, the tries);
//   the panel it drives (src/unk_020b536c.cpp) shows the texts "HotSeatPlayer", "HotSeatStart", "HotSeatTime" and
//   "HotSeatNoTries", and the result screen (src/unk_020bdbf0.cpp, "HotSeatWinner") asks it for the winner.
//   Was Unk_020b39f4.
struct HotSeatRace : RaceState {
    u8 unk_46;
    s32 unk_48;
    s32 unk_4C;  // the player
    s32 unk_50;  // the time each player has
    s32 unk_54;
    s32 unk_58;  // the tries each player has
    u8 unk_5C;   // by time (else by tries)
    u8 unk_5D;
    u8 unk_5E;
    u8 unk_5F;
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 unk_63;
    std::vector<Unk_020b39f4_Rec> unk_64;
    s32 unk_70;
    u8* unk_74[8];

    HotSeatRace();
    virtual ~HotSeatRace() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void unload(u32 flags);
    virtual void restart(BOOL arg);
    virtual BOOL canRestart() { return unk_61; }

    // A player's best ghost and best time. 0x020b273c reads the ghost twice and forms the record's address for
    // the time on its own; only the two reads through separate inline accessors give that.
    CarRecording* ghostOf(int j) const { return unk_64[j].unk_00.ptr; }
    s32 bestOf(int j) const { return unk_64[j].unk_04; }

    void func_020b28b8();
    CarRecording* func_020b273c();
    s32 func_020b25d8();
};

HotSeatRace::HotSeatRace()
    : RaceState(0x29), unk_48(0), unk_4C(0), unk_50(0), unk_58(0), unk_5C(1), unk_5D(0), unk_5E(0), unk_5F(0),
      unk_61(1), unk_62(0), unk_70(0) {
    for (int i = 0; i < 8; i++) {
        unk_74[i] = 0;
    }
}

void HotSeatRace::enter(int arg) {
    // The buffers' loop index is declared here, before s: as a local of the loop the settings take r4 and arg r5,
    // the other way round from the ROM (docs/2026-11-30_mwcc_compiler_behaviour.md, "Found finishing the hot seat race").
    int i;
    Unk_020ffc58* s;
    if (arg == 0x50 && unk_5D) {
        func_ov002_0211ab18(data_ov002_0212e5c0, 1, 0, 1);
        unk_5D = 0;
    }
    if (arg == 0x50 || arg == 0x51) {
        return;
    }
    func_ov002_021200f8(data_027e0bb4);
    for (int i = 0; i < 3; i++) {
        func_ov002_02120068(data_027e0bb4, i)->vf4(0);
    }
    RaceState::enter(arg);
    u32 fastest;
    RecordingManager* ghosts = recordingManager;
    if (arg == 0x23 || arg == 0x30) {
        s = data_020ffc58;
        if (arg == 0x23) {
            unk_70 = 0x19000;
            if (s->unk_38 >= 6) {
                unk_70 -= 0x8000;
            } else if (s->unk_38 >= 4) {
                unk_70 -= 0x4000;
            }
            for (i = 0; i < s->unk_38; i++) {
                unk_74[i] = new u8[unk_70];
            }
        }
        unk_48 = 0;
        unk_62 = 0;
        unk_46 = 1;
        unk_4C = 0;
        unk_5F = 1;
        unk_61 = 1;
        unk_5E = 0;
        unk_60 = 0;
        unk_63 = 0;
        unk_5D = 0;
        unk_64.clear();
        unk_64.resize(s->unk_38);
        ghosts->func_0209d79c((int)unk_74[unk_4C], unk_70);
        ghosts->unk_10.ptr->unk_B8 = 0;
        unk_50 = s->unk_30;
        unk_58 = s->unk_34;
        unk_5C = s->unk_10 == 4;
        unk_54 = 0;
        restart(TRUE);
        Unk_020b7068* panel = Unk_020b39f4_panel(data_ov002_0212e5c0);
        if (arg == 0x23) {
            panel->func_020b6408(unk_64.size());
            if (unk_5C) {
                panel->func_020b55a4(unk_50);
            } else {
                panel->func_020b554c(unk_58);
            }
        } else {
            panel->func_020b5ffc();
            panel->func_020b5b00();
        }
        panel->func_020b5b8c(unk_4C);
        panel->func_020b58cc(unk_4C);
        func_ov002_0211ab18(data_ov002_0212e5c0, 1, 0, 1);
        return;
    }
    if (arg != 0x29) {
        return;
    }
    u32 next = (u32)-1;
    s32 left = 0;
    fastest = (u32)-1;
    s32 worst = 0;
    s32 best = 0x7ffffffe;
    for (int i = 0; i < unk_64.size(); i++) {
        bool on;
        if (unk_5C) {
            on = unk_64[i].unk_08 < unk_50;
        } else {
            on = unk_64[i].unk_10 < unk_58 ? true : false;
        }
        if (on) {
            left++;
        }
        if (on && unk_64[i].unk_04 > worst) {
            worst = unk_64[i].unk_04;
            next = i;
        }
        if (on && unk_64[i].unk_04 < unk_54) {
            unk_54 = unk_64[i].unk_04;
        }
        if (unk_64[i].unk_04 < best) {
            best = unk_64[i].unk_04;
            fastest = i;
        }
    }
    if (!(next != (u32)-1 && (!unk_5C || left != 1 || unk_64[next].unk_04 == 0x7fffffff) &&
          (unk_5C || left != 1 || next != fastest))) {
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        func_ov002_0211b50c(race);
        func_ov002_0211b320(race);
        Unk_020b39f4_panel(data_ov002_0212e5c0)->func_020b5a10();
        unk_61 = 0;
        unk_62 = 1;
        stateMachine->setNextState(0x30);
    } else {
        unk_48 = 0;
        unk_46 = 1;
        unk_4C = next;
        unk_5F = 1;
        unk_5E = 0;
        unk_60 = 0;
        unk_63 = 0;
        unk_5D = 0;
        // REVISIT: the loop stand-in (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object") keeps
        // the name's load before the call, as in the ROM.
        s32 name;
        for (int i = 0; i < 1; i++) {
            name = data_027e0bb4->unk_00[unk_4C % 4]->unk_08;
        }
        func_ov002_0210bdfc(func_ov002_02120074(data_027e0bb4)->unk_4C, name);
        ghosts->func_0209d79c((int)unk_74[unk_4C], unk_70);
        int k = 0;
        ghosts->unk_10.ptr->unk_B8 = 0;
        std::vector<Unk_020b39f4_Entry> order;
        for (int i = 0; i < unk_64.size(); i++) {
            order.push_back(Unk_020b39f4_Entry(i, unk_64[i].unk_04));
        }
        std::sort(order.begin(), order.end());
        for (int i = 0; i < unk_64.size(); i++) {
            s32 j = order[i].unk_00;
            if (j != unk_4C && unk_64[j].unk_00.ptr != 0 && k < 3) {
                Unk_027e0bb4_Elem* e = func_ov002_02120068(data_027e0bb4, k);
                Unk_020b39f4_ghost(e)->setGhost(unk_64[j].unk_00.ptr);
                e->vf4(1);
                func_ov002_0210bdfc(e->unk_4C, data_027e0bb4->unk_00[j % 4]->unk_08);
                k++;
            }
        }
        for (int i = 0; i < 3; i++) {
            func_ov002_02120068(data_027e0bb4, i)->vf8();
        }
        restart(TRUE);
        Unk_020b7068* panel = Unk_020b39f4_panel(data_ov002_0212e5c0);
        panel->func_020b5b8c(unk_4C);
        panel->func_020b58cc(unk_4C);
        func_ov002_0211ab18(data_ov002_0212e5c0, 1, 0, 1);
    }
}

void HotSeatRace::unload(u32 flags) {
    for (int i = 0; i < 8; i++) {
        delete[] unk_74[i];
        unk_74[i] = 0;
    }
    std::vector<Unk_020b39f4_Rec> none;
    none.swap(unk_64);
    unk_4C = 0;
}

void HotSeatRace::restart(BOOL arg) {
    int i;
    if (unk_5E) {
        return;
    }
    if (arg == FALSE && checkpointsPassed == 0) {
        arg = TRUE;
    }
    RaceState::restart(arg);
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    if (arg != FALSE) {
    unk_5E = 0;
    unk_46 = 0;
    countdownRunning = 1;
    unk_61 = 0;
    countdownStep = -1;
    func_ov002_0210eb60(Unk_020b39f4_counter(race));
    Unk_020b39f4_counter(race)->func_0210eb34(1);
    Unk_020b39f4_counter(race)->func_0210e8e0(0x3000);
    func_ov002_0210e8ac(Unk_020b39f4_counter(race));
    func_ov002_0210e974(Unk_020b39f4_counter(race), 0xb4);
    u8* buf = unk_74[unk_4C];
    if (buf != 0) {
        recordingManager->func_0209d79c((int)buf, unk_70);
        for (i = 0; i < 3; i++) {
            Unk_027e0bb4_Elem* e = func_ov002_02120068(data_027e0bb4, i);
            if (e->unk_AC && e->unk_D4 != 0) {
                CarRecording* g = Unk_020b39f4_ghost(e)->unk_D4.ptr;
                g->rewind();
                Unk_020b39f4_ghost(e)->unk_D4.ptr->begin(1, 0, 0);
                Unk_020b39f4_ghost(e)->unk_D4.ptr->pause();
            }
        }
    }
    if (!unk_62 && !unk_5C && unk_4C >= 0 && (u32)unk_4C < unk_64.size()) {
        Unk_020b39f4_Rec& r = unk_64[unk_4C];
        if (!r.unk_14) {
            r.unk_10++;
        }
        unk_64[unk_4C].unk_14 = 0;
        if (unk_64[unk_4C].unk_10 > unk_58) {
            func_020b28b8();
        }
        Unk_020b39f4_panel(race)->func_020b5b30(unk_4C, unk_64[unk_4C].unk_10);
    }
    func_ov002_021149b8(data_ov002_0212e598, data_027e0bb8->unk_E8, 1);
    } else {
        func_ov002_021201e0(data_027e0bb4);
    }
}

void HotSeatRace::update(int arg) {
    Unk_027e0bb4_Elem* me = func_ov002_02120074(data_027e0bb4);
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    updateRace(data_ov002_0212e598, arg);
    if (unk_62) {
        return;
    }
    if (countdownRunning && !unk_5F) {
        updateCountdown();
        if (!countdownRunning) {
            unk_61 = 1;
            for (int i = 0; i < 3; i++) {
                Unk_027e0bb4_Elem* e = func_ov002_02120068(data_027e0bb4, i);
                if (e->unk_AC && e->unk_D4 != 0) {
                    Unk_020b39f4_ghost(e)->unk_D4.ptr->resume();
                }
            }
        }
    }
    if (!unk_5F && !unk_60 && !countdownRunning) {
        Unk_020b39f4_Rec& r = unk_64[unk_4C];
        fx32 step = (u32)(arg << 12) + 0.5;
        r.unk_08 += FX_MUL(step, data_020f3638);
    }
    Unk_020b39f4_panel(race)->func_020b5b3c(unk_4C, unk_64[unk_4C].unk_08);
    if (finished) {
        void* q = cameraManager;
        if (!unk_5E) {
            s32 t = race->unk_150;
            me->vf6();
            me->vf10(t);
            unk_64[unk_4C].unk_0C = t;
            Unk_020b39f4_Rec& r = unk_64[unk_4C];
            if (t < r.unk_04 || r.unk_04 == 0) {
                r.unk_04 = t;
                unk_63 = 1;
            } else {
                unk_63 = 0;
            }
            unk_64[unk_4C].unk_10++;
            func_ov002_0210e894(Unk_020b39f4_counter(race));
            func_ov002_0210e930(Unk_020b39f4_counter(race), 1000);
            Unk_020b39f4_panel(race)->func_020b5b48(unk_4C, unk_64[unk_4C].unk_04);
            Unk_020b39f4_panel(race)->func_020b5b30(unk_4C, unk_64[unk_4C].unk_10);
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
            unk_5E = 1;
            unk_60 = 1;
            unk_48 = 0;
        }
    }
    if (unk_5C && !unk_5F && !unk_60 && unk_64[unk_4C].unk_08 >= unk_50) {
        func_ov002_0211ab18(race, 1, 0, 1);
        func_ov002_0210e894(Unk_020b39f4_counter(race));
        func_ov002_0210e930(Unk_020b39f4_counter(race), 1000);
        Unk_020b39f4_panel(race)->func_020b5774(unk_4C);
        me->vf6();
        me->vf10(unk_50);
        unk_64[unk_4C].unk_08 = unk_50;
        unk_61 = 0;
        recordingManager->func_0209d690(FALSE, FALSE);
        void* q = cameraManager;
        cameraManagerSetSwitchEnabled(q, 0);
        cameraManagerSwitchTo(q, 4, 0);
        unk_5F = 1;
        unk_48 = 0;
    }
    Unk_020e54c0* in = data_020e54c0;
    if (unk_5F && in->vf4(1)) {
        if (countdownRunning) {
            func_ov002_0211ab18(race, 0, 0, 1);
            Unk_020b39f4_panel(race)->func_020b55cc();
            unk_5F = 0;
        } else {
            recordingManager->func_0209d690(FALSE, FALSE);
            stateMachine->setNextState(0x29);
            unk_5F = 0;
            unk_60 = 0;
            unk_5D = 0;
        }
    }
    if (unk_60) {
        unk_48++;
        if (!((u8*)race)[0xa8] && unk_48 > 0x78) {
            if (unk_63) {
                unk_64[unk_4C].unk_00 = recordingManager->unk_10.ptr;
            }
            CarRecording* g = unk_64[unk_4C].unk_00.ptr;
            if (g != 0) {
                g->dataSize = g->position;
                g->fromFile = 1;
            }
            recordingManager->func_0209d690(FALSE, FALSE);
            stateMachine->setNextState(0x29);
            unk_5F = 0;
            unk_60 = 0;
            unk_63 = 0;
            return;
        }
    }
    data_ov002_0212e598->unk_24A0 = !unk_5F;
    RaceState::update(arg);
}

void HotSeatRace::func_020b28b8() {
    if (unk_5C) {
        unk_64[unk_4C].unk_08 = unk_50;
    } else {
        unk_64[unk_4C].unk_10 = unk_58;
        finished = 0;
        unk_61 = 0;
        unk_5E = 0;
        countdownRunning = 0;
        unk_5D = 1;
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        Unk_020b39f4_counter(race)->func_0210e8e0(0);
        func_ov002_0211ab18(race, 1, 0, 1);
        func_ov002_0210e894(Unk_020b39f4_counter(race));
        func_ov002_0210e930(Unk_020b39f4_counter(race), 1000);
        Unk_020b39f4_panel(race)->func_020b561c(unk_4C);
        Unk_020b39f4_panel(race)->func_020b5b30(unk_4C, unk_64[unk_4C].unk_10);
        void* q = cameraManager;
        cameraManagerSetSwitchEnabled(q, 0);
        cameraManagerSwitchTo(q, 4, 0);
        unk_5F = 1;
        unk_48 = 0;
    }
    unk_61 = 0;
    countdownRunning = 0;
}

CarRecording* HotSeatRace::func_020b273c() {
    std::vector<Unk_020b39f4_Entry> order;
    for (int i = 0; i < unk_64.size(); i++) {
        order.push_back(Unk_020b39f4_Entry(i, unk_64[i].unk_04));
    }
    std::sort(order.begin(), order.end());
    for (int i = 0; i < unk_64.size(); i++) {
        s32 j = order[i].unk_00;
        if (j != unk_4C) {
            if (ghostOf(j) && bestOf(j)) {
                return ghostOf(j);
            }
        }
    }
    return 0;
}

// The winner: the player with the best time (-1: nobody has one). The result screen (src/unk_020bdbf0.cpp) calls it.
s32 HotSeatRace::func_020b25d8() {
    std::vector<Unk_020b39f4_Entry> order;
    for (int i = 0; i < unk_64.size(); i++) {
        order.push_back(Unk_020b39f4_Entry(i, unk_64[i].unk_04));
    }
    std::sort(order.begin(), order.end());
    for (int i = 0; i < unk_64.size(); i++) {
        s32 t = order[i].unk_04;
        if (t != 0 && t != 0x7fffffff) {
            return order[i].unk_00;
        }
    }
    return -1;
}
