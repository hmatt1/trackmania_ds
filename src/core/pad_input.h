// The pad input's global and C functions (padInput*, src/core/pad_input.cpp), and the eight empty functions before them in
// that object. Light: the classes are only named here.
#ifndef PAD_INPUT_H
#define PAD_INPUT_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct PadInput;
struct PlaneTriggerPart;
struct Trigger;

extern "C" {
// the one PadInput (src/core/in_game_mode.cpp makes and deletes it), in DTCM
extern PadInput* padInput;

void padInputSetKeys(PadInput* self, int keyScheme, int swapHands);
void padInputUpdate(PadInput* self);
void padInputReset(PadInput* self);

// Empty; called only from overlay 2's plane trigger (src/overlay2/ov002_track_object_setup.cpp's PlaneTriggerPart), whose
// calls give the parameters (the bodies do not read them). REVISIT: what they were for.
void func_020a7318(PlaneTriggerPart* p, const MtxFx43* m);
void func_020a731c(PlaneTriggerPart* p, const VecFx32* v);
void func_020a7320(PlaneTriggerPart* p, const MtxFx43* m);
void func_020a7324(PlaneTriggerPart* p);
void func_020a7328(PlaneTriggerPart* p, int i);
void func_020a732c(PlaneTriggerPart* p, int i);
void func_020a7330(PlaneTriggerPart* p, int i);
void func_020a7334(PlaneTriggerPart* p, Trigger* base, const char* name, const MtxFx43* m);
}

#endif
