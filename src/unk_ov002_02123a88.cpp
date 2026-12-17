// Overlay 2, 0x02123a88..0x02124314 (.text), 0x0212dcd0..0x0212dd28 (.data): one translation unit, all ARM code.
//
// Unk_ov002_0212426c (src/unk_ov002_0212426c.h), one of the classes 0x02042b70 creates (index 0x98): the puzzle
// editor's unk_54 in its test drive (src/unk_020986dc.cpp; src/unk_020b1070.cpp derives the other kind from it).
// vf13 opens it (the "HUD/cell/HUD_UI_palette" palette, the race reset); vf4 runs it: a key ends the test drive
// (state 0x50) or restarts it, and at the race's end it waits unk_10 frames before state 0x2d. vf8 drops the car
// onto the track below the place func_ov002_02123db0 set. The functions come in the reverse of their order here,
// after the destructor's and constructor's copies. See docs/2026-12-10_object_ov002_02123a88_notes.md. Names are
// placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_02046e5c.h"
// The 12th table (src/unk_02046e5c.h), which src/unk_0205e334.h needs, as src/unk_02079064.cpp has it.
UNK_0204C114_TABLE(Unk_020f57b8, Unk_020f35f0)
#include "unk_0205e334.h"
#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

#include "unk_ov002_0212426c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's race object data_ov002_0212e598; only what this file reads.
// REVISIT: unk_0004's type is not known; the code reaches its two bytes through its address.
struct Unk_ov002_0212e598_04 {
    u8 unk_00;
    u8 unk_01;
};

struct Unk_ov002_0212e598 {
    u8 unk_0000[4];
    Unk_ov002_0212e598_04 unk_0004;
    u8 unk_0006[0x24a9 - 0x6];
    u8 unk_24A9;
    u8 unk_24AA[2];
    s32 unk_24AC;
};

// Overlay 2's singleton data_ov002_0212e5bc (0x318 bytes, constructor 0x02119484), as src/unk_020b1070.cpp has it.
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// data_020ffca4 (0x48 bytes, constructor 0x020a79ac), as src/unk_ov002_020ffe00.cpp has it.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// What Unk_0209d25c_e598Elem::unk_94 points to (src/unk_020986dc.cpp); only what this file writes.
// REVISIT: unk_18's type is not known; three of its bytes are written.
struct Unk_0209d25c_94 : virtual Unk_020065f0 {
    u8 unk_04[0x14];
    u8* unk_18;
};

// An element of overlay 2's 0x0212e598 list; its counted getter is main's (src/unk_020986dc.cpp).
struct Unk_0209d25c_e598Elem {
    Unk_0203fb84_T<Unk_0209d25c_94> func_0209d150();
};

// The race's Unk_020b86ec at 0x264 (src/unk_020b7f00.h); only the function called here.
struct Unk_020b86ec {
    void func_020b7f84(long a);
};

struct Unk_ov002_0212e674;
struct Unk_027e0bb8;

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_020a79ac* data_020ffca4;
extern void* cameraManager;
extern Unk_027e0bb8* data_027e0bb8;

void updateRace(Unk_ov002_0212e598* p, int arg);
void func_020a76c8(Unk_020a79ac* p);
void func_ov002_02108b28(Unk_0209d25c_e598Elem* e);
Unk_0209d25c_e598Elem* func_ov002_02113e48(Unk_ov002_0212e598* p);
void func_ov002_02114368(Unk_ov002_0212e598* p, Unk_ov002_0212e674* grid, int a);
BOOL func_ov002_0211584c(Unk_ov002_0212e598* p, VecFx32* pos);
void func_ov002_02116eb4(Unk_ov002_02119484* p, int a);
void func_ov002_0211b318(Unk_0212e5c0* p, int a);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void func_ov002_0211b66c(Unk_0212e5c0* p);
void func_ov002_0211b8d8(Unk_0212e5c0* p);
void func_ov002_0211bd20(Unk_0212e5c0* p);
void func_ov002_0211cea8(Unk_0212e5c0* p);
void func_ov002_0211cef0(Unk_0212e5c0* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
void func_ov002_02120d64(Unk_027e0bb8* p, Unk_0209d25c_94* q);
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// ---- the unit ----

// REVISIT: main calls these two by address (src/unk_020986dc.cpp) with its view of the class; C linkage kept.
extern "C" {
void func_ov002_02123d88(Unk_ov002_0212426c* p);
void func_ov002_02123db0(Unk_ov002_0212426c* p, int a, VecFx32* pos, u8 rot);
}

Unk_ov002_0212426c::Unk_ov002_0212426c() : RaceState(0x98) {
    unk_46 = 0;
    unk_59 = 0;
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    func_ov002_0211b50c(race);
    func_ov002_0211b320(race);
}

Unk_ov002_0212426c::~Unk_ov002_0212426c() {}

void Unk_ov002_0212426c::restart(BOOL arg) {
    RaceState::restart(arg);
    if (unk_48) {
        VecFx32 pos;
        pos.x = unk_4C.x;
        pos.y = unk_4C.y;
        pos.z = unk_4C.z;
        for (; pos.y >= 0; pos.y -= 0x8000) {
            if (func_ov002_0211584c(data_ov002_0212e598, &pos)) {
                Unk_0205d438_Seg seg;
                seg.unk_00.x = pos.x;
                seg.unk_00.y = pos.y + 0x4000;
                seg.unk_00.z = pos.z;
                seg.unk_0C.x = 0;
                seg.unk_0C.y = -0xfff;
                seg.unk_0C.z = 0;
                seg.unk_18 = 0x12000;
                std::vector<Unk_0205d438_Hit> hits;
                if (Unk_020dec44_T<Unk_020debe8>::s_instance->vf8(&seg, &hits, 1, 0) && hits.size() != 0) {
                    const Unk_0205d438_Vec& v = hits[0].unk_08;
                    unk_4C.x = v.x;
                    unk_4C.y = v.y;
                    unk_4C.z = v.z;
                    break;
                }
            }
        }
        if (pos.y < 0) {
            unk_4C.y = 0;
        }
        setRespawnPoint(&unk_4C, unk_58, 0);
        func_ov002_02120074(data_027e0bb4)->vf8();
        countdownRunning = 0;
        Unk_0209d25c_e598Elem* e = func_ov002_02113e48(data_ov002_0212e598);
        if (e != 0) {
            Unk_0209d25c_94* q = e->func_0209d150();
            if (q != 0) {
                q->unk_18[4] = 13;
                q->unk_18[5] = 0;
                q->unk_18[6] = 0;
            }
        }
    }
    if (unk_59) {
        func_ov002_0211b318(data_ov002_0212e5c0, 0);
    } else {
        func_ov002_02120074(data_027e0bb4)->vf5();
        // REVISIT: the race's byte at 0x54 (inside what main reads as unk_03C).
        data_ov002_0212e5c0->unk_03C[0x54 - 0x3c] = 0;
    }
    func_ov002_0211bd20(data_ov002_0212e5c0);
}

void Unk_ov002_0212426c::vf13() {
    func_ov002_02114368(data_ov002_0212e598, data_ov002_0212e674, 1);
    Unk_0209d25c_e598Elem* e = func_ov002_02113e48(data_ov002_0212e598);
    if (e != 0) {
        func_ov002_02108b28(e);
        func_ov002_02120d64(data_027e0bb8, e->func_0209d150().ptr);
    }
    data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>("HUD/cell/HUD_UI_palette"), 0);
    Unk_ov002_0212e598* p = data_ov002_0212e598;
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    Unk_ov002_0212e598_04* s = &p->unk_0004;
    if (unk_59) {
        u8 v = s->unk_00;
        p->unk_24AC = v;
        p->unk_24A9 = v != 1;
    } else {
        p->unk_24AC = 1;
        p->unk_24A9 = 0;
    }
    if (s->unk_01) {
        func_ov002_0211cea8(race);
        ((Unk_020b86ec*)race->unk_264)->func_020b7f84(0);
    } else {
        func_ov002_0211cef0(race);
    }
    func_ov002_0211b8d8(race);
    func_ov002_0211b66c(race);
    func_ov002_0211b3b0(race);
    unk_10 = 100;
    unk_46 = 0;
    unk_47 = 0;
    unk_23 = 1;
    restart(TRUE);
    cameraManagerSetSwitchEnabled(cameraManager, 1);
}

void func_ov002_02123db0(Unk_ov002_0212426c* p, int a, VecFx32* pos, u8 rot) {
    p->unk_48 = a;
    if (p->unk_48) {
        p->unk_4C.x = pos->x;
        p->unk_4C.y = pos->y;
        p->unk_4C.z = pos->z;
        p->unk_58 = rot;
    }
}

void func_ov002_02123d88(Unk_ov002_0212426c* p) {
    func_ov002_02114368(data_ov002_0212e598, data_ov002_0212e674, 0);
}

void Unk_ov002_0212426c::update(int arg) {
    updateRace(data_ov002_0212e598, arg);
    if (unk_59 && countdownRunning) {
        updateCountdown();
    }
    Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
    Unk_020e54c0* in = data_020e54c0;
    if (unk_23 && in->vf4(8) && !in->vf2(0x100)) {
        if (unk_59) {
            if (!finished) {
                stateMachine->setNextState(0x50);
            }
            return;
        }
        e->vf8();
        e->vf4(0);
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        func_ov002_02116eb4(Unk_ov002_02119484_getInstance(), 0);
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        func_ov002_0211b50c(race);
        func_ov002_0211b320(race);
        unk_46 = 1;
        return;
    }
    if (unk_59 && finished) {
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        if (!unk_47) {
            Unk_027e0bb4_Elem* e2 = func_ov002_02120074(data_027e0bb4);
            e2->vf6();
            e2->vf10(race->unk_150);
            unk_47 = 1;
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
        }
        unk_23 = 0;
        unk_10 -= arg;
        if (unk_10 <= 0 && stateMachine->current->index == 0x56) {
            if (data_020ffca4 == 0) {
                data_020ffca4 = new Unk_020a79ac();
            }
            func_020a76c8(data_020ffca4);
            stateMachine->setNextState(0x2d);
        }
    }
    RaceState::update(arg);
}

void Unk_ov002_0212426c::onCheckpoint(int index, int arg) {
    if (unk_59) {
        RaceState::onCheckpoint(index, arg);
    }
}

void Unk_ov002_0212426c::onFinishLine(int arg) {
    if (unk_59) {
        RaceState::onFinishLine(arg);
    }
}

void Unk_ov002_0212426c::leave(int arg) {}
