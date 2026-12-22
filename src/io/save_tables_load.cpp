// 0x02041e40..0x02042750 (.text), 0x020dd2e0..0x020dd310 (.data), 0x020f361c..0x020f362c (.bss, saveTables,
// saveTextBuffer): one translation unit, Thumb with ARM regions.
//
// The save tables' constructor and load (src/io/save_tables.h), with the writer's and the reader's functions. The
// object's functions come in the reverse of their order here; the destructors of SaveTable and SavedTracks are
// copies of inline functions their vtables need. src/io/save_tables_save_check.cpp, which calls this file's writer functions, is
// a file of its own: the compiler would inline 0x02041f34 into 0x02041d50 if they were in one.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro/types.h>
#include <string.h>

#include "save_tables.h"

// The save tables, made by Application::start (src/core/application.cpp).
// EVIDENCE: saveTables: the one SaveTables. Was data_020f361c.
SaveTables* saveTables;

// The buffer readSaveText (src/io/profile.cpp) reads a save text into through SaveReader (10 characters and the
// terminator; the next object's .bss starts 4-aligned at 0x020f362c).
// REVISIT: owner picked, not shown. With saveTables here and stateMachine in src/core/state_machine_states.cpp, the link order
// allows this object or one of the three after it (game_state.o, boot_state.o, state_machine.o, which have no
// .bss in delinks.txt); not state_machine_states.o, where the size sort would put its 4-byte words before an 11-byte item.
// Nothing in any of them refers to it (its one user, readSaveText, is in src/io/profile.cpp), and each choice
// links to the same bytes; picked for SaveReader, this file's reader class. Only the original's source or map
// would decide. The size sort puts it after saveTables here (4 bytes, then 11).
extern "C" {
// EVIDENCE: readSaveText reads a save text (10 characters and the terminator) into it and returns it. Was
//   data_020f3620.
char saveTextBuffer[11];
}

SaveTables::SaveTables() : hasProfile(0), profile(0) {
    for (int i = 0; i < 3; i++) {
        tables[i * 3].table = new Profile;
        tables[i * 3].objectSize = sizeof(Profile);
        tables[i * 3 + 2].table = new ProfileProgress;
        tables[i * 3 + 2].objectSize = sizeof(ProfileProgress);
    }
    for (int i = 0; i < 3; i++) {
        tables[i * 3 + 1].table = new ShopLocks;
        tables[i * 3 + 1].objectSize = sizeof(ShopLocks);
    }
    tables[9].table = new SavedTrackSlots;
    tables[9].objectSize = sizeof(SavedTrackSlots);
    if (savedTracks == NULL) {
        savedTracks = new SavedTracks;
    }
    for (u32 i = 0; i < 10; i++) {
        if (tables[i].table != NULL) {
            tables[i].table->reset();
        }
    }
}

// Nothing calls this, so the link drops it; it is here because the ROM has what it makes the compiler emit: the
// vtable of SaveTable with copies of its destructors (0x020425e0, 0x02042710), placed around the constructor.
// REVISIT: the body is a guess. The link removed the original's, so only the copies it makes the compiler emit
// are checked; any body that asks for the same copies matches.
SaveTables::~SaveTables() {
    for (u32 i = 0; i < 10; i++) {
        delete tables[i].table;
    }
}

// EVIDENCE: copyProfile: copies profile `from`'s three tables onto profile `to`'s (index * 3 + 0/1/2) and marks them
//   dirty; the profile screen's backup (src/overlay3/profile_management.cpp). Was func_02042568.
void SaveTables::copyProfile(int to, int from) {
    if (progression->cheats != 0) {
        return;
    }
    int fromTable = from * 3;
    int toTable = to * 3;
    memcpy(tables[toTable].table, tables[fromTable].table, tables[fromTable].objectSize);
    tables[toTable].table->dirty = 1;
    memcpy(tables[toTable + 1].table, tables[fromTable + 1].table, tables[fromTable + 1].objectSize);
    tables[toTable + 1].table->dirty = 1;
    memcpy(tables[toTable + 2].table, tables[fromTable + 2].table, tables[fromTable + 2].objectSize);
    tables[toTable + 2].table->dirty = 1;
}

#include <nitro/code32.h>

void SaveReader::init(u32 size, u16 blockMarker_, u32 blockSize_, u32 cardOffset_, u32 bytesLeft_) {
    delete[] buffer;
    bitPos = 0;
    bufferBits = size << 3;
    bufferBytes = 0;
    blockMarker = blockMarker_;
    blockSize = blockSize_;
    blockBitsLeft = 0;
    cardOffset = cardOffset_;
    failed = 0;
    crc = 1;
    blockCount = 0;
    goodBlocks = 0;
    bitsRead = 0;
    bytesLeft = bytesLeft_;
    buffer = new u8[size];
    memset(buffer, 0, size);
    u32 partial = cardOffset % blockSize;
    if (partial != 0) {
        u32 n = blockSize - partial;
        u32 got = cardBackup->read(cardOffset, buffer, n);
        if (got != n) {
            failed = 1;
        }
        cardOffset += n;
        bufferBytes = n;
        bytesLeft -= n;
        bitPos = 0;
        blockBitsLeft = n << 3;
    }
}

void SaveReader::readBlockHeader() {
    if ((bitPos >> 3) >= bufferBytes) {
        u32 n = bufferBits >> 3;
        if (n > bytesLeft) {
            n = bytesLeft;
        }
        if (n == 0) {
            failed = 1;
        } else {
            u32 got = cardBackup->read(cardOffset, buffer, n);
            if (got != n) {
                failed = 1;
            }
        }
        cardOffset += n;
        bufferBytes = n;
        bytesLeft -= n;
        bitPos = 0;
    }
    u16 marker = (buffer[(bitPos >> 3) + 1] << 8) | buffer[bitPos >> 3];
    blockBitsLeft = blockSize * 8 - 16;
    bitPos += 16;
    bitsRead += 16;
    blockCount++;
    if (marker == blockMarker) {
        goodBlocks++;
    }
}

u32 SaveReader::readBits(u32 count) {
    u32 value = 0;
    bitsRead += count;
    for (u32 i = 0; i < count; i++) {
        if (blockBitsLeft == 0) {
            readBlockHeader();
        }
        blockBitsLeft--;
        u32 s = bitPos & 7;
        u32 bit = buffer[bitPos >> 3] & (1 << s);
        crc <<= 1;
        crc |= bit >> s;
        if (crc & 0x80000000) {
            crc ^= crcPolynomial;
        }
        value |= (bit >> s) << i;
        bitPos++;
    }
    return value;
}

#include <nitro/codereset.h>

// EVIDENCE: load: reads every table through a SaveReader, records its offset and size, checks the 32-bit value; on a
//   read error or a bad check it resets the tables (returns 2, 0 or 3); the save screen's job 0. Was func_020420f8.
int SaveTables::load() {
    u32 blockCount = 0;
    u32 goodBlocks = 0;
    BOOL readFailed = FALSE;
    BOOL crcMismatch = FALSE;
    u32 size = cardBackup->getSize();
    u32 pos = 0;
    for (u32 i = 0; i < 10; i++) {
        if (tables[i].table != NULL) {
            SaveReader reader;
            reader.init(0x200, 0x3a44, 0x100, pos, size - pos);
            tables[i].offset = pos;
            tables[i].table->load(&reader);
            blockCount += reader.blockCount;
            goodBlocks += reader.goodBlocks;
            u32 x = reader.crc;
            u32 y = reader.readBits(32);
            if (reader.failed) {
                readFailed = TRUE;
            } else if (x != y) {
                crcMismatch = TRUE;
            }
            pos += reader.bitsRead >> 3;
            if (reader.bitsRead & 7) {
                pos++;
            }
            tables[i].size = pos - tables[i].offset;
            delete[] reader.buffer;
        }
    }
    if (readFailed) {
        for (u32 i = 0; i < 10; i++) {
            if (tables[i].table != NULL) {
                tables[i].table->reset();
            }
        }
        for (u32 i = 0; i < 10; i++) {
            if (tables[i].table != NULL) {
                tables[i].table->dirty = 1;
            }
        }
        return 2;
    }
    if (crcMismatch) {
        if (goodBlocks * 100 / blockCount < 40) {
            for (u32 i = 0; i < 10; i++) {
                if (tables[i].table != NULL) {
                    tables[i].table->reset();
                }
            }
            for (u32 i = 0; i < 10; i++) {
                if (tables[i].table != NULL) {
                    tables[i].table->dirty = 1;
                }
            }
            return 0;
        }
        for (u32 i = 0; i < 10; i++) {
            if (tables[i].table != NULL) {
                tables[i].table->reset();
            }
        }
        for (u32 i = 0; i < 10; i++) {
            if (tables[i].table != NULL) {
                tables[i].table->dirty = 1;
            }
        }
        return 3;
    }
    for (u32 i = 0; i < 10; i++) {
        if (tables[i].table != NULL) {
            tables[i].table->dirty = 0;
        }
    }
    return savedTracks->loadHeaders();
}

#include <nitro/code32.h>

void SaveWriter::writeByteBits(u8 value, u32 count) {
    bitsWritten += count;
    for (u32 i = 0; i < count; i++) {
        if (bitPos >= bufferBits) {
            flush();
        }
        if ((cardOffset + (bitPos >> 3)) % blockSize == 0) {
            buffer[bitPos >> 3] = blockMarker;
            buffer[(bitPos >> 3) + 1] = (blockMarker & 0xff00) >> 8;
            bitPos += 16;
            bitsWritten += 16;
        }
        u8 bit = (value & (1 << i)) >> i;
        buffer[bitPos >> 3] |= bit << (bitPos & 7);
        crc <<= 1;
        crc |= bit;
        if (crc & 0x80000000) {
            crc ^= crcPolynomial;
        }
        bitPos++;
    }
}

void SaveWriter::writeBits(u32 value, u32 bitCount) {
    writeByteBits(value & 0xff, bitCount >= 8 ? 8 : bitCount);
    if (bitCount > 8) {
        writeByteBits((value & 0xff00) >> 8, bitCount >= 16 ? 8 : bitCount - 8);
    }
    if (bitCount > 16) {
        writeByteBits((value & 0xff0000) >> 16, bitCount >= 24 ? 8 : bitCount - 16);
    }
    if (bitCount > 24) {
        writeByteBits((value & 0xff000000) >> 24, bitCount - 24);
    }
}

BOOL SaveWriter::flush() {
    if (bitPos & 7) {
        bitPos |= 7;
        bitPos++;
    }
    CardBackupBase* cardBackup_ = cardBackup;
    u32 bits = bitPos;
    int n = bits >> 3;
    if (cardOffset + (bits >> 3) >= cardBackup_->getSize()) {
        n = cardBackup_->getSize() - cardOffset;
    }
    if (n <= 0) {
        failed = 1;
    } else if (cardBackup_->write(cardOffset, buffer, n) == 0) {
        failed = 1;
    }
    cardOffset += bitPos >> 3;
    bytesLeft -= bitPos >> 3;
    memset(buffer, 0, bitPos >> 3);
    bitPos = 0;
    return failed == 0;
}

#include <nitro/codereset.h>
