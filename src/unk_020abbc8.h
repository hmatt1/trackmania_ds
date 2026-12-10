#ifndef UNK_020ABBC8_H
#define UNK_020ABBC8_H

// Unk_020ac75c, the camera of kind 2 ("Chase2"): src/unk_020abbc8.cpp (vf6, the settings), src/unk_020ac714.cpp
// (the constructor and destructor); vf7 (0x020abe68) is not matched yet (docs/drafts/unk_020abbc8_vf7.cpp.txt).

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02097eb0.h"

struct Unk_020ac75c : Unk_020e1afc {
    u8 unk_68;  // set once unk_74 has been taken from the car
    fx32 height;
    fx32 distance;
    VecFx32 unk_74;  // the forward row, following the car's (the game's vector, Unk_020738a0_Vec, in vf7's draft)
    fx32 unk_80;  // the distance
    fx32 unk_84;  // the swing round the up axis (0..pi)
    s32 unk_88;
    s32 unk_8C;
    fx32 directionDamp;
    fx32 directionDampInAir;
    fx32 distanceMultiplier;
    fx32 lookAtOffset;
    fx32 unk_A0;  // how far the camera is raised
    s32 unk_A4;  // frames in the air (0..200)
    s32 unk_A8;  // frames driving backward
    u8 unk_AC;  // set while driving backward

    Unk_020ac75c();
    virtual int vf11() { return 1; }
    virtual int vf3() { return 1; }
    // REVISIT: vf6 is declared before the destructor so that it is the key function and the vtable comes with
    // src/unk_020abbc8.cpp (the ROM has the vtable in that object's .data, before its strings) while the destructor
    // is in src/unk_020ac714.cpp: the two files are one object in the ROM, split around the unmatched vf7.
    virtual void vf6();
    virtual ~Unk_020ac75c();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    void func_020abbd8();
};

#endif
