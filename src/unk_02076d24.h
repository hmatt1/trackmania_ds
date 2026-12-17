// dsPackedFile: a file of the zip in the ROM file system (0x20 bytes, from the pool data_020fc058, which its file
// names "dsPackedFile" and makes room for 8 of). src/unk_02076d24.cpp has its functions.
#ifndef UNK_02076D24_H
#define UNK_02076D24_H

#include <nitro/types.h>

#include "unk_020dd150.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fc058;

struct dsPackedFile : FileStream {
    void* zipCopy;           // EVIDENCE: its own handle on the zip (unzOpenCopy). Was unk_0C.
    u32 centralDirOffset;    // EVIDENCE: its central directory entry's offset (FileSystem::findPackedEntry). Was unk_10.
    u8 opened;               // EVIDENCE: unzLocateFileMy and unzOpenCurrentFile succeeded; isOpen returns it. Was unk_14.
    u32 bytesRead;           // EVIDENCE: read adds what unzReadCurrentFile gave. Was unk_18.
    u8 waitForLoader;        // EVIDENCE: made on the loading thread: read goes 0x400 bytes at a time and calls waitForWork between. Was unk_1C.

    dsPackedFile(const char* name, u8 wait);
    virtual ~dsPackedFile();
    virtual BOOL isOpen();
    virtual s32 read(void* buf, s32 size);
    virtual s32 write(const void* buf, u32 size);
    virtual void close();
    virtual s32 getSize();

    inline s32 getUncompressedSize();  // unzGetCurrentFileInfoMy's uncompressed_size, -1 when not open
    static s32 getFileSize(const char* name);  // EVIDENCE: opens the entry and returns its uncompressed_size (-1 when missing); FileSystem::getFileSize. Was func_02076e08.
    static BOOL fileExists(const char* name);  // EVIDENCE: opens the entry and returns isOpen(); FileSystem::exists. Was func_02076e90.

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc058, p, size, size); }
};

#endif
