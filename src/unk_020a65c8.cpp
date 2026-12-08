// 0x020a65c8..0x020a6acc (.text), 0x020e1f8c..0x020e1f98 (.data): one translation unit, ARM.
//
// Unk_020a6a88 (vtable 0x020e1f8c, one slot), made from a matrix (func_020a674c): its fourth row (unk_08), its third
// row normalised (unk_14, (0, 0, FX32_ONE) when it is zero), the plane through unk_08 with that normal (unk_20, minus
// the dot product), the length of half its first two rows (unk_04), what func_02056f64 makes of the matrix (unk_24)
// and eight sides of the plane (unk_54: -0xfff, 0 or FX32_ONE). func_020a68d4 records on which side a point is and,
// when that changed and the point is within unk_04 of unk_08, tells whether the point taken through unk_24 lies
// within FX32_CONST(0.55) on x and y. The slot hands four corners of a square through a matrix to data_020f5728.
// The functions come in the reverse of their order here. Names are placeholders.
#include <nitro.h>

#include "unk_020f5728.h"

extern "C" BOOL func_02056f64(MtxFx43* m);

struct Unk_020a6a88 {
    fx32 unk_04;
    VecFx32 unk_08;
    VecFx32 unk_14;
    fx32 unk_20;
    MtxFx43 unk_24;
    fx32 unk_54[8];

    Unk_020a6a88(const MtxFx43* m);
    virtual void vf0(const MtxFx43* m);
    void func_020a674c(const MtxFx43* m);
    void func_020a68b4(const VecFx32* v);
    void func_020a68d0();
    BOOL func_020a68d4(const VecFx32* v, int i);
    void func_020a6a18(int i, const VecFx32* v);
};

#include <nitro/code32.h>

Unk_020a6a88::Unk_020a6a88(const MtxFx43* m) {
    unk_04 = 0;
    func_020a674c(m);
    for (int i = 0; i < 8; i++) {
        unk_54[i] = 0;
    }
}

void Unk_020a6a88::func_020a6a18(int i, const VecFx32* v) {
    fx32 d = unk_20 + (fx32)(((fx64)unk_14.x * v->x + (fx64)unk_14.y * v->y + (fx64)unk_14.z * v->z + 0x800) >>
                             FX32_SHIFT);
    fx32 s = 0;
    if (d < 0) {
        s = -0xfff;
    } else if (d > 0) {
        s = FX32_ONE;
    }
    unk_54[i] = s;
}

BOOL Unk_020a6a88::func_020a68d4(const VecFx32* v, int i) {
    fx32 d = unk_20 + (fx32)(((fx64)unk_14.x * v->x + (fx64)unk_14.y * v->y + (fx64)unk_14.z * v->z + 0x800) >>
                             FX32_SHIFT);
    fx32 s = 0;
    if (d < 0) {
        s = -0xfff;
    } else if (d > 0) {
        s = FX32_ONE;
    }
    fx32* side = &unk_54[i];
    if (s != *side) {
        *side = s;
        if (VEC_Distance(&unk_08, v) <= unk_04) {
            VecFx32 p;
            p.x = v->x;
            p.y = v->y;
            p.z = v->z;
            MTX_MultVec43(&p, &unk_24, &p);
            return p.x > -FX32_CONST(0.55) && p.x < FX32_CONST(0.55) && p.y > -FX32_CONST(0.55) &&
                   p.y < FX32_CONST(0.55);
        }
        return FALSE;
    }
    return FALSE;
}

void Unk_020a6a88::func_020a68d0() {}

void Unk_020a6a88::func_020a68b4(const VecFx32* v) {
    unk_08.x = v->x;
    unk_08.y = v->y;
    unk_08.z = v->z;
}

void Unk_020a6a88::func_020a674c(const MtxFx43* m) {
    unk_08.x = m->m[3][0];
    unk_08.y = m->m[3][1];
    unk_08.z = m->m[3][2];
    VecFx32 n;
    n.x = m->m[2][0];
    n.y = m->m[2][1];
    n.z = m->m[2][2];
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        n.x = 0;
        n.y = 0;
        n.z = FX32_ONE;
    } else {
        VEC_Normalize(&n, &n);
    }
    unk_14.x = n.x;
    unk_14.y = n.y;
    unk_14.z = n.z;
    unk_20 = -(fx32)(((fx64)unk_14.x * unk_08.x + (fx64)unk_14.y * unk_08.y + (fx64)unk_14.z * unk_08.z + 0x800) >>
                     FX32_SHIFT);
    fx32 a = VEC_Mag((const VecFx32*)m->m[0]);
    fx32 b = VEC_Mag((const VecFx32*)m->m[1]);
    VecFx32 h;
    h.x = (fx32)(((fx64)a * FX32_HALF + 0x800) >> FX32_SHIFT);
    h.y = (fx32)(((fx64)b * FX32_HALF + 0x800) >> FX32_SHIFT);
    h.z = 0;
    unk_04 = VEC_Mag(&h);
    MI_CpuCopyFast(m, &unk_24, sizeof(MtxFx43));
    func_02056f64(&unk_24);
}

static inline Unk_020f5728* Unk_020a65c8_get() {
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    return data_020f5728;
}

void Unk_020a6a88::vf0(const MtxFx43* m) {
    VecFx32 c[4];
    c[0].x = FX32_HALF;
    c[0].y = -FX32_HALF;
    c[0].z = 0;
    c[1].x = FX32_HALF;
    c[1].y = FX32_HALF;
    c[1].z = 0;
    c[2].x = -FX32_HALF;
    c[2].y = FX32_HALF;
    c[2].z = 0;
    c[3].x = -FX32_HALF;
    c[3].y = -FX32_HALF;
    c[3].z = 0;
    MTX_MultVec43(&c[0], m, &c[0]);
    MTX_MultVec43(&c[1], m, &c[1]);
    MTX_MultVec43(&c[2], m, &c[2]);
    MTX_MultVec43(&c[3], m, &c[3]);
    Unk_020a65c8_get()->func_0205ae14(&c[0], &c[1], &c[2]);
    Unk_020a65c8_get()->func_0205ae14(&c[0], &c[2], &c[3]);
    fx32 r = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[0]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    Unk_020a65c8_get()->func_0205afc0((const VecFx32*)m->m[3], r);
}
