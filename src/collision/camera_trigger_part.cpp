// 0x020a6acc..0x020a6b5c (.text): one translation unit, ARM, no data.
//
// CameraTriggerPart (src/collision/camera_trigger_part.h). gaTrigger's file calls each of these once and none is inlined there, so they
// are another file's. The functions come in the reverse of their order here. The names' evidence is in the header.
#include "camera_trigger_part.h"

#include <nitro/code32.h>

CameraTriggerPart::CameraTriggerPart(Trigger* base, const char* name, const MtxFx43* matrix) : trigger(base) {
    mode = 0;
    newFov = 0x41000;
    lerpDuration = FX32_ONE;
    trigger->setCameraTrigger(1);
}

void CameraTriggerPart::setCameraName(const NameId<CameraNames>& id) {
    mode = 0;
    cameraName = id;
}

void CameraTriggerPart::setFovLerp(fx32 newFov_, fx32 lerpDuration_) {
    mode = 8;
    newFov = newFov_;
    lerpDuration = lerpDuration_;
}

void CameraTriggerPart::setMode(s32 kind) {
    mode = kind;
}

void CameraTriggerPart::onEnter(int playerIndex) {}

void CameraTriggerPart::onStay(int playerIndex) {}

void CameraTriggerPart::onLeave(int playerIndex) {}

void CameraTriggerPart::update() {}

void CameraTriggerPart::reset(const MtxFx43* matrix) {}

void CameraTriggerPart::setPosition(const VecFx32* position) {}

void CameraTriggerPart::setMatrix(const MtxFx43* matrix) {}
