// 0x02091904..0x02091b64 (.text), 0x020ffc44..0x020ffc4c (.bss, brightnessFade, heapControl): one translation
// unit, Thumb.
//
// BrightnessFade (src/graphics/brightness_fade.h), the screens' brightness fade. The functions come in the reverse of their order
// here.
#include <nitro.h>

#include "graphics_manager.h"
#include "brightness_fade.h"

// EVIDENCE: the one BrightnessFade (NitroMain creates it). Was data_020ffc44.
BrightnessFade* brightnessFade;

// HeapControl's interface (earlier read as Rumble's; its only non-empty slot trims the heap): points to the static object src/core/game_allocator.cpp's __sinit builds (heapControlObject).
// REVISIT: owner picked, not shown: nothing in this file uses it; the link order allows only this unit (after
// brightnessFade) or src/core/rumble_pak.cpp (before its 0x020ffc4c; all its words are 4 bytes, so the size sort allows
// it), and neither refers to it. Both link to the same bytes: only the original's source or map would decide.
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
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->setBrightness(0x3f, mainBrightness, FALSE);
    graphicsManager_->setBrightness(0x3f, subBrightness, TRUE);
}

extern "C" {

// Moves the brightness of each screen by its step towards its target and sets it.
// EVIDENCE: as above; the state machine calls it once a frame (src/core/state_machine.cpp). Was func_02091a74.
void brightnessFadeUpdate(BrightnessFade* self) {
    if (self->fading) {
        self->mainBrightness += self->mainStep;
        if (self->mainStep > 0) {
            if (self->mainBrightness > self->mainTarget) {
                self->mainBrightness = self->mainTarget;
            }
        } else {
            if (self->mainBrightness < self->mainTarget) {
                self->mainBrightness = self->mainTarget;
            }
        }
        self->subBrightness += self->subStep;
        if (self->subStep > 0) {
            if (self->subBrightness > self->subTarget) {
                self->subBrightness = self->subTarget;
            }
        } else {
            if (self->subBrightness < self->subTarget) {
                self->subBrightness = self->subTarget;
            }
        }
        if (!self->unk_1C) {
            GraphicsManagerBase* graphicsManager_ = graphicsManager;
            if (self->mainPlanes) {
                graphicsManager_->setBrightness(self->mainPlanes, self->mainBrightness, FALSE);
            }
            if (self->subPlanes) {
                graphicsManager_->setBrightness(self->subPlanes, self->subBrightness, TRUE);
            }
        }
    }
    self->fading = self->mainBrightness != self->mainTarget || self->subBrightness != self->subTarget;
}

// Fades both screens to 0, 0x1000 and -0x0fff, and both to one target.
// EVIDENCE: starts a fade of both screens to brightness 0 (no change). Was func_02091a58.
void brightnessFadeToNormal(BrightnessFade* self, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(self, 0, 0, mainPlanes, subPlanes, step, step);
}

// EVIDENCE: starts a fade of both screens to -0x0fff (G2_SetBlendBrightness -15: darker). Was func_02091a38.
void brightnessFadeToBlack(BrightnessFade* self, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(self, -0xfff, -0xfff, mainPlanes, subPlanes, step, step);
}

// EVIDENCE: starts a fade of both screens to 0x1000 (G2_SetBlendBrightness 16: white); the screens call it
//   before they switch state. Was func_02091a18.
void brightnessFadeToWhite(BrightnessFade* self, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(self, 0x1000, 0x1000, mainPlanes, subPlanes, step, step);
}

// EVIDENCE: starts a fade of both screens to target. Was func_020919fc.
void brightnessFadeTo(BrightnessFade* self, s32 target, u8 mainPlanes, u8 subPlanes, s32 step) {
    brightnessFadeStart(self, target, target, mainPlanes, subPlanes, step, step);
}

// Starts a fade of each screen to its target; the step's sign is taken from the direction.
// EVIDENCE: as above. Was func_02091954.
void brightnessFadeStart(BrightnessFade* self, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes, s32 mainStep, s32 subStep) {
    if (self->mainBrightness != main || self->mainPlanes != mainPlanes) {
        self->mainTarget = main;
        self->mainPlanes = mainPlanes;
        self->mainStep = mainStep;
        if (self->mainTarget < self->mainBrightness) {
            self->mainStep *= -1;
        }
        self->fading = 1;
    } else {
        self->mainTarget = main;
        self->mainStep = mainStep;
        if (self->mainTarget < self->mainBrightness) {
            self->mainStep *= -1;
        }
    }
    if (self->subBrightness != sub || self->subPlanes != subPlanes) {
        self->subTarget = sub;
        self->subPlanes = subPlanes;
        self->subStep = subStep;
        if (self->subTarget < self->subBrightness) {
            self->subStep *= -1;
        }
        self->fading = 1;
    } else {
        self->subTarget = sub;
        self->subStep = subStep;
        if (self->subTarget < self->subBrightness) {
            self->subStep *= -1;
        }
    }
}

// Sets the brightness of each screen at once.
// EVIDENCE: as above. Was func_02091904.
void brightnessFadeSet(BrightnessFade* self, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes) {
    self->mainPlanes = mainPlanes;
    self->subPlanes = subPlanes;
    self->mainStep = 0;
    self->subStep = 0;
    self->mainBrightness = main;
    self->subBrightness = sub;
    self->mainTarget = main;
    self->subTarget = sub;
    self->fading = 0;
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->setBrightness(mainPlanes, main, FALSE);
    graphicsManager_->setBrightness(subPlanes, sub, TRUE);
}

}  // extern "C"
