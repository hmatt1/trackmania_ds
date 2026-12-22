// Visual: the base of the layer elements (a layer's objects, layerGetVisuals/layerGetVisualCount; the ITCM frame code
// draws them by visualType), and the pool the elements are made in. The base's own functions (its constructor 0x020578d4,
// its destructors 0x02057850..0x020578d4) are another object's; the elements' files only call them.
#ifndef UNK_020578D4_H
#define UNK_020578D4_H

#include <nitro/types.h>
#include <vector>

#include "ref_counted.h"

struct VisualContext;  // src/graphics/visual_context.h

// A pool of blocks of one size (poolAlloc takes a block, poolFree gives one back): chunkBlocks the number of
// blocks, name its name (the pooled class's: "elVisual3d", ...). Each one is a global its class's file defines.
// EVIDENCE: a pool of blocks of one class's size, named by the class ("gaTrigger", "dsVisual2dSpriteContextFast",
//   ...): poolAlloc / poolFree / poolRelease (src/graphics/object_pool.cpp). Was Unk_020fbef4.
struct ObjectPool {
    u32 chunkBlocks;  // EVIDENCE: the constructor's n: poolAlloc allocates that many blocks at once (new u8[chunkBlocks * size]). Was unk_00.
    const char* name;  // EVIDENCE: the constructor's name ("elVisual3d", "dsTexture", "gaTrigger", ...). Was unk_04.
    std::vector<void*> freeBlocks;  // EVIDENCE: the free blocks: poolAlloc pops one, poolFree pushes it back. Was unk_08.
    std::vector<void*> chunks;  // EVIDENCE: the chunks poolAlloc allocated; poolRelease deletes them. Was unk_14.
    u32 usedBlocks;  // EVIDENCE: counted up by poolAlloc, down by poolFree; poolRelease frees the chunks only at 0. Was unk_20.
    u32 heapBlocks;  // EVIDENCE: the blocks taken from operator new instead (another size, or the chunk used up). Was unk_24.
    u32 blockSize;  // EVIDENCE: poolAlloc's block size (b); poolFree's test whether a block is in the chunk. Was unk_28.

    ObjectPool(u32 chunkBlocks_, const char* name_) : chunkBlocks(chunkBlocks_), name(name_), usedBlocks(0), heapBlocks(0), blockSize(0) {}
};

extern "C" void* poolAlloc(ObjectPool* pool, u32 size, u32 blockSize);
extern "C" void poolFree(ObjectPool* pool, void* block, u32 size, u32 blockSize);

// The elements' base (vtable 0x020de1f4; the counted virtual base at +0x14).
// EVIDENCE: the common base of the classes whose pools are named "elVisual3d", "elVisual2dSprite", "elVisual2dMap"
//   and "elVisualParticle" (the pools' names are their classes' names; "elVisualShader" is a fifth pool), as
//   Visual3d is "elVisual3d" without the prefix. Was Unk_020578d4.
struct Visual : virtual RefCounted {
    u32 visualType;  // EVIDENCE: set by each element class's constructor: 1 Visual3d, 2 Visual2dSprite, 3 Visual2dMap, 4 VisualParticle; the frame code draws by it. Was unk_04.
    u8 drawOrder;  // EVIDENCE: Layer::sortVisuals / sortVisualsStep sort the layer's elements by it (ascending). Was unk_08.
    VisualContext* context;  // EVIDENCE: what the graphics manager made to draw the element (Visual2dSprite::getContext, makeVisual3dContext); deleted by ~Visual and deleteContexts. Was unk_0C.
    u8 visible;  // EVIDENCE: 1 from the constructor; the frame code skips the element when clear (MenuNode's show/hide set it). Was unk_10.

    Visual();
    virtual ~Visual();
};

#endif
