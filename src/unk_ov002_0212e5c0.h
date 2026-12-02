// data_ov002_0212e5c0: an object in overlay 2. Only the members the main program uses are known: unk_03C (passed to
// func_020b1e1c with a text) and unk_128 (passed to overlay 2's 0x0210e8a0, 0x0210e8c4 and 0x0210eb60).
#ifndef UNK_OV002_0212E5C0_H
#define UNK_OV002_0212E5C0_H

#include <nitro/types.h>

struct Unk_0212e5c0 {
    u8 unk_000[0x3c];
    u8 unk_03C[0x128 - 0x3c];
    u8 unk_128[0x28];
    s32 unk_150;
    u8 unk_154[0xd];
    u8 unk_161;
};

extern "C" Unk_0212e5c0* data_ov002_0212e5c0;

#endif
