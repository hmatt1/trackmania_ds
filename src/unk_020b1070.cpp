// 0x020b1070..0x020b1454 (.text), 0x020e2ec0..0x020e2f00 (.data): one translation unit, ARM.
//
// Unk_020b1410, on overlay 2's Unk_ov002_0212426c (src/unk_ov002_0212426c.h): one of the two kinds of the puzzle
// editor's unk_54 (0x0209c474 creates it). vf4 counts unk_10 down like Unk_020b104c's (src/unk_020b0cb0.cpp) and
// fades the screens out (unk_5B) before going to state 0x2c; vf5 deletes two of overlay 2's singletons. The first
// two functions are the base's empty inline vf3 and vf7. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_020ffc44.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// Included in ARM mode: the ROM's copies of the base's inline vf3 and vf7 are this file's (ARM).
#include "unk_ov002_0212426c.h"

// ---- what the unit uses from elsewhere ----

// Overlay 2's object at data_ov002_0212e598; only what this file reads.
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x24a4];
    s32 unk_24A4;
};

// src/unk_0209d598.cpp.
struct RecordingManager {
    void func_0209d79c(int a, int b);
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// Overlay 2's grid of pieces (0x02126548 is its destructor) and the object at data_ov002_0212e240 (0x02106604).
struct Unk_ov002_0212e674 {
    ~Unk_ov002_0212e674();
};

struct Unk_ov002_0212e240 {
    ~Unk_ov002_0212e240();
};

extern "C" {
extern RecordingManager* recordingManager;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_ov002_0212e240* data_ov002_0212e240;
extern void* cameraManager;

void updateRace(Unk_ov002_0212e598* p, int arg);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
void func_ov002_02116eb4(Unk_ov002_02119484* p, int a);
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// ---- the unit ----

struct Unk_020b1410 : Unk_ov002_0212426c {
    u8 unk_5A;
    u8 unk_5B;

    Unk_020b1410();
    virtual ~Unk_020b1410();
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void restart(BOOL arg);
    virtual void onFinishLine(int arg);
    virtual void onCheckpoint(int index, int arg);
    virtual void vf13();
};

Unk_020b1410::Unk_020b1410() {
    Unk_0212e5c0* race = data_ov002_0212e5c0;
    func_ov002_0211b50c(race);
    func_ov002_0211b320(race);
}

Unk_020b1410::~Unk_020b1410() {
}

void Unk_020b1410::restart(BOOL arg) {
    RaceState::restart(arg);
}

void Unk_020b1410::vf13() {
    unk_10 = 100;
    unk_46 = 0;
    unk_5A = 0;
    unk_5B = 0;
    countdownRunning = 1;
    finished = 0;
    unk_59 = 0;
    Unk_ov002_0212426c::vf13();
    if (data_ov002_0212e598->unk_24A4 == 0) {
        recordingManager->func_0209d79c(0, 0);
    }
}

void Unk_020b1410::leave(int arg) {
    delete data_ov002_0212e674;
    data_ov002_0212e674 = 0;
    delete data_ov002_0212e240;
    data_ov002_0212e240 = 0;
}

void Unk_020b1410::update(int arg) {
    if (unk_5B) {
        if (!data_020ffc44->unk_1D) {
            unk_5B = 0;
            Unk_0212e5c0* race = data_ov002_0212e5c0;
            func_ov002_0211b50c(race);
            func_ov002_0211b320(race);
            stateMachine->setNextState(0x2c);
        }
        return;
    }
    if (data_ov002_0212e598->unk_24A4 == 1) {
        return;
    }
    if (data_ov002_0212e598->unk_24A4 == 2 && data_020e54c0->vf4(8)) {
        unk_5B = 1;
        func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
        finished = 0;
        return;
    }
    if (countdownRunning) {
        updateCountdown();
    }
    if (finished) {
        Unk_0212e5c0* race = data_ov002_0212e5c0;
        if (!unk_5A) {
            Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
            e->vf6();
            e->vf10(race->unk_150);
            unk_5A = 1;
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
            func_ov002_02116eb4(Unk_ov002_02119484_getInstance(), 0x1e);
        }
        unk_23 = 0;
        unk_10 -= arg;
        if (unk_10 <= 0 && stateMachine->current->index == 0x56) {
            unk_5B = 1;
            func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
            finished = 0;
        }
    }
    RaceState::update(arg);
    updateRace(data_ov002_0212e598, arg);
}

void Unk_020b1410::onCheckpoint(int index, int arg) {
    RaceState::onCheckpoint(index, arg);
}

void Unk_020b1410::onFinishLine(int arg) {
    RaceState::onFinishLine(arg);
}
