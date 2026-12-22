// The tables' objects of MapPaletteTable (tag MapNames): MapPalette, a palette loaded by name from
// "graphics/2dmaps/<region>/<name>.nclr" (or ".../common/<name>.nclr"), and the palette's data as NitroSystem's
// unpacked palette gives it. src/resources/map_palette.cpp has the functions. Included by src/graphics/graphics_manager.h, after
// src/resources/model_resource.h (FileResource).
#ifndef UNK_020711D4_H
#define UNK_020711D4_H

#include <nitro/types.h>

// NitroSystem's NNSG2dPaletteData, the part used: unk_0C is its colours (pRawData).
// EVIDENCE: a view of NitroSystem's NNSG2dPaletteData (pRawData at 0x0c). Was Unk_0204701c_Data.
struct PaletteDataView {
    u8 unk_00[0xc];
    u16* pRawData;  // Was unk_0C. EVIDENCE: NitroSystem's NNSG2dPaletteData's colours at 0x0c; copied by graphics manager and tile map contexts (graphics_manager.cpp:1710,2415,2422,2615-2616; palette_slots.cpp:62; map_palette.cpp:47).
};

// fileData the file, paletteData its palette data, compressInfo its compress info (both point into it), usedPalettes
// how many of the 16 palettes are used (the last ones whose 15 colours are all 0 do not count), unk_11 set once it is
// loaded.
// EVIDENCE: load reads "graphics/2dmaps/<region>/<name>.nclr" (NNS_G2dGetUnpackedPaletteData); MapPaletteTable's
//   object. Was Unk_020711d4.
struct MapPalette : FileResource<MapNames> {
    u8 unk_11;  // NOTE: set once the palette data is there; nothing reads it.
    u8* fileData;  // EVIDENCE: the .nclr file load reads (or loadFromMemory's data); freeFileData delete[]s it. Was unk_14.
    PaletteDataView* paletteData;  // EVIDENCE: NNS_G2dGetUnpackedPaletteData(fileData, &paletteData); its colours are what the tile map contexts and setPalette copy. Was unk_18.
    void* compressInfo;  // EVIDENCE: NNS_G2dGetUnpackedPaletteCompressInfo(fileData, &compressInfo). Was unk_1C.
    s32 usedPalettes;  // EVIDENCE: 16 less the trailing palettes whose 15 colours are all 0; setPalette copies usedPalettes << 5 bytes. Was unk_20.
    s32 paletteSlots[2][16];  // EVIDENCE: by screen and palette: the tile map context stores paletteSlotsAcquire's slot (-1 when released) and maps the entries' palettes through it (the graphics manager stores at [j][7]). Was unk_24.

    MapPalette();
    virtual ~MapPalette();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
    BOOL loadFromMemory(u32 data);
    inline BOOL func_init();
};

#endif
