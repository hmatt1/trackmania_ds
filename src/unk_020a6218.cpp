// 0x020a6218..0x020a65c8 (.text), 0x020e1f80..0x020e1f8c (.data): one translation unit, ARM.
//
// Unk_020a64d8 (vtable 0x020e1f80, one slot): a matrix (unk_04), what func_02056f64 makes of a copy of it (unk_34;
// src/unk_020567e0.cpp describes it as an inverse) and half the lengths of its first three rows (unk_64..unk_6C).
// Its slot hands the matrix to data_020f5728's func_0205af28; func_020a63fc tells whether a point, taken through
// unk_34, lies within -0x800..0x800 on each axis. Overlay 2 calls the other functions. They come in the reverse of
// their order here. Names are placeholders.
#include <nitro.h>

#include "unk_020f5728.h"

extern "C" BOOL func_02056f64(MtxFx43* m);

struct Unk_020a64d8 {
    MtxFx43 unk_04;
    MtxFx43 unk_34;
    fx32 unk_64;
    fx32 unk_68;
    fx32 unk_6C;

    Unk_020a64d8(const MtxFx43* m);
    // REVISIT: the parameters are read from overlay 2's box trigger, which passes a matrix to both; neither uses it.
    virtual void vf0(const MtxFx43* unused);
    void func_020a6278(const MtxFx43* m);
    void func_020a627c(fx32 s);
    void func_020a63a8(const VecFx32* v);
    BOOL func_020a63fc(const VecFx32* v, int unused, u8* out);
    void func_020a64d4();
};

#include <nitro/code32.h>

Unk_020a64d8::Unk_020a64d8(const MtxFx43* m) {
    MI_CpuCopyFast(m, &unk_04, sizeof(MtxFx43));
    MI_CpuCopyFast(m, &unk_34, sizeof(MtxFx43));
    unk_64 = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[0]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    unk_68 = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[1]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    unk_6C = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[2]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    MI_CpuCopyFast(&unk_04, &unk_34, sizeof(MtxFx43));
    func_02056f64(&unk_34);
}

void Unk_020a64d8::func_020a64d4() {}

BOOL Unk_020a64d8::func_020a63fc(const VecFx32* v, int unused, u8* out) {
    VecFx32 p;
    p.x = v->x;
    p.y = v->y;
    p.z = v->z;
    MTX_MultVec43(&p, &unk_34, &p);
    *out = p.x > -FX32_HALF && p.x < FX32_HALF && p.y > -FX32_HALF && p.y < FX32_HALF && p.z > -FX32_HALF &&
           p.z < FX32_HALF;
    return *out;
}

void Unk_020a64d8::func_020a63a8(const VecFx32* v) {
    unk_04.m[3][0] += v->x;
    unk_04.m[3][1] += v->y;
    unk_04.m[3][2] += v->z;
    MI_CpuCopyFast(&unk_04, &unk_34, sizeof(MtxFx43));
    func_02056f64(&unk_34);
}

void Unk_020a64d8::func_020a627c(fx32 s) {
    unk_04.m[0][0] = (fx32)(((fx64)unk_04.m[0][0] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[0][1] = (fx32)(((fx64)unk_04.m[0][1] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[0][2] = (fx32)(((fx64)unk_04.m[0][2] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[1][0] = (fx32)(((fx64)unk_04.m[1][0] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[1][1] = (fx32)(((fx64)unk_04.m[1][1] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[1][2] = (fx32)(((fx64)unk_04.m[1][2] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[2][0] = (fx32)(((fx64)unk_04.m[2][0] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[2][1] = (fx32)(((fx64)unk_04.m[2][1] * s + 0x800) >> FX32_SHIFT);
    unk_04.m[2][2] = (fx32)(((fx64)unk_04.m[2][2] * s + 0x800) >> FX32_SHIFT);
    MI_CpuCopyFast(&unk_04, &unk_34, sizeof(MtxFx43));
    func_02056f64(&unk_34);
}

void Unk_020a64d8::func_020a6278(const MtxFx43* m) {}

void Unk_020a64d8::vf0(const MtxFx43* unused) {
    MtxFx43 m;
    MI_CpuCopyFast(&unk_04, &m, sizeof(MtxFx43));
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    data_020f5728->func_0205af28(&m);
}
