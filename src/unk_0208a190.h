// Unk_0208a190: a file in memory (0x1c bytes): unk_0C its data, unk_10 its size, unk_14 the position; the data is
// deleted with it when unk_18 is set. data_020f5720's vf0 makes one for its file in memory. src/unk_0208a048.cpp
// has its functions.
#ifndef UNK_0208A190_H
#define UNK_0208A190_H

#include <nitro/types.h>

#include "unk_020dd150.h"

struct Unk_0208a190 : Unk_020dd150 {
    u8* unk_0C;
    u32 unk_10;
    u32 unk_14;
    u8 unk_18;

    Unk_0208a190(void* buf, u32 size, int own);
    virtual ~Unk_0208a190();
    virtual BOOL vf2();
    virtual s32 vf3(void* buf, s32 size);
    virtual s32 vf4(const void* buf, u32 size);
    virtual void vf5();
    virtual s32 vf6();
};

#endif
