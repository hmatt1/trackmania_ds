#ifndef UNK_0207A648_H
#define UNK_0207A648_H

#include <nitro/types.h>

// An OBJ VRAM allocator (src/graphics/obj_vram_allocator.cpp): the graphics manager has two (objVram[2], [0] main, [1] sub). The
// VRAM is cut into 32-byte units: units is a u16 per unit (0xf000 free; the first unit of a block holds its length,
// the others 0xfffe), unitCount the number of units, freeUnits how many are free, engine the engine.
// EVIDENCE: hands out and takes back runs of OBJ VRAM units (objVramAlloc / objVramFree) for the main and sub
//   OBJ VRAM (GraphicsManager::objVram). Was Unk_0207a648.
struct ObjVramAllocator {
    ObjVramAllocator();
    ~ObjVramAllocator();
    u16* units;      // EVIDENCE: a u16 per 32-byte unit (0xf000 free, the block length, 0xfffe). Was unk_00.
    u32 unitCount;   // EVIDENCE: size >> 5 (objVramInit); objVramAlloc's loop bound. Was unk_04.
    u16 freeUnits;   // EVIDENCE: objVramAlloc subtracts n, objVramFree adds it back. Was unk_08.
    int engine;     // EVIDENCE: 0 main, 1 sub (objVramInit); picks objCharShift[engine & 1]. Was unk_0C.
};

extern "C" {
void objVramFree(ObjVramAllocator* self, u32 unitIndex);
u16 objVramAlloc(ObjVramAllocator* self, u32 count);
void objVramRelease(ObjVramAllocator* self);
void objVramInit(ObjVramAllocator* self, void* vram, u32 size, int engine);
}

#endif
