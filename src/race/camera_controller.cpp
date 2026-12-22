// 0x02097eb0..0x02098040 (.text), 0x020e1afc..0x020e1b30 (.data): one translation unit, ARM.
//
// The functions of CameraController (src/race/camera_controller.h), a camera. They come in the reverse of their order here, after
// the inline destructor and alwaysUpdates, which the vtable brings in. The names and their evidence are in the header.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/mi/memory.h>

#include "camera_controller.h"
#include "startup_globals.h"


#include <nitro/code32.h>

void CameraController::startFade(fx32 speed) {
    weightSpeed = speed;
    active = 1;
}

MtxFx43* CameraController::getMatrix() {
    return &matrix;
}

fx32 CameraController::getWeight() {
    return weight;
}

fx32 CameraController::getFov() {
    return fov;
}

void CameraController::setActive(BOOL on) {
    active = on;
    weightSpeed = 0;
    if (on) {
        weight = FX32_ONE;
    } else {
        weight = 0;
    }
}

void CameraController::reset() {
}

void CameraController::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    if (weightSpeed != 0) {
        weight += FX_Mul(frameTime, weightSpeed);
        if (weight <= 0) {
            weight = 0;
            weightSpeed = 0;
            active = 0;
        } else if (weight >= FX32_ONE) {
            weight = FX32_ONE;
            weightSpeed = 0;
        }
    }
    if (fovSteps > 0) {
        fov += fovStep;
        fovSteps--;
    }
}

u8 CameraController::isActive() {
    return active;
}

void CameraController::copyFrom(const CameraController* other) {
    MI_CpuCopyFast(&other->matrix, &matrix, sizeof(MtxFx43));
    position = other->position;
    unk_20 = other->unk_20;
    unk_24 = other->unk_24;
    unk_28 = other->unk_28;
    fov = other->fov;
}


#include <nitro/codereset.h>
