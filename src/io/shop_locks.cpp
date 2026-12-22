// 0x020c59f8..0x020c5d20 (.text), 0x020e40e4..0x020e4104 (.data): one translation unit, all ARM code.
//
// ShopLocks, one of the objects of the save tables (src/io/save_tables.h; SaveTables's constructor makes three):
// three tables of flags (3 x 64, 48 and 49 bytes). vf2 sets them all, vf3 reads them one bit each, vf4 writes them
// so, vf5 gives 12; the setters mark the object changed (unk_04). The functions come in the reverse of their order
// here, after the copies of the destructor the vtable needs.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "save_tables.h"

#include <nitro/code32.h>

ShopLocks::ShopLocks() {
    reset();
}

void ShopLocks::reset() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 64; j++) {
            blockLocks[i][j] = 1;
        }
    }
    for (int i = 0; i < 48; i++) {
        trackLocks[i] = 1;
    }
    for (int i = 0; i < 49; i++) {
        skinLocks[i] = 1;
    }
}

void ShopLocks::load(SaveReader* reader) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 64; j++) {
            blockLocks[i][j] = reader->readBits(1) ? 1 : 0;
        }
    }
    for (int i = 0; i < 48; i++) {
        trackLocks[i] = reader->readBits(1) ? 1 : 0;
    }
    for (int i = 0; i < 49; i++) {
        skinLocks[i] = reader->readBits(1) ? 1 : 0;
    }
}

void ShopLocks::save(SaveWriter* writer) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 64; j++) {
            writer->writeByteBits(blockLocks[i][j] != 0, 1);
        }
    }
    for (int i = 0; i < 48; i++) {
        writer->writeByteBits(trackLocks[i] != 0, 1);
    }
    for (int i = 0; i < 49; i++) {
        writer->writeByteBits(skinLocks[i] != 0, 1);
    }
}

u8 ShopLocks::getBlockLock(u32 environment, u32 blockIndex) {
    return blockLocks[environment][blockIndex];
}

void ShopLocks::setBlockLock(u32 environment, u32 blockIndex, u8 locked) {
    blockLocks[environment][blockIndex] = locked;
    dirty = 1;
}

u8 ShopLocks::getTrackLock(u32 trackIndex) {
    return trackLocks[trackIndex];
}

void ShopLocks::setTrackLock(u32 trackIndex, u8 locked) {
    trackLocks[trackIndex] = locked;
    dirty = 1;
}

u8 ShopLocks::getSkinLock(u32 skinIndex) {
    return skinLocks[skinIndex];
}

void ShopLocks::setSkinLock(u32 skinIndex, u8 locked) {
    skinLocks[skinIndex] = locked;
    dirty = 1;
}

u32 ShopLocks::vf5() {
    return 12;
}
