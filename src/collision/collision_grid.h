#ifndef UNK_0207EA1C_H
#define UNK_0207EA1C_H

#include <nitro.h>

// EVIDENCE: the collision mesh's uniform grid (initCollisionGrid, src/collision/collision_grid.cpp, sets it up): cell counts,
//   origin, size, cells per unit (dims / size, fx64c), the inverse of that, and the cell size (size / dims). Was
//   Unk_02069814_Grid.
struct CollisionGrid {
    u32 cellCount[3];  // EVIDENCE: dims; the cells array is x*y*z of them. Was unk_00.
    VecFx32 origin;  // EVIDENCE: the low corner (min); points are taken off it into grid space. Was unk_0C.
    VecFx32 size;  // EVIDENCE: the grid's extent. Was unk_18.
    fx64 cellsPerUnit[3];  // EVIDENCE: dims / size, multiplies a point into cell units. Was unk_24.
    fx64 unitsPerCell[3];  // EVIDENCE: the inverse; cell indices back to points (debugDrawGrid). Was unk_3C.
    fx32 cellSize[3];  // EVIDENCE: size / dims, the step of debugDrawGrid's lines. Was unk_54.
};

// EVIDENCE: stores the cell counts, origin and size and derives the scales. Was func_0207ea1c.
extern "C" void initCollisionGrid(CollisionGrid* self, const u32* dims, const VecFx32* min, const VecFx32* size);

// ITCM (0x01ffc950): the cells along a segment, calling back for each (src/collision/collision_grid.cpp).
// EVIDENCE: steps a unit grid cell by cell from a to b, calling cb for each cell. Was func_01ffc950.
struct CollisionMesh;
extern "C" BOOL walkGridSegment(const VecFx32* a, const VecFx32* b, BOOL (*cb)(u32* cell, CollisionMesh* o),
                              CollisionMesh* o);

#endif
