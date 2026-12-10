// 0x02098040..0x02098398 (.text), 0x020e1b30..0x020e1b6c (.data): one translation unit, ARM.
//
// Unk_020e1b34, a camera (src/unk_02097eb0.h) that follows a point on a spring: 450 per unit of distance, 20 of
// damping, the speed in unk_68 and the place in unk_74. Its constructor is inline: Unk_027e0bac's constructor
// (0x0211df14, overlay 2) has it, the only code but the destructors that stores the vtable. The functions come in the
// reverse of their order here, after the destructors.
// It is a unit of its own: its vf5 and vf6 call Unk_020e1afc's instead of inlining them, which one unit with both
// classes does. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

#include "unk_02097eb0.h"

extern fx32 data_020f3638;
extern "C" void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);

#include <nitro/code32.h>

// The game's vector (src/unk_020a58ac.h, src/unk_020567e0.cpp have the same class). Its user copy constructor is what
// gives vf7 the ROM's code: the copy of the speed is read first and kept as three 64-bit values on the stack.
// REVISIT: operator- and operator* are guessed (neither of the other units has them): built by the constructor, whose
// arguments are evaluated z, y, x, they give vf7's order of operations.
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

struct Unk_020e1b34 : Unk_020e1afc {
    Unk_020738a0_Vec unk_68;  // speed
    Unk_020738a0_Vec unk_74;  // place

    virtual ~Unk_020e1b34() {}
    virtual void vf5(BOOL on);
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

void Unk_020e1b34::vf6() {
    Unk_020e1afc::vf6();
    unk_68.x = 0;
    unk_68.y = 0;
    unk_68.z = 0;
}

void Unk_020e1b34::vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    Unk_020e1afc::vf7(target, vel, 0);
    Unk_020738a0_Vec damping(unk_68);
    Unk_020738a0_Vec force = (target->unk_24 - unk_74) * FX32_CONST(450);
    damping *= FX32_CONST(20);
    force -= damping;
    force *= data_020f3638;
    unk_68 += force;
    unk_74 += unk_68 * data_020f3638;
    Unk_020738a0_Vec up(0, FX32_ONE, 0);
    func_01ff9748(&unk_38, &unk_14, &unk_74, &up);
}

void Unk_020e1b34::vf5(BOOL on) {
    Unk_020e1afc::vf5(on);
}

int Unk_020e1b34::vf11() {
    return 0;
}

#include <nitro/codereset.h>
