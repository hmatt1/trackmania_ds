// The tables' objects of MapScreenTable (tag MapNames): MapScreen, a screen loaded by name from
// "graphics/2dmaps/<region>/<name>.nsc" (or ".../common/<name>.nsc"), or made empty (func_020714c8: the graphics
// manager's). src/resources/map_screen.cpp has the functions. Included by src/graphics/graphics_manager.h, after src/resources/map_palette.h.
#ifndef UNK_0207179C_H
#define UNK_0207179C_H

#include <nitro/types.h>

// What the screen is: byteSize its size in bytes, width/height in pixels, wordEntries 1 when its entries are words
// ("ESCR"), unk_18 0x3ff, entries its entries.
// EVIDENCE: MapScreen::screenData's type (what load reads from the "SCRN"/"ESCR" block). Was Unk_0207179c_18.
struct MapScreenData {
    u32 byteSize;  // EVIDENCE: width * height in tiles * 2 (SCRN), * 4 (ESCR); createBlank's size. Was unk_00.
    s32 width;  // EVIDENCE: the width in tiles << 3; the tile map contexts take it as their width. Was unk_04.
    s32 height;  // EVIDENCE: as width for the height. Was unk_08.
    u32 wordEntries;  // EVIDENCE: 1 for the "ESCR" block (4-byte entries), 0 for "SCRN"; the tile map context doubles its placed size then. Was unk_0C.
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    void* entries;  // EVIDENCE: the block's entries (or createBlank's cleared buffer); placeTiles reads them. Was unk_1C.
};

// EVIDENCE: load reads "graphics/2dmaps/<region>/<name>.nsc" (its "SCRN"/"ESCR" block); MapScreenTable's object.
//   Was Unk_0207179c.
struct MapScreen : FileResource<MapNames> {
    u8 unk_11;  // NOTE: set by load/createBlank and by the tile map contexts when they (re)place it; nothing reads it.
    u8* fileData;  // EVIDENCE: the .nsc file load reads (or createBlank's buffer); freeFileData delete[]s it. Was unk_14.
    MapScreenData screenData;  // EVIDENCE: what load reads from the "SCRN"/"ESCR" block (size, width, height, entries); the tile map contexts read it. Was unk_18.

    MapScreen();
    virtual ~MapScreen();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();
    BOOL createBlank(int w, int h);
};

#endif
