// The tables' objects of MapPaletteTable (tag MapNames): MapPalette, a palette loaded by name from
// "graphics/2dmaps/<region>/<name>.nclr" (or ".../common/<name>.nclr"), and the palette's data as NitroSystem's
// unpacked palette gives it. src/unk_02070d3c.cpp has the functions. Included by src/unk_02046e5c.h, after
// src/unk_02054d08.h (FileResource).
#ifndef UNK_020711D4_H
#define UNK_020711D4_H

#include <nitro/types.h>

// NitroSystem's NNSG2dPaletteData, the part used: unk_0C is its colours (pRawData).
struct Unk_0204701c_Data {
    u8 unk_00[0xc];
    u16* unk_0C;
};

// unk_14 the file, unk_18 its palette data, unk_1C its compress info (both point into it), unk_20 how many of the
// 16 palettes are used (the last ones whose 15 colours are all 0 do not count), unk_11 set once it is loaded.
// EVIDENCE: load reads "graphics/2dmaps/<region>/<name>.nclr" (NNS_G2dGetUnpackedPaletteData); MapPaletteTable's
//   object. Was Unk_020711d4.
struct MapPalette : FileResource<MapNames> {
    u8 unk_11;
    u8* unk_14;
    Unk_0204701c_Data* unk_18;
    void* unk_1C;
    s32 unk_20;
    s32 unk_24[2][16];  // by screen and palette (the graphics manager stores at [j][7])

    MapPalette();
    virtual ~MapPalette();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name);
    virtual void freeFileData();
    BOOL loadFromMemory(u32 data);
    inline BOOL func_init();
};

#endif
