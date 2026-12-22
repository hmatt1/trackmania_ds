// Visual2dTileMapContext (src/graphics/visual2d_tile_map_context.cpp): the 2D map context of a layer element of type 3 (0xe0 bytes from the pool
// mapContextPool, named "dsVisual2dTileMapContext"). It holds the element's screen, characters and palette (the
// tables MapScreenTable, MapCharTable, MapPaletteTable), keeps a copy of the BG screen (placed) whose characters it
// places in a character area (charArea), and copies it to VRAM once a frame (flushTileMap, from the graphics
// manager's end of frame). Needs src/graphics/graphics_manager.h's table templates, src/resources/map_screen.h, src/resources/map_characters.h and
// src/resources/map_palette.h.
#ifndef UNK_02080778_H
#define UNK_02080778_H

#include <nitro/types.h>

#include "visual_context.h"
#include "visual.h"

extern ObjectPool mapContextPool;

struct Visual2dMap;
struct CharArea;

// A rectangle of the map (fx32), and which edges it wraps over (edges: 1 left, 2 right, 4 top, 8 bottom).
// EVIDENCE: the rectangles getUpdateRects / splitRect make (the map, the view and its parts past the map's edges)
//   and wrapRectOrOffMap moves to the map's other side by the edge flags. Was Unk_02080778_R.
struct MapRect {
    u32 edges;  // EVIDENCE: the map edges it is past (splitRect: 1 left, 2 right, 4 top, 8 bottom; wrapRectOrOffMap tests them). Was unk_00.
    s32 left;  // EVIDENCE: splitRect / wrapRectOrOffMap: the x the rectangle starts at (right - left its width). Was unk_04.
    s32 top;  // EVIDENCE: the y it starts at (bottom - top its height). Was unk_08.
    s32 right;  // EVIDENCE: left + 0x108000 for the view (getUpdateRects); the map's width for the map. Was unk_0C.
    s32 bottom;  // EVIDENCE: top + 0xc8000 for the view; the map's height for the map. Was unk_10.
};

// A point of the map (fx32).
// EVIDENCE: the element's position (Visual2dMap posX, posY read as one) wrapPosition wraps. Was Unk_02080778_P.
struct MapPoint {
    s32 x;  // EVIDENCE: Visual2dMap::posX's copy (wrapped by the map's width). Was unk_00.
    s32 y;  // EVIDENCE: posY's copy. Was unk_04.

    MapPoint() {}
    MapPoint(const MapPoint& other) : x(other.x), y(other.y) {}
};

// EVIDENCE: the class of the pool mapContextPool, named "dsVisual2dTileMapContext" (src/graphics/visual2d_tile_map_context.cpp); the
//   frame code makes it for a Visual2dMap that is not affine (as Visual2dTileMapContextAffine for one that is).
//   Was Unk_02080778.
struct Visual2dTileMapContext : VisualContext {
    NameId<MapNames> mapName;  // EVIDENCE: a map name (its type, NameId<MapNames>; default-constructed, not written by the class's code), as Visual2dTileMapContextAffine::mapName. Was unk_04.
    ResourceHandle<MapScreenTable> screenHandle;  // EVIDENCE: MapScreenTable get of the map's screen name (the constructor). Was unk_08.
    ResourceHandle<MapCharTable> charHandle;  // EVIDENCE: MapCharTable get of its character name. Was unk_0C.
    ResourceHandle<MapPaletteTable> paletteHandle;  // EVIDENCE: MapPaletteTable get of its palette name. Was unk_10.
    MapScreen* screen;  // EVIDENCE: the screen (screenHandle's object). Was unk_14.
    MapCharacters* chars;  // EVIDENCE: the characters (charHandle's object). Was unk_18.
    MapPalette* palette;  // EVIDENCE: the palette (paletteHandle's object). Was unk_1C.
    s32 lastX;  // EVIDENCE: the element's position when the screen was last copied (flushTileMap); updateTileMap compares. Was unk_20.
    s32 lastY;  // EVIDENCE: as lastX. Was unk_24.
    s32 width;  // EVIDENCE: the screen's width in pixels (initTileMap). Was unk_28.
    s32 height;  // EVIDENCE: its height in pixels. Was unk_2C.
    s32 widthTiles;  // EVIDENCE: width / 8. Was unk_30.
    s32 heightTiles;  // EVIDENCE: height / 8. Was unk_34.
    s32 subScreen;  // EVIDENCE: 0 for BG 0..3 (main), 1 for 4..7 (sub) (initTileMap); the palettes' index. Was unk_38.
    u32 screenBase;  // EVIDENCE: the BG control's screen base (initTileMap). Was unk_3C.
    u32 charBase;  // EVIDENCE: the BG control's character base. Was unk_40.
    u16* vramScreen;  // EVIDENCE: the BG screen in VRAM (screenBase * 0x800). Was unk_44.
    void* vramChars;  // EVIDENCE: the BG characters in VRAM (charBase * 0x4000). Was unk_48.
    u32* offsetReg;  // EVIDENCE: the BG offset register (REG_BGxOFS); cleared by the destructor. Was unk_4C.
    u16* placed;  // EVIDENCE: the screen as placed, copied to vramScreen (0xffff: empty). Was unk_50.
    u32 placedSize;  // EVIDENCE: placed's size in u16. Was unk_54.
    u16* changedPalette;  // EVIDENCE: the palette's copy setTileMapColor changes; flushTileMap loads it instead. Was unk_58.
    CharArea* charArea;  // EVIDENCE: the BG's character area (GraphicsManager::getCharArea); placeTiles allocates in it. Was unk_5C.
    u32 bgOffset;  // EVIDENCE: the BG offset flushTileMap writes to offsetReg. Was unk_60.
    u32 rectCount;  // EVIDENCE: how many of rects are used (getUpdateRects' count). Was unk_64.
    MapRect rects[5];  // EVIDENCE: [0] the map, [1..] the view's rectangles split at its edges (getUpdateRects, splitRect). Was unk_68.
    s32 tileX;  // EVIDENCE: the position in tiles the rectangles are relative to. Was unk_CC.
    s32 tileY;  // EVIDENCE: as tileX. Was unk_D0.
    u8 offMap;  // EVIDENCE: updateTileMap sets it when the view (rects[1]) does not overlap the map (rects[0]); flushTileMap then releases the rectangles' tiles instead of placing them. Was unk_D4.
    u8 screenDirty;  // EVIDENCE: set by updateTileMap; flushTileMap redoes the screen when set. Was unk_D5.
    u8 paletteDirty;  // EVIDENCE: flushTileMap loads the palette when set (showTileMap, setTileMapColor). Was unk_D6.
    u8 flipped;  // EVIDENCE: placeTiles mirrors the columns and flips each tile (0x400) when set (the map's flipped). Was unk_D7.
    u8 extendedPalette;  // EVIDENCE: BG2/3 of an extended-BG screen: the palette goes to the BG extended palette (GX_LoadBGExtPltt). Was unk_D8.
    Visual2dMap* map;  // EVIDENCE: the Visual2dMap it draws (the constructor's p). Was unk_DC.

    Visual2dTileMapContext(void* unused, Visual2dMap* map_);
    virtual ~Visual2dTileMapContext();

    static void operator delete(void* p, size_t size) { poolFree(&mapContextPool, p, size, size); }
};

#endif
