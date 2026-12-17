// 0x020a7a0c..0x020a863c (.text), 0x020e2084..0x020e20c0 (.data): one translation unit, ARM.
//
// NetworkRace, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x27), on RaceState
// (src/unk_020052cc.cpp): a race state with a time limit (unk_4C, counted down by data_020f3638 a frame) and a
// second countdown (unk_50) shown by the HUD (data_ov002_0212e5c0's Unk_020c6ffc at +0x4ec, src/unk_020c6010.cpp).
// data_020f3618->unk_8DC.unk_0F (0..2) chooses the mode in vf3. Overlay 2 calls func_020a7a5c. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_0203ff90.h"
#include "unk_0203df5c.h"
#include "unk_020416bc.h"
#include "unk_020935ac.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_ov002_02110e00.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Overlay 2's object at data_ov002_0212e5c0 + 0x128 (the race's own counter).
struct Unk_ov002_0210f04c {
    void func_0210e8e0(s32 v);
    void func_0210eb34(u8 show);
};

// The HUD (src/unk_020c6010.cpp); only the functions this file calls.
struct Unk_020c6ffc {
    void func_020c6694(s32 count, u8 points, s32 limit);
    void func_020c6438();
    s32 func_020c63a8(int i);
    void func_020c639c(int i, s32 v);
    void func_020c6374(s32 v);
    void func_020c62fc(s32 v);
    void func_020c6168();
    void func_020c6140();
    void func_020c60c8(u8 v);
    void func_020c6010(fx32 v);
};

struct Unk_ov002_0212e598 {
    u8 unk_0000[0x24a0];
    u8 unk_24A0;
};

struct Unk_ov002_02119484 {
    u8 unk_000[0x318];
    Unk_ov002_02119484();
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern void* cameraManager;
extern fx32 data_020f3638;

void updateRace(Unk_ov002_0212e598* p, int arg);
BOOL func_02095320(Unk_020ffc5c* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211d078(Unk_0212e5c0* p);
void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c);
void func_ov002_0211d3ac(Unk_0212e5c0* p, u8 a);
void func_ov002_0210e894(Unk_ov002_0210f04c* p);
void func_ov002_0210e908(Unk_ov002_0210f04c* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
s32 cameraManagerGetMainKind(void* p);
void cameraManagerSwitchTo(void* p, int a, int b);
void func_ov002_02116eb4(Unk_ov002_02119484* p, int a);
void func_ov002_021201e0(Unk_027e0bb4* p);
void func_ov002_021200f8(Unk_027e0bb4* p);
}

// ---- the unit ----

// EVIDENCE: the network race (state 0x27): every frame update runs the network game state (data_020f3618,
//   Unk_020f3618, "the network game's state", src/unk_0203ff90.h: func_02040f70 before updateRace, func_02040f28 after),
//   leaves (state 80) when that state's unk_B4 is set, and keeps the HUD's per-player best times from the players'
//   finishTime; its mode and time limit come from data_020f3618->unk_8DC. Was Unk_020a85ec.
struct NetworkRace : RaceState {
    s32 unk_48;
    s32 unk_4C;  // the time left (fx32 seconds)
    s32 unk_50;
    s32 unk_54;
    u8 unk_58;
    u8 unk_59;
    u8 unk_5A;
    u8 unk_5B;
    u8 unk_5C;
    u8 unk_5D;
    u8 unk_5E;
    u8 unk_5F;
    u8 unk_60;
    u8 unk_61;

    NetworkRace();
    virtual ~NetworkRace() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void restart(BOOL arg);
    virtual BOOL canRestart() { return unk_59; }
    virtual void onStart();

    void func_020a7a5c();
    void func_reset();
};

// REVISIT: Unk_0212e5c0 (src/unk_ov002_0212e5c0.h) has bytes where the HUD and the counter are; these give them.
static inline Unk_020c6ffc* Hud(Unk_0212e5c0* p) {
    return (Unk_020c6ffc*)((u8*)p + 0x4ec);
}

static inline Unk_ov002_0210f04c* Counter(Unk_0212e5c0* p) {
    return (Unk_ov002_0210f04c*)p->unk_128;
}

static inline void HudStop() {
    Hud(data_ov002_0212e5c0)->func_020c6168();
    Unk_0212e5c0* p = data_ov002_0212e5c0;
    func_ov002_0211b50c(p);
    func_ov002_0211b320(p);
}

static inline void SoundStop() {
    void* q = cameraManager;
    cameraManagerSetSwitchEnabled(q, 0);
    cameraManagerSwitchTo(q, 4, 0);
}

NetworkRace::NetworkRace() : RaceState(0x27) {
    unk_48 = 0;
    unk_4C = 0;
    unk_50 = 0;
    unk_58 = 0;
    unk_59 = 1;
    unk_5B = 0;
    unk_5C = 0;
    unk_5E = 0;
    unk_61 = 0;
}

void NetworkRace::enter(int arg) {
    if (arg == 35) {
        unk_58 = 0;
        unk_59 = 1;
        unk_5A = 1;
        unk_5D = 0;
        unk_5E = 0;
        unk_60 = 0;
        unk_5F = 0;
        unk_5B = 0;
        Unk_020f3618_8DC* c = &data_020f3618->unk_8DC;
        switch (c->unk_0F) {
        case 0:
            unk_5C = 1;
            unk_61 = 1;
            break;
        case 1:
            unk_5C = 0;
            unk_61 = 0;
            break;
        case 2:
            unk_5C = 1;
            unk_61 = 0;
            break;
        }
        unk_48 = c->unk_10 * 10;
        if (unk_5C && !unk_61) {
            unk_48 = 0;
        }
        unk_4C = c->unk_10 * 0x3c000;
        unk_50 = 0;
        SaveTables* t = saveTables;
        ((Unk_020cc8b0*)t->tables[t->profile * 3 + 2].table)->func_020cba28(c->unk_0F);
    }
    RaceState::enter(arg);
    if (arg == 35) {
        countdownRunning = 0;
        unk_5D = 0;
        Unk_020f3618* s = data_020f3618;
        s->func_02041170();
        s->func_02040708();
        func_ov002_021200f8(data_027e0bb4);
        Hud(data_ov002_0212e5c0)->func_020c6694(data_027e0bb4->unk_00.size(), unk_5C, unk_5C ? unk_48 : unk_4C);
        if (unk_5C) {
            Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
            Hud(data_ov002_0212e5c0)->func_020c62fc(s->unk_92C[e->unk_50]);
        }
    }
    data_020f35e0->unk_44 = 1;
}

void NetworkRace::restart(BOOL arg) {
    if (unk_5F) {
        return;
    }
    if (!arg && checkpointsPassed == 0) {
        arg = TRUE;
    }
    RaceState::restart(arg);
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    if (unk_5B || arg) {
        if (unk_5B || arg) {
            countdownRunning = 1;
        }
        countdownStep = -1;
        if (!unk_5A && !unk_60 && unk_5C) {
            func_ov002_021201e0(data_027e0bb4);
            countdownRunning = 0;
        } else {
            func_ov002_0211d3ac(race, 1);
        }
        Counter(race)->func_0210eb34(1);
        if (unk_5A) {
            func_ov002_0210e894(Counter(race));
        } else {
            Hud(race)->func_020c60c8(0);
        }
        func_ov002_0210e908(Counter(race));
        Counter(race)->func_0210eb34(1);
        unk_60 = 0;
        if (unk_5B) {
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 1);
            cameraManagerSwitchTo(q, unk_54, 1);
            func_ov002_0211ab18(race, 0, 0, 1);
            unk_5B = 0;
        } else if (unk_5C) {
            Hud(race)->func_020c6438();
        }
    } else {
        func_ov002_021201e0(data_027e0bb4);
    }
}

inline void NetworkRace::func_reset() {
    SoundStop();
    func_ov002_02120074(data_027e0bb4)->vf6();
    unk_5F = 0;
    unk_5B = 0;
    unk_5D = 0;
    countdownRunning = 0;
    unk_58 = 0;
    stateMachine->setNextState(49);
    HudStop();
}

void NetworkRace::update(int arg) {
    Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    Unk_020f3618* s = data_020f3618;
    s->func_02040f70(arg);
    updateRace(data_ov002_0212e598, arg);
    s->func_02040f28(arg);
    if (unk_5E) {
        if (data_020ffc44->unk_1D) {
            return;
        }
        data_020f35d0->unk_2C[1] = 1;
        data_020ffc5c->func_020953c0(0);
        func_020935ac(0, 60, 1);
        return;
    }
    if (!data_020ffc5c->func_02095484() || func_02095320(data_020ffc5c)) {
        unk_5E = 1;
        if (data_ov002_0212e5bc == 0) {
            data_ov002_0212e5bc = new Unk_ov002_02119484();
        }
        func_ov002_02116eb4(data_ov002_0212e5bc, 15);
        func_02091a18(data_020ffc44, 63, 63, 246);
    }
    if (!unk_5E && s->unk_B4 && data_ov002_0212e598->unk_24A0) {
        stateMachine->setNextState(80);
    }
    if (unk_5A && s->func_020406c0()) {
        countdownRunning = 1;
        unk_5A = 0;
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (!unk_5C) {
        if (unk_5D) {
            unk_4C -= arg * data_020f3638;
        }
        if (unk_4C < 0) {
            unk_4C = 0;
            unk_59 = 0;
            func_reset();
        }
        Hud(race)->func_020c6374(unk_4C);
    }
    if (finished) {
        void* q = cameraManager;
        if (!unk_60) {
            e->vf6();
            e->vf10(race->unk_150 & ~31);
            Counter(race)->func_0210e8e0(e->unk_A8);
            func_ov002_0211d078(race);
            func_ov002_0211ab18(race, 1, 0, 1);
            Hud(race)->func_020c60c8(1);
            unk_54 = cameraManagerGetMainKind(q);
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
            unk_60 = 1;
            unk_5B = 1;
            if (unk_5C) {
                e->unk_AD = 1;
                unk_5F = 1;
                unk_59 = 0;
            }
        }
    }
    BOOL changed = FALSE;
    for (int i = 0; i < (int)data_027e0bb4->unk_00.size(); i++) {
        s32 t = data_027e0bb4->unk_00[i]->unk_A8;
        if (t != 0 && t < s->func_02040064()) {
            if (t < Hud(race)->func_020c63a8(i) || Hud(race)->func_020c63a8(i) == 0) {
                changed = TRUE;
                Hud(race)->func_020c639c(i, t);
            }
        }
    }
    s32 done = race->unk_150;
    if (done >= s->func_02040064()) {
        func_020a7a5c();
    }
    if (unk_5C && unk_61 && changed && unk_50 == 0) {
        unk_50 = 0xefd7;
    }
    if (unk_61 && unk_50 != 0) {
        unk_50 -= arg * data_020f3638;
        Hud(race)->func_020c6010(unk_50);
        if (unk_50 < 0x1000) {
            unk_50 = 0;
            if (!func_ov002_02120074(data_027e0bb4)->unk_AD) {
                func_020a7a5c();
            }
        }
    }
    if (unk_5F && s->unk_B6) {
        func_reset();
    }
    RaceState::update(arg);
}

void NetworkRace::onStart() {
    unk_5D = 1;
}

// The players' base class's vf6 (src/unk_ov002_02110e00.h): its vtable and its derived classes' (overlay 2,
// 0x0212d2e8..0x0212d3cc) point here.
void Player::vf6() {
}

void NetworkRace::func_020a7a5c() {
    HudStop();
    Hud(data_ov002_0212e5c0)->func_020c6140();
    SoundStop();
    Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
    e->vf6();
    e->unk_AD = 1;
    e->vf10(0x7fffffff);
    data_ov002_0212e598->unk_24A0 = 0;
    unk_5F = 1;
    unk_59 = 0;
}
