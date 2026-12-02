// data_020f35d0: an object created by Unk_020f35e0::vf0 (0x30 bytes); its functions are elsewhere.
#ifndef UNK_020F35D0_H
#define UNK_020F35D0_H

#include <nitro/types.h>

struct Unk_020f35d0 {
    u8 unk_00[0x14];
    u8 unk_14[0xc];
    u8 unk_20[0xc];
    u8 unk_2C[4];

    Unk_020f35d0();
    void func_0203d16c(void* a);
};

extern "C" Unk_020f35d0* data_020f35d0;

#endif
