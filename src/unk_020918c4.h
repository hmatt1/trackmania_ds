// Visual2dTileMapContextExtended (src/unk_020912f8.cpp): what the graphics manager makes from the pool extendedMapContextPool
// ("dsVisual2dTileMapContextExtended", 0x30 bytes) for BG 2 of each screen (GraphicsManager::unk_904). It keeps a
// bitmap of 256x192 pixels, one byte each, as 8x8 tiles of 64 bytes in 32 columns (unk_20), a screen that shows the
// tiles in order (unk_1C) and an extended palette (unk_24), and copies what changed to VRAM once a frame
// (bitmapBgFlush). Sprites' cells are drawn into it (bitmapBgDrawSprite).
// src/unk_02046e5c.h has a light view of the class (what the graphics manager uses).
#ifndef UNK_020918C4_H
#define UNK_020918C4_H

#include <nitro/types.h>

#include "unk_020578d4.h"

extern Unk_020fbef4 extendedMapContextPool;

// EVIDENCE: the class of the pool extendedMapContextPool, named "dsVisual2dTileMapContextExtended"
//   (src/unk_020912f8.cpp). Was Unk_020918c4.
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

    static void operator delete(void* p, size_t size) { func_0207a6e4(&extendedMapContextPool, p, size, size); }
};

#endif
