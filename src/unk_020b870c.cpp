// 0x020b870c..0x020b8b00 (.text), 0x020e30e8..0x020e3124 (.data): one translation unit, ARM.
//
// Unk_020b8ad0, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x5a), on RaceState
// (src/unk_020052cc.cpp). Close to Unk_020b104c (src/unk_020b0cb0.cpp): vf3 takes states 46 and 35, vf4 watches
// data_ov002_0212e598's unk_24A4 and counts unk_10 down from 100, then starts a fade (data_020ffc44) and goes to
// state 46 when the fade is over. vf8 counts its calls in unk_48 except the first after state 35. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_020ffc44.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

struct Unk_ov002_0212e598 {
    u8 unk_0000[0x24a4];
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
void func_ov002_0211b318(Unk_0212e5c0* p, u32 i);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_02115bac(Unk_ov002_0212e598* p);
void func_ov002_021201e0(Unk_027e0bb4* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
}

// ---- the unit ----

struct Unk_020b8ad0 : RaceState {
    s32 unk_48;
    u8 unk_4C;
    u8 unk_4D;
    u8 unk_4E;

    Unk_020b8ad0();
    virtual ~Unk_020b8ad0() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void restart(BOOL arg);
    virtual BOOL canRestart();
};

Unk_020b8ad0::Unk_020b8ad0() : RaceState(0x5a) {
    unk_48 = 0;
    unk_4C = 0;
}

void Unk_020b8ad0::enter(int arg) {
    unk_10 = 100;
    unk_23 = 1;
    unk_4D = 0;
    unk_4E = 0;
    func_ov002_0211b318(data_ov002_0212e5c0, 0);
    if (arg == 46) {
        restart(TRUE);
        func_ov002_0211b3b0(data_ov002_0212e5c0);
    } else if (arg == 35) {
        RaceState::enter(arg);
        unk_4C = 1;
        recordingManager->func_0209d79c(0, 0);
        u32 none = 0;  // REVISIT: a local 0 for the ROM's unsigned "> 0" (bls); a literal gives "!= 0"
        if (data_027e0bb4->unk_28 > none) {
            func_ov002_02120068(data_027e0bb4, 0)->vf4(0);
        }
    } else {
        recordingManager->func_0209d79c(0, 0);
    }
}

void Unk_020b8ad0::update(int arg) {
    if (unk_4E) {
        if (!data_020ffc44->unk_1D) {
            unk_4E = 0;
            func_ov002_0211b320(data_ov002_0212e5c0);
            stateMachine->setNextState(46);
        }
        return;
    }
    Unk_ov002_0212e598* p;
    Unk_027e0bb4* players;
    players = data_027e0bb4;
    p = data_ov002_0212e598;
    updateRace(p, arg);
    if (p->unk_24A4 == 1) {
        Unk_027e0bb4_Elem* e = func_ov002_02120068(players, 0);
        if (e->unk_D4->unk_16) {
            e->vf8();
            func_ov002_02115bac(p);
            func_ov002_021201e0(data_027e0bb4);
        }
        RaceState::update(arg);
        return;
    }
    if (p->unk_24A4 == 2 && data_020e54c0->vf4(8)) {
        unk_4E = 1;
        func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
        finished = 0;
        return;
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        if (!unk_4D) {
            Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
            e->vf6();
            e->vf10(race->unk_150);
            unk_4D = 1;
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
        }
        unk_23 = 0;
        unk_10 -= arg;
        if (unk_10 <= 0 && stateMachine->current == this) {
            unk_23 = 1;
            unk_4E = 1;
            func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
            finished = 0;
        }
    }
    RaceState::update(arg);
}

void Unk_020b8ad0::restart(BOOL arg) {
    RaceState::restart(arg);
    if (unk_4C) {
        unk_4C = 0;
    } else {
        unk_48++;
    }
}

BOOL Unk_020b8ad0::canRestart() {
    return unk_23;
}
