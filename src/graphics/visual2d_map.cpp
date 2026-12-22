// 0x02070a04..0x02070d3c (.text), 0x020d3ae8..0x020d3b30 (.init), 0x020db60c (.ctor), 0x020dfdd0..0x020dfe40
// (.data), 0x020fbf20..0x020fbf58 (.bss): one translation unit, Thumb.
//
// Visual2dMap (src/graphics/visual2d_map.h), the layer elements of type 3: its two constructors, its destructors, three
// accessors and its pool mapPool. The object's functions come in the reverse of their order here, then the
// virtual base thunks, as in src/graphics/visual2d_sprite.cpp.
#include <nitro.h>

#include "visual2d_map.h"

// EVIDENCE: the pool of Visual2dMap, named "elVisual2dMap". Was data_020fbf2c.
ObjectPool mapPool(0x10, "elVisual2dMap");

Visual2dMap::Visual2dMap()
    : posX(0), posY(0), unk_1C(0), unk_20(0), wrapX(2), wrapY(2), bgLayer(2), windowMin(0, 0), windowMax(0xff000, 0xc0000),
      unk_6C(0xff), unk_6D_0(0), fullScreen(0), hasScreen(0), hasChars(0), hasPalette(0), wasVisible(0), flipped(0),
      affine(0) {
    visualType = 3;
    drawOrder = 4;
}

Visual2dMap::Visual2dMap(const H& name)
    : posX(0), posY(0), unk_1C(0), unk_20(0), wrapX(2), wrapY(2), bgLayer(2), screenName(name), charsName(name), paletteName(name),
      windowMin(0, 0), windowMax(0xff000, 0xc0000), unk_6C(0xff), unk_6D_0(0), fullScreen(0), hasScreen(1), hasChars(1), hasPalette(1), wasVisible(0), flipped(0),
      affine(0) {
    visualType = 3;
    drawOrder = 4;
}

Visual2dMap::~Visual2dMap() {}

void Visual2dMap::getAffine(s32* outCos, s32* outSin, FxVec2* outCenter, FxVec2* outOffset) {
    *outCenter = affineCenter;
    *outOffset = affineOffset;
    *outCos = affineCos;
    *outSin = affineSin;
}

void Visual2dMap::getWindow(FxVec2* outMin, FxVec2* outMax) {
    *outMin = windowMin;
    *outMax = windowMax;
}

// Was func_02070a04.
void Visual2dMap::setBgPalette(u8 a, u8 b) {
    unk_6C = a;
    unk_6D_0 = b;
}
