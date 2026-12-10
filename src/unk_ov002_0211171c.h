// Unk_ov002_0211171c: overlay 2's player that drives a recorded ghost (0xdc bytes), derived from the players' base
// class. Its object (0x02110e78..0x02111758) is split in two files around vf9 (0x02110f80), still the ROM's code:
// src/unk_ov002_02110e78.cpp and src/unk_ov002_0211149c.cpp. Include after the file's own Unk_020738a0_Vec.
#ifndef UNK_OV002_0211171C_H
#define UNK_OV002_0211171C_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_ov002_02110e00.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"

struct Unk_ov002_0211171c : Unk_ov002_02110e00 {
    u8 unk_B4;
    u8 unk_B5;  // set: the car is not moved (vf8 sets it, vf5 clears it)
    Unk_020738a0_Vec unk_B8;  // the front wheels' place
    Unk_020738a0_Vec unk_C4;  // the rear wheels'
    s32 unk_D0;  // which recording (-1: the last race's)
    Unk_Ptr<Unk_0209f3d8> unk_D4;
    s32 unk_D8;

    Unk_ov002_0211171c(s32 a);
    virtual ~Unk_ov002_0211171c();
    virtual void vf2();
    virtual void vf4(int a);
    virtual void vf5();
    virtual void vf8();
    virtual void vf9(int a);
    virtual void vf14();
    // (Read through this, unk_D0 is loaded again after the calls before it, as in the ROM.)
    s32 getD0() const { return unk_D0; }
};

#endif
