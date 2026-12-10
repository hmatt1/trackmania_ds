#ifndef UNK_020AACB0_H
#define UNK_020AACB0_H

// Unk_020abae4, the camera of kind 1 ("Chase1"): src/unk_020aacb0.cpp (vf6, the settings), src/unk_020aba9c.cpp
// (the constructor and destructor); vf7 (0x020aaf88) is not matched yet (docs/drafts/unk_020aacb0_vf7.cpp.txt).

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02097eb0.h"

struct Unk_020abae4 : Unk_020e1afc {
    u8 unk_68;  // set once unk_74 and unk_80 have been taken from the car
    fx32 height;
    fx32 distance;
    VecFx32 unk_74;  // the forward row, following the car's (the game's vector, Unk_020738a0_Vec, in vf7's draft)
    VecFx32 unk_80;  // the up row, following the car's (the same)
    fx32 unk_8C;  // the distance
    fx32 unk_90;  // the swing round the up axis (0..pi)
    s32 unk_94;
    s32 unk_98;
    fx32 directionDamp;
    fx32 directionDampInAir;
    fx32 upDamp;
    fx32 distanceMultiplier;
    fx32 lookAtOffset;
    fx32 rollDamp;
    fx32 unk_B4;  // extra distance while upside down in the air (0..3.0)
    fx32 unk_B8;  // how far the camera is raised
    s32 unk_BC;  // frames in the air (0..200)
    s32 unk_C0;  // frames driving backward
    u8 unk_C4;  // set while driving backward

    Unk_020abae4();
    virtual int vf11() { return 1; }
    virtual int vf3() { return 1; }
    // REVISIT: vf6 is declared before the destructor so that it is the key function and the vtable comes with
    // src/unk_020aacb0.cpp (the ROM has the vtable in that object's .data, before its strings) while the destructor
    // is in src/unk_020aba9c.cpp: the two files are one object in the ROM, split around the unmatched vf7.
    virtual void vf6();
    virtual ~Unk_020abae4();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    void func_020aacc0();
};

#endif
