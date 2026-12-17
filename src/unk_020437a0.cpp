// 0x020437a0..0x02043858 (.text), 0x020dd388..0x020dd390 (.data), 0x020f3638..0x020f3640 (.bss, data_020f3638,
// data_020f363c), __sinit
// 0x020d37b0 (.ctor 0x020db5ec): one translation unit, Thumb with an ARM region (at the end, so the __sinit is ARM).
//
// Four small functions and two globals other objects read (func_020a5024 and the static initializer read
// data_020dd388; overlay 3 and the static initializer data_020dd38c). 0x0204382c and 0x02043830 are in vtables of
// classes whose other functions are elsewhere (0x020de6e8, 0x020def80): members of those classes defined here.
// The object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/fx/fx_cp.h>

extern s32 data_027e0484;
extern s32 data_027e0494;
extern s32 data_027e0498;

struct Unk_0204382c {
    u8 unk_00[8];
    u8 unk_08;
    u8 func_0204382c();
};

// The wireless layer's class (src/unk_0206472c.cpp): its vtable slot 17 is this object's function. A view with
// the one field it reads.
struct WirelessLayer {
    u8 unk_000[0xde8];
    u32 unk_DE8;
    u32 getState();
};

struct Unk_020437a0 {
    fx32 unk_00;
    u8 unk_04;
    void func_020437a0(u32 a);
};

// The video player (src/unk_020fc1b4.h; its base Unk_020e0dc8_T keeps this pointing at the one object).
// REVISIT: owner picked, not shown: nothing in this file uses it; of the two units the link order allows, this is
// the one with globals of its own (src/unk_02043858.cpp has only template copies). Defined first so the size sort
// keeps all four of the file's words in the ROM's order.
struct Unk_020f363c;
extern "C" {
Unk_020f363c* data_020f363c;
}

extern s32 data_020dd38c;
// The frame time (1 / data_020dd38c, the refresh rate in fx32), set by the file's __sinit (0x020d37b0).
// REVISIT: defined before the two .data globals only because that keeps them in the ROM's order (the size sort:
// defined after them, data_020dd38c comes first).
fx32 data_020f3638 = FX_Inv(data_020dd38c);
s32 data_020dd388 = 0x3c;
s32 data_020dd38c = 0x3bd38;

void func_0204383c(s32 a, s32 b, s32 c) {
    data_027e0498 = b;
    data_027e0484 = c;
    data_027e0494 = a;
}

u32 WirelessLayer::getState() {
    return unk_DE8;
}

u8 Unk_0204382c::func_0204382c() {
    return unk_08;
}

#include <nitro/code32.h>

void Unk_020437a0::func_020437a0(u32 a) {
    fx32 v = FX_Mul((fx32)((double)(a * FX32_ONE) + 0.5), data_020f3638);
    if (unk_04) {
        unk_00 -= v;
        if (unk_00 < 0) {
            unk_00 = 0;
        }
    } else {
        unk_00 += v;
    }
}

// No nitro/codereset.h: the file ends in ARM, as its __sinit (ARM) shows.
