// data_ov002_0212e5c0: an object in overlay 2. Only the members the main program uses are known: unk_03C (passed to
// func_020b1e1c with a text) and unk_128 (passed to overlay 2's 0x0210e8a0, 0x0210e8c4 and 0x0210eb60).
#ifndef UNK_OV002_0212E5C0_H
#define UNK_OV002_0212E5C0_H

#include <nitro/types.h>

// 0x710 bytes; its constructor and vf0, vf1 and destructor are overlay 2's (src/unk_02091efc.cpp creates it).
struct Unk_0212e5c0 {
    virtual void vf0();
    virtual void vf1();
    virtual ~Unk_0212e5c0();
    u8 unk_004[0x38];
    u8 unk_03C[0x128 - 0x3c];
    u8 unk_128[0x28];
    s32 unk_150;
    u8 unk_154[0xd];
    u8 unk_161;
    u8 unk_162[0x264 - 0x162];
    u8 unk_264[0x710 - 0x264];  // an object whose 0x04 0x020b7f80 reads (src/unk_020bdbf0.cpp)

    Unk_0212e5c0();
};

extern "C" Unk_0212e5c0* data_ov002_0212e5c0;

#endif
