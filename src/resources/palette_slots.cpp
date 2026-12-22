// 0x02078244..0x02078434 (.text), DTCM .bss 0x027e089c..0x027e08a4 (subObjPaletteState, mainObjPaletteState): one translation
// unit, Thumb.
//
// PaletteSlots, the graphics manager's palette slots (src/resources/palette_slots.h): a palette (one of the 16 of an
// MapPalette) is copied into a free slot the first time it is asked for and shared by count after that. Slot 0 is
// kept back unless the caller allows it. The functions come in the reverse of their order here.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>

#include "graphics_manager.h"
#include "palette_slots.h"

// Per engine (0x027e089c the sub, 0x027e08a0 the main), what has taken the whole OBJ palette: 1 a 2D sprite context
// (src/graphics/visual2d_sprite_context_fast.cpp), 2 the graphics manager's setSpritePalette (src/graphics/graphics_manager.cpp), 0 none. In DTCM.
// REVISIT: owner picked, not shown: the link order allows src/graphics/visual3d_context.cpp (its three 4-byte DTCM words could
// sort either side of them) or any object after it and before sbc_tm.o (not sbc_tm.o itself: its 1-byte
// data_027e08a4 would sort before them), or an overlay object linked there; the two need not even share an object.
// Their users (src/graphics/graphics_manager.cpp, src/graphics/visual2d_sprite_context_fast.cpp) are outside that range, and each choice links to the
// same bytes, so only the original's source or map would decide. This file's palette slots are the closest topic;
// nothing in it uses them. Defined main first only because the size sort then gives the ROM's order (sub first);
// defined in address order they come out swapped.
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

void paletteSlotsInit(PaletteSlots* self, void* pltt) {
    for (int i = 0; i < 16; i++) {
        self->nextFree[i] = i + 1;
    }
    self->paletteMemory = (u16*)pltt;
    self->takenCount = 0;
    self->firstFree = 0;
    MI_CpuClearFast(self->slots, sizeof(self->slots));
}

void paletteSlotsClose(PaletteSlots* self) { self->paletteMemory = 0; }

s32 paletteSlotsAcquire(PaletteSlots* self, MapPalette* key, int id, u8 any) {
    PaletteSlot* slots = self->slots;
    for (int k = 0; k < 16; slots++, k++) {
        if (slots->key == key && slots->paletteIndex == id) {
            slots->users++;
            return k;
        }
    }
    // REVISIT: assigned in two statements only so the address is computed before the byte argument is stored
    // (a local assigned once is folded into the call); the original may have had another shape.
    const u16* src = key->paletteData->pRawData;
    src += id * 16;
    return paletteSlotsAdd(self, key, id, src, any);
}

// REVISIT: the ROM calls this from paletteSlotsAcquire, its only caller, and a function called once is always inlined;
// the pragma stands for whatever kept it out of line in the original (another caller the link removed?).
#pragma auto_inline off
s32 paletteSlotsAdd(PaletteSlots* self, void* key, s32 id, const void* src, u8 any) {
    if (self->takenCount == 16) {
        return -1;
    }
    s32 i = self->firstFree;
    if (any == 0 && i == 0) {
        i = self->nextFree[i];
        self->nextFree[0] = self->nextFree[i];
    } else {
        self->firstFree = self->nextFree[i];
    }
    self->takenCount++;
    MI_CpuCopy16(src, self->paletteMemory + i * 16, 0x20);
    self->slots[i].key = key;
    self->slots[i].paletteIndex = id;
    self->slots[i].users = 1;
    return i;
}
#pragma auto_inline reset

void paletteSlotsRelease(PaletteSlots* self, s32 slot) {
    if (self->slots[slot].users != 0) {
        if (--self->slots[slot].users == 0) {
            self->nextFree[slot] = self->firstFree;
            self->firstFree = slot;
            self->takenCount--;
            self->slots[slot].key = 0;
        }
    }
}

BOOL paletteSlotsTakeAll(PaletteSlots* self, BOOL on) {
    BOOL r = FALSE;
    if (on) {
        r = self->allTaken == 0;
        if (self->allTaken == 0 && self->takenCount != 0) {
            for (int i = 0; i < 16; i++) {
                self->nextFree[i] = i + 1;
            }
            self->firstFree = 0;
            self->takenCount = 0;
            MI_CpuClearFast(self->slots, sizeof(self->slots));
        }
        self->allTaken = 1;
        self->takenCount = 16;
    } else if (self->allTaken == 1) {
        self->allTaken = 0;
        self->takenCount = 0;
    }
    return r;
}

}
