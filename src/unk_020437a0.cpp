// 0x020437a0..0x02043858 (.text), 0x020dd388..0x020dd390 (.data): one translation unit, Thumb with an ARM region.
//
// Four small functions and two globals other objects read (func_020a5024 and the static initializer read
// data_020dd388; overlay 3 and the static initializer data_020dd38c). 0x0204382c and 0x02043830 are in vtables of
// classes whose other functions are elsewhere (0x020de6e8, 0x020def80): members of those classes defined here.
// The object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

extern s32 data_027e0484;
extern s32 data_027e0494;
extern s32 data_027e0498;
extern fx32 data_020f3638;

struct Unk_0204382c {
    u8 unk_00[8];
    u8 unk_08;
    u8 func_0204382c();
};

// The wireless layer's class (src/unk_0206472c.cpp): its vtable slot 17 is this object's function. A view with
// the one field it reads.
struct Unk_020def3c {
    u8 unk_000[0xde8];
    u32 unk_DE8;
    u32 vf17();
};

struct Unk_020437a0 {
    fx32 unk_00;
    u8 unk_04;
    void func_020437a0(u32 a);
};

s32 data_020dd388 = 0x3c;
s32 data_020dd38c = 0x3bd38;

void func_0204383c(s32 a, s32 b, s32 c) {
    data_027e0498 = b;
    data_027e0484 = c;
    data_027e0494 = a;
}

u32 Unk_020def3c::vf17() {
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

#include <nitro/codereset.h>
