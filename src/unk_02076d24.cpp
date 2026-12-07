// 0x02076d24..0x02076fec (.text), 0x020d3ba4..0x020d3bec (.init), 0x020db614 (.ctor), 0x020e05b8..0x020e05ec
// (.data), 0x020fc04c..0x020fc084 (.bss): one translation unit, Thumb.
//
// dsPackedFile (src/unk_02076d24.h): a file of the zip the file system data_020f5720 opened, read through a handle
// of its own on the zip; and its pool data_020fc058. The object's functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_02076d24.h"
#include "unk_020f5720.h"
#include "game_unzip.h"

Unk_020fbef4 data_020fc058(8, "dsPackedFile");

dsPackedFile::dsPackedFile(const char* name, u8 wait) : unk_14(0), unk_18(0), unk_1C(wait) {
    Unk_020f5720* fs = data_020f5720;
    u32* e = fs->func_02075f18(name);
    if (unk_1C) {
        fs->func_0207586c();
    }
    unk_14 = e != 0;
    if (unk_14) {
        unk_10 = *e;
        uLong pos = unk_10 + unzGetOffsetCentralDir(fs->unk_1D4C);
        uLong num = e - fs->func_02075ef8();
        unk_0C = unzOpenCopy();
        if (unzLocateFileMy(unk_0C, pos, num) != 0) {
            unk_14 = 0;
            unzClose(unk_0C);
        }
        if (unk_1C) {
            fs->func_0207586c();
        }
        if (unzOpenCurrentFile(unk_0C) != 0) {
            unk_14 = 0;
            unzClose(unk_0C);
        }
        if (unk_1C) {
            fs->func_0207586c();
        }
    }
}

// REVISIT: the flag is read volatile only so that func_02076e08's failure path reads it again for the destructor,
// as the ROM does (a plain read reuses the value just tested). What the original wrote is not known.
dsPackedFile::~dsPackedFile() {
    if (*(volatile u8*)&unk_14) {
        vf5();
    }
}

BOOL dsPackedFile::func_02076e90(const char* name) {
    dsPackedFile f(name, 0);
    // REVISIT: through the base, so that vf2 is a virtual call as in the ROM (called on f, it is inlined).
    Unk_020dd150& g = f;
    return g.vf2();
}

inline s32 dsPackedFile::getSize() {
    if (unk_14) {
        unz_file_info info;
        uLong off;
        if (unzGetCurrentFileInfoMy(unk_0C, &info, 0, 0, 0, 0, 0, 0, &off) != 0) {
            return -1;
        }
        return info.uncompressed_size;
    }
    return -1;
}

s32 dsPackedFile::func_02076e08(const char* name) {
    dsPackedFile f(name, 0);
    if (f.unk_14) {
        return f.getSize();
    }
    return -1;
}

s32 dsPackedFile::vf3(void* buf, s32 size) {
    if (unk_14) {
        Unk_020f5720* fs = data_020f5720;
        s32 total = 0;
        u8* p = (u8*)buf;
        u32 n = size;
        while (n != 0 && total != -1) {
            u32 len = n;
            if (unk_1C && len > 0x400) {
                len = 0x400;
            }
            s32 r = unzReadCurrentFile(unk_0C, p, len);
            if (r != -1) {
                unk_18 += r;
                p += len;
                n -= len;
                total += r;
            } else {
                total = -1;
            }
            if (unk_1C) {
                fs->func_0207586c();
            }
        }
        return total;
    }
    return -1;
}

void dsPackedFile::vf5() {
    if (unk_14) {
        unzCloseCopy(unk_0C);
    }
    unk_14 = 0;
}

s32 dsPackedFile::vf6() {
    return getSize();
}

s32 dsPackedFile::vf4(const void* buf, u32 size) {
    return 0;
}

BOOL dsPackedFile::vf2() {
    return unk_14;
}
