// 0x020a65c8..0x020a6acc (.text), 0x020e1f8c..0x020e1f98 (.data): one translation unit, ARM.
//
// TriggerPlane (vtable 0x020e1f8c, one slot), made from a matrix (setFromMatrix): its fourth row (center), its third
// row normalised (normal, (0, 0, FX32_ONE) when it is zero), the plane through center with that normal (distance, minus
// the dot product), the length of half its first two rows (radius), what mtxInvert43 makes of the matrix (inverse)
// and eight sides of the plane (sides: -0xfff, 0 or FX32_ONE). crossedInside records on which side a point is and,
// when that changed and the point is within radius of center, tells whether the point taken through inverse lies
// within FX32_CONST(0.55) on x and y. The slot hands four corners of a square through a matrix to debugDraw.
// The functions come in the reverse of their order here. Names still in placeholder form (an address, a vtable slot or
// an offset) say nothing about what a thing is for.
#include <nitro.h>

#include "unk_020a6a88.h"
#include "unk_020f5728.h"

extern "C" BOOL mtxInvert43(MtxFx43* m);

#include <nitro/code32.h>

TriggerPlane::TriggerPlane(const MtxFx43* matrix_) {
    radius = 0;
    setFromMatrix(matrix_);
    for (int i = 0; i < 8; i++) {
        sides[i] = 0;
    }
}

void TriggerPlane::recordSide(int sideIndex, const VecFx32* point) {
    fx32 d = distance + (fx32)(((fx64)normal.x * point->x + (fx64)normal.y * point->y + (fx64)normal.z * point->z + 0x800) >>
                             FX32_SHIFT);
    fx32 s = 0;
    if (d < 0) {
        s = -0xfff;
    } else if (d > 0) {
        s = FX32_ONE;
    }
    sides[sideIndex] = s;
}

BOOL TriggerPlane::crossedInside(const VecFx32* point, int sideIndex, u8* unused) {
    fx32 d = distance + (fx32)(((fx64)normal.x * point->x + (fx64)normal.y * point->y + (fx64)normal.z * point->z + 0x800) >>
                             FX32_SHIFT);
    fx32 s = 0;
    if (d < 0) {
        s = -0xfff;
    } else if (d > 0) {
        s = FX32_ONE;
    }
    fx32* side = &sides[sideIndex];
    if (s != *side) {
        *side = s;
        if (VEC_Distance(&center, point) <= radius) {
            VecFx32 p;
            p.x = point->x;
            p.y = point->y;
            p.z = point->z;
            MTX_MultVec43(&p, &inverse, &p);
            return p.x > -FX32_CONST(0.55) && p.x < FX32_CONST(0.55) && p.y > -FX32_CONST(0.55) &&
                   p.y < FX32_CONST(0.55);
        }
        return FALSE;
    }
    return FALSE;
}

void TriggerPlane::func_020a68d0() {}

void TriggerPlane::setCenter(const VecFx32* center_) {
    center.x = center_->x;
    center.y = center_->y;
    center.z = center_->z;
}

void TriggerPlane::setFromMatrix(const MtxFx43* matrix_) {
    center.x = matrix_->m[3][0];
    center.y = matrix_->m[3][1];
    center.z = matrix_->m[3][2];
    VecFx32 n;
    n.x = matrix_->m[2][0];
    n.y = matrix_->m[2][1];
    n.z = matrix_->m[2][2];
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        n.x = 0;
        n.y = 0;
        n.z = FX32_ONE;
    } else {
        VEC_Normalize(&n, &n);
    }
    normal.x = n.x;
    normal.y = n.y;
    normal.z = n.z;
    distance = -(fx32)(((fx64)normal.x * center.x + (fx64)normal.y * center.y + (fx64)normal.z * center.z + 0x800) >>
                     FX32_SHIFT);
    fx32 a = VEC_Mag((const VecFx32*)matrix_->m[0]);
    fx32 b = VEC_Mag((const VecFx32*)matrix_->m[1]);
    VecFx32 h;
    h.x = (fx32)(((fx64)a * FX32_HALF + 0x800) >> FX32_SHIFT);
    h.y = (fx32)(((fx64)b * FX32_HALF + 0x800) >> FX32_SHIFT);
    h.z = 0;
    radius = VEC_Mag(&h);
    MI_CpuCopyFast(matrix_, &inverse, sizeof(MtxFx43));
    mtxInvert43(&inverse);
}

static inline DebugDraw* Unk_020a65c8_get() {
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    return debugDraw;
}

void TriggerPlane::drawDebug(const MtxFx43* matrix_) {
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
    MTX_MultVec43(&c[0], matrix_, &c[0]);
    MTX_MultVec43(&c[1], matrix_, &c[1]);
    MTX_MultVec43(&c[2], matrix_, &c[2]);
    MTX_MultVec43(&c[3], matrix_, &c[3]);
    Unk_020a65c8_get()->addTriangle(&c[0], &c[1], &c[2]);
    Unk_020a65c8_get()->addTriangle(&c[0], &c[2], &c[3]);
    fx32 r = (fx32)(((fx64)VEC_Mag((const VecFx32*)matrix_->m[0]) * FX32_HALF + 0x800) >> FX32_SHIFT);
    Unk_020a65c8_get()->addSphere((const VecFx32*)matrix_->m[3], r);
}
