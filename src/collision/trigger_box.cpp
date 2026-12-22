// 0x020a6218..0x020a65c8 (.text), 0x020e1f80..0x020e1f8c (.data): one translation unit, ARM.
//
// TriggerBox (vtable 0x020e1f80, one slot): a matrix (matrix), what mtxInvert43 makes of a copy of it (inverse;
// src/collision/matrix_math.cpp describes it as an inverse) and half the lengths of its first three rows (halfX..halfZ).
// Its slot hands the matrix to debugDraw's addBox; isInside tells whether a point, taken through
// inverse, lies within -0x800..0x800 on each axis. Overlay 2 calls the other functions. They come in the reverse of
// their order here. Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a
// thing is for.
#include <nitro.h>

#include "debug_draw.h"

extern "C" BOOL mtxInvert43(MtxFx43* m);

// EVIDENCE: the box of ChallengeFinishBoxTrigger (src/overlay2/ov002_track_object_handlers_data.cpp, at 0x80): its testPoint asks isInside,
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

    TriggerBox(const MtxFx43* matrix_);
    // REVISIT: the parameters are read from overlay 2's box trigger, which passes a matrix to both; neither uses it.
    virtual void drawDebug(const MtxFx43* unused);
    void setMatrix(const MtxFx43* matrix_);  // NOTE: empty stub in the ROM (does nothing); reset() calls it as if it restores the saved matrix, but moveBy/scaleBy changes persist.
    void scaleBy(fx32 scale);
    void moveBy(const VecFx32* delta);
    BOOL isInside(const VecFx32* point, int unused, u8* out);
    void func_020a64d4();
};

#include <nitro/code32.h>

TriggerBox::TriggerBox(const MtxFx43* matrix_) {
    MI_CpuCopyFast(matrix_, &matrix, sizeof(MtxFx43));
    MI_CpuCopyFast(matrix_, &inverse, sizeof(MtxFx43));
    halfX = (fx32)(((fx64)VEC_Mag((const VecFx32*)matrix_->m[0]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    halfY = (fx32)(((fx64)VEC_Mag((const VecFx32*)matrix_->m[1]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    halfZ = (fx32)(((fx64)VEC_Mag((const VecFx32*)matrix_->m[2]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    MI_CpuCopyFast(&matrix, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

void TriggerBox::func_020a64d4() {}

BOOL TriggerBox::isInside(const VecFx32* point, int unused, u8* out) {
    VecFx32 p;
    p.x = point->x;
    p.y = point->y;
    p.z = point->z;
    MTX_MultVec43(&p, &inverse, &p);
    *out = p.x > -FX32_HALF && p.x < FX32_HALF && p.y > -FX32_HALF && p.y < FX32_HALF && p.z > -FX32_HALF &&
           p.z < FX32_HALF;
    return *out;
}

void TriggerBox::moveBy(const VecFx32* delta) {
    matrix.m[3][0] += delta->x;
    matrix.m[3][1] += delta->y;
    matrix.m[3][2] += delta->z;
    MI_CpuCopyFast(&matrix, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

void TriggerBox::scaleBy(fx32 scale) {
    matrix.m[0][0] = (fx32)(((fx64)matrix.m[0][0] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[0][1] = (fx32)(((fx64)matrix.m[0][1] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[0][2] = (fx32)(((fx64)matrix.m[0][2] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[1][0] = (fx32)(((fx64)matrix.m[1][0] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[1][1] = (fx32)(((fx64)matrix.m[1][1] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[1][2] = (fx32)(((fx64)matrix.m[1][2] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[2][0] = (fx32)(((fx64)matrix.m[2][0] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[2][1] = (fx32)(((fx64)matrix.m[2][1] * scale + 0x800) >> FX32_SHIFT);
    matrix.m[2][2] = (fx32)(((fx64)matrix.m[2][2] * scale + 0x800) >> FX32_SHIFT);
    MI_CpuCopyFast(&matrix, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

// Was func_020a6278.
// NOTE: empty stub in the ROM — does nothing; ChallengeFinishBoxTrigger::reset() calls it as if it restores the saved matrix,
// but moveBy/scaleBy changes to matrix/inverse persist, so the box does not go back.
void TriggerBox::setMatrix(const MtxFx43* matrix_) {}

void TriggerBox::drawDebug(const MtxFx43* unused) {
    MtxFx43 m;
    MI_CpuCopyFast(&matrix, &m, sizeof(MtxFx43));
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    debugDraw->addBox(&m);
}
