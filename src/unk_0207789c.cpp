// 0x0207789c..0x02078244 (.text), .data 0x020e0740..0x020e0774: one translation unit, Thumb.
//
// CharArea, the graphics manager's character areas (src/unk_02077d68.h): a character of an MapCharacters is
// copied into a free slot of the area the first time it is asked for and shared by count after that; a slot whose
// count reaches 0 is given back to its characters object and freed. The functions come in the reverse of their
// order here, then the copies of the vector of counted pointers.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_02077d68.h"

CharArea::CharArea()
    : nextFree(0), counts(0), pendingReleases(0), firstFree(0), slotCount(0), vram(0), usedCount(0), slotSize(0x20), engine(-1) {}

CharArea::~CharArea() { charAreaFree(this); }

extern "C" {

// EVIDENCE: deletes the slot tables; the destructor calls it. Was func_02077d18.
void charAreaFree(CharArea* p) {
    delete[] p->nextFree;
    delete[] p->counts;
    delete[] p->pendingReleases;
    p->nextFree = 0;
    p->counts = 0;
    p->pendingReleases = 0;
    p->owners.resize(0);
}

// EVIDENCE: cuts size bytes of VRAM into slots of slot bytes and makes the free list (GraphicsManager::setDisplayMode).
//   Was func_02077b94.
void charAreaInit(CharArea* p, int engine, void* vram, u32 size, u32 slot, int first) {
    if (size == 0) {
        p->slotCount = 0;
        return;
    }
    p->slotSize = slot;
    MI_CpuClear16(vram, slot);
    p->vram = (u8*)vram;
    p->slotCount = size / p->slotSize;
    if (p->slotCount > 0x400) {
        p->slotCount = 0x400;
    }
    p->nextFree = new u16[p->slotCount];
    p->counts = new u32[p->slotCount];
    p->owners.resize(p->slotCount);
    p->pendingReleases = new u16[p->slotCount];
    for (int i = 0; i < p->slotCount; i++) {
        p->nextFree[i] = i + 1;
        p->counts[i] = 0;
        p->owners[i] = 0;
        p->pendingReleases[i] = 0;
    }
    p->nextFree[p->slotCount - 1] = 0xffff;
    p->firstFree = first;
    p->engine = engine;
    p->usedCount = 0;
}

// EVIDENCE: takes a free slot and DMAs character n of q into it; returns the slot (0xffff: full). Was func_02077ae0.
u16 charAreaAdd(CharArea* p, MapCharacters* q, u16 n) {
    if (p->slotCount == 0) {
        return 0xffff;
    }
    u16 i = p->firstFree;
    if (i == 0xffff) {
        return i;
    }
    p->firstFree = p->nextFree[i];
    p->counts[i] = 1;
    p->owners.at(i) = q;
    q->func_02071898(p->engine, n, i);
    u32 size = p->slotSize;
    MI_DmaCopy16(3, q->characterData->unk_14 + n * size, p->vram + i * size, size);
    p->usedCount++;
    return i;
}

// EVIDENCE: takes one user off slot i (or, later, counts it for charAreaFlushReleases); frees the slot at 0. Was
//   func_02077a34.
void charAreaRelease(CharArea* p, u16 i, BOOL later) {
    if (i == 0xffff) {
        return;
    }
    if (later) {
        p->pendingReleases[i]++;
        return;
    }
    if (p->counts[i] != 0) {
        if (--p->counts[i] == 0) {
            RefPtr<MapCharacters>& r = p->owners.at(i);
            r->func_02071868(p->engine, i);
            r = 0;
            p->nextFree[i] = p->firstFree;
            p->firstFree = i;
            p->usedCount--;
            if (i != 0) {
                MI_CpuClear16(p->vram, p->slotSize);
            }
        }
    }
}

static inline void Unk_02077d68_free(CharArea* p, u16 i) {
    p->owners.at(i)->func_02071868(p->engine, i);
    p->owners.at(i) = 0;
    p->nextFree[i] = p->firstFree;
    p->firstFree = i;
    p->usedCount--;
    if (i != 0) {
        MI_CpuClear16(p->vram, p->slotSize);
    }
}

// EVIDENCE: applies the releases counted in pendingReleases. Was func_02077968.
void charAreaFlushReleases(CharArea* p) {
    u16* q = p->pendingReleases;
    for (u32 i = 0; i < p->slotCount; q++, i++) {
        if (*q != 0) {
            p->counts[i] -= *q;
            if (p->counts[i] == 0) {
                p->owners.at(i)->func_02071868(p->engine, (u16)i);
                p->owners.at(i) = 0;
                p->nextFree[i] = p->firstFree;
                p->firstFree = i;
                p->usedCount--;
                if (i != 0) {
                    MI_CpuClear16(p->vram, p->slotSize);
                }
            }
            *q = 0;
        }
    }
}

// EVIDENCE: frees every slot (charAreaFreeSlot). Was func_02077944.
void charAreaClear(CharArea* p) {
    for (u32 i = 0; i < p->slotCount; i++) {
        charAreaFreeSlot(p, i);
    }
}

// REVISIT: charAreaClear is the only caller and a function called once is always inlined; the pragma stands for
// whatever kept it out of line in the original.
#pragma auto_inline off
// EVIDENCE: frees slot i whatever its count (not slot 0). Was func_0207789c.
void charAreaFreeSlot(CharArea* p, u16 i) {
    if (i != 0 && i != 0xffff && p->counts != 0 && p->counts[i] != 0) {
        p->counts[i] = 0;
        Unk_02077d68_free(p, i);
    }
}
#pragma auto_inline reset

}
