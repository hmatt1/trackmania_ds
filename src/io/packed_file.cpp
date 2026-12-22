// 0x02076d24..0x02076fec (.text), 0x020d3ba4..0x020d3bec (.init), 0x020db614 (.ctor), 0x020e05b8..0x020e05ec
// (.data), 0x020fc04c..0x020fc084 (.bss): one translation unit, Thumb.
//
// dsPackedFile (src/io/packed_file.h): a file of the zip the file system fileSystem opened, read through a handle
// of its own on the zip; and its pool packedFilePool. The object's functions come in the reverse of their order here.
#include <nitro.h>

#include "packed_file.h"
#include "file_system.h"
#include "game_unzip.h"

// EVIDENCE: the pool "dsPackedFile": dsPackedFile's new/delete use it. Was data_020fc058.
ObjectPool packedFilePool(8, "dsPackedFile");

dsPackedFile::dsPackedFile(const char* name, u8 wait) : opened(0), bytesRead(0), waitForLoader(wait) {
    FileSystem* fs = fileSystem;
    u32* entry = fs->findPackedEntry(name);
    if (waitForLoader) {
        fs->waitForWork();
    }
    opened = entry != 0;
    if (opened) {
        centralDirOffset = *entry;
        uLong pos = centralDirOffset + unzGetOffsetCentralDir(fs->zipFile);
        uLong num = entry - fs->getPackedEntryWords();
        zipCopy = unzOpenCopy();
        if (unzLocateFileMy(zipCopy, pos, num) != 0) {
            opened = 0;
            unzClose(zipCopy);
        }
        if (waitForLoader) {
            fs->waitForWork();
        }
        if (unzOpenCurrentFile(zipCopy) != 0) {
            opened = 0;
            unzClose(zipCopy);
        }
        if (waitForLoader) {
            fs->waitForWork();
        }
    }
}

// REVISIT: the flag is read volatile only so that dsPackedFile::getFileSize's failure path reads it again for the destructor,
// as the ROM does (a plain read reuses the value just tested). What the original wrote is not known.
dsPackedFile::~dsPackedFile() {
    if (*(volatile u8*)&opened) {
        close();
    }
}

BOOL dsPackedFile::fileExists(const char* name) {
    dsPackedFile f(name, 0);
    // REVISIT: through the base, so that open is a virtual call as in the ROM (called on f, it is inlined).
    FileStream& g = f;
    return g.isOpen();
}

inline s32 dsPackedFile::getUncompressedSize() {
    if (opened) {
        unz_file_info info;
        uLong off;
        if (unzGetCurrentFileInfoMy(zipCopy, &info, 0, 0, 0, 0, 0, 0, &off) != 0) {
            return -1;
        }
        return info.uncompressed_size;
    }
    return -1;
}

s32 dsPackedFile::getFileSize(const char* name) {
    dsPackedFile file(name, 0);
    if (file.opened) {
        return file.getUncompressedSize();
    }
    return -1;
}

s32 dsPackedFile::read(void* buf, s32 size) {
    if (opened) {
        FileSystem* fs = fileSystem;
        s32 total = 0;
        u8* dst = (u8*)buf;
        u32 n = size;
        while (n != 0 && total != -1) {
            u32 len = n;
            if (waitForLoader && len > 0x400) {
                len = 0x400;
            }
            s32 got = unzReadCurrentFile(zipCopy, dst, len);
            if (got != -1) {
                bytesRead += got;
                dst += len;
                n -= len;
                total += got;
            } else {
                total = -1;
            }
            if (waitForLoader) {
                fs->waitForWork();
            }
        }
        return total;
    }
    return -1;
}

void dsPackedFile::close() {
    if (opened) {
        unzCloseCopy(zipCopy);
    }
    opened = 0;
}

s32 dsPackedFile::getSize() {
    return getUncompressedSize();
}

s32 dsPackedFile::write(const void* buf, u32 size) {
    return 0;
}

BOOL dsPackedFile::isOpen() {
    return opened;
}
