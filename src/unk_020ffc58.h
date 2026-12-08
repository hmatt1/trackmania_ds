// data_020ffc58: an object created by Unk_020f35e0::vf0 (0x98 bytes); its functions (0x02094c5c, 0x02094c78) are
// elsewhere. unk_20 and unk_24 are copied from the save tables' Unk_02093828 (see src/unk_02042600.h).
#ifndef UNK_020FFC58_H
#define UNK_020FFC58_H

#include <nitro/types.h>

struct Unk_020ffc58 {
    u8 unk_00[8];
    u32 unk_08;
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14[4];
    s32 unk_18;  // src/unk_020986dc.cpp sets it
    u8 unk_1C[4];
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;  // the players (the in-race HUD, src/unk_020b2570.cpp)
    u8 unk_3C[0x98 - 0x3c];

    Unk_020ffc58();
};

extern "C" Unk_020ffc58* data_020ffc58;

#endif
