// 0x020559dc..0x02055e14 (.text), 0x020d3814..0x020d3860 (.init), 0x020db5f4 (.ctor), 0x020ddd6c..0x020dddd8
// (.data), 0x020f56e8..0x020f5720 (.bss): one translation unit, Thumb.
//
// elVisual3d (src/unk_020559dc.h), the layer elements of type 1: its constructor and destructors, and its pool
// visual3dPool (made by the static initializer, its destructor 0x02055d44 registered for the end). The object's
// functions come in the reverse of their order here, then the pool's destructor and the virtual base thunks (the
// base's two come first: the base's own object, later in the link, has copies of them).
#include <nitro.h>

#include "unk_020559dc.h"

// EVIDENCE: the pool of elVisual3d, named "elVisual3d". Was data_020f56f4.
Unk_020fbef4 visual3dPool(0x136, "elVisual3d");

elVisual3d::elVisual3d()
    : unk_50(FX32_ONE), unk_54(FX32_ONE), unk_58(FX32_ONE), unk_60(0), unk_64(0), unk_68(0), unk_6C(0), unk_70(FX32_ONE),
      unk_74(FX32_ONE), unk_78(FX32_ONE), unk_7C(FX32_ONE), unk_80(FX32_ONE), unk_84(0), unk_85(0x1f), unk_86_0(0),
      unk_86_1(0), unk_86_2(0), unk_86_3(0), unk_86_4(0), unk_86_5(1), unk_86_6(0) {
    unk_04 = 1;
    MTX_Identity43(&unk_20);
    unk_08 = 0x10;
}

elVisual3d::~elVisual3d() {
    unk_5C = 0;
    unk_18 = 0;
}
