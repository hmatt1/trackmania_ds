// Visual2dTileMapContextExtended (src/graphics/visual2d_tile_map_context_extended.cpp): what the graphics manager makes from the pool extendedMapContextPool
// ("dsVisual2dTileMapContextExtended", 0x30 bytes) for BG 2 of each screen (GraphicsManager::bitmapBgs). It keeps a
// bitmap of 256x192 pixels, one byte each, as 8x8 tiles of 64 bytes in 32 columns (bitmap), a screen that shows the
// tiles in order (screen) and an extended palette (palette), and copies what changed to VRAM once a frame
// (bitmapBgFlush). Sprites' cells are drawn into it (bitmapBgDrawSprite).
// src/graphics/graphics_manager.h has a light view of the class (what the graphics manager uses).
#ifndef UNK_020918C4_H
#define UNK_020918C4_H

#include <nitro/types.h>

#include "visual.h"

extern ObjectPool extendedMapContextPool;

// EVIDENCE: the class of the pool extendedMapContextPool, named "dsVisual2dTileMapContextExtended"
//   (src/graphics/visual2d_tile_map_context_extended.cpp). Was Unk_020918c4.
struct Visual2dTileMapContextExtended {
    s32 subScreen;     // EVIDENCE: 0 main screen, 1 sub screen. Was unk_04.
    u32 screenBase;     // EVIDENCE: the BG's screen base. Was unk_08.
    u32 charBase;     // EVIDENCE: and character base. Was unk_0C.
    u16* screenVram;    // EVIDENCE: the BG screen in VRAM. Was unk_10.
    void* charVram;   // EVIDENCE: the BG characters in VRAM. Was unk_14.
    u32* scrollReg;    // EVIDENCE: the BG offset register. Was unk_18.
    u16* screen;    // EVIDENCE: the screen (0x300 entries). Was unk_1C.
    u8* bitmap;     // EVIDENCE: the bitmap's characters (0xc000 bytes). Was unk_20.
    u16* palette;    // EVIDENCE: the palette (0x100 colours). Was unk_24.
    u8 screenDirty;      // EVIDENCE: the screen is to be copied. Was unk_28.
    u8 bitmapDirty;      // EVIDENCE: the characters are to be copied. Was unk_29.
    u8 paletteDirty;      // EVIDENCE: the palette is to be copied. Was unk_2A.
    u8 show;      // EVIDENCE: the BG is to be shown. Was unk_2B.
    u8 hide;      // EVIDENCE: and hidden. Was unk_2C.

    Visual2dTileMapContextExtended(int bg);
    virtual ~Visual2dTileMapContextExtended();

    static void operator delete(void* p, size_t size) { poolFree(&extendedMapContextPool, p, size, size); }
};

#endif
