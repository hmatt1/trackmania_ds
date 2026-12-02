// 0x0205383c..0x02053a68 (.text), 0x020dd980..0x020dd9a8 (.data): one translation unit, Thumb.
//
// The camera's functions (Unk_020538ec, src/unk_0203df5c.h): its constructor and func_0205383c, which sets unk_58
// and from it unk_5C and unk_60 (the sine and cosine of half of unk_58 in degrees; the ITCM code gives unk_5C/unk_60
// to the projection as the field of view's sine and cosine). The object's functions come in the reverse of their
// order here, then the copies of the destructors (the class has no destructor of its own; the virtual base's is
// virtual) and their virtual base thunks.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_0203df5c.h"

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_02046e5c.cpp but with a
// bool: with BOOL the sine's and the cosine's copies share the sign test (the ROM makes it twice).
static inline int Unk_radToIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

Unk_020538ec::Unk_020538ec() : unk_04(0x1555), unk_08(0x19a), unk_0C(0x190000) {
    MTX_Identity43(&unk_28);
    func_0205383c(0x3c000);
}

void Unk_020538ec::func_0205383c(s32 v) {
    unk_58 = v;
    fx32 half = (fx32)(((fx64)(unk_58 / 360) * 0x6488 + 0x800) >> 12) / 2;
    unk_5C = FX_SinIdx(Unk_radToIdx(half));
    unk_60 = FX_CosIdx(Unk_radToIdx(half));
}
