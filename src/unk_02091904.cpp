// 0x02091904..0x02091b64 (.text), 0x020ffc44..0x020ffc4c (.bss, data_020ffc44, data_020ffc48): one translation
// unit, Thumb.
//
// Unk_020ffc44 (src/unk_020ffc44.h), the screens' brightness fade. The functions come in the reverse of their order
// here.
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_020ffc44.h"

Unk_020ffc44* data_020ffc44;

// Rumble's interface: points to the static object src/unk_020771d0.cpp's __sinit builds (data_020fc0cc).
// REVISIT: owner picked, not shown: nothing in this file uses it; the link order allows only this unit (after
// data_020ffc44) or src/unk_02091b64.cpp (before its 0x020ffc4c), and neither refers to it.
struct Unk_020e061c_I;
extern "C" {
Unk_020e061c_I* data_020ffc48;
}

Unk_020ffc44::Unk_020ffc44() {
    unk_00 = 0x3f;
    unk_01 = 0x3f;
    unk_04 = 0xf6;
    unk_08 = 0x1000;
    unk_0C = 0;
    unk_10 = 0xf6;
    unk_14 = 0x1000;
    unk_18 = 0;
    unk_1C = 0;
    GraphicsManagerBase* g = graphicsManager;
    g->vf46(0x3f, unk_08, FALSE);
    g->vf46(0x3f, unk_14, TRUE);
}

extern "C" {

// Moves the brightness of each screen by its step towards its target and sets it.
void func_02091a74(Unk_020ffc44* p) {
    if (p->unk_1D) {
        p->unk_08 += p->unk_04;
        if (p->unk_04 > 0) {
            if (p->unk_08 > p->unk_0C) {
                p->unk_08 = p->unk_0C;
            }
        } else {
            if (p->unk_08 < p->unk_0C) {
                p->unk_08 = p->unk_0C;
            }
        }
        p->unk_14 += p->unk_10;
        if (p->unk_10 > 0) {
            if (p->unk_14 > p->unk_18) {
                p->unk_14 = p->unk_18;
            }
        } else {
            if (p->unk_14 < p->unk_18) {
                p->unk_14 = p->unk_18;
            }
        }
        if (!p->unk_1C) {
            GraphicsManagerBase* g = graphicsManager;
            if (p->unk_00) {
                g->vf46(p->unk_00, p->unk_08, FALSE);
            }
            if (p->unk_01) {
                g->vf46(p->unk_01, p->unk_14, TRUE);
            }
        }
    }
    p->unk_1D = p->unk_08 != p->unk_0C || p->unk_14 != p->unk_18;
}

// Fades both screens to 0, 0x1000 and -0x0fff, and both to one target.
void func_02091a58(Unk_020ffc44* p, u8 mainPlanes, u8 subPlanes, s32 step) {
    func_02091954(p, 0, 0, mainPlanes, subPlanes, step, step);
}

void func_02091a38(Unk_020ffc44* p, u8 mainPlanes, u8 subPlanes, s32 step) {
    func_02091954(p, -0xfff, -0xfff, mainPlanes, subPlanes, step, step);
}

void func_02091a18(Unk_020ffc44* p, u8 mainPlanes, u8 subPlanes, s32 step) {
    func_02091954(p, 0x1000, 0x1000, mainPlanes, subPlanes, step, step);
}

void func_020919fc(Unk_020ffc44* p, s32 target, u8 mainPlanes, u8 subPlanes, s32 step) {
    func_02091954(p, target, target, mainPlanes, subPlanes, step, step);
}

// Starts a fade of each screen to its target; the step's sign is taken from the direction.
void func_02091954(Unk_020ffc44* p, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes, s32 mainStep, s32 subStep) {
    if (p->unk_08 != main || p->unk_00 != mainPlanes) {
        p->unk_0C = main;
        p->unk_00 = mainPlanes;
        p->unk_04 = mainStep;
        if (p->unk_0C < p->unk_08) {
            p->unk_04 *= -1;
        }
        p->unk_1D = 1;
    } else {
        p->unk_0C = main;
        p->unk_04 = mainStep;
        if (p->unk_0C < p->unk_08) {
            p->unk_04 *= -1;
        }
    }
    if (p->unk_14 != sub || p->unk_01 != subPlanes) {
        p->unk_18 = sub;
        p->unk_01 = subPlanes;
        p->unk_10 = subStep;
        if (p->unk_18 < p->unk_14) {
            p->unk_10 *= -1;
        }
        p->unk_1D = 1;
    } else {
        p->unk_18 = sub;
        p->unk_10 = subStep;
        if (p->unk_18 < p->unk_14) {
            p->unk_10 *= -1;
        }
    }
}

// Sets the brightness of each screen at once.
void func_02091904(Unk_020ffc44* p, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes) {
    p->unk_00 = mainPlanes;
    p->unk_01 = subPlanes;
    p->unk_04 = 0;
    p->unk_10 = 0;
    p->unk_08 = main;
    p->unk_14 = sub;
    p->unk_0C = main;
    p->unk_18 = sub;
    p->unk_1D = 0;
    GraphicsManagerBase* g = graphicsManager;
    g->vf46(mainPlanes, main, FALSE);
    g->vf46(subPlanes, sub, TRUE);
}

}  // extern "C"
