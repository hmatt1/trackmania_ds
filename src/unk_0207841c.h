// PaletteSlots: the graphics manager's palette slots (0x06c: OBJ, 0x294: BG; [0] main, [1] sub). Sixteen slots of
// 16 colours each in the palette memory at unk_108, shared by count: unk_000 says which palette (an MapPalette
// and one of its 16) a slot holds, unk_0C0 links the free slots, unk_100 is the first free one and unk_104 how many
// are taken. src/unk_02078244.cpp has the functions (C names: the graphics manager declares them so).
// EVIDENCE: sixteen 16-colour palette slots in one palette memory, shared by count (the graphics manager's
//   objPalettes / bgPalettes on HW_OBJ_PLTT, HW_BG_PLTT, ...). Was Unk_0207841c; PaletteSlot was Unk_0207841c_E.
#ifndef UNK_0207841C_H
#define UNK_0207841C_H

#include <nitro/types.h>

struct MapPalette;

struct PaletteSlot {
    void* unk_00;  // the palette object
    s32 unk_04;    // which of its palettes
    s32 unk_08;    // how many use the slot
};

struct PaletteSlots {
    PaletteSlots();
    ~PaletteSlots();
    PaletteSlot unk_000[16];
    s32 unk_0C0[16];
    s32 unk_100;
    s32 unk_104;
    u16* unk_108;
    u8 unk_10C[4];
    u8 unk_110;  // set by paletteSlotsTakeAll: all 16 slots taken (unk_104 = 16)
};

extern "C" {
// EVIDENCE: on: marks all 16 slots taken (clearing them first if nothing had taken them); off: frees them again.
//   The 2D sprite context calls it to take a whole OBJ palette. Was func_02078244.
BOOL paletteSlotsTakeAll(PaletteSlots* p, BOOL on);
// EVIDENCE: counts slot i's users down and frees it at 0 (the font, the 2D maps). Was func_020782bc.
void paletteSlotsRelease(PaletteSlots* p, s32 i);
// EVIDENCE: copies 16 colours from src into the first free slot (slot 0 only when any), records key/id, count 1.
//   Was func_02078308.
s32 paletteSlotsAdd(PaletteSlots* p, void* key, s32 id, const void* src, u8 any);
// EVIDENCE: the slot holding palette i of q, counted up, or paletteSlotsAdd of its colours. Was func_02078394.
s32 paletteSlotsAcquire(PaletteSlots* p, MapPalette* q, int i, u8 b);
// EVIDENCE: clears the palette memory pointer (setDisplayMode, before setting up the new mode). Was func_020783d4.
void paletteSlotsClose(PaletteSlots* p);
// EVIDENCE: all slots free on palette memory pltt (setDisplayMode: HW_BG_PLTT, HW_DB_BG_PLTT, HW_OBJ_PLTT,
//   HW_DB_OBJ_PLTT). Was func_020783e0.
void paletteSlotsInit(PaletteSlots* p, void* pltt);
}

#endif
