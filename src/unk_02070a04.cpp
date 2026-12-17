// 0x02070a04..0x02070d3c (.text), 0x020d3ae8..0x020d3b30 (.init), 0x020db60c (.ctor), 0x020dfdd0..0x020dfe40
// (.data), 0x020fbf20..0x020fbf58 (.bss): one translation unit, Thumb.
//
// Visual2dMap (src/unk_02047bfc.h), the layer elements of type 3: its two constructors, its destructors, three
// accessors and its pool mapPool. The object's functions come in the reverse of their order here, then the
// virtual base thunks, as in src/unk_02070678.cpp.
#include <nitro.h>

#include "unk_02047bfc.h"

// EVIDENCE: the pool of Visual2dMap, named "elVisual2dMap". Was data_020fbf2c.
Unk_020fbef4 mapPool(0x10, "elVisual2dMap");

Visual2dMap::Visual2dMap()
    : unk_14(0), unk_18(0), unk_1C(0), unk_20(0), wrapX(2), wrapY(2), unk_34(2), unk_44(0, 0), unk_4C(0xff000, 0xc0000),
      unk_6C(0xff), unk_6D_0(0), unk_6D_1(0), unk_6D_2(0), unk_6D_3(0), unk_6D_4(0), unk_6D_5(0), unk_6D_6(0),
      unk_6D_7(0) {
    unk_04 = 3;
    unk_08 = 4;
}

Visual2dMap::Visual2dMap(const H& h)
    : unk_14(0), unk_18(0), unk_1C(0), unk_20(0), wrapX(2), wrapY(2), unk_34(2), screenName(h), charsName(h), paletteName(h),
      unk_44(0, 0), unk_4C(0xff000, 0xc0000), unk_6C(0xff), unk_6D_0(0), unk_6D_1(0), unk_6D_2(1), unk_6D_3(1), unk_6D_4(1), unk_6D_5(0), unk_6D_6(0),
      unk_6D_7(0) {
    unk_04 = 3;
    unk_08 = 4;
}

Visual2dMap::~Visual2dMap() {}

void Visual2dMap::func_02070a34(s32* a, s32* b, Unk_02047bfc_V* c, Unk_02047bfc_V* d) {
    *c = unk_54;
    *d = unk_5C;
    *a = unk_64;
    *b = unk_68;
}

void Visual2dMap::func_02070a20(Unk_02047bfc_V* a, Unk_02047bfc_V* b) {
    *a = unk_44;
    *b = unk_4C;
}

void Visual2dMap::func_02070a04(u8 a, u8 b) {
    unk_6C = a;
    unk_6D_0 = b;
}
