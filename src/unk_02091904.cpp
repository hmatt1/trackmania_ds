// 0x02091904..0x02091b64 (.text), 0x020ffc44..0x020ffc4c (.bss, brightnessFade, heapControl): one translation
// unit, Thumb.
//
// BrightnessFade (src/unk_020ffc44.h), the screens' brightness fade. The functions come in the reverse of their order
// here.
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_020ffc44.h"

// EVIDENCE: the one BrightnessFade (NitroMain creates it). Was data_020ffc44.
BrightnessFade* brightnessFade;

// HeapControl's interface (earlier read as Rumble's; its only non-empty slot trims the heap): points to the static object src/unk_020771d0.cpp's __sinit builds (heapControlObject).
// REVISIT: owner picked, not shown: nothing in this file uses it; the link order allows only this unit (after
// brightnessFade) or src/unk_02091b64.cpp (before its 0x020ffc4c), and neither refers to it.
struct HeapControlView;
extern "C" {
HeapControlView* heapControl;
}

BrightnessFade::BrightnessFade() {
    mainPlanes = 0x3f;
    subPlanes = 0x3f;
    mainStep = 0xf6;
    mainBrightness = 0x1000;
    mainTarget = 0;
    subStep = 0xf6;
    subBrightness = 0x1000;
    subTarget = 0;
    unk_1C = 0;
    GraphicsManagerBase* g = graphicsManager;
    g->setBrightness(0x3f, mainBrightness, FALSE);
    g->setBrightness(0x3f, subBrightness, TRUE);
}

extern "C" {

// Moves the brightness of each screen by its step towards its target and sets it.
// EVIDENCE: as above; the state machine calls it once a frame (src/unk_0204288c.cpp). Was func_02091a74.
void brightnessFadeUpdate(BrightnessFade* p) {
    if (p->fading) {
        p->mainBrightness += p->mainStep;
        if (p->mainStep > 0) {
            if (p->mainBrightness > p->mainTarget) {
                p->mainBrightness = p->mainTarget;
            }
        } else {
            if (p->mainBrightness < p->mainTarget) {
                p->mainBrightness = p->mainTarget;
            }
        }
        p->subBrightness += p->subStep;
        if (p->subStep > 0) {
            if (p->subBrightness > p->subTarget) {
                p->subBrightness = p->subTarget;
            }
        } else {
            if (p->subBrightness < p->subTarget) {
                p->subBrightness = p->subTarget;
            }
        }
        if (!p->unk_1C) {
            GraphicsManagerBase* g = graphicsManager;
            if (p->mainPlanes) {
                g->setBrightness(p->mainPlanes, p->mainBrightness, FALSE);
            }
            if (p->subPlanes) {
                g->setBrightness(p->subPlanes, p->subBrightness, TRUE);
            }
        }
    }
    p->fading = p->mainBrightness != p->mainTarget || p->subBrightness != p->subTarget;
}

// Fades both screens to 0, 0x1000 and -0x0fff, and both to one target.
// EVIDENCE: starts a fade of both screens to brightness 0 (no change). Was func_02091a58.
void brightnessFadeToNormal(BrightnessFade* p, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(p, 0, 0, mainPlanes, subPlanes, step, step);
}

// EVIDENCE: starts a fade of both screens to -0x0fff (G2_SetBlendBrightness -15: darker). Was func_02091a38.
void brightnessFadeToBlack(BrightnessFade* p, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(p, -0xfff, -0xfff, mainPlanes, subPlanes, step, step);
}

// EVIDENCE: starts a fade of both screens to 0x1000 (G2_SetBlendBrightness 16: white); the screens call it
//   before they switch state. Was func_02091a18.
void brightnessFadeToWhite(BrightnessFade* p, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(p, 0x1000, 0x1000, mainPlanes, subPlanes, step, step);
}

// EVIDENCE: starts a fade of both screens to target. Was func_020919fc.
void brightnessFadeTo(BrightnessFade* p, s32 target, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(p, target, target, mainPlanes, subPlanes, step, step);
}

// Starts a fade of each screen to its target; the step's sign is taken from the direction.
// EVIDENCE: as above. Was func_02091954.
void brightnessFadeStart(BrightnessFade* p, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes, s32 mainStep, s32 subStep) {
    if (p->mainBrightness != main || p->mainPlanes != mainPlanes) {
        p->mainTarget = main;
        p->mainPlanes = mainPlanes;
        p->mainStep = mainStep;
        if (p->mainTarget < p->mainBrightness) {
            p->mainStep *= -1;
        }
        p->fading = 1;
    } else {
        p->mainTarget = main;
        p->mainStep = mainStep;
        if (p->mainTarget < p->mainBrightness) {
            p->mainStep *= -1;
        }
    }
    if (p->subBrightness != sub || p->subPlanes != subPlanes) {
        p->subTarget = sub;
        p->subPlanes = subPlanes;
        p->subStep = subStep;
        if (p->subTarget < p->subBrightness) {
            p->subStep *= -1;
        }
        p->fading = 1;
    } else {
        p->subTarget = sub;
        p->subStep = subStep;
        if (p->subTarget < p->subBrightness) {
            p->subStep *= -1;
        }
    }
}

// Sets the brightness of each screen at once.
// EVIDENCE: as above. Was func_02091904.
void brightnessFadeSet(BrightnessFade* p, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes) {
    p->mainPlanes = mainPlanes;
    p->subPlanes = subPlanes;
    p->mainStep = 0;
    p->subStep = 0;
    p->mainBrightness = main;
    p->subBrightness = sub;
    p->mainTarget = main;
    p->subTarget = sub;
    p->fading = 0;
    GraphicsManagerBase* g = graphicsManager;
    g->setBrightness(mainPlanes, main, FALSE);
    g->setBrightness(subPlanes, sub, TRUE);
}

}  // extern "C"
