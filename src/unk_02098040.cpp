// 0x02098040..0x02098398 (.text), 0x020e1b30..0x020e1b6c (.data): one translation unit, ARM.
//
// SpringCamera, a camera (src/unk_02097eb0.h) that follows a point on a spring: 450 per unit of distance, 20 of
// damping, the speed in velocity and the place in lookAt. Its constructor is inline: CameraManager's constructor
// (0x0211df14, overlay 2) has it, the only code but the destructors that stores the vtable. The functions come in the
// reverse of their order here, after the destructors.
// It is a unit of its own: its setActive and reset call CameraController's instead of inlining them, which one unit with both
// classes does. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "unk_02097eb0.h"

extern fx32 frameTime;
extern "C" void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);

#include <nitro/code32.h>

// FxVec3 (src/unk_020567e0.h). Its user copy constructor is what gives update the ROM's code: the copy of the speed is
// read first and kept as three 64-bit values on the stack.
#include "unk_020567e0.h"
#include "unk_020567e0_impl.h"

inline FxVec3 operator-(const VecFx32& a, const VecFx32& b) {
    return FxVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// EVIDENCE: the camera of kind 11: update looks from position (the base's) at lookAt, which follows the car's
//   position on a spring (force 450 per unit of distance, damping 20 times velocity, integrated by the frame's time).
//   Was Unk_020e1b34.
//   NOTE: not executed in any recording: in session 20261217-125958 (editor, Stadium/Sunrise) CameraManager made it
//   (f4929) but TrackEditor::enter switched to kind 5 (StaticCamera::reset, f5047); no SpringCamera method ran. No
//   cameraManagerSwitchTo/FadeTo call in src passes 11 as a constant; who switches to it is not known.
struct SpringCamera : CameraController {
    FxVec3 velocity;  // EVIDENCE: the spring point's speed (damped, integrated into lookAt). Was unk_68.
    FxVec3 lookAt;  // EVIDENCE: the spring point, mtxLookAt's look-at argument. Was unk_74.

    virtual ~SpringCamera() {}
    virtual void setActive(BOOL on);
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

void SpringCamera::reset() {
    CameraController::reset();
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
}

void SpringCamera::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    CameraController::update(target, vel, 0);
    FxVec3 damping(velocity);
    FxVec3 force = (target->position - lookAt) * FX32_CONST(450);
    damping *= FX32_CONST(20);
    force -= damping;
    force *= frameTime;
    velocity += force;
    lookAt += velocity * frameTime;
    FxVec3 up(0, FX32_ONE, 0);
    mtxLookAt(&matrix, &position, &lookAt, &up);
}

void SpringCamera::setActive(BOOL on) {
    CameraController::setActive(on);
}

int SpringCamera::vf11() {
    return 0;
}

#include <nitro/codereset.h>
