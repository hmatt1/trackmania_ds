// 0x020567e0..0x02057850 (.text), 0x01ff9748..0x01ff9950 (.itcm): one translation unit, Thumb (no .rodata/.data/.bss).
// 3D fixed-point matrix/vector math utilities:
// - mtxBasisFromDirection: build 4x3 basis matrix from pos, dir, up
// - mtxInvert43: invert 4x3 matrix with pre-scaling
// - mtxInterpolate43: interpolate two 4x3 matrices with scale interpolation and Gram-Schmidt orthonormalization
// - mtxLookAt (ITCM): mtxBasisFromDirection for a point to look at (row 2 from pos towards target)
// Names are placeholders except where an EVIDENCE comment gives the reason for one.

#include <nitro.h>

// EVIDENCE: a VecFx32 with the vector operations (-=, *= fx32, dot, normalize, orthogonalize) whose copies
//   (0x02056e48..) many objects share (CarPhysics, the cameras, overlay 2); each object declares the members it needs.
//   Was Unk_020738a0_Vec.
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    FxVec3(const FxVec3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }

    FxVec3& operator-=(const FxVec3& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }

    FxVec3& operator*=(fx32 s) {
        x = FX_MulInline(x, s);
        y = FX_MulInline(y, s);
        z = FX_MulInline(z, s);
        return *this;
    }

    fx32 dot(const FxVec3& o) const {
        return FX32_CAST(((s64)x * o.x + (s64)y * o.y + (s64)z * o.z + 0x800LL) >> FX32_SHIFT);
    }

    fx32 lenSq() const {
        return dot(*this);
    }

    FxVec3& normalize() {
        if (x == 0 && y == 0 && z == 0) {
            x = 0;
            y = 0;
            z = FX32_ONE;
        } else {
            VEC_Normalize(this, this);
        }
        return *this;
    }

    void orthogonalize(const FxVec3& o) {
        FxVec3 tmp(o);
        tmp.normalize();
        tmp *= dot(tmp);
        *this -= tmp;
        normalize();
    }
};

// REVISIT: explicit fx64 locals in this order match the CSE-hoisted load order in mtxBasisFromDirection.
static inline void crossProduct(const FxVec3& a, const FxVec3& b, FxVec3& dst) {
    fx64 bz = b.z;
    fx64 ax = a.x;
    fx64 bx = b.x;
    fx64 az = a.z;
    fx64 ay = a.y;
    fx64 by = b.y;
    dst.x = FX32_CAST((ay * bz - az * by + 0x800LL) >> FX32_SHIFT);
    dst.y = FX32_CAST((az * bx - ax * bz + 0x800LL) >> FX32_SHIFT);
    dst.z = FX32_CAST((ax * by - ay * bx + 0x800LL) >> FX32_SHIFT);
}

// EVIDENCE: a MtxFx43 seen as four FxVec3 rows (the callers pass MtxFx43*). Was Unk_020567e0_Mtx.
struct RowMtx43 {
    FxVec3 row0;
    FxVec3 row1;
    FxVec3 row2;
    FxVec3 row3;
};

static inline FxVec3 crossVec(const FxVec3& a, const FxVec3& b) {
    FxVec3 dst;
    dst.x = FX32_CAST(((s64)a.y * b.z - (s64)a.z * b.y + 0x800LL) >> FX32_SHIFT);
    dst.y = FX32_CAST(((s64)a.z * b.x - (s64)a.x * b.z + 0x800LL) >> FX32_SHIFT);
    dst.z = FX32_CAST(((s64)a.x * b.y - (s64)a.y * b.x + 0x800LL) >> FX32_SHIFT);
    return dst;
}

static inline FxVec3 operator-(const FxVec3& a, const FxVec3& b) {
    return FxVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// EVIDENCE: row 2 the normalized dir, row 0 up x row 2, row 1 row 2 x row 0, row 3 pos (overlay 2's arrows and
//   objects face a direction with it). Was func_02057654.
extern "C" void mtxBasisFromDirection(RowMtx43* dst, const FxVec3* pos, const FxVec3* dir, const FxVec3* up) {
    dst->row2 = *dir;
    dst->row2.normalize();
    crossProduct(*up, dst->row2, dst->row0);
    dst->row0.normalize();
    crossProduct(dst->row2, dst->row0, dst->row1);
    dst->row3 = *pos;
}

// EVIDENCE: the 3x3 part scaled to its largest row, inverted by cofactors over the determinant, the translation
//   -inv * row 3; identity and FALSE when (near) singular. Was func_02056f64.
extern "C" BOOL mtxInvert43(RowMtx43* m) {
    fx32 lenSq0 = m->row0.lenSq();
    fx32 lenSq1 = m->row1.lenSq();
    fx32 maxLenSq = (lenSq1 > lenSq0) ? lenSq1 : lenSq0;
    fx32 lenSq2 = m->row2.lenSq();
    fx32 scale = FX_Sqrt((lenSq2 > maxLenSq) ? lenSq2 : maxLenSq);
    if (scale < 4) {
        MTX_Identity43((MtxFx43*)m);
        return FALSE;
    }

    fx32 invScale = FX_Inv(scale);
    m->row0.x = FX_MulInline(m->row0.x, invScale);
    m->row0.y = FX_MulInline(m->row0.y, invScale);
    m->row0.z = FX_MulInline(m->row0.z, invScale);
    m->row1.x = FX_MulInline(m->row1.x, invScale);
    m->row1.y = FX_MulInline(m->row1.y, invScale);
    m->row1.z = FX_MulInline(m->row1.z, invScale);
    m->row2.x = FX_MulInline(m->row2.x, invScale);
    m->row2.y = FX_MulInline(m->row2.y, invScale);
    m->row2.z = FX_MulInline(m->row2.z, invScale);

    MtxFx43 inv;
    inv._00 = FX_MulInline(m->row1.y, m->row2.z) - FX_MulInline(m->row2.y, m->row1.z);
    inv._10 = FX_MulInline(m->row1.z, m->row2.x) - FX_MulInline(m->row1.x, m->row2.z);
    inv._20 = FX_MulInline(m->row1.x, m->row2.y) - FX_MulInline(m->row2.x, m->row1.y);

    fx32 det = FX_MulInline(m->row0.x, inv._00) + FX_MulInline(m->row0.y, inv._10) + FX_MulInline(m->row0.z, inv._20);
    if (MATH_ABS(det) < 4) {
        MTX_Identity43((MtxFx43*)m);
        return FALSE;
    }

    inv._01 = -FX_MulInline(m->row0.y, m->row2.z) + FX_MulInline(m->row2.y, m->row0.z);
    inv._11 = FX_MulInline(m->row0.x, m->row2.z) - FX_MulInline(m->row2.x, m->row0.z);
    inv._21 = FX_MulInline(m->row2.x, m->row0.y) - FX_MulInline(m->row0.x, m->row2.y);

    inv._02 = FX_MulInline(m->row0.y, m->row1.z) - FX_MulInline(m->row1.y, m->row0.z);
    inv._12 = FX_MulInline(m->row1.x, m->row0.z) - FX_MulInline(m->row0.x, m->row1.z);
    inv._22 = FX_MulInline(m->row0.x, m->row1.y) - FX_MulInline(m->row1.x, m->row0.y);

    fx32 invDet = 0;
    if (det != 0) {
        invDet = FX_Div(invScale, det);
    }

    inv._00 = FX_MulInline(inv._00, invDet);
    inv._01 = FX_MulInline(inv._01, invDet);
    inv._02 = FX_MulInline(inv._02, invDet);
    inv._10 = FX_MulInline(inv._10, invDet);
    inv._11 = FX_MulInline(inv._11, invDet);
    inv._12 = FX_MulInline(inv._12, invDet);
    inv._20 = FX_MulInline(inv._20, invDet);
    inv._21 = FX_MulInline(inv._21, invDet);
    inv._22 = FX_MulInline(inv._22, invDet);

    inv._30 = -FX_MulInline(inv._00, m->row3.x) - FX_MulInline(inv._10, m->row3.y) - FX_MulInline(inv._20, m->row3.z);
    inv._31 = -FX_MulInline(inv._01, m->row3.x) - FX_MulInline(inv._11, m->row3.y) - FX_MulInline(inv._21, m->row3.z);
    inv._32 = -FX_MulInline(inv._02, m->row3.x) - FX_MulInline(inv._12, m->row3.y) - FX_MulInline(inv._22, m->row3.z);

    MI_CpuCopyFast(&inv, m, sizeof(MtxFx43));
    return TRUE;
}

// EVIDENCE: each row a + (b - a) * t, row 2 normalized, row 1 made orthogonal to it, row 0 their cross product, the
//   scale interpolated too. Was func_020567e0.
extern "C" void mtxInterpolate43(RowMtx43* dst, const RowMtx43* a, const RowMtx43* b, fx32 t) {
    fx32 lenSqA = a->row0.lenSq();
    fx32 lenSqB = b->row0.lenSq();

    BOOL hasScale = !(MATH_ABS(FX32_ONE - lenSqA) <= 1 && MATH_ABS(FX32_ONE - lenSqB) <= 1);
    fx32 scale = FX32_ONE;
    if (hasScale) {
        fx32 scaleA = FX_Sqrt(lenSqA);
        fx32 scaleB = FX_Sqrt(lenSqB);
        scale = scaleA + FX_MulInline(scaleB - scaleA, t);
    }

    // REVISIT: row0 and row3 subtracted componentwise while row1 and row2 use operator-
    // (which constructs FxVec3(x, y, z) evaluating z, y, x) to match exact stack slots and order.
    FxVec3 row0;
    row0.x = b->row0.x - a->row0.x;
    row0.y = b->row0.y - a->row0.y;
    row0.z = b->row0.z - a->row0.z;
    FxVec3 row1 = b->row1 - a->row1;
    FxVec3 row2 = b->row2 - a->row2;
    FxVec3 row3;
    row3.x = b->row3.x - a->row3.x;
    row3.y = b->row3.y - a->row3.y;
    row3.z = b->row3.z - a->row3.z;
    row0 *= t;
    row1 *= t;
    row2 *= t;
    row3 *= t;
    row0.x += a->row0.x;
    row0.y += a->row0.y;
    row0.z += a->row0.z;
    row1.x += a->row1.x;
    row1.y += a->row1.y;
    row1.z += a->row1.z;
    row2.x += a->row2.x;
    row2.y += a->row2.y;
    row2.z += a->row2.z;
    row3.x += a->row3.x;
    row3.y += a->row3.y;
    row3.z += a->row3.z;

    row2.normalize();
    row1.orthogonalize(row2);

    FxVec3 newRow0 = crossVec(row1, row2);

    if (newRow0.dot(row0) < 0) {
        // REVISIT: ROM literal is 0xfffff001 (-4095, likely from a fixed-point conversion macro of -1.0f).
        newRow0 *= -4095;
    }

    if (hasScale) {
        newRow0 *= scale;
        row1 *= scale;
        row2 *= scale;
    }

    dst->row0 = newRow0;
    dst->row1 = row1;
    dst->row2 = row2;
    dst->row3 = row3;
}

// ======== ITCM (0x01ff9748 .. 0x01ff9950) ========
// mtxBasisFromDirection's twin for a point to look at: row 2 is the direction from pos to target.
#include <nitro/itcm_begin.h>

// EVIDENCE: mtxBasisFromDirection with dir = target - pos; the cameras pass their eye and look-at point
//   (CameraController, updateCamera). Was func_01ff9748.
extern "C" void mtxLookAt(RowMtx43* dst, const FxVec3* pos, const FxVec3* target,
                              const FxVec3* up) {
    dst->row2 = *target - *pos;
    dst->row2.normalize();
    crossProduct(*up, dst->row2, dst->row0);
    dst->row0.normalize();
    crossProduct(dst->row2, dst->row0, dst->row1);
    dst->row3 = *pos;
}

#include <nitro/itcm_end.h>
