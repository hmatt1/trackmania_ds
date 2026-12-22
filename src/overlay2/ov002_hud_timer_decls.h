// The HUD timer's C functions (hudTimer*, src/overlay2/ov002_hud_timer.cpp). Light: the classes are only named here
// (src/overlay2/ov002_hud_timer.h has HudTimer, and includes this file).
#ifndef OV002_HUD_TIMER_DECLS_H
#define OV002_HUD_TIMER_DECLS_H

#include <nitro/types.h>

struct HudTimer;
struct FxVec2;

extern "C" {
void hudTimerStop(HudTimer* self);
void hudTimerStart(HudTimer* self);
void hudTimerSetCountDown(HudTimer* self);
void hudTimerSetCountUp(HudTimer* self);
void hudTimerClearBlinkAndHold(HudTimer* self);
void hudTimerBlink(HudTimer* self, int blinkFrames);
void hudTimerResetCells(HudTimer* self);
void hudTimerResetCellsFor(HudTimer* self, int cellResetFrames);
// the size of the timer's digits (small: the small font)
FxVec2 hudTimerGetSize(int small);
void hudTimerReset(HudTimer* self);
}

#endif
