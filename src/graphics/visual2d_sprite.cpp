// 0x02070678..0x02070a04 (.text), 0x020d3a9c..0x020d3ae8 (.init), 0x020db608 (.ctor), 0x020dfd5c..0x020dfdd0
// (.data), 0x020fbee8..0x020fbf20 (.bss): one translation unit, Thumb.
//
// Visual2dSprite (src/graphics/visual2d_sprite.h), the layer elements of type 2: its two constructors and its destructors, and
// its pool spritePool (made by the static initializer, its destructor registered for the end). The object's
// functions come in the reverse of their order here, then the virtual base thunks (the base's own come from an
// earlier object's copies), as in src/graphics/visual3d.cpp.
#include <nitro.h>

#include "visual2d_sprite.h"

// EVIDENCE: the pool of Visual2dSprite, named "elVisual2dSprite" here. Was data_020fbef4.
ObjectPool spritePool(0x1d6, "elVisual2dSprite");

Visual2dSprite::Visual2dSprite()
    : scaleX(FX32_ONE), scaleY(FX32_ONE), x(0), y(0), rotation(0), width(0), height(0), cellCount(0),
      sequence(0xffff), cell(0xffff), depth(0), flip(0), screen(1), paletteOffset(0), hasCells(0), hasPalette(0), hasChars(0),
      hasAnimation(0), unk_4E_4(0), unk_4E_5(0), animated(0), restartAnimation(0) {
    visualType = 2;
    drawOrder = 200;
}

Visual2dSprite::Visual2dSprite(const H& spriteName, const H& paletteName_, int screen_, u8 depth_, int cell_)
    : cellsName(spriteName), paletteName(paletteName_), charsName(spriteName), scaleX(FX32_ONE), scaleY(FX32_ONE), x(0), y(0), rotation(0),
      width(0), height(0), cellCount(0), sequence(0xffff), cell(cell_), depth(depth_), flip(0), screen(screen_), paletteOffset(0),
      hasCells(1), hasPalette(1), hasChars(1), hasAnimation(0), unk_4E_4(0), unk_4E_5(0), animated(0), restartAnimation(0) {
    visualType = 2;
    drawOrder = 200;
}

Visual2dSprite::~Visual2dSprite() {}
