// 0x02076fec..0x020771d0 (.text), 0x020d3bec..0x020d3c34 (.init), 0x020db618 (.ctor), 0x020e05ec..0x020e061c
// (.data), 0x020fc084..0x020fc0bc (.bss): one translation unit, Thumb.
//
// dsRawFile (src/unk_02076fec.h): a file of the ROM file system opened with FS_OpenFile; and its pool
// rawFilePool. The object's functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_02076fec.h"

// EVIDENCE: the pool "dsRawFile": dsRawFile's new/delete use it. Was data_020fc090.
ObjectPool rawFilePool(8, "dsRawFile");

dsRawFile::dsRawFile(const char* path) : opened(0) {
    FS_InitFile(&fsFile);
    opened = FS_OpenFile(&fsFile, path) > 0;
}

// REVISIT: read volatile as in dsPackedFile's destructor (src/unk_02076d24.cpp): the statics' destructors read
// the flag again where a plain read reuses the value just tested.
dsRawFile::~dsRawFile() {
    if (*(volatile u8*)&opened) {
        close();
    }
}

BOOL dsRawFile::fileExists(const char* path) {
    dsRawFile file(path);
    return file.isOpen();
}

inline s32 dsRawFile::getLength() {
    if (opened) {
        return FS_GetLength(&fsFile);
    }
    return -1;
}

s32 dsRawFile::getFileSize(const char* path) {
    dsRawFile file(path);
    if (file.opened) {
        return file.getLength();
    }
    return -1;
}

void dsRawFile::close() {
    if (opened) {
        FS_CloseFile(&fsFile);
        opened = 0;
    }
}

s32 dsRawFile::read(void* buf, s32 size) {
    if (opened) {
        return FS_ReadFile(&fsFile, buf, size);
    }
    return -1;
}

s32 dsRawFile::getSize() {
    return getLength();
}

s32 dsRawFile::write(const void* buf, u32 size) {
    return -1;
}

BOOL dsRawFile::isOpen() {
    return opened;
}
