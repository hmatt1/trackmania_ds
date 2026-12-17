// 0x020b0cb0..0x020b1070 (.text), 0x020e2e8c..0x020e2ec0 (.data): one translation unit, ARM.
//
// Unk_020b104c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x59), on RaceState
// (src/unk_020052cc.cpp). vf3 takes states 47, 35 and 88; vf4 watches data_ov002_0212e598's unk_24A4 (1 or 2) and
// counts unk_10 down from 100 before going to state 47. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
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

struct Unk_020b104c : RaceState {
    u8 unk_46;

    Unk_020b104c();
    virtual ~Unk_020b104c() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual BOOL canRestart();
};

Unk_020b104c::Unk_020b104c() : RaceState(0x59) {
}

void Unk_020b104c::enter(int arg) {
    unk_10 = 100;
    unk_23 = 1;
    unk_46 = 0;
    if (arg == 47) {
        restart(TRUE);
        func_ov002_0211b3b0(data_ov002_0212e5c0);
    } else if (arg == 35) {
        RaceState::enter(arg);
        func_ov002_0211b320(data_ov002_0212e5c0);
        stateMachine->setNextState(88);
        u8 saved = countdownRunning;
        countdownRunning = 0;
        data_ov002_0212e598->unk_0058->vf4(0);
        countdownRunning = saved;
    } else if (arg == 88) {
        func_ov002_0211b3b0(data_ov002_0212e5c0);
        recordingManager->func_0209d79c(0, 0);
    }
}

void Unk_020b104c::update(int arg) {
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
            finished = 0;
            func_ov002_0211b320(data_ov002_0212e5c0);
            stateMachine->setNextState(47);
            return;
        }
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        if (!unk_46) {
            Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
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
            func_ov002_0211b320(data_ov002_0212e5c0);
            stateMachine->setNextState(47);
            finished = 0;
        }
    }
    RaceState::update(arg);
}

BOOL Unk_020b104c::canRestart() {
    return unk_23;
}
