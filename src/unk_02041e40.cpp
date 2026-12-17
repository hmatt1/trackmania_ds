// 0x02041e40..0x02042750 (.text), 0x020dd2e0..0x020dd310 (.data), 0x020f361c..0x020f362c (.bss, saveTables,
// data_020f3620): one translation unit, Thumb with ARM regions.
//
// The save tables' constructor and load (src/unk_02042600.h), with the writer's and the reader's functions. The
// object's functions come in the reverse of their order here; the destructors of SaveTable and Unk_02042720 are
// copies of inline functions their vtables need. src/unk_02041c40.cpp, which calls this file's writer functions, is
// a file of its own: the compiler would inline 0x02041f34 into 0x02041d50 if they were in one.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"

// The save tables, made by Unk_020f35e0::vf0 (src/unk_0203df5c.cpp).
// EVIDENCE: saveTables: the one SaveTables. Was data_020f361c.
SaveTables* saveTables;

// The buffer func_020aff40 (src/unk_020af860.cpp) reads a save text into through SaveReader (10 characters and the
// terminator; the next object's .bss starts 4-aligned at 0x020f362c).
// REVISIT: owner picked, not shown: the only unit the link order allows between saveTables and 0x020f362c, and
// SaveReader is this file's reader class. The size sort puts it after saveTables (4 bytes, then 11).
extern "C" {
char data_020f3620[11];
}

SaveTables::SaveTables() : unk_01(0), profile(0) {
    for (int i = 0; i < 3; i++) {
        tables[i * 3].table = new Unk_020b00a4;
        tables[i * 3].objectSize = sizeof(Unk_020b00a4);
        tables[i * 3 + 2].table = new Unk_020cc8b0;
        tables[i * 3 + 2].objectSize = sizeof(Unk_020cc8b0);
    }
    for (int i = 0; i < 3; i++) {
        tables[i * 3 + 1].table = new ShopLocks;
        tables[i * 3 + 1].objectSize = sizeof(ShopLocks);
    }
    tables[9].table = new Unk_020b5344;
    tables[9].objectSize = sizeof(Unk_020b5344);
    if (data_020ffdc8 == NULL) {
        data_020ffdc8 = new Unk_02042720;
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

// EVIDENCE: copyProfile: copies profile b's three tables onto profile a's (index * 3 + 0/1/2) and marks them dirty; the
//   profile screen's backup (src/unk_ov003_0211e1fc.cpp). Was func_02042568.
void SaveTables::copyProfile(int a, int b) {
    if (progression->cheats != 0) {
        return;
    }
    int s = b * 3;
    int d = a * 3;
    memcpy(tables[d].table, tables[s].table, tables[s].objectSize);
    tables[d].table->dirty = 1;
    memcpy(tables[d + 1].table, tables[s + 1].table, tables[s + 1].objectSize);
    tables[d + 1].table->dirty = 1;
    memcpy(tables[d + 2].table, tables[s + 2].table, tables[s + 2].objectSize);
    tables[d + 2].table->dirty = 1;
}

#include <nitro/code32.h>

void SaveReader::init(u32 size, u16 a, u32 b, u32 c, u32 d) {
    delete[] unk_00;
    unk_08 = 0;
    unk_0C = size << 3;
    unk_10 = 0;
    unk_14 = a;
    unk_18 = b;
    unk_1C = 0;
    unk_24 = c;
    unk_28 = 0;
    unk_2C = 1;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_20 = d;
    unk_00 = new u8[size];
    memset(unk_00, 0, size);
    u32 r = unk_24 % unk_18;
    if (r != 0) {
        u32 n = unk_18 - r;
        u32 got = data_020f362c->vf3(unk_24, unk_00, n);
        if (got != n) {
            unk_28 = 1;
        }
        unk_24 += n;
        unk_10 = n;
        unk_20 -= n;
        unk_08 = 0;
        unk_1C = n << 3;
    }
}

void SaveReader::readBlockHeader() {
    if ((unk_08 >> 3) >= unk_10) {
        u32 n = unk_0C >> 3;
        if (n > unk_20) {
            n = unk_20;
        }
        if (n == 0) {
            unk_28 = 1;
        } else {
            u32 got = data_020f362c->vf3(unk_24, unk_00, n);
            if (got != n) {
                unk_28 = 1;
            }
        }
        unk_24 += n;
        unk_10 = n;
        unk_20 -= n;
        unk_08 = 0;
    }
    u16 v = (unk_00[(unk_08 >> 3) + 1] << 8) | unk_00[unk_08 >> 3];
    unk_1C = unk_18 * 8 - 16;
    unk_08 += 16;
    unk_38 += 16;
    unk_30++;
    if (v == unk_14) {
        unk_34++;
    }
}

u32 SaveReader::readBits(u32 n) {
    u32 v = 0;
    unk_38 += n;
    for (u32 i = 0; i < n; i++) {
        if (unk_1C == 0) {
            readBlockHeader();
        }
        unk_1C--;
        u32 s = unk_08 & 7;
        u32 bit = unk_00[unk_08 >> 3] & (1 << s);
        unk_2C <<= 1;
        unk_2C |= bit >> s;
        if (unk_2C & 0x80000000) {
            unk_2C ^= unk_04;
        }
        v |= (bit >> s) << i;
        unk_08++;
    }
    return v;
}

#include <nitro/codereset.h>

// EVIDENCE: load: reads every table through a SaveReader, records its offset and size, checks the 32-bit value; on a
//   read error or a bad check it resets the tables (returns 2, 0 or 3); the save screen's job 0. Was func_020420f8.
int SaveTables::load() {
    u32 a = 0;
    u32 b = 0;
    BOOL c = FALSE;
    BOOL d = FALSE;
    u32 size = data_020f362c->vf2();
    u32 pos = 0;
    for (u32 i = 0; i < 10; i++) {
        if (tables[i].table != NULL) {
            SaveReader r;
            r.init(0x200, 0x3a44, 0x100, pos, size - pos);
            tables[i].offset = pos;
            tables[i].table->load(&r);
            a += r.unk_30;
            b += r.unk_34;
            u32 x = r.unk_2C;
            u32 y = r.readBits(32);
            if (r.unk_28) {
                c = TRUE;
            } else if (x != y) {
                d = TRUE;
            }
            pos += r.unk_38 >> 3;
            if (r.unk_38 & 7) {
                pos++;
            }
            tables[i].size = pos - tables[i].offset;
            delete[] r.unk_00;
        }
    }
    if (c) {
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
    if (d) {
        if (b * 100 / a < 40) {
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
    return data_020ffdc8->func_020d1af4();
}

#include <nitro/code32.h>

void SaveWriter::writeByteBits(u8 value, u32 n) {
    unk_28 += n;
    for (u32 i = 0; i < n; i++) {
        if (unk_08 >= unk_0C) {
            flush();
        }
        if ((unk_1C + (unk_08 >> 3)) % unk_14 == 0) {
            unk_00[unk_08 >> 3] = unk_10;
            unk_00[(unk_08 >> 3) + 1] = (unk_10 & 0xff00) >> 8;
            unk_08 += 16;
            unk_28 += 16;
        }
        u8 bit = (value & (1 << i)) >> i;
        unk_00[unk_08 >> 3] |= bit << (unk_08 & 7);
        unk_24 <<= 1;
        unk_24 |= bit;
        if (unk_24 & 0x80000000) {
            unk_24 ^= unk_04;
        }
        unk_08++;
    }
}

void SaveWriter::writeBits(u32 value, u32 n) {
    writeByteBits(value & 0xff, n >= 8 ? 8 : n);
    if (n > 8) {
        writeByteBits((value & 0xff00) >> 8, n >= 16 ? 8 : n - 8);
    }
    if (n > 16) {
        writeByteBits((value & 0xff0000) >> 16, n >= 24 ? 8 : n - 16);
    }
    if (n > 24) {
        writeByteBits((value & 0xff000000) >> 24, n - 24);
    }
}

BOOL SaveWriter::flush() {
    if (unk_08 & 7) {
        unk_08 |= 7;
        unk_08++;
    }
    Unk_020f362c* p = data_020f362c;
    u32 bits = unk_08;
    int n = bits >> 3;
    if (unk_1C + (bits >> 3) >= p->vf2()) {
        n = p->vf2() - unk_1C;
    }
    if (n <= 0) {
        unk_20 = 1;
    } else if (p->vf4(unk_1C, unk_00, n) == 0) {
        unk_20 = 1;
    }
    unk_1C += unk_08 >> 3;
    unk_18 -= unk_08 >> 3;
    memset(unk_00, 0, unk_08 >> 3);
    unk_08 = 0;
    return unk_20 == 0;
}

#include <nitro/codereset.h>
