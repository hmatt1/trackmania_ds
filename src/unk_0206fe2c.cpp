// 0x0206fe2c..0x02070014 (.text): one translation unit, Thumb, one function and no data.
//
// The plane through three points: the normal of (c - a) x (b - a), normalized (straight up when the points are on
// one line), and the distance that puts a on the plane. The .pvs object (src/unk_02058474.cpp) makes its view
// volumes' six planes with it.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_0206fe2c.h"

static inline fx32 Unk_abs(fx32 a) { return a < 0 ? -a : a; }

static inline fx32 Unk_max(fx32 a, fx32 b) { return a > b ? a : b; }

extern "C" Unk_020598f8_Plane* func_0206fe2c(Unk_020598f8_Plane* p, const VecFx32* a, const VecFx32* b,
                                             const VecFx32* c) {
    fx32 ux, uy, uz;
    uz = b->z - a->z;
    uy = b->y - a->y;
    ux = b->x - a->x;
    fx32 vz = c->z - a->z;
    fx32 vy = c->y - a->y;
    fx32 vx = c->x - a->x;
    // (c - a) is scaled down to below one first, so that the products stay small.
    fx32 m = Unk_max(Unk_abs(vx), Unk_abs(vy));
    m = Unk_max(m, Unk_abs(vz));
    if (m > FX32_ONE) {
        fx64c inv = FX_InvFx64c(m);
        vx = FX_Mul32x64cInline(vx, inv);
        vy = FX_Mul32x64cInline(vy, inv);
        vz = FX_Mul32x64cInline(vz, inv);
    }
    p->x = (fx32)(((fx64)vy * uz - (fx64)vz * uy + 0x800) >> FX32_SHIFT);
    p->y = (fx32)(((fx64)vz * ux - (fx64)vx * uz + 0x800) >> FX32_SHIFT);
    p->z = (fx32)(((fx64)vx * uy - (fx64)vy * ux + 0x800) >> FX32_SHIFT);
    if (p->x == 0 && p->y == 0 && p->z == 0) {
        p->x = 0;
        p->y = 0;
        p->z = FX32_ONE;
    } else {
        VEC_Normalize((VecFx32*)p, (VecFx32*)p);
    }
    p->d = -(fx32)(((fx64)p->z * a->z + ((fx64)p->x * a->x + (fx64)p->y * a->y) + 0x800) >> FX32_SHIFT);
    return p;
}
