// Unk_ov002_02110e00: overlay 2's base class of the players (src/unk_027e0bb4.h's Unk_027e0bb4_Elem is a view of it),
// 0xb4 bytes, functions in src/unk_ov002_021108dc.cpp except vf6, which is the main module's (an empty function at
// 0x020a7b40, src/unk_020a7a0c.cpp). Its derived classes are overlay 2's (the ghosts at 0x02110e78, 0x02111758, the
// race code at 0x021125a8); they call the constructor 0x02110e00 and the destructor's D2 copy 0x02110d68.
#ifndef UNK_OV002_02110E00_H
#define UNK_OV002_02110E00_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020069b8.h"

// The player's car (overlay 2's Unk_0210d6a4, 0x2e4 bytes, src/unk_020aa35c.cpp makes it); only what the players'
// base class uses.
// REVISIT: a view; the class has a vtable and many more members.
struct Unk_ov002_02110e00_Car {
    u8 unk_000[0x84];
    s32 unk_084;      // set: the network player does not turn its wheels (src/unk_ov002_02111d04.cpp)
    MtxFx43 unk_088;  // its transform
    u8 unk_0B8[0x2b4 - 0xb8];
    s32 unk_2B4;  // the wheels' angle, set by the network player
    u8 unk_2B8[0x2d0 - 0x2b8];
    VecFx32 unk_2D0;  // how far the last transform moved it
};

struct Unk_ov002_02110e00 {
    Unk_020069b8 unk_04;  // the vehicle's name
    s32 unk_08;
    char unk_0C[0x40];
    Unk_ov002_02110e00_Car* unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s64 unk_5C;  // sums the distance covered (vf9)
    MtxFx43 unk_64;
    VecFx32 unk_94;  // the car's movement in the last frame (vf9)
    fx32 unk_A0;     // its length
    s32 unk_A4;
    u32 unk_A8;
    u8 unk_AC;
    u8 unk_AD;
    fx32 unk_B0;  // the vehicle's top gear speed

    Unk_ov002_02110e00(s32 a);
    virtual ~Unk_ov002_02110e00();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(u8 a);  // a byte: the overlay passes it on without masking it
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(int a);  // a: passed on by the ghosts' vf9, not used here
    virtual void vf10(u32 a);
    virtual s32 vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();

    void func_ov002_02110bd8(const MtxFx43* m);
    void func_ov002_02110d34(const char* name);
    void func_ov002_02110d44(const Unk_020069b8& name, s32 b);
};

#endif
