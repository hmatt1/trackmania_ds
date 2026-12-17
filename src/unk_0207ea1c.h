#ifndef UNK_0207EA1C_H
#define UNK_0207EA1C_H

#include <nitro.h>

// The grid (func_0207ea1c, src/unk_0207ea1c.cpp, sets it up): cell counts, origin, size, cells per unit
// (dims / size, fx64c), the inverse of that, and the cell size (size / dims).
struct Unk_02069814_Grid {
    u32 unk_00[3];
    VecFx32 unk_0C;
    VecFx32 unk_18;
    fx64 unk_24[3];
    fx64 unk_3C[3];
    fx32 unk_54[3];
};

extern "C" void func_0207ea1c(Unk_02069814_Grid* g, const u32* dims, const VecFx32* min, const VecFx32* size);

// ITCM (0x01ffc950): the cells along a segment, calling back for each (src/unk_0207ea1c.cpp).
struct CollisionMesh;
extern "C" BOOL func_01ffc950(const VecFx32* a, const VecFx32* b, BOOL (*cb)(u32* cell, CollisionMesh* o),
                              CollisionMesh* o);

#endif
