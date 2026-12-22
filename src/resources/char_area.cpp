// 0x0207789c..0x02078244 (.text), .data 0x020e0740..0x020e0774: one translation unit, Thumb.
//
// CharArea, the graphics manager's character areas (src/resources/char_area.h): a character of an MapCharacters is
// copied into a free slot of the area the first time it is asked for and shared by count after that; a slot whose
// count reaches 0 is given back to its characters object and freed. The functions come in the reverse of their
// order here, then the copies of the vector of counted pointers.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>

#include "graphics_manager.h"
#include "char_area.h"

CharArea::CharArea()
    : nextFree(0), counts(0), pendingReleases(0), firstFree(0), slotCount(0), vram(0), usedCount(0), slotSize(0x20), engine(-1) {}

CharArea::~CharArea() { charAreaFree(this); }

extern "C" {

// EVIDENCE: deletes the slot tables; the destructor calls it. Was func_02077d18.
void charAreaFree(CharArea* self) {
    delete[] self->nextFree;
    delete[] self->counts;
    delete[] self->pendingReleases;
    self->nextFree = 0;
    self->counts = 0;
    self->pendingReleases = 0;
    self->owners.resize(0);
}

// EVIDENCE: cuts size bytes of VRAM into slots of slotSize bytes and makes the free list (GraphicsManager::setDisplayMode).
//   Was func_02077b94.
void charAreaInit(CharArea* self, int engine, void* vram, u32 size, u32 slotSize, int firstFree) {
    if (size == 0) {
        self->slotCount = 0;
        return;
    }
    self->slotSize = slotSize;
    MI_CpuClear16(vram, slotSize);
    self->vram = (u8*)vram;
    self->slotCount = size / self->slotSize;
    if (self->slotCount > 0x400) {
        self->slotCount = 0x400;
    }
    self->nextFree = new u16[self->slotCount];
    self->counts = new u32[self->slotCount];
    self->owners.resize(self->slotCount);
    self->pendingReleases = new u16[self->slotCount];
    for (int i = 0; i < self->slotCount; i++) {
        self->nextFree[i] = i + 1;
        self->counts[i] = 0;
        self->owners[i] = 0;
        self->pendingReleases[i] = 0;
    }
    self->nextFree[self->slotCount - 1] = 0xffff;
    self->firstFree = firstFree;
    self->engine = engine;
    self->usedCount = 0;
}

// EVIDENCE: takes a free slot and DMAs character charIndex of owner into it; returns the slot (0xffff: full). Was func_02077ae0.
u16 charAreaAdd(CharArea* self, MapCharacters* owner, u16 charIndex) {
    if (self->slotCount == 0) {
        return 0xffff;
    }
    u16 i = self->firstFree;
    if (i == 0xffff) {
        return i;
    }
    self->firstFree = self->nextFree[i];
    self->counts[i] = 1;
    self->owners.at(i) = owner;
    owner->setCharSlot(self->engine, charIndex, i);
    u32 size = self->slotSize;
    MI_DmaCopy16(3, owner->characterData->pRawData + charIndex * size, self->vram + i * size, size);
    self->usedCount++;
    return i;
}

// EVIDENCE: takes one user off slot i (or, later, counts it for charAreaFlushReleases); frees the slot at 0. Was
//   func_02077a34.
void charAreaRelease(CharArea* self, u16 slot, BOOL later) {
    if (slot == 0xffff) {
        return;
    }
    if (later) {
        self->pendingReleases[slot]++;
        return;
    }
    if (self->counts[slot] != 0) {
        if (--self->counts[slot] == 0) {
            RefPtr<MapCharacters>& owner = self->owners.at(slot);
            owner->freeSlot(self->engine, slot);
            owner = 0;
            self->nextFree[slot] = self->firstFree;
            self->firstFree = slot;
            self->usedCount--;
            if (slot != 0) {
                MI_CpuClear16(self->vram, self->slotSize);
            }
        }
    }
}

static inline void freeCharAreaSlot(CharArea* self, u16 slot) {  // Was Unk_02077d68_free.
    self->owners.at(slot)->freeSlot(self->engine, slot);
    self->owners.at(slot) = 0;
    self->nextFree[slot] = self->firstFree;
    self->firstFree = slot;
    self->usedCount--;
    if (slot != 0) {
        MI_CpuClear16(self->vram, self->slotSize);
    }
}

// EVIDENCE: applies the releases counted in pendingReleases. Was func_02077968.
void charAreaFlushReleases(CharArea* self) {
    u16* pendingReleases = self->pendingReleases;
    for (u32 i = 0; i < self->slotCount; pendingReleases++, i++) {
        if (*pendingReleases != 0) {
            self->counts[i] -= *pendingReleases;
            if (self->counts[i] == 0) {
                self->owners.at(i)->freeSlot(self->engine, (u16)i);
                self->owners.at(i) = 0;
                self->nextFree[i] = self->firstFree;
                self->firstFree = i;
                self->usedCount--;
                if (i != 0) {
                    MI_CpuClear16(self->vram, self->slotSize);
                }
            }
            *pendingReleases = 0;
        }
    }
}

// EVIDENCE: frees every slot (charAreaFreeSlot). Was func_02077944.
void charAreaClear(CharArea* self) {
    for (u32 i = 0; i < self->slotCount; i++) {
        charAreaFreeSlot(self, i);
    }
}

// REVISIT: charAreaClear is the only caller and a function called once is always inlined; the pragma stands for
// whatever kept it out of line in the original.
#pragma auto_inline off
// EVIDENCE: frees slot i whatever its count (not slot 0). Was func_0207789c.
void charAreaFreeSlot(CharArea* self, u16 slot) {
    if (slot != 0 && slot != 0xffff && self->counts != 0 && self->counts[slot] != 0) {
        self->counts[slot] = 0;
        freeCharAreaSlot(self, slot);
    }
}
#pragma auto_inline reset

}
