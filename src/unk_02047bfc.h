// Visual2dMap: the layer elements of type 3 (0x78 bytes, from the pool mapPool, which src/unk_02070a04.cpp
// names "elVisual2dMap" and makes room for 0x10 of). The ITCM frame code draws it through context, an Visual2dTileMapContextAffine
// when affine, else an Visual2dTileMapContext (the graphics manager's setMapColor makes one too); bgLayer is its BG layer (4.. the
// sub screen's). src/unk_02070a04.cpp has its constructors, destructors and three accessors.
#ifndef UNK_02047BFC_H
#define UNK_02047BFC_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

extern "C" ObjectPool mapPool;

// Two fx32 (the accessors copy them a word at a time).
// EVIDENCE: two fx32, x and y: Visual2dMap's window corners, affine centre and sprite positions (FxVec3's two-component kind). Was Unk_02047bfc_V.
struct FxVec2 {
    fx32 x;  // EVIDENCE: the first of the pair: the window's x (G2S_SetWnd0Position), the affine centre's x (G2S_SetBG2Affine), a sprite's x (addSpriteToAffineMap). Was unk_00.
    fx32 y;  // EVIDENCE: the second: the matching y. Was unk_04.

    FxVec2() {}
    FxVec2(fx32 x_, fx32 y_) : x(x_), y(y_) {}
};

// EVIDENCE: the class of the pool mapPool, which src/unk_02070a04.cpp makes with the name "elVisual2dMap" (pool
//   names are the pooled class's name, as "elVisual2dSprite" for Visual2dSprite); a layer element of type 3 drawn
//   as a 2D BG map by its tile map context. Was Unk_02047bfc.
struct Visual2dMap : Visual {
    typedef NameId<MapNames> H;

    s32 posX;  // EVIDENCE: with posY the map's position (fx32) updateTileMap compares to the context's lastX and wraps into the BG offset. Was unk_14.
    s32 posY;  // EVIDENCE: as posX (lastY). Was unk_18.
    s32 unk_1C;
    s32 unk_20;
    s32 wrapX;  // EVIDENCE: x edge mode: 0 none (clears past the edge), 1 wrap (wrapPosition/wrapRect), 2 clamp; 2 by the constructors. Was unk_24.
    s32 wrapY;  // EVIDENCE: as wrapX for y. Was unk_28.
    s32 scrollX;  // EVIDENCE: with scrollY the BG offset flushTileMap writes for a fullScreen map (fx32 >> 12). Was unk_2C.
    s32 scrollY;  // EVIDENCE: as scrollX. Was unk_30.
    u32 bgLayer;  // EVIDENCE: the BG the map is drawn on, 0..3 main, 4..7 sub (the frame code's GX_SetVisiblePlane bit, GX_LoadBGExtPltt slot); 2 by the constructors. Was unk_34.
    H screenName;  // EVIDENCE: the MapScreenTable name the tile map context loads. Was unk_38.
    H charsName;  // EVIDENCE: the MapCharTable name it loads. Was unk_3C.
    H paletteName;  // EVIDENCE: the MapPaletteTable name it loads (setMapPalette). Was unk_40.
    FxVec2 windowMin;  // EVIDENCE: getWindow's first; the affine context passes it (>> 12) as G2S_SetWnd0Position's x1, y1 ((0, 0) by the constructors). Was unk_44.
    FxVec2 windowMax;  // EVIDENCE: its second: G2S_SetWnd0Position's x2, y2 ((255, 192) by the constructors). Was unk_4C.
    FxVec2 affineCenter;  // EVIDENCE: getAffine's c: G2S_SetBG2Affine's centre (x, y). Was unk_54.
    FxVec2 affineOffset;  // EVIDENCE: getAffine's d: G2S_SetBG2Affine's x1, y1 (the BG offset). Was unk_5C.
    s32 affineCos;  // EVIDENCE: getAffine's a: the affine matrix's _00 and _11 (with affineSin a rotation/scale). Was unk_64.
    s32 affineSin;  // EVIDENCE: getAffine's b: the matrix's _01 (and -_10). Was unk_68.
    u8 unk_6C;  // NOTE: a BG palette number: 0xff (the constructors') makes showTileMap take BG palette slots for the map's palette; func_02070a04 sets it.
    // bit fields are allocated from bit 0 up
    u8 unk_6D_0 : 1;  // NOTE: func_02070a04's b; with unk_6C != 0xff showTileMap marks the palette for loading when set.
    u8 fullScreen : 1;  // EVIDENCE: the tile map context places the whole 32x32 screen (placedSize 0x400, both rectangles the full map), queues a flush every frame and takes the BG offset from scrollX/Y. Was unk_6D_1.
    u8 hasScreen : 1;  // EVIDENCE: set with screenName (the named constructor, editorSetMapScreen); the context loads the screen only when set, the frame code makes no context without it. Was unk_6D_2.
    u8 hasChars : 1;  // EVIDENCE: set with charsName; the context loads the characters only when set. Was unk_6D_3.
    u8 hasPalette : 1;  // EVIDENCE: set with paletteName (setMapPalette); the context loads the palette only when set. Was unk_6D_4.
    u8 wasVisible : 1;  // EVIDENCE: visible as the context last applied it (= visible after showTileMap / hideTileMap / updateTileMap); a change shows or hides the BG. Was unk_6D_5.
    u8 flipped : 1;  // EVIDENCE: copied to the tile map context's flipped (placeTiles mirrors the columns). Was unk_6D_6.
    u8 affine : 1;  // EVIDENCE: the frame code draws the map through a Visual2dTileMapContextAffine when set, a Visual2dTileMapContext when clear. Was unk_6D_7.

    Visual2dMap();
    Visual2dMap(const H& h);
    virtual ~Visual2dMap();
    void func_02070a04(u8 a, u8 b);
    // EVIDENCE: returns windowMin and windowMax; the affine tile map context passes them (>> 12) to
    //   G2S_SetWnd0Position (src/unk_02088bc4.cpp). Was func_02070a20.
    void getWindow(FxVec2* outMin, FxVec2* outMax);
    // EVIDENCE: returns affineCos, affineSin, affineCenter and affineOffset; the affine tile map context builds
    //   G2S_SetBG2Affine's matrix and arguments from them (src/unk_02088bc4.cpp). Was func_02070a34.
    void getAffine(s32* outCos, s32* outSin, FxVec2* outCenter, FxVec2* outOffset);

    static void operator delete(void* p, size_t size) { poolFree(&mapPool, p, size, size); }
};

#endif
