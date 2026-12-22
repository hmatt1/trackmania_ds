// CharArea: the graphics manager's character areas (0x4bc[6]): an area of VRAM cut into slotCount slots of slotSize
// bytes, each holding one character of an MapCharacters and shared by count. nextFree links the free slots (0xffff
// ends the list, firstFree is the first), counts is each slot's count, owners the characters object each slot
// holds, pendingReleases the releases asked for until the next charAreaFlushReleases, vram the VRAM, usedCount how
// many slots are taken, engine the screen. src/resources/char_area.cpp has the functions (C names: the graphics manager declares them so).
#ifndef UNK_02077D68_H
#define UNK_02077D68_H

#include <nitro/types.h>

#include <vector>

#include "ref_counted.h"

struct MapCharacters;

// EVIDENCE: a BG character area: GraphicsManager::setDisplayMode sets each up over a part of BG VRAM
//   (charAreaInit), the font's glyphs and the maps' tiles are copied into its slots (charAreaAdd) and given back
//   (charAreaRelease). Was Unk_02077d68.
struct CharArea {
    CharArea();
    ~CharArea();
    u16* nextFree;  // EVIDENCE: per slot, the next free slot (0xffff: none). Was unk_00.
    u32* counts;  // EVIDENCE: per slot, its users (charAreaAdd 1, charAreaRelease takes one; 0 frees it). Was unk_04.
    std::vector<RefPtr<MapCharacters> > owners;  // EVIDENCE: per slot, the characters object copied into it. Was unk_08.
    u16* pendingReleases;  // EVIDENCE: per slot, releases charAreaRelease(later) counts until charAreaFlushReleases. Was unk_14.
    u16 firstFree;  // EVIDENCE: the first free slot. Was unk_18.
    u32 slotCount;  // EVIDENCE: size / slotSize, at most 0x400. Was unk_1C.
    u8* vram;  // EVIDENCE: the area's VRAM (charAreaInit; the DMA destination). Was unk_20.
    s32 usedCount;  // EVIDENCE: the slots taken. Was unk_24.
    u32 slotSize;  // EVIDENCE: the bytes of one slot (32 or 64). Was unk_28.
    s32 engine;  // EVIDENCE: 0 main, 1 sub (charAreaInit's engine; passed to the characters object). Was unk_2C.
};

extern "C" {
void charAreaFreeSlot(CharArea* self, u16 slot);
void charAreaClear(CharArea* self);
void charAreaFlushReleases(CharArea* self);
void charAreaRelease(CharArea* self, u16 slot, BOOL later);
u16 charAreaAdd(CharArea* self, MapCharacters* owner, u16 charIndex);
void charAreaInit(CharArea* self, int engine, void* vram, u32 size, u32 slotSize, int firstFree);
void charAreaFree(CharArea* self);
}

#endif
