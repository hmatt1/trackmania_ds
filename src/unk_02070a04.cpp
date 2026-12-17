// 0x02070a04..0x02070d3c (.text), 0x020d3ae8..0x020d3b30 (.init), 0x020db60c (.ctor), 0x020dfdd0..0x020dfe40
// (.data), 0x020fbf20..0x020fbf58 (.bss): one translation unit, Thumb.
//
// Visual2dMap (src/unk_02047bfc.h), the layer elements of type 3: its two constructors, its destructors, three
// accessors and its pool mapPool. The object's functions come in the reverse of their order here, then the
// virtual base thunks, as in src/unk_02070678.cpp.
#include <nitro.h>

#include "unk_02047bfc.h"

// EVIDENCE: the pool of Visual2dMap, named "elVisual2dMap". Was data_020fbf2c.
ObjectPool mapPool(0x10, "elVisual2dMap");

Visual2dMap::Visual2dMap()
    : posX(0), posY(0), unk_1C(0), unk_20(0), wrapX(2), wrapY(2), bgLayer(2), windowMin(0, 0), windowMax(0xff000, 0xc0000),
      unk_6C(0xff), unk_6D_0(0), fullScreen(0), hasScreen(0), hasChars(0), hasPalette(0), wasVisible(0), flipped(0),
      affine(0) {
    visualType = 3;
    drawOrder = 4;
}

Visual2dMap::Visual2dMap(const H& h)
    : posX(0), posY(0), unk_1C(0), unk_20(0), wrapX(2), wrapY(2), bgLayer(2), screenName(h), charsName(h), paletteName(h),
      windowMin(0, 0), windowMax(0xff000, 0xc0000), unk_6C(0xff), unk_6D_0(0), fullScreen(0), hasScreen(1), hasChars(1), hasPalette(1), wasVisible(0), flipped(0),
      affine(0) {
    visualType = 3;
    drawOrder = 4;
}

Visual2dMap::~Visual2dMap() {}

void Visual2dMap::func_02070a34(s32* a, s32* b, Unk_02047bfc_V* c, Unk_02047bfc_V* d) {
    *c = affineCenter;
    *d = affineOffset;
    *a = affineCos;
    *b = affineSin;
}

void Visual2dMap::func_02070a20(Unk_02047bfc_V* a, Unk_02047bfc_V* b) {
    *a = windowMin;
    *b = windowMax;
}

void Visual2dMap::func_02070a04(u8 a, u8 b) {
    unk_6C = a;
    unk_6D_0 = b;
}
