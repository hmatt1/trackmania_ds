// 0x0205d438..0x0205e334 (.text), 0x020de760..0x020deacc (.data): one translation unit, Thumb.
//
// The collision shapes of src/collision/collision_shape.h: a sphere, a box and a plane, each tested against a segment
// (intersectSegment) or a point (containsPoint), and the matrix taken by setMatrix. The object's functions come in
// the reverse of their order here, after the copies its vtables need (the destructors and the base's slots 2..5).
// Nothing in the ROM constructs these classes (the derived classes' constructors in the next objects use construction
// vtables of their own), so dsd-config/arm9/keep.txt names their destructors for the link to keep.
// The divider and the square-root unit are used directly (CP_SetDiv64_64, CP_SetSqrt64) in the sphere's test.
// Names (batch 24) carry their evidence in src/collision/collision_shape.h; the rest are placeholders.
#include <nitro.h>

// REVISIT: the ROM's object has no data of NameTableStorage::add (its two -1 temporaries): the original's
// headers did not give this file that inline function. Hidden here so that the data comes out in the ROM's order.
#define UNK_020069B8_NO_FUNC_02044DB4
#include "collision_shape.h"

// ---- the sphere (vtable 0x020de8f8) ----

// The segment against the sphere: b and c of the quadratic (in units of half the length), the root with the square-
// root unit, the point, and the normal as the difference times 2^56 / radius (the divider's result).
// REVISIT: shapes only there for the ROM's code: the start point read into x, y, z before the centre is taken off
// (as in containsPoint), the 64-bit copies declared y, x, z, the normal's difference in the same x, y, z again (new locals give
// other registers), and a second wait for the square-root unit with nothing read after it.
BOOL SphereShape::intersectSegment(const CollisionSegment* seg, CollisionHit* hit) {
    CP_SetDiv64_64((u64)FX32_ONE << 44, radius);
    fx32 x = seg->start.x;
    fx32 y = seg->start.y;
    fx32 z = seg->start.z;
    x -= center.x;
    y -= center.y;
    z -= center.z;
    fx64 Y = y;
    fx64 X = x;
    fx64 Z = z;
    fx64 b = (seg->dir.x * X + seg->dir.y * Y + seg->dir.z * Z) >> 11;
    fx64 r = radius;
    fx64 c = X * X + Y * Y + Z * Z - r * r;
    fx64 d = b * b - (c << 2);
    CP_SetSqrt64((u64)(d << 2));
    if (d >= 0) {
        fx32 s = (s32)CP_GetSqrtResult32() >> 1;
        fx32 t = -((fx32)b + s) >> 1;
        if (t >= 0 && t < seg->length * 2) {
            if (hit != 0) {
                hit->shape = this;
                hit->surface = materials.size() - 1;
                CP_WaitSqrt();
                hit->distance = t >> 1;
                hit->depth = 0;
                hit->point.x = seg->start.x + (seg->dir.x * hit->distance >> 12);
                hit->point.y = seg->start.y + (seg->dir.y * hit->distance >> 12);
                hit->point.z = seg->start.z + (seg->dir.z * hit->distance >> 12);
                x = hit->point.x;
                y = hit->point.y;
                z = hit->point.z;
                x -= center.x;
                y -= center.y;
                z -= center.z;
                s64 inv = CP_GetDivResult64();
                hit->normal.x = (fx32)(inv * x >> 44);
                hit->normal.y = (fx32)(inv * y >> 44);
                hit->normal.z = (fx32)(inv * z >> 44);
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL SphereShape::containsPoint(const VecFx32* point) {
    fx32 x = point->x;
    fx32 y = point->y;
    fx32 z = point->z;
    x -= center.x;
    y -= center.y;
    z -= center.z;
    fx64 r = radius;
    return (fx64)x * x + (fx64)y * y + (fx64)z * z <= r * r;
}

void SphereShape::setMatrix(MtxFx43* matrix_) {
    CollisionShape::setMatrix(matrix_);
    center.x = matrix_->_30;
    center.y = matrix_->_31;
    center.z = matrix_->_32;
}

// ---- the box (vtable 0x020de978) ----

BOOL BoxShape::containsPoint(const VecFx32* point) {
    fx32 x = point->x - center.x;
    fx32 y = point->y - center.y;
    fx32 z = point->z - center.z;
    fx32 c = (fx32)(((fx64)x * axes[2].x + (fx64)y * axes[2].y + (fx64)z * axes[2].z + 0x800) >> 12);
    fx32 b = (fx32)(((fx64)x * axes[1].x + (fx64)y * axes[1].y + (fx64)z * axes[1].z + 0x800) >> 12);
    fx32 a = (fx32)(((fx64)x * axes[0].x + (fx64)y * axes[0].y + (fx64)z * axes[0].z + 0x800) >> 12);
    return a >= -halfSize.x && a <= halfSize.x && b >= -halfSize.y && b <= halfSize.y && c >= -halfSize.z && c <= halfSize.z;
}

void BoxShape::setMatrix(MtxFx43* matrix_) {
    CollisionShape::setMatrix(matrix_);
    center.x = matrix_->_30;
    center.y = matrix_->_31;
    center.z = matrix_->_32;
    VEC_Set(&axes[0], -matrix_->_00, -matrix_->_01, -matrix_->_02);
    axes[1].x = matrix_->_10;
    axes[1].y = matrix_->_11;
    axes[1].z = matrix_->_12;
    VEC_Set(&axes[2], -matrix_->_20, -matrix_->_21, -matrix_->_22);
}

// ---- the plane (vtable 0x020de8b8) ----

// The side of the plane a dot product is on.
static inline fx32 signFx32(fx32 v) {
    fx32 r;
    if (v < 0) {
        r = -0xfff;
    } else if (v > 0) {
        r = FX32_ONE;
    } else {
        r = 0;
    }
    return r;
}

BOOL PlaneShape::containsPoint(const VecFx32* point) { return FALSE; }

BOOL PlaneShape::intersectSegment(const CollisionSegment* seg, CollisionHit* hit) {
    VecFx32 e;
    VEC_Set(&e, seg->start.x + FX_MulInline(seg->dir.x, seg->length),
            seg->start.y + FX_MulInline(seg->dir.y, seg->length),
            seg->start.z + FX_MulInline(seg->dir.z, seg->length));
    fx32 d0 = (fx32)(((fx64)normal.x * seg->start.x + (fx64)normal.y * seg->start.y +
                      (fx64)normal.z * seg->start.z) >> 12);
    fx32 d1 = (fx32)(((fx64)normal.x * e.x + (fx64)normal.y * e.y + (fx64)normal.z * e.z) >> 12);
    fx32 s0 = signFx32(d0);
    fx32 s1 = signFx32(d1);
    if (s0 != s1) {
        fx32 t;
        if (d1 - d0 == 0) {
            t = 0;
        } else {
            t = FX_Div(-d0, d1 - d0);
        }
        VecFx32 v;
        VEC_Set(&v, e.x - seg->start.x, e.y - seg->start.y, e.z - seg->start.z);
        v.x = FX_MulInline(v.x, t);
        v.y = FX_MulInline(v.y, t);
        v.z = FX_MulInline(v.z, t);
        VecFx32 q;
        VEC_Set(&q, seg->start.x + v.x, seg->start.y + v.y, seg->start.z + v.z);
        if (hit != 0) {
            hit->normal.x = normal.x;
            hit->normal.y = normal.y;
            hit->normal.z = normal.z;
            hit->depth = 0;
            hit->point.x = q.x;
            hit->point.y = q.y;
            hit->point.z = q.z;
            hit->distance = VEC_Mag(&v);
            hit->surface = surface;
        }
        return TRUE;
    }
    return FALSE;
}

// ---- TrimeshShape (vtable 0x020dea38) ----

BOOL TrimeshShape::containsPoint(const VecFx32* point) { return FALSE; }

void TrimeshShape::setMatrix(MtxFx43* matrix_) {
    MI_CpuCopyFast(matrix_, &matrix, sizeof(MtxFx43));
    if (childShape) {
        childShape->setMatrix(matrix_);
    }
}

void TrimeshShape::transform(u32 matrix_, u32 inverseMatrix) {
    if (childShape) {
        childShape->transform(matrix_, inverseMatrix);
    }
}

void TrimeshShape::vf4(u32 a, u32 b) {
    if (childShape) {
        childShape->vf4(a, b);
    }
}

void TrimeshShape::rebuildGrid(u32 cellsX, u32 cellsY, u32 cellsZ) {
    if (childShape) {
        childShape->rebuildGrid(cellsX, cellsY, cellsZ);
    }
}
