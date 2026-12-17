// 0x02078244..0x02078434 (.text), DTCM .bss 0x027e089c..0x027e08a4 (subObjPaletteState, mainObjPaletteState): one translation
// unit, Thumb.
//
// PaletteSlots, the graphics manager's palette slots (src/unk_0207841c.h): a palette (one of the 16 of an
// MapPalette) is copied into a free slot the first time it is asked for and shared by count after that. Slot 0 is
// kept back unless the caller allows it. The functions come in the reverse of their order here.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_0207841c.h"

// Per engine (0x027e089c the sub, 0x027e08a0 the main), what has taken the whole OBJ palette: 1 a 2D sprite context
// (src/unk_02081fd0.cpp), 2 the graphics manager's setSpritePalette (src/unk_02046e5c.cpp), 0 none. In DTCM.
// REVISIT: owner picked, not shown: the link order allows any object from src/unk_02071d9c.cpp to sbc_tm.o; this
// file's palette slots are the closest topic. Nothing in this file uses them. Defined main first only because the
// size sort then gives the ROM's order (sub first); defined in address order they come out swapped.
#include <nitro/dtcm_begin.h>
extern "C" {
// EVIDENCE: the main screen's OBJ palette (objPalettes[0], HW_OBJ_PLTT): 0 free, 1 loaded by a sprite context, 2 set
//   by setSpritePalette. Was data_027e08a0.
u32 mainObjPaletteState;
// EVIDENCE: the sub screen's OBJ palette (objPalettes[1], HW_DB_OBJ_PLTT): 0 free, 1 loaded by a sprite context, 2 set
//   by setSpritePalette. Was data_027e089c.
u32 subObjPaletteState;
}
#include <nitro/dtcm_end.h>

PaletteSlots::PaletteSlots() : paletteMemory(0), allTaken(0) {}

PaletteSlots::~PaletteSlots() {}

extern "C" {

void paletteSlotsInit(PaletteSlots* p, void* pltt) {
    for (int i = 0; i < 16; i++) {
        p->nextFree[i] = i + 1;
    }
    p->paletteMemory = (u16*)pltt;
    p->takenCount = 0;
    p->firstFree = 0;
    MI_CpuClearFast(p->slots, sizeof(p->slots));
}

void paletteSlotsClose(PaletteSlots* p) { p->paletteMemory = 0; }

s32 paletteSlotsAcquire(PaletteSlots* p, MapPalette* key, int id, u8 b) {
    PaletteSlot* e = p->slots;
    for (int k = 0; k < 16; e++, k++) {
        if (e->key == key && e->paletteIndex == id) {
            e->users++;
            return k;
        }
    }
    // REVISIT: assigned in two statements only so the address is computed before the byte argument is stored
    // (a local assigned once is folded into the call); the original may have had another shape.
    const u16* src = key->paletteData->unk_0C;
    src += id * 16;
    return paletteSlotsAdd(p, key, id, src, b);
}

// REVISIT: the ROM calls this from paletteSlotsAcquire, its only caller, and a function called once is always inlined;
// the pragma stands for whatever kept it out of line in the original (another caller the link removed?).
#pragma auto_inline off
s32 paletteSlotsAdd(PaletteSlots* p, void* key, s32 id, const void* src, u8 any) {
    if (p->takenCount == 16) {
        return -1;
    }
    s32 i = p->firstFree;
    if (any == 0 && i == 0) {
        i = p->nextFree[i];
        p->nextFree[0] = p->nextFree[i];
    } else {
        p->firstFree = p->nextFree[i];
    }
    p->takenCount++;
    MI_CpuCopy16(src, p->paletteMemory + i * 16, 0x20);
    p->slots[i].key = key;
    p->slots[i].paletteIndex = id;
    p->slots[i].users = 1;
    return i;
}
#pragma auto_inline reset

void paletteSlotsRelease(PaletteSlots* p, s32 i) {
    if (p->slots[i].users != 0) {
        if (--p->slots[i].users == 0) {
            p->nextFree[i] = p->firstFree;
            p->firstFree = i;
            p->takenCount--;
            p->slots[i].key = 0;
        }
    }
}

BOOL paletteSlotsTakeAll(PaletteSlots* p, BOOL on) {
    BOOL r = FALSE;
    if (on) {
        r = p->allTaken == 0;
        if (p->allTaken == 0 && p->takenCount != 0) {
            for (int i = 0; i < 16; i++) {
                p->nextFree[i] = i + 1;
            }
            p->firstFree = 0;
            p->takenCount = 0;
            MI_CpuClearFast(p->slots, sizeof(p->slots));
        }
        p->allTaken = 1;
        p->takenCount = 16;
    } else if (p->allTaken == 1) {
        p->allTaken = 0;
        p->takenCount = 0;
    }
    return r;
}

}
