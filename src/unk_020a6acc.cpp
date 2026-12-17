// 0x020a6acc..0x020a6b5c (.text): one translation unit, ARM, no data.
//
// CameraTriggerPart (src/unk_020a6b1c.h). gaTrigger's file calls each of these once and none is inlined there, so they
// are another file's. The functions come in the reverse of their order here. The names' evidence is in the header.
#include "unk_020a6b1c.h"

#include <nitro/code32.h>

CameraTriggerPart::CameraTriggerPart(Unk_020a6154* base, const char* name, const MtxFx43* m) : trigger(base) {
    mode = 0;
    newFov = 0x41000;
    lerpDuration = FX32_ONE;
    trigger->func_020a6104(1);
}

void CameraTriggerPart::setCameraName(const Unk_020069b8_T<Unk_020f35fc>& id) {
    mode = 0;
    cameraName = id;
}

void CameraTriggerPart::setFovLerp(fx32 a, fx32 b) {
    mode = 8;
    newFov = a;
    lerpDuration = b;
}

void CameraTriggerPart::setMode(s32 kind) {
    mode = kind;
}

void CameraTriggerPart::onEnter(int i) {}

void CameraTriggerPart::onStay(int i) {}

void CameraTriggerPart::onLeave(int i) {}

void CameraTriggerPart::func_020a6ad8() {}

void CameraTriggerPart::func_020a6ad4(const MtxFx43* m) {}

void CameraTriggerPart::func_020a6ad0(const VecFx32* v) {}

void CameraTriggerPart::func_020a6acc(const MtxFx43* m) {}
