// 0x0207ea1c..0x0207eacc (.text), 0x01ffc950..0x01ffcc58 (.itcm): one translation unit, Thumb, two functions and no
// data. func_0207ea1c sets up the grid of the .hzc collision mesh (the object at 0x02069814, which calls it twice);
// func_01ffc950 (ITCM) gives the cells of a unit grid along a segment (that object's segment query calls it).
// REVISIT: that func_01ffc950 is this object's is a guess. Its place in ITCM says only that its object is linked
// after unk_02078434 and before the game's sbc.c (0x0208100c); it has no data, and nothing but unk_02069814 calls it.
// This file is in that range, is Thumb too, serves the same caller and uses the same fx64c arithmetic. It could be an
// object of its own with nothing but this function.
#include "unk_0207ea1c.h"

extern "C" void func_0207ea1c(Unk_02069814_Grid* g, const u32* dims, const VecFx32* min, const VecFx32* size) {
    g->unk_00[0] = dims[0];
    g->unk_00[1] = dims[1];
    g->unk_00[2] = dims[2];
    g->unk_0C.x = min->x;
    g->unk_0C.y = min->y;
    g->unk_0C.z = min->z;
    g->unk_18.x = size->x;
    g->unk_18.y = size->y;
    g->unk_18.z = size->z;
    g->unk_54[0] = FX_Div(g->unk_18.x, g->unk_00[0] << FX32_SHIFT);
    g->unk_54[1] = FX_Div(g->unk_18.y, g->unk_00[1] << FX32_SHIFT);
    g->unk_54[2] = FX_Div(g->unk_18.z, g->unk_00[2] << FX32_SHIFT);
    g->unk_24[0] = FX_DivFx64c(g->unk_00[0] << FX32_SHIFT, g->unk_18.x);
    g->unk_24[1] = FX_DivFx64c(g->unk_00[1] << FX32_SHIFT, g->unk_18.y);
    g->unk_24[2] = FX_DivFx64c(g->unk_00[2] << FX32_SHIFT, g->unk_18.z);
    g->unk_3C[0] = FX_InvFx64c((fx32)(g->unk_24[0] >> 20));
    g->unk_3C[1] = FX_InvFx64c((fx32)(g->unk_24[1] >> 20));
    g->unk_3C[2] = FX_InvFx64c((fx32)(g->unk_24[2] >> 20));
}

// ======== ITCM (0x01ffc950 .. 0x01ffcc58) ========
#include <nitro/itcm_begin.h>

// The cells of a grid of unit cells (FX32_ONE) along the segment from a to b: cb is called with each cell's three
// indices, from a's cell on, until b's cell is reached or the segment's length is passed. It returns 0 as soon as
// cb returns 0, else 1.
extern "C" BOOL func_01ffc950(const VecFx32* a, const VecFx32* b, BOOL (*cb)(u32* cell, CollisionMesh* o),
                              CollisionMesh* o) {
    VecFx32 d;
    s32 cell[3];
    fx32 len;
    s32 endX, endY, endZ;
    s32 stepX;
    fx64 dtx;
    s32 stepY;
    fx64 dty;
    s32 stepZ;
    fx64 dtz;
    fx32 tx, ty, tz;
    s32 n;
    s32 axis;

    d.x = b->x;
    d.y = b->y;
    d.z = b->z;
    d.x -= a->x;
    d.y -= a->y;
    d.z -= a->z;
    len = VEC_Mag(&d);
    if (d.x == 0 && d.y == 0 && d.z == 0) {
        d.x = 0;
        d.y = 0;
        d.z = FX32_ONE;
    } else {
        VEC_Normalize(&d, &d);
    }
    cell[0] = (fx32)(a->x & 0xfffff000) >> FX32_SHIFT;
    cell[1] = (fx32)(a->y & 0xfffff000) >> FX32_SHIFT;
    cell[2] = (fx32)(a->z & 0xfffff000) >> FX32_SHIFT;
    endX = (fx32)(b->x & 0xfffff000) >> FX32_SHIFT;
    endY = (fx32)(b->y & 0xfffff000) >> FX32_SHIFT;
    endZ = (fx32)(b->z & 0xfffff000) >> FX32_SHIFT;

    if (d.x > 0) {
        stepX = 1;
        n = cell[0] + 1;
    } else {
        stepX = -1;
        n = cell[0];
    }
    if (d.x != 0) {
        fx64c inv = FX_InvFx64c(d.x);
        tx = (fx32)((inv * ((n << FX32_SHIFT) - a->x) + 0x80000000LL) >> 32);
        dtx = (inv * stepX + 0x80000) >> 20;
    } else {
        tx = 0x7fffffff;
        dtx = 0;
    }
    if (d.y > 0) {
        stepY = 1;
        n = cell[1] + 1;
    } else {
        stepY = -1;
        n = cell[1];
    }
    if (d.y != 0) {
        fx64c inv = FX_InvFx64c(d.y);
        ty = (fx32)((inv * ((n << FX32_SHIFT) - a->y) + 0x80000000LL) >> 32);
        dty = (inv * stepY + 0x80000) >> 20;
    } else {
        ty = 0x7fffffff;
        dty = 0;
    }
    if (d.z > 0) {
        stepZ = 1;
        n = cell[2] + 1;
    } else {
        stepZ = -1;
        n = cell[2];
    }
    if (d.z != 0) {
        fx64c inv = FX_InvFx64c(d.z);
        tz = (fx32)((inv * ((n << FX32_SHIFT) - a->z) + 0x80000000LL) >> 32);
        dtz = (inv * stepZ + 0x80000) >> 20;
    } else {
        tz = 0x7fffffff;
        dtz = 0;
    }

    if (!cb((u32*)cell, o)) {
        return FALSE;
    }
    while ((cell[0] != endX || cell[1] != endY || cell[2] != endZ) &&
           (tx <= len + 4 || ty <= len + 4 || tz <= len + 4)) {
        if (tx <= ty && tx < tz) {
            axis = 0;
        } else if (ty <= tx && ty < tz) {
            axis = 1;
        } else if (tz <= tx && tz < ty) {
            axis = 2;
        } else {
            axis = -1;
        }
        switch (axis) {
        case 0:
            tx += dtx;
            cell[0] += stepX;
            break;
        case 1:
            ty += dty;
            cell[1] += stepY;
            break;
        case 2:
            tz += dtz;
            cell[2] += stepZ;
            break;
        case -1:
            if (tx == ty) {
                if (tx == tz) {
                    tz += dtz;
                    cell[2] += stepZ;
                }
                tx += dtx;
                cell[0] += stepX;
                ty += dty;
                cell[1] += stepY;
            } else if (ty == tz) {
                if (ty == tx) {
                    tx += dtx;
                    cell[0] += stepX;
                }
                ty += dty;
                cell[1] += stepY;
                tz += dtz;
                cell[2] += stepZ;
            } else if (tz == tx) {
                if (tz == ty) {
                    ty += dty;
                    cell[1] += stepY;
                }
                tz += dtz;
                cell[2] += stepZ;
                tx += dtx;
                cell[0] += stepX;
            }
            break;
        }
        if (!cb((u32*)cell, o)) {
            return FALSE;
        }
    }
    return TRUE;
}

#include <nitro/itcm_end.h>
