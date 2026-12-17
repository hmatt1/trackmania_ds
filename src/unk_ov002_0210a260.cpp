// Overlay 2, 0x0210a260..0x0210a6e8 (.text), 0x0212d008..0x0212d044 (.data, the vtable), 0x0212c22c..0x0212c278
// (.init, the __sinit), 0x0212e4e8..0x0212e500 (.bss): one translation unit, ARM.
//
// Unk_ov002_0210a6c4, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x57), on
// RaceState (src/unk_020052cc.cpp): the track editor's test drive, the twin of main's Unk_020b104c
// (src/unk_020b0cb0.cpp). vf3 takes states 43 and 35 (and 88); vf4 watches data_ov002_0212e598's unk_24A4 (1 or 2):
// B leaves through a fade (unk_47) to state 43, the end of the race waits unk_10 frames and does the same. The
// functions come in the reverse of their order here. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

struct Unk_ov002_0212e598_58 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int arg);
};

// Overlay 2's object at data_ov002_0212e598; only what this file reads.
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x58];
    Unk_ov002_0212e598_58* unk_0058;
    u8 unk_005C[0x24a4 - 0x5c];
    s32 unk_24A4;
};

// src/unk_0209d598.cpp.
struct RecordingManager {
    void func_0209d79c(int a, int b);
};

extern "C" {
extern RecordingManager* recordingManager;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern void* cameraManager;

void updateRace(Unk_ov002_0212e598* p, int arg);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_02115bac(Unk_ov002_0212e598* p);
void func_ov002_021201e0(Unk_027e0bb4* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
}

// ---- the unit ----

// Three fx32s with a constructor; the __sinit (0x0212c22c) makes the two below, which no code here uses.
// REVISIT: what they are is not known (main's Unk_Vec2 is the two-value kind).
struct Unk_ov002_0210a260_Vec3 {
    s32 x;
    s32 y;
    s32 z;
    Unk_ov002_0210a260_Vec3(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
};

static Unk_ov002_0210a260_Vec3 data_ov002_0212e4f4(-0x265, 0, -0x199);
static Unk_ov002_0210a260_Vec3 data_ov002_0212e4e8(0x266, 0x19a, 0x19a);

struct Unk_ov002_0210a6c4 : RaceState {
    u8 unk_46;
    u8 unk_47;  // set: leaving through a fade

    Unk_ov002_0210a6c4();
    virtual ~Unk_ov002_0210a6c4() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    // REVISIT: vf11 is defined in the class only because that puts its copy between the destructor copies (D1, vf11, D0) as in the ROM.
    virtual BOOL canRestart() { return unk_23; }
};

Unk_ov002_0210a6c4::Unk_ov002_0210a6c4() : RaceState(0x57) {
}

void Unk_ov002_0210a6c4::enter(int arg) {
    unk_10 = 100;
    unk_23 = 1;
    unk_46 = 0;
    unk_47 = 0;
    if (arg == 43) {
        restart(TRUE);
        func_ov002_0211b3b0(data_ov002_0212e5c0);
    } else if (arg == 35) {
        RaceState::enter(arg);
        if (data_020ffc58->unk_28 == 6) {
            func_ov002_0211b3b0(data_ov002_0212e5c0);
            recordingManager->func_0209d79c(0, 0);
            for (int i = 0; i < 4; i++) {
                if ((u32)i < data_027e0bb4->unk_28) {
                    func_ov002_02120068(data_027e0bb4, i)->vf4(0);
                }
            }
        } else {
            func_ov002_0211b320(data_ov002_0212e5c0);
            stateMachine->setNextState(88);
            u8 saved = countdownRunning;
            countdownRunning = 0;
            data_ov002_0212e598->unk_0058->vf4(0);
            countdownRunning = saved;
        }
    } else if (arg == 88) {
        func_ov002_0211b3b0(data_ov002_0212e5c0);
        recordingManager->func_0209d79c(0, 0);
    }
}

void Unk_ov002_0210a6c4::update(int arg) {
    if (unk_47) {
        if (!data_020ffc44->unk_1D) {
            unk_47 = 0;
            func_ov002_0211b320(data_ov002_0212e5c0);
            stateMachine->setNextState(43);
        }
        return;
    }
    Unk_ov002_0212e598* p = data_ov002_0212e598;
    updateRace(p, arg);
    if (p->unk_24A4 == 1) {
        Unk_027e0bb4_Elem* e = func_ov002_02120068(data_027e0bb4, 3);
        if (e->unk_D4->unk_16) {
            e->vf8();
            func_ov002_02115bac(p);
            func_ov002_021201e0(data_027e0bb4);
        }
        RaceState::update(arg);
        return;
    }
    if (p->unk_24A4 == 2) {
        Unk_020e54c0* in = data_020e54c0;
        if (in->vf4(unk_22 ? 0x400 : 0x40)) {
            func_ov002_02120068(data_027e0bb4, 3)->vf8();
            func_ov002_02115bac(p);
            restart(TRUE);
            return;
        }
        if (in->vf4(8)) {
            unk_47 = 1;
            func_02091a18(data_020ffc44, 63, 63, 246);
            finished = 0;
            return;
        }
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        if (!unk_46) {
            e->vf6();
            e->vf10(race->unk_150);
            unk_46 = 1;
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
        }
        unk_23 = 0;
        unk_10 -= arg;
        if (unk_10 <= 0 && stateMachine->current == this) {
            unk_23 = 1;
            unk_47 = 1;
            func_02091a18(data_020ffc44, 63, 63, 246);
            finished = 0;
        }
    }
    RaceState::update(arg);
}

