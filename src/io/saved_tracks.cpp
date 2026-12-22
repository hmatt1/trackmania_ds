// 0x020d0da0..0x020d1bdc (.text): one translation unit, all ARM code.
//
// SavedTracks (src/io/save_tables.h, savedTracks): 60 records (TrackInfo) and two save buffers. The slot table at
// saveTables->tables[9] (SavedTrackSlots) gives a record's index and a buffer's size. The functions come in the
// reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "save_tables.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct CardBackupBase;
extern "C" {
u32 savedTrackSlotsFind(SaveTable* self, u8 slot);
u16 savedTrackSlotsGetSize(SaveTable* self, u8 slot);
void savedTrackSlotsClear(SaveTable* self, u8 slot);
u32 savedTrackSlotsSet(SaveTable* self, u8 slot, u16 size);
u32 savedTrackSlotsCount(SaveTable* self);
}

// ---- the unit ----

// EVIDENCE: savedTracks: the one SavedTracks (made by SaveTables' constructor, src/io/save_tables_load.cpp). Was
//   data_020ffdc8.
// The one SavedTracks, made on first use by src/io/save_tables_load.cpp (.bss 0x020ffdc8..0x020ffdcc). Defined here, with
// the class's own functions; the link order of .bss allows any unit from src/hud/countdown_display.cpp to src/menus/share_name_entry_screen.cpp.
SavedTracks* savedTracks;

// REVISIT: the ROM inlines none of the unit's functions into another (only the inline readBits and readBit); auto_inline off is a
// stand-in for whatever kept them apart.
#pragma auto_inline off

// EVIDENCE: reads every used slot's data (readTrack) and parses its header into infos, repairing a bad first copy
//   (repairCopy). Was func_020d1af4.
int SavedTracks::loadHeaders() {
    int n;
    int i;
    SaveTable* slotTable;
    s32 error;
    needsRepair = 0;
    slotTable = saveTables->tables[9].table;
    error = 0;
    n = savedTrackSlotsCount(saveTables->tables[9].table);
    for (i = 0; i < n; i++) {
        u32 idx = savedTrackSlotsFind(slotTable, i);
        u16 size;
        u8* trackData = readTrack(i, &size, &error);
        if (error == 0) {
            parseInfo(trackData, &infos[idx]);
        } else if (error == 3) {
            error = 0;
            n--;
            i--;
        } else {
            return error;
        }
        if (needsRepair) {
            error = repairCopy();
            if (error) {
                return error;
            }
        }
    }
    return error;
}

// EVIDENCE: the number of saved tracks (savedTrackSlotsCount); the screens list that many. Was func_020d1ad8.
int SavedTracks::savedCount() {
    return savedTrackSlotsCount(saveTables->tables[9].table);
}

// EVIDENCE: 60 minus savedCount ("CustomDataAvailableBlocks" on the save screen). Was func_020d1ab0.
u32 SavedTracks::freeSlotCount() {
    return 60 - savedTrackSlotsCount(saveTables->tables[9].table);
}

// EVIDENCE: savedCount below 60 (the save screen's blank slot, SavedTrackScreen::hasBlankSlot). Was func_020d1a80.
BOOL SavedTracks::hasFreeSlot() {
    return savedTrackSlotsCount(saveTables->tables[9].table) < 60;
}

// EVIDENCE: track slot's TrackInfo::environment (the screens' environment filter). Was func_020d1a30.
s32 SavedTracks::getEnvironment(int slot) {
    TrackInfo info;
    info.copyFrom(infos[savedTrackSlotsFind(saveTables->tables[9].table, slot)]);
    return info.environment;
}

// EVIDENCE: track slot's TrackInfo::pieceCount (the screens' "%u CustomDataBlocks"). Was func_020d19e0.
u8 SavedTracks::getPieceCount(int slot) {
    TrackInfo info;
    info.copyFrom(infos[savedTrackSlotsFind(saveTables->tables[9].table, slot)]);
    return info.pieceCount;
}

// EVIDENCE: copies track slot's TrackInfo (infos, through its slot). Was func_020d199c.
void SavedTracks::getInfo(int slot, TrackInfo* out) {
    out->copyFrom(infos[savedTrackSlotsFind(saveTables->tables[9].table, slot)]);
}

// EVIDENCE: reads the track of slot repairSlot_ (readCopy); when the first copy fails its check (3) the second is read and kept for
//   repairCopy, and when both fail the slot is freed. Was func_020d18e8.
u8* SavedTracks::readTrack(int repairSlot_, u16* size, s32* error) {
    needsRepair = 0;
    u8* data = readCopy(repairSlot_, size, error, FALSE);
    if (*error == 3) {
        data = readCopy(repairSlot_, size, error, TRUE);
        if (*error == 0) {
            needsRepair = 1;
            repairSlot = repairSlot_;
            repairSize = *size;
            memcpy(backupBuffer, data, *size);
        } else {
            savedTrackSlotsClear(saveTables->tables[9].table, repairSlot_);
        }
    }
    return data;
}

// EVIDENCE: reads slot's place in the save (0xd00 + slot * 0x1fc, or the second copy at 0x8500) into trackBuffer, checking
//   its sum: error 2 unreadable, 3 a bad sum. Was func_020d17bc.
u8* SavedTracks::readCopy(int slot, u16* size, s32* error, u8 second) {
    BOOL readFailed = FALSE;
    BOOL crcMismatch = FALSE;
    u32 off = savedTrackSlotsFind(saveTables->tables[9].table, slot) * 0x1fc;
    u32 pos = off + 0xd00;
    if (second) {
        pos = off + 0x8500;
    }
    u32 total = cardBackup->getSize();
    SaveReader reader;
    reader.init(0x200, 0x3a44, 0x100, pos, total - pos);
    u16 n = savedTrackSlotsGetSize(saveTables->tables[9].table, slot);
    reader.readBytes(n, trackBuffer);
    u32 x = reader.crc;
    u32 y = reader.readBits(32);
    if (reader.failed) {
        readFailed = TRUE;
    } else if (x != y) {
        crcMismatch = TRUE;
    }
    *size = n;
    *error = 0;
    if (readFailed) {
        *error = 2;
    } else if (crcMismatch) {
        *error = 3;
    }
    delete[] reader.buffer;
    return trackBuffer;
}

// EVIDENCE: takes pendingSize_ bytes of a packed track for slot (savedTrackSlotsSet), parses its header into infos and keeps the
//   data for writeTrack. Was func_020d174c.
void SavedTracks::storeTrack(int slot, u32 pendingSize_, const u8* src) {
    u32 idx = savedTrackSlotsSet(saveTables->tables[9].table, slot, pendingSize_);
    parseInfo(src, &infos[idx]);
    memcpy(trackBuffer, src, pendingSize_);
    pendingIndex = idx;
    pendingSize = pendingSize_;
}

// EVIDENCE: writes storeTrack's data to both copies of its slot (SaveWriter); 1 on a failure. Was func_020d1584.
int SavedTracks::writeTrack() {
    int error = repairCopy();
    if (error) {
        return error;
    }
    SaveWriter w(pendingIndex * 0x1fc + 0xd00, pendingSize);
    w.writeBytes(trackBuffer, pendingSize);
    w.writeBits(w.crc, 32);
    w.flush();
    if (w.failed) {
        delete[] w.buffer;
        return 1;
    }
    SaveWriter writer(pendingIndex * 0x1fc + 0x8500, pendingSize);
    writer.writeBytes(trackBuffer, pendingSize);
    writer.writeBits(writer.crc, 32);
    writer.flush();
    if (writer.failed) {
        delete[] writer.buffer;
        delete[] w.buffer;
        return 1;
    }
    delete[] writer.buffer;
    delete[] w.buffer;
    return 0;
}

// EVIDENCE: writes the second copy readTrack kept back over the bad first one. Was func_020d147c.
int SavedTracks::repairCopy() {
    if (!needsRepair) {
        return 0;
    }
    needsRepair = 0;
    SaveWriter w(repairSlot * 0x1fc + 0xd00, repairSize);
    w.writeBytes(backupBuffer, repairSize);
    w.writeBits(w.crc, 32);
    w.flush();
    if (w.failed) {
        delete[] w.buffer;
        return 1;
    }
    delete[] w.buffer;
    return 0;
}

// EVIDENCE: frees track slot's slot (savedTrackSlotsClear); the save screen's overwrite/delete path. Was func_020d145c.
void SavedTracks::deleteTrack(int slot) {
    savedTrackSlotsClear(saveTables->tables[9].table, slot);
}

// EVIDENCE: copies a 12-character track name into packed track data, every second byte (parseInfo reads the track
//   and author names interleaved); ReceiveTrackScreen renames a received track with it. Was func_020d1434.
void SavedTracks::setPackedTrackName(u8* dst, const u8* src) {
    u8 i = 0;
    for (int j = 0; j < 24; j += 2) {
        dst[j] = src[i++];
    }
}

// EVIDENCE: a packed track's header (names, laps, environment, date, medal times, piece count) into a TrackInfo, bit by
//   bit. Was func_020d0ec8.
void SavedTracks::parseInfo(const u8* buf, TrackInfo* out) {
    bitPos = 0;
    for (int i = 0; i < 12; i++) {
        out->trackName[i] = readBits(buf, 8);
        out->authorName[i] = readBits(buf, 8);
    }
    out->trackName[11] = 0;
    out->authorName[11] = 0;
    out->lapCount = readBits(buf, 8);
    out->isPlatform = readBits(buf, 1);
    out->authorRetries = readBits(buf, 8);
    out->environment = (TrackEnvironment)readBits(buf, 2);
    out->timeOfDay = readBits(buf, 2);
    out->difficulty = readBits(buf, 4);
    out->year = readBits(buf, 7);
    out->month = readBits(buf, 4);
    out->day = readBits(buf, 5);
    out->hour = readBits(buf, 5);
    out->minute = readBits(buf, 6);
    out->second = readBits(buf, 6);
    out->authorTime = readU32(buf);
    out->goldTime = readU32(buf);
    out->silverTime = readU32(buf);
    out->bronzeTime = readU32(buf);
    out->goldRetries = readBits(buf, 8);
    out->silverRetries = readBits(buf, 8);
    out->bronzeRetries = readBits(buf, 8);
    out->pieceCount = readBits(buf, 7);
}

// EVIDENCE: four bytes, high first (parseInfo's times). Was func_020d0da0.
u32 SavedTracks::readU32(const u8* buf) {
    u32 value = readBits(buf, 8) << 24;
    value |= readBits(buf, 8) << 16;
    value |= readBits(buf, 8) << 8;
    return value | readBits(buf, 8);
}

#pragma auto_inline reset

#include <nitro/codereset.h>
