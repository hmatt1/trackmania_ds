// dsPackedFile: a file of the zip in the ROM file system (0x20 bytes, from the pool data_020fc058, which its file
// names "dsPackedFile" and makes room for 8 of). src/unk_02076d24.cpp has its functions.
#ifndef UNK_02076D24_H
#define UNK_02076D24_H

#include <nitro/types.h>

#include "unk_020dd150.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fc058;

struct dsPackedFile : Unk_020dd150 {
    void* unk_0C;  // its own handle on the zip (unzOpenCopy)
    u32 unk_10;    // its central directory entry's offset
    u8 unk_14;     // open
    u32 unk_18;    // bytes read
    u8 unk_1C;     // wait for the loading thread between steps

    dsPackedFile(const char* name, u8 wait);
    virtual ~dsPackedFile();
    virtual BOOL vf2();
    virtual s32 vf3(void* buf, s32 size);
    virtual s32 vf4(const void* buf, u32 size);
    virtual void vf5();
    virtual s32 vf6();

    inline s32 getSize();
    static s32 func_02076e08(const char* name);
    static BOOL func_02076e90(const char* name);

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc058, p, size, size); }
};

#endif
