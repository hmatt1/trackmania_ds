// 0x0207a4c0..0x0207a668: the OBJ VRAM allocators (ObjVramAllocator, src/graphics/obj_vram_allocator.h). objVramAlloc takes n
// 32-byte units (halved or quartered by objCharShift's mode for the engine) and returns the first one's index, or
// 0xffff; objVramFree gives a block back. The object has no data. Its functions come in the reverse of their
// order here.
#include <nitro.h>

#include "obj_vram_allocator.h"

extern u32 objCharShift[2];  // a mode per engine (1: half the units, 2: a quarter), set by the graphics manager

ObjVramAllocator::ObjVramAllocator() : units(0), unitCount(0), engine(0) {}

ObjVramAllocator::~ObjVramAllocator() {
    delete[] units;
    units = 0;
}

// EVIDENCE: the graphics manager calls it for HW_OBJ_VRAM (engine 0) and HW_DB_OBJ_VRAM (1) with the OBJ
//   VRAM size: one u16 per 32-byte unit, all free (0xf000). Was func_0207a600.
void objVramInit(ObjVramAllocator* self, void* vram, u32 size, int engine) {
    if (size != 0) {
        self->unitCount = size >> 5;
        self->units = new u16[self->unitCount];
        self->engine = engine;
        if (self->units != 0) {
            u32 i;
            for (i = 0; i < self->unitCount; i++) {
                self->units[i] = 0xf000;
            }
            self->freeUnits = self->unitCount;
        }
    }
}

// EVIDENCE: deletes the unit map (the graphics manager, before setting a new display mode). Was
//   func_0207a5f0.
void objVramRelease(ObjVramAllocator* self) {
    delete[] self->units;
    self->units = 0;
}

// EVIDENCE: the first run of count free units (count scaled by objCharShift), marked used; its index or 0xffff.
//   Visual2dSpriteContextFast takes its sprite's tiles with it. Was func_0207a4f8.
u16 objVramAlloc(ObjVramAllocator* self, u32 count) {
    u16* map = self->units;
    if (map == 0 || count == 0) {
        return 0xffff;
    }
    u32 mode = objCharShift[self->engine & 1];
    if (mode == 1 && count > 1) {
        count = (count >> 1) + (count & 1);
    } else if (mode == 2 && count > 2) {
        count = (count & 1) + ((count >> 2) + ((count >> 1) & 1));
    }
    for (u32 i = 0; i < self->unitCount; i++) {
        u16 v = map[i];
        if (v < 0xfff) {
            i = i + v - 1;
        } else {
            // REVISIT: the block's address through p->units (twice) where the test reads map: with &map[i] the
            // compiler shares the address with v's load and computes it before the v < 0xfff test, the ROM after.
            // Also j declared before r, and r++ before j++, for the ROM's registers. What the original wrote is not
            // known (an iterator over the units?).
            u16* q = &self->units[i];
            if (v == 0xf000) {
                BOOL ok = TRUE;
                u32 j = 0;
                u16* r = &self->units[i];
                for (; j < count; r++, j++) {
                    if (*r != 0xf000) {
                        ok = FALSE;
                    }
                }
                if (ok) {
                    *q = count;
                    for (u32 j = 1; j < count; j++) {
                        self->units[i + j] = 0xfffe;
                    }
                    self->freeUnits -= count;
                    return i;
                }
            }
        }
    }
    return 0xffff;
}

// EVIDENCE: marks block unitIndex's units free again (Visual2dSpriteContextFast::freeVram). Was func_0207a4c0.
void objVramFree(ObjVramAllocator* self, u32 unitIndex) {
    if (unitIndex != 0xffff) {
        u16 n = self->units[unitIndex];
        for (int j = unitIndex; j < unitIndex + n; j++) {
            self->units[j] = 0xf000;
        }
        self->freeUnits += n;
    }
}
