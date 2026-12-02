// 0x02070678..0x02070a04 (.text), 0x020d3a9c..0x020d3ae8 (.init), 0x020db608 (.ctor), 0x020dfd5c..0x020dfdd0
// (.data), 0x020fbee8..0x020fbf20 (.bss): one translation unit, Thumb.
//
// Unk_02070894 (src/unk_02070894.h), the layer elements of type 2: its two constructors and its destructors, and
// its pool data_020fbef4 (made by the static initializer, its destructor registered for the end). The object's
// functions come in the reverse of their order here, then the virtual base thunks (the base's own come from an
// earlier object's copies), as in src/unk_020559dc.cpp.
#include <nitro.h>

#include "unk_02070894.h"

Unk_020fbef4 data_020fbef4(0x1d6, "elVisual2dSprite");

Unk_02070894::Unk_02070894()
    : unk_24(FX32_ONE), unk_28(FX32_ONE), unk_2C(0), unk_30(0), unk_34(0), unk_38(0), unk_3C(0), unk_40(0),
      unk_42(0xffff), unk_46(0xffff), unk_4A(0), unk_4B(0), unk_4C(1), unk_4D(0), unk_4E_0(0), unk_4E_1(0), unk_4E_2(0),
      unk_4E_3(0), unk_4E_4(0), unk_4E_5(0), unk_4E_6(0), unk_4E_7(0) {
    unk_04 = 2;
    unk_08 = 200;
}

Unk_02070894::Unk_02070894(const H& a, const H& b, int c, u8 d, int e)
    : unk_14(a), unk_18(b), unk_1C(a), unk_24(FX32_ONE), unk_28(FX32_ONE), unk_2C(0), unk_30(0), unk_34(0),
      unk_38(0), unk_3C(0), unk_40(0), unk_42(0xffff), unk_46(e), unk_4A(d), unk_4B(0), unk_4C(c), unk_4D(0),
      unk_4E_0(1), unk_4E_1(1), unk_4E_2(1), unk_4E_3(0), unk_4E_4(0), unk_4E_5(0), unk_4E_6(0), unk_4E_7(0) {
    unk_04 = 2;
    unk_08 = 200;
}

Unk_02070894::~Unk_02070894() {}
