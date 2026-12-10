// Unk_ov002_02112538: overlay 2's player another console drives in a network race (0x3b4 bytes), derived from the
// players' base class. Its object (0x02111d04..0x021125a8) is split in two files around func_ov002_02111f44
// (0x02111f44), still the ROM's code: src/unk_ov002_02111d04.cpp and src/unk_ov002_021123b0.cpp. The network game's
// state (src/unk_0203ff90.cpp) calls func_ov002_02111d04, func_ov002_02111d54 and func_ov002_02111f44 with its own
// view of the player (src/unk_027e0bb4.h). Include after the file's own Unk_020738a0_Vec.
#ifndef UNK_OV002_02112538_H
#define UNK_OV002_02112538_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_ov002_02110e00.h"
#include "unk_0203ff90.h"

// A state received: the position, two direction vectors and the flags (Unk_020f3618_14 unpacked).
struct Unk_ov002_02112538_State {
    fx32 unk_00;  // position
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;  // the second row of the transform
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;  // the third row
    fx32 unk_1C;
    fx32 unk_20;
    u32 unk_24;  // the flags (bits 0..7 a counter)
    u8 unk_28;   // set: received, not used yet
    u8 unk_29;   // set: the directions are new

    Unk_ov002_02112538_State() : unk_28(0), unk_29(0) {}
};

struct Unk_ov002_02112538 : Unk_ov002_02110e00 {
    Unk_020738a0_Vec unk_B4;  // the front wheels' place
    Unk_020738a0_Vec unk_C0;  // the rear wheels'
    s32 unk_CC;  // the wheels' angle (0 to 2 pi)
    s32 unk_D0;  // its step per frame
    s32 unk_D4;  // the ring's slot for this frame
    s32 unk_D8;  // the last counter received
    s32 unk_DC;  // frames to wait
    s32 unk_E0;
    u8 unk_E4;   // set: waiting
    Unk_ov002_02112538_State unk_E8[16];
    Unk_020738a0_Vec unk_3A8;  // how far the shown position is from the car's (eased towards the states)

    Unk_ov002_02112538(s32 a);
    virtual ~Unk_ov002_02112538();
    virtual void vf2();
    virtual void vf8();
    virtual void vf9(int a);
    virtual void vf13();
};

// REVISIT: members (main calls them by these names, src/unk_0203ff90.cpp, with its view of the player).
extern "C" {
void func_ov002_02111d04(Unk_ov002_02112538* p);
void func_ov002_02111d54(Unk_ov002_02112538* p, const Unk_020f3618_14* s);
void func_ov002_02111f44(Unk_ov002_02112538* p, u32 n);
}

#endif
