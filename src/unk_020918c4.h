// Visual2dTileMapContextExtended (src/unk_020912f8.cpp): what the graphics manager makes from the pool extendedMapContextPool
// ("dsVisual2dTileMapContextExtended", 0x30 bytes) for BG 2 of each screen (GraphicsManager::unk_904). It keeps a
// bitmap of 256x192 pixels, one byte each, as 8x8 tiles of 64 bytes in 32 columns (unk_20), a screen that shows the
// tiles in order (unk_1C) and an extended palette (unk_24), and copies what changed to VRAM once a frame
// (func_02091624). Sprites' cells are drawn into it (func_020913ac).
// src/unk_02046e5c.h has a light view of the class (what the graphics manager uses).
#ifndef UNK_020918C4_H
#define UNK_020918C4_H

#include <nitro/types.h>

#include "unk_020578d4.h"

extern Unk_020fbef4 extendedMapContextPool;

// EVIDENCE: the class of the pool extendedMapContextPool, named "dsVisual2dTileMapContextExtended"
//   (src/unk_020912f8.cpp). Was Unk_020918c4.
struct Visual2dTileMapContextExtended {
    s32 unk_04;     // 0 main screen, 1 sub screen
    u32 unk_08;     // the BG's screen base
    u32 unk_0C;     // and character base
    u16* unk_10;    // the BG screen in VRAM
    void* unk_14;   // the BG characters in VRAM
    u32* unk_18;    // the BG offset register
    u16* unk_1C;    // the screen (0x300 entries)
    u8* unk_20;     // the bitmap's characters (0xc000 bytes)
    u16* unk_24;    // the palette (0x100 colours)
    u8 unk_28;      // the screen is to be copied
    u8 unk_29;      // the characters are to be copied
    u8 unk_2A;      // the palette is to be copied
    u8 unk_2B;      // the BG is to be shown
    u8 unk_2C;      // and hidden

    Visual2dTileMapContextExtended(int bg);
    virtual ~Visual2dTileMapContextExtended();

    static void operator delete(void* p, size_t size) { func_0207a6e4(&extendedMapContextPool, p, size, size); }
};

#endif
