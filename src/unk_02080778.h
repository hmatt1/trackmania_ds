// Visual2dTileMapContext (src/unk_0207eacc.cpp): the 2D map context of a layer element of type 3 (0xe0 bytes from the pool
// mapContextPool, named "dsVisual2dTileMapContext"). It holds the element's screen, characters and palette (the
// tables MapScreenTable, MapCharTable, MapPaletteTable), keeps a copy of the BG screen (unk_50) whose characters it
// places in a character area (unk_5C), and copies it to VRAM once a frame (func_0207ebf8, from the graphics
// manager's end of frame). Needs src/unk_02046e5c.h's table templates, src/unk_0207179c.h, src/unk_02071cc4.h and
// src/unk_020711d4.h.
#ifndef UNK_02080778_H
#define UNK_02080778_H

#include <nitro/types.h>

#include "unk_020dd5b8.h"
#include "unk_020578d4.h"

extern Unk_020fbef4 mapContextPool;

struct Visual2dMap;
struct Unk_02077d68;

// A rectangle of the map (fx32), and which edges it wraps over (unk_00: 1 left, 2 right, 4 top, 8 bottom).
struct Unk_02080778_R {
    u32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
};

// A point of the map (fx32).
struct Unk_02080778_P {
    s32 unk_00;
    s32 unk_04;

    Unk_02080778_P() {}
    Unk_02080778_P(const Unk_02080778_P& o) : unk_00(o.unk_00), unk_04(o.unk_04) {}
};

// EVIDENCE: the class of the pool mapContextPool, named "dsVisual2dTileMapContext" (src/unk_0207eacc.cpp); the
//   frame code makes it for a Visual2dMap that is not affine (as Visual2dTileMapContextAffine for one that is).
//   Was Unk_02080778.
struct Visual2dTileMapContext : Unk_020dd5b8 {
    NameId<MapNames> unk_04;
    ResourceHandle<MapScreenTable> unk_08;
    ResourceHandle<MapCharTable> unk_0C;
    ResourceHandle<MapPaletteTable> unk_10;
    MapScreen* unk_14;  // the screen
    MapCharacters* unk_18;  // the characters
    MapPalette* unk_1C;  // the palette
    s32 unk_20;            // the element's position when the screen was last copied
    s32 unk_24;
    s32 unk_28;  // the screen's size in pixels
    s32 unk_2C;
    s32 unk_30;  // and in tiles
    s32 unk_34;
    s32 unk_38;    // 0 main screen, 1 sub screen
    u32 unk_3C;    // the BG's screen base
    u32 unk_40;    // and character base
    u16* unk_44;   // the BG screen in VRAM
    void* unk_48;  // the BG characters in VRAM
    u32* unk_4C;   // the BG offset register
    u16* unk_50;   // the screen as placed (0xffff: empty)
    u32 unk_54;    // its size in u16
    u16* unk_58;   // the palette, when changed (func_0207fe4c)
    Unk_02077d68* unk_5C;
    u32 unk_60;  // the BG offset
    u32 unk_64;  // how many of unk_68 are used
    Unk_02080778_R unk_68[5];
    s32 unk_CC;  // the position in tiles
    s32 unk_D0;
    u8 unk_D4;
    u8 unk_D5;  // the screen is to be copied
    u8 unk_D6;  // the palette is to be copied
    u8 unk_D7;  // flipped
    u8 unk_D8;  // the BG uses an extended palette
    Visual2dMap* unk_DC;

    Visual2dTileMapContext(void* a, Visual2dMap* p);
    virtual ~Visual2dTileMapContext();

    static void operator delete(void* p, size_t size) { func_0207a6e4(&mapContextPool, p, size, size); }
};

#endif
