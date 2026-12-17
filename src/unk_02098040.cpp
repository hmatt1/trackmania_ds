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

extern fx32 data_020f3638;
extern "C" void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);

#include <nitro/code32.h>

// The game's vector (src/unk_020a58ac.h, src/unk_020567e0.cpp have the same class). Its user copy constructor is what
// gives update the ROM's code: the copy of the speed is read first and kept as three 64-bit values on the stack.
// REVISIT: operator- and operator* are guessed (neither of the other units has them): built by the constructor, whose
// arguments are evaluated z, y, x, they give update's order of operations.
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Unk_020738a0_Vec& operator+=(const Unk_020738a0_Vec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Unk_020738a0_Vec& operator-=(const Unk_020738a0_Vec& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    Unk_020738a0_Vec& operator*=(fx32 s) {
        x = FX_MulInline(x, s);
        y = FX_MulInline(y, s);
        z = FX_MulInline(z, s);
        return *this;
    }
    Unk_020738a0_Vec operator*(fx32 s) const {
        return Unk_020738a0_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

inline Unk_020738a0_Vec operator-(const VecFx32& a, const VecFx32& b) {
    return Unk_020738a0_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// EVIDENCE: the camera of kind 11: update looks from position (the base's) at lookAt, which follows the car's
//   position on a spring (force 450 per unit of distance, damping 20 times velocity, integrated by the frame's time).
//   Was Unk_020e1b34.
struct SpringCamera : CameraController {
    Unk_020738a0_Vec velocity;  // EVIDENCE: the spring point's speed (damped, integrated into lookAt). Was unk_68.
    Unk_020738a0_Vec lookAt;  // EVIDENCE: the spring point, func_01ff9748's look-at argument. Was unk_74.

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
    Unk_020738a0_Vec damping(velocity);
    Unk_020738a0_Vec force = (target->position - lookAt) * FX32_CONST(450);
    damping *= FX32_CONST(20);
    force -= damping;
    force *= data_020f3638;
    velocity += force;
    lookAt += velocity * data_020f3638;
    Unk_020738a0_Vec up(0, FX32_ONE, 0);
    func_01ff9748(&matrix, &position, &lookAt, &up);
}

void SpringCamera::setActive(BOOL on) {
    CameraController::setActive(on);
}

int SpringCamera::vf11() {
    return 0;
}

#include <nitro/codereset.h>
