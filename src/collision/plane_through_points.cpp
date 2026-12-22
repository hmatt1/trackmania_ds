// 0x0206fe2c..0x02070014 (.text): one translation unit, Thumb, one function and no data.
//
// The plane through three points: the normal of (c - a) x (b - a), normalized (straight up when the points are on
// one line), and the distance that puts a on the plane. The .pvs object (src/resources/pvs_data.cpp) makes its view
// volumes' six planes with it.
#include <nitro.h>

#include "pvs_plane.h"

static inline fx32 absFx32(fx32 a) { return a < 0 ? -a : a; }

static inline fx32 maxFx32(fx32 a, fx32 b) { return a > b ? a : b; }

extern "C" PvsPlane* planeFromPoints(PvsPlane* out, const VecFx32* a, const VecFx32* b,
                                             const VecFx32* c) {
    fx32 ux, uy, uz;
    uz = b->z - a->z;
    uy = b->y - a->y;
    ux = b->x - a->x;
    fx32 vz = c->z - a->z;
    fx32 vy = c->y - a->y;
    fx32 vx = c->x - a->x;
    // (c - a) is scaled down to below one first, so that the products stay small.
    fx32 m = maxFx32(absFx32(vx), absFx32(vy));
    m = maxFx32(m, absFx32(vz));
    if (m > FX32_ONE) {
        fx64c inv = FX_InvFx64c(m);
        vx = FX_Mul32x64cInline(vx, inv);
        vy = FX_Mul32x64cInline(vy, inv);
        vz = FX_Mul32x64cInline(vz, inv);
    }
    out->x = (fx32)(((fx64)vy * uz - (fx64)vz * uy + 0x800) >> FX32_SHIFT);
    out->y = (fx32)(((fx64)vz * ux - (fx64)vx * uz + 0x800) >> FX32_SHIFT);
    out->z = (fx32)(((fx64)vx * uy - (fx64)vy * ux + 0x800) >> FX32_SHIFT);
    if (out->x == 0 && out->y == 0 && out->z == 0) {
        out->x = 0;
        out->y = 0;
        out->z = FX32_ONE;
    } else {
        VEC_Normalize((VecFx32*)out, (VecFx32*)out);
    }
    out->d = -(fx32)(((fx64)out->z * a->z + ((fx64)out->x * a->x + (fx64)out->y * a->y) + 0x800) >> FX32_SHIFT);
    return out;
}
