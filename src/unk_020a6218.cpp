// 0x020a6218..0x020a65c8 (.text), 0x020e1f80..0x020e1f8c (.data): one translation unit, ARM.
//
// TriggerBox (vtable 0x020e1f80, one slot): a matrix (matrix), what mtxInvert43 makes of a copy of it (inverse;
// src/unk_020567e0.cpp describes it as an inverse) and half the lengths of its first three rows (halfX..halfZ).
// Its slot hands the matrix to debugDraw's addBox; isInside tells whether a point, taken through
// inverse, lies within -0x800..0x800 on each axis. Overlay 2 calls the other functions. They come in the reverse of
// their order here. Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a
// thing is for.
#include <nitro.h>

#include "unk_020f5728.h"

extern "C" BOOL mtxInvert43(MtxFx43* m);

// EVIDENCE: the box of ChallengeFinishBoxTrigger (src/unk_ov002_0211e7ac.cpp, at 0x80): its testPoint asks isInside,
//   its drawDebug draws the box (debugDraw->addBox). Was Unk_020a64d8.
// EVIDENCE: methods: isInside (the point taken through inverse lies within +-0.5 on each axis; was func_020a63fc),
//   moveBy (adds v to the position; setPosition; was func_020a63a8), scaleBy (scales the three rows; vf4; was
//   func_020a627c), drawDebug (was vf0). Fields: matrix (was unk_04), inverse (its mtxInvert43, was unk_34), halfX/Y/Z
//   (half the rows' lengths, were unk_64/68/6C).
struct TriggerBox {
    MtxFx43 matrix;
    MtxFx43 inverse;
    fx32 halfX;
    fx32 halfY;
    fx32 halfZ;

    TriggerBox(const MtxFx43* m);
    // REVISIT: the parameters are read from overlay 2's box trigger, which passes a matrix to both; neither uses it.
    virtual void drawDebug(const MtxFx43* unused);
    void func_020a6278(const MtxFx43* m);
    void scaleBy(fx32 s);
    void moveBy(const VecFx32* v);
    BOOL isInside(const VecFx32* v, int unused, u8* out);
    void func_020a64d4();
};

#include <nitro/code32.h>

TriggerBox::TriggerBox(const MtxFx43* m) {
    MI_CpuCopyFast(m, &matrix, sizeof(MtxFx43));
    MI_CpuCopyFast(m, &inverse, sizeof(MtxFx43));
    halfX = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[0]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    halfY = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[1]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    halfZ = (fx32)(((fx64)VEC_Mag((const VecFx32*)m->m[2]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    MI_CpuCopyFast(&matrix, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

void TriggerBox::func_020a64d4() {}

BOOL TriggerBox::isInside(const VecFx32* v, int unused, u8* out) {
    VecFx32 p;
    p.x = v->x;
    p.y = v->y;
    p.z = v->z;
    MTX_MultVec43(&p, &inverse, &p);
    *out = p.x > -FX32_HALF && p.x < FX32_HALF && p.y > -FX32_HALF && p.y < FX32_HALF && p.z > -FX32_HALF &&
           p.z < FX32_HALF;
    return *out;
}

void TriggerBox::moveBy(const VecFx32* v) {
    matrix.m[3][0] += v->x;
    matrix.m[3][1] += v->y;
    matrix.m[3][2] += v->z;
    MI_CpuCopyFast(&matrix, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

void TriggerBox::scaleBy(fx32 s) {
    matrix.m[0][0] = (fx32)(((fx64)matrix.m[0][0] * s + 0x800) >> FX32_SHIFT);
    matrix.m[0][1] = (fx32)(((fx64)matrix.m[0][1] * s + 0x800) >> FX32_SHIFT);
    matrix.m[0][2] = (fx32)(((fx64)matrix.m[0][2] * s + 0x800) >> FX32_SHIFT);
    matrix.m[1][0] = (fx32)(((fx64)matrix.m[1][0] * s + 0x800) >> FX32_SHIFT);
    matrix.m[1][1] = (fx32)(((fx64)matrix.m[1][1] * s + 0x800) >> FX32_SHIFT);
    matrix.m[1][2] = (fx32)(((fx64)matrix.m[1][2] * s + 0x800) >> FX32_SHIFT);
    matrix.m[2][0] = (fx32)(((fx64)matrix.m[2][0] * s + 0x800) >> FX32_SHIFT);
    matrix.m[2][1] = (fx32)(((fx64)matrix.m[2][1] * s + 0x800) >> FX32_SHIFT);
    matrix.m[2][2] = (fx32)(((fx64)matrix.m[2][2] * s + 0x800) >> FX32_SHIFT);
    MI_CpuCopyFast(&matrix, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

void TriggerBox::func_020a6278(const MtxFx43* m) {}

void TriggerBox::drawDebug(const MtxFx43* unused) {
    MtxFx43 m;
    MI_CpuCopyFast(&matrix, &m, sizeof(MtxFx43));
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    debugDraw->addBox(&m);
}
