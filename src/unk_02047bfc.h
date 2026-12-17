// Visual2dMap: the layer elements of type 3 (0x78 bytes, from the pool mapPool, which src/unk_02070a04.cpp
// names "elVisual2dMap" and makes room for 0x10 of). The ITCM frame code draws it through unk_0C, an Visual2dTileMapContextAffine
// when unk_6D_7, else an Visual2dTileMapContext (the graphics manager's vf74 makes one too); unk_34 is its BG layer (4.. the
// sub screen's). src/unk_02070a04.cpp has its constructors, destructors and three accessors.
#ifndef UNK_02047BFC_H
#define UNK_02047BFC_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 mapPool;

// Two fx32 (the accessors copy them a word at a time).
struct Unk_02047bfc_V {
    fx32 unk_00;
    fx32 unk_04;

    Unk_02047bfc_V() {}
    Unk_02047bfc_V(fx32 a, fx32 b) : unk_00(a), unk_04(b) {}
};

// EVIDENCE: the class of the pool mapPool, which src/unk_02070a04.cpp makes with the name "elVisual2dMap" (pool
//   names are the pooled class's name, as "elVisual2dSprite" for Visual2dSprite); a layer element of type 3 drawn
//   as a 2D BG map by its tile map context. Was Unk_02047bfc.
struct Visual2dMap : Visual {
    typedef NameId<MapNames> H;

    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 wrapX;  // EVIDENCE: x edge mode: 0 none (clears past the edge), 1 wrap (wrapPosition/wrapRect), 2 clamp; 2 by the constructors. Was unk_24.
    s32 wrapY;  // EVIDENCE: as wrapX for y. Was unk_28.
    s32 unk_2C;
    s32 unk_30;
    u32 unk_34;
    H screenName;  // EVIDENCE: the MapScreenTable name the tile map context loads. Was unk_38.
    H charsName;  // EVIDENCE: the MapCharTable name it loads. Was unk_3C.
    H paletteName;  // EVIDENCE: the MapPaletteTable name it loads (setMapPalette). Was unk_40.
    Unk_02047bfc_V unk_44;
    Unk_02047bfc_V unk_4C;
    Unk_02047bfc_V unk_54;
    Unk_02047bfc_V unk_5C;
    s32 unk_64;
    s32 unk_68;
    u8 unk_6C;
    // bit fields are allocated from bit 0 up
    u8 unk_6D_0 : 1;
    u8 unk_6D_1 : 1;
    u8 unk_6D_2 : 1;
    u8 unk_6D_3 : 1;
    u8 unk_6D_4 : 1;
    u8 unk_6D_5 : 1;
    u8 unk_6D_6 : 1;
    u8 unk_6D_7 : 1;

    Visual2dMap();
    Visual2dMap(const H& h);
    virtual ~Visual2dMap();
    void func_02070a04(u8 a, u8 b);
    void func_02070a20(Unk_02047bfc_V* a, Unk_02047bfc_V* b);
    void func_02070a34(s32* a, s32* b, Unk_02047bfc_V* c, Unk_02047bfc_V* d);

    static void operator delete(void* p, size_t size) { func_0207a6e4(&mapPool, p, size, size); }
};

#endif
