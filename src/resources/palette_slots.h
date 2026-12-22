// PaletteSlots: the graphics manager's palette slots (0x06c: OBJ, 0x294: BG; [0] main, [1] sub). Sixteen slots of
// 16 colours each in paletteMemory, shared by count: slots says which palette (a MapPalette and one of its 16) a
// slot holds, nextFree links the free slots, firstFree is the first free one and takenCount how many are taken. src/resources/palette_slots.cpp has the functions (C names: the graphics manager declares them so).
// EVIDENCE: sixteen 16-colour palette slots in one palette memory, shared by count (the graphics manager's
//   objPalettes / bgPalettes on HW_OBJ_PLTT, HW_BG_PLTT, ...). Was Unk_0207841c; PaletteSlot was Unk_0207841c_E.
#ifndef UNK_0207841C_H
#define UNK_0207841C_H

#include <nitro/types.h>

struct MapPalette;

struct PaletteSlot {
    void* key;  // EVIDENCE: the palette object the slot holds (paletteSlotsAdd's key; Acquire compares it). Was unk_00.
    s32 paletteIndex;  // EVIDENCE: which of its 16 palettes (paletteSlotsAdd's id). Was unk_04.
    s32 users;  // EVIDENCE: Acquire counts it up, Release down and frees the slot at 0. Was unk_08.
};

struct PaletteSlots {
    PaletteSlots();
    ~PaletteSlots();
    PaletteSlot slots[16];  // EVIDENCE: what each slot holds (paletteSlotsAdd/Acquire/Release). Was unk_000.
    s32 nextFree[16];  // EVIDENCE: the free list's links (Release pushes, Add pops; Init: i + 1). Was unk_0C0.
    s32 firstFree;  // EVIDENCE: the first free slot (paletteSlotsAdd takes it). Was unk_100.
    s32 takenCount;  // EVIDENCE: the slots taken (16: none left, paletteSlotsAdd fails). Was unk_104.
    u16* paletteMemory;  // EVIDENCE: the palette memory (paletteSlotsInit's pltt); slot i is 16 colours at i * 16. Was unk_108.
    u8 unk_10C[4];
    u8 allTaken;  // EVIDENCE: set by paletteSlotsTakeAll: all 16 slots taken (takenCount = 16). Was unk_110.
};

extern "C" {
// EVIDENCE: on: marks all 16 slots taken (clearing them first if nothing had taken them); off: frees them again.
//   The 2D sprite context calls it to take a whole OBJ palette. Was func_02078244.
BOOL paletteSlotsTakeAll(PaletteSlots* self, BOOL on);
// EVIDENCE: counts slot i's users down and frees it at 0 (the font, the 2D maps). Was func_020782bc.
void paletteSlotsRelease(PaletteSlots* self, s32 slot);
// EVIDENCE: copies 16 colours from src into the first free slot (slot 0 only when any), records key/id, count 1.
//   Was func_02078308.
s32 paletteSlotsAdd(PaletteSlots* self, void* key, s32 id, const void* src, u8 any);
// EVIDENCE: the slot holding palette id of key, counted up, or paletteSlotsAdd of its colours. Was func_02078394.
s32 paletteSlotsAcquire(PaletteSlots* self, MapPalette* key, int id, u8 any);
// EVIDENCE: clears the palette memory pointer (setDisplayMode, before setting up the new mode). Was func_020783d4.
void paletteSlotsClose(PaletteSlots* self);
// EVIDENCE: all slots free on palette memory pltt (setDisplayMode: HW_BG_PLTT, HW_DB_BG_PLTT, HW_OBJ_PLTT,
//   HW_DB_OBJ_PLTT). Was func_020783e0.
void paletteSlotsInit(PaletteSlots* self, void* pltt);
}

// The two screens' OBJ palettes' state (src/resources/palette_slots.cpp; DTCM): 0 free, 1 loaded by a sprite context, 2 set
// by setSpritePalette.
extern "C" {
extern u32 mainObjPaletteState;
extern u32 subObjPaletteState;
}

#endif
