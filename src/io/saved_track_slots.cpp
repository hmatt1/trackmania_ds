// 0x020b5208..0x020b536c (.text), 0x020e3004..0x020e3024 (.data): one translation unit, Thumb except vf5.
//
// SavedTrackSlots, the fourth of the save tables' objects (src/io/save_tables.h; SaveTables's constructor makes it as
// saveTables->tables[9]): 60 slots of a 10-bit number each. The n-th used slot is found by counting the non-zero
// ones (savedTrackSlotsFind, which gives the first free slot when there are fewer); the setters mark the object changed
// (unk_04). vf2 clears the slots, vf3 reads them, vf4 writes them, vf5 gives 410. The functions come in the reverse of
// their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "save_tables.h"

// Plain functions, as the first save table's (src/io/profile.cpp); the record object (src/io/saved_tracks.cpp) calls
// them by these names.
extern "C" {
// EVIDENCE: the a-th used slot, or the first free one when fewer are used; SavedTracks indexes infos and the save
//   with it. Was func_020b5214.
u8 savedTrackSlotsFind(SavedTrackSlots* self, u8 slot);
// EVIDENCE: the a-th used slot's size: SavedTracks::readCopy reads that many bytes. Was func_020b5258.
u16 savedTrackSlotsGetSize(SavedTrackSlots* self, u8 slot);
// EVIDENCE: frees the a-th used slot (size 0): SavedTracks::deleteTrack. Was func_020b5268.
void savedTrackSlotsClear(SavedTrackSlots* self, u8 slot);
// EVIDENCE: stores a track's size n in the a-th used slot (or the first free one): SavedTracks::storeTrack. Was
//   func_020b5280.
u8 savedTrackSlotsSet(SavedTrackSlots* self, u8 slot, u16 size);
// EVIDENCE: the used slots (size not 0): SavedTracks::savedCount. Was func_020b529c.
u8 savedTrackSlotsCount(SavedTrackSlots* self);
}

SavedTrackSlots::SavedTrackSlots() {
    reset();
}

// Out of line: its copies (D0, then D1) come just before the constructor.
SavedTrackSlots::~SavedTrackSlots() {}

void SavedTrackSlots::reset() {
    memset(sizes, 0, sizeof(sizes));
    dirty = 1;
}

void SavedTrackSlots::load(SaveReader* reader) {
    for (int i = 0; i < 60; i++) {
        sizes[i] = reader->readBits(10);
    }
}

void SavedTrackSlots::save(SaveWriter* writer) {
    for (int i = 0; i < 60; i++) {
        writer->writeBits(sizes[i], 10);
    }
}

u8 savedTrackSlotsCount(SavedTrackSlots* self) {
    u8 n = 0;
    for (int i = 0; i < 60; i++) {
        if (self->sizes[i] != 0) {
            n++;
        }
    }
    return n;
}

u8 savedTrackSlotsSet(SavedTrackSlots* self, u8 slot, u16 size) {
    u8 i = savedTrackSlotsFind(self, slot);
    self->sizes[i] = size;
    self->dirty = 1;
    return i;
}

void savedTrackSlotsClear(SavedTrackSlots* self, u8 slot) {
    self->sizes[savedTrackSlotsFind(self, slot)] = 0;
    self->dirty = 1;
}

u16 savedTrackSlotsGetSize(SavedTrackSlots* self, u8 slot) {
    return self->sizes[savedTrackSlotsFind(self, slot)];
}

// The a-th used slot, or the first free one when fewer than a + 1 are used.
// REVISIT: auto_inline off only so the three getters/setters call it, as the ROM does; what kept it out of line in the
// original is not known.
#pragma auto_inline off
u8 savedTrackSlotsFind(SavedTrackSlots* self, u8 slot) {
    u8 n = 0;
    u32 free = (u32)-1;
    for (u8 i = 0; i < 60; i++) {
        if (self->sizes[i] != 0) {
            if (n == slot) {
                return i;
            }
            n++;
        } else if (free == (u32)-1) {
            free = i;
        }
    }
    return free;
}
#pragma auto_inline reset

#include <nitro/code32.h>

u32 SavedTrackSlots::vf5() {
    return 410;
}
