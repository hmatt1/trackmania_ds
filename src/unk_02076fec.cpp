// 0x02076fec..0x020771d0 (.text), 0x020d3bec..0x020d3c34 (.init), 0x020db618 (.ctor), 0x020e05ec..0x020e061c
// (.data), 0x020fc084..0x020fc0bc (.bss): one translation unit, Thumb.
//
// dsRawFile (src/unk_02076fec.h): a file of the ROM file system opened with FS_OpenFile; and its pool
// data_020fc090. The object's functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_02076fec.h"

Unk_020fbef4 data_020fc090(8, "dsRawFile");

dsRawFile::dsRawFile(const char* path) : unk_09(0) {
    FS_InitFile(&unk_0C);
    unk_09 = FS_OpenFile(&unk_0C, path) > 0;
}

// REVISIT: read volatile as in dsPackedFile's destructor (src/unk_02076d24.cpp): the statics' destructors read
// the flag again where a plain read reuses the value just tested.
dsRawFile::~dsRawFile() {
    if (*(volatile u8*)&unk_09) {
        vf5();
    }
}

BOOL dsRawFile::func_020770d4(const char* path) {
    dsRawFile f(path);
    return f.vf2();
}

inline s32 dsRawFile::getLength() {
    if (unk_09) {
        return FS_GetLength(&unk_0C);
    }
    return -1;
}

s32 dsRawFile::func_02077040(const char* path) {
    dsRawFile f(path);
    if (f.unk_09) {
        return f.getLength();
    }
    return -1;
}

void dsRawFile::vf5() {
    if (unk_09) {
        FS_CloseFile(&unk_0C);
        unk_09 = 0;
    }
}

s32 dsRawFile::vf3(void* buf, s32 size) {
    if (unk_09) {
        return FS_ReadFile(&unk_0C, buf, size);
    }
    return -1;
}

s32 dsRawFile::vf6() {
    return getLength();
}

s32 dsRawFile::vf4(const void* buf, u32 size) {
    return -1;
}

BOOL dsRawFile::vf2() {
    return unk_09;
}
