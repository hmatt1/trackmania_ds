// 0x0205d438..0x0205e334 (.text), 0x020de760..0x020deacc (.data): one translation unit, Thumb.
//
// The counted shapes of src/unk_0205d438.h: a sphere, a box and a plane, each tested against a segment (vf0) or a
// point (vf1), and the base's matrix handed down from the parent (vf2). The object's functions come in the reverse of
// their order here, after the copies its vtables need (the destructors and the base's vf2..vf5). Nothing in the ROM
// constructs these classes (the derived classes' constructors in the next objects use construction vtables of their
// own), so dsd-config/arm9/keep.txt names their destructors for the link to keep.
// The divider and the square-root unit are used directly (CP_SetDiv64_64, CP_SetSqrt64) in the sphere's test.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

// REVISIT: the ROM's object has no data of Unk_02006a40::func_02044db4 (its two -1 temporaries): the original's
// headers did not give this file that inline function. Hidden here so that the data comes out in the ROM's order.
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_0205d438.h"

// ---- the sphere (vtable 0x020de8f8) ----

// The segment against the sphere: b and c of the quadratic (in units of half the length), the root with the square-
// root unit, the point, and the normal as the difference times 2^56 / radius (the divider's result).
// REVISIT: shapes only there for the ROM's code: the start point read into x, y, z before the centre is taken off
// (as in vf1), the 64-bit copies declared y, x, z, the normal's difference in the same x, y, z again (new locals give
// other registers), and a second wait for the square-root unit with nothing read after it.
BOOL Unk_020de8f8::vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit) {
    CP_SetDiv64_64((u64)FX32_ONE << 44, unk_5C);
    fx32 x = seg->unk_00.x;
    fx32 y = seg->unk_00.y;
    fx32 z = seg->unk_00.z;
    x -= unk_50.x;
    y -= unk_50.y;
    z -= unk_50.z;
    fx64 Y = y;
    fx64 X = x;
    fx64 Z = z;
    fx64 b = (seg->unk_0C.x * X + seg->unk_0C.y * Y + seg->unk_0C.z * Z) >> 11;
    fx64 r = unk_5C;
    fx64 c = X * X + Y * Y + Z * Z - r * r;
    fx64 d = b * b - (c << 2);
    CP_SetSqrt64((u64)(d << 2));
    if (d >= 0) {
        fx32 s = (s32)CP_GetSqrtResult32() >> 1;
        fx32 t = -((fx32)b + s) >> 1;
        if (t >= 0 && t < seg->unk_18 * 2) {
            if (hit != 0) {
                hit->unk_24 = this;
                hit->unk_20 = unk_44.size() - 1;
                CP_WaitSqrt();
                hit->unk_00 = t >> 1;
                hit->unk_04 = 0;
                hit->unk_08.x = seg->unk_00.x + (seg->unk_0C.x * hit->unk_00 >> 12);
                hit->unk_08.y = seg->unk_00.y + (seg->unk_0C.y * hit->unk_00 >> 12);
                hit->unk_08.z = seg->unk_00.z + (seg->unk_0C.z * hit->unk_00 >> 12);
                x = hit->unk_08.x;
                y = hit->unk_08.y;
                z = hit->unk_08.z;
                x -= unk_50.x;
                y -= unk_50.y;
                z -= unk_50.z;
                s64 inv = CP_GetDivResult64();
                hit->unk_14.x = (fx32)(inv * x >> 44);
                hit->unk_14.y = (fx32)(inv * y >> 44);
                hit->unk_14.z = (fx32)(inv * z >> 44);
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Unk_020de8f8::vf1(const VecFx32* p) {
    fx32 x = p->x;
    fx32 y = p->y;
    fx32 z = p->z;
    x -= unk_50.x;
    y -= unk_50.y;
    z -= unk_50.z;
    fx64 r = unk_5C;
    return (fx64)x * x + (fx64)y * y + (fx64)z * z <= r * r;
}

void Unk_020de8f8::vf2(MtxFx43* m) {
    Unk_020de838::vf2(m);
    unk_50.x = m->_30;
    unk_50.y = m->_31;
    unk_50.z = m->_32;
}

// ---- the box (vtable 0x020de978) ----

BOOL Unk_020de978::vf1(const VecFx32* p) {
    fx32 x = p->x - unk_50.x;
    fx32 y = p->y - unk_50.y;
    fx32 z = p->z - unk_50.z;
    fx32 c = (fx32)(((fx64)x * unk_68[2].x + (fx64)y * unk_68[2].y + (fx64)z * unk_68[2].z + 0x800) >> 12);
    fx32 b = (fx32)(((fx64)x * unk_68[1].x + (fx64)y * unk_68[1].y + (fx64)z * unk_68[1].z + 0x800) >> 12);
    fx32 a = (fx32)(((fx64)x * unk_68[0].x + (fx64)y * unk_68[0].y + (fx64)z * unk_68[0].z + 0x800) >> 12);
    return a >= -unk_5C.x && a <= unk_5C.x && b >= -unk_5C.y && b <= unk_5C.y && c >= -unk_5C.z && c <= unk_5C.z;
}

void Unk_020de978::vf2(MtxFx43* m) {
    Unk_020de838::vf2(m);
    unk_50.x = m->_30;
    unk_50.y = m->_31;
    unk_50.z = m->_32;
    VEC_Set(&unk_68[0], -m->_00, -m->_01, -m->_02);
    unk_68[1].x = m->_10;
    unk_68[1].y = m->_11;
    unk_68[1].z = m->_12;
    VEC_Set(&unk_68[2], -m->_20, -m->_21, -m->_22);
}

// ---- the plane (vtable 0x020de8b8) ----

// The side of the plane a dot product is on.
static inline fx32 Unk_0205d9e8_sign(fx32 v) {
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

BOOL Unk_020de8b8::vf1(const VecFx32* p) { return FALSE; }

BOOL Unk_020de8b8::vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit) {
    VecFx32 e;
    VEC_Set(&e, seg->unk_00.x + FX_MulInline(seg->unk_0C.x, seg->unk_18),
            seg->unk_00.y + FX_MulInline(seg->unk_0C.y, seg->unk_18),
            seg->unk_00.z + FX_MulInline(seg->unk_0C.z, seg->unk_18));
    fx32 d0 = (fx32)(((fx64)unk_50.x * seg->unk_00.x + (fx64)unk_50.y * seg->unk_00.y +
                      (fx64)unk_50.z * seg->unk_00.z) >> 12);
    fx32 d1 = (fx32)(((fx64)unk_50.x * e.x + (fx64)unk_50.y * e.y + (fx64)unk_50.z * e.z) >> 12);
    fx32 s0 = Unk_0205d9e8_sign(d0);
    fx32 s1 = Unk_0205d9e8_sign(d1);
    if (s0 != s1) {
        fx32 t;
        if (d1 - d0 == 0) {
            t = 0;
        } else {
            t = FX_Div(-d0, d1 - d0);
        }
        VecFx32 v;
        VEC_Set(&v, e.x - seg->unk_00.x, e.y - seg->unk_00.y, e.z - seg->unk_00.z);
        v.x = FX_MulInline(v.x, t);
        v.y = FX_MulInline(v.y, t);
        v.z = FX_MulInline(v.z, t);
        VecFx32 q;
        VEC_Set(&q, seg->unk_00.x + v.x, seg->unk_00.y + v.y, seg->unk_00.z + v.z);
        if (hit != 0) {
            hit->unk_14.x = unk_50.x;
            hit->unk_14.y = unk_50.y;
            hit->unk_14.z = unk_50.z;
            hit->unk_04 = 0;
            hit->unk_08.x = q.x;
            hit->unk_08.y = q.y;
            hit->unk_08.z = q.z;
            hit->unk_00 = VEC_Mag(&v);
            hit->unk_20 = unk_60;
        }
        return TRUE;
    }
    return FALSE;
}

// ---- Unk_020dea38 (vtable 0x020dea38) ----

BOOL Unk_020dea38::vf1(const VecFx32* p) { return FALSE; }

void Unk_020dea38::vf2(MtxFx43* m) {
    MI_CpuCopyFast(m, &unk_10, sizeof(MtxFx43));
    if (unk_40) {
        unk_40->vf2(m);
    }
}

void Unk_020dea38::vf3(u32 a, u32 b) {
    if (unk_40) {
        unk_40->vf3(a, b);
    }
}

void Unk_020dea38::vf4(u32 a, u32 b) {
    if (unk_40) {
        unk_40->vf4(a, b);
    }
}

void Unk_020dea38::vf5(u32 a, u32 b, u32 c) {
    if (unk_40) {
        unk_40->vf5(a, b, c);
    }
}
