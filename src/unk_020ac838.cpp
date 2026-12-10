// 0x020ac838..0x020aca90 (.text), 0x020e2b7c..0x020e2bb4 (.data, the vtable): one translation unit, ARM.
//
// Unk_020e2b7c, the camera of kind 4 (src/unk_02097eb0.h; overlay 2's Unk_027e0bac makes it, with the constructor
// inlined, at ov002 0x0211e00a). vf5(TRUE) takes the matrix of the first layer's camera and, after a delay of
// 0x19a (unk_98, counted down by the frame's time), moves it back along its z row by unk_9C, which grows by unk_A8
// each frame until it passes unk_A0 and then shrinks by unk_A4 back to 0. vf7 copies the result to the base's matrix.
// The functions come in the reverse of their order here, after the destructor's copies. Names are placeholders.
#include <nitro.h>

#include "unk_02097eb0.h"
#include "unk_0203df5c.h"

extern fx32 data_020f3638;

#include <nitro/code32.h>

// The game's vector (src/unk_020a58ac.h and src/unk_02098040.cpp have the same class).
// REVISIT: operator* is guessed: built by the constructor, whose arguments are evaluated z, y, x, it gives vf7's
// order of operations.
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
    Unk_020738a0_Vec& operator-=(const Unk_020738a0_Vec& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    Unk_020738a0_Vec operator*(fx32 s) const {
        return Unk_020738a0_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

// A matrix as four rows (src/unk_020a58ac.h's Unk_020a58ac_Mtx).
struct Unk_020e2b7c_Mtx {
    Unk_020738a0_Vec row0;
    Unk_020738a0_Vec row1;
    Unk_020738a0_Vec row2;
    Unk_020738a0_Vec row3;
};

struct Unk_020e2b7c : Unk_020e1afc {
    Unk_020e2b7c_Mtx unk_68;
    s32 unk_98;  // the delay
    fx32 unk_9C;
    fx32 unk_A0;
    fx32 unk_A4;
    fx32 unk_A8;
    u8 unk_AC;  // set while unk_9C grows

    virtual ~Unk_020e2b7c() {}
    virtual void vf5(BOOL on);
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

void Unk_020e2b7c::vf6() {
    Unk_020e1afc::vf6();
    MTX_Identity43((MtxFx43*)&unk_68);
    unk_98 = 0;
    unk_9C = 0;
    unk_A4 = 0;
    unk_A8 = 0;
    unk_A0 = 0;
    unk_AC = 1;
}

void Unk_020e2b7c::vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    Unk_020e1afc::vf7(target, vel, 0);
    if (unk_98 > 0) {
        unk_98 -= data_020f3638;
    } else {
        unk_68.row3 -= unk_68.row2 * unk_9C;
        if (unk_AC) {
            unk_9C += unk_A8;
        } else {
            unk_9C -= unk_A4;
        }
        if (unk_9C > unk_A0) {
            unk_AC = 0;
        }
        if (unk_9C < 0) {
            unk_9C = 0;
        }
    }
    MI_CpuCopyFast(&unk_68, &unk_38, sizeof(MtxFx43));
}

void Unk_020e2b7c::vf5(BOOL on) {
    if (on) {
        unk_98 = 0x19a;
        unk_9C = 0;
        unk_A0 = 0x148;
        unk_A4 = 4;
        unk_A8 = 0x14;
        unk_AC = 1;
        MI_CpuCopyFast(&data_020f35e0->func_0203dc64(0)->unk_28->unk_28, &unk_68, sizeof(MtxFx43));
    }
    Unk_020e1afc::vf5(on);
}

int Unk_020e2b7c::vf11() {
    return 0;
}

#include <nitro/codereset.h>
