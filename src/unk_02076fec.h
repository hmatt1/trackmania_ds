// dsRawFile: a file of the ROM file system itself (0x54 bytes, from the pool data_020fc090, which its file names
// "dsRawFile" and makes room for 8 of). src/unk_02076fec.cpp has its functions.
#ifndef UNK_02076FEC_H
#define UNK_02076FEC_H

#include <nitro.h>

#include "unk_020dd150.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fc090;

struct dsRawFile : FileStream {
    u8 opened;      // EVIDENCE: FS_OpenFile succeeded; isOpen returns it. Was unk_09.
    FSFile fsFile;  // EVIDENCE: the FSFile FS_OpenFile/FS_ReadFile/FS_CloseFile use. Was unk_0C.

    dsRawFile(const char* path);
    virtual ~dsRawFile();
    virtual BOOL isOpen();
    virtual s32 read(void* buf, s32 size);
    virtual s32 write(const void* buf, u32 size);
    virtual void close();
    virtual s32 getSize();

    inline s32 getLength();
    static s32 getFileSize(const char* path);  // EVIDENCE: FS_GetLength of the opened file (-1 when missing); FileSystem::getFileSize. Was func_02077040.
    static BOOL fileExists(const char* path);  // EVIDENCE: opens it and returns isOpen(); FileSystem::exists. Was func_020770d4.

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc090, p, size, size); }
};

#endif
