// 0x0207ea1c..0x0207eacc (.text): one translation unit, Thumb, one function and no data. It sets up the grid of the
// .hzc collision mesh (the object at 0x02069814, which calls it twice).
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
