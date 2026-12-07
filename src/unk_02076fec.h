// dsRawFile: a file of the ROM file system itself (0x54 bytes, from the pool data_020fc090, which its file names
// "dsRawFile" and makes room for 8 of). src/unk_02076fec.cpp has its functions.
#ifndef UNK_02076FEC_H
#define UNK_02076FEC_H

#include <nitro.h>

#include "unk_020dd150.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fc090;

struct dsRawFile : Unk_020dd150 {
    u8 unk_09;  // open
    FSFile unk_0C;

    dsRawFile(const char* path);
    virtual ~dsRawFile();
    virtual BOOL vf2();
    virtual s32 vf3(void* buf, s32 size);
    virtual s32 vf4(const void* buf, u32 size);
    virtual void vf5();
    virtual s32 vf6();

    inline s32 getLength();
    static s32 func_02077040(const char* path);
    static BOOL func_020770d4(const char* path);

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc090, p, size, size); }
};

#endif
