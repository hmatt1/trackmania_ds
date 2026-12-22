// Visual2dTileMapContextAffine (src/graphics/visual2d_tile_map_context_affine.cpp): the affine 2D map context of a layer
// element of type 3 (0x80 bytes from the pool affineMapContextPool), and Visual2dMapView::getContext, which makes one.
// Reads graphics_manager.h's resource tables. Was declared twice: a light view in src/graphics/graphics_manager.h
// (which the .cpp renamed with a #define) and the whole class in the .cpp.
#ifndef VISUAL2D_TILE_MAP_CONTEXT_AFFINE_H
#define VISUAL2D_TILE_MAP_CONTEXT_AFFINE_H

#include "graphics_manager.h"
#include "visual_context.h"

struct CharArea;

// EVIDENCE: the class of the pool affineMapContextPool, named "dsVisual2dTileMapContextAffine" here; its BG is an
//   affine one (G2S_SetBG2Affine in drawAffineMap). Was Unk_02089b20.
struct Visual2dTileMapContextAffine : VisualContext {
    NameId<MapNames> mapName;  // EVIDENCE: a map name (its type, NameId<MapNames>; default-constructed, not written in this file), as Visual2dTileMapContext::mapName. Was unk_04.
    ResourceHandle<MapScreenTable> screenHandle;  // EVIDENCE: ResourceTable<MapScreenTable>::get. Was unk_08.
    ResourceHandle<MapCharTable> charHandle;  // EVIDENCE: ResourceTable<MapCharTable>::get. Was unk_0C, then charsHandle.
    ResourceHandle<MapPaletteTable> paletteHandle;  // EVIDENCE: ResourceTable<MapPaletteTable>::get. Was unk_10.
    MapScreen* screen;  // the screen  // EVIDENCE: the loaded screen. Was unk_14.
    MapCharacters* chars;  // the characters  // EVIDENCE: the loaded characters. Was unk_18.
    MapPalette* palette;  // the palette  // EVIDENCE: the loaded palette. Was unk_1C.
    // NOTE: set to 0xfffff / 0xffffe, as Visual2dTileMapContext::lastX/lastY are; not read in this file.
    s32 unk_20;
    s32 unk_24;
    s32 width;  // the screen's size in pixels  // EVIDENCE: 0x100, or the screen's width (attachAffineMapToBg). Was unk_28.
    s32 height;  // EVIDENCE: as width. Was unk_2C.
    s32 widthTiles;  // and in tiles  // EVIDENCE: width >> 3. Was unk_30.
    s32 heightTiles;  // EVIDENCE: height >> 3. Was unk_34.
    s32 subScreen;    // 0 main screen, 1 sub screen  // EVIDENCE: 0 for BG 0..3, 1 for 4..7. Was unk_38.
    u32 screenBase;    // the BG's screen base  // EVIDENCE: the BG control's screenBase. Was unk_3C.
    u32 charBase;    // and character base  // EVIDENCE: the BG control's charBase. Was unk_40.
    u8* vramScreen;    // the BG screen in VRAM  // EVIDENCE: BG VRAM + screenBase * 0x800. Was unk_44, then screenVram.
    void* vramChars;  // the BG characters in VRAM  // EVIDENCE: BG VRAM + charBase * 0x4000. Was unk_48, then charVram.
    u32* offsetReg;   // the BG offset register  // EVIDENCE: the BG's offset register. Was unk_4C.
    u8* placed;    // the screen as placed (0xff: empty)  // EVIDENCE: copied to vramScreen by drawAffineMap. Was unk_50.
    u32 placedSize;    // its size  // EVIDENCE: 0x400. Was unk_54.
    CharArea* charArea;  // EVIDENCE: the BG's character area (GraphicsManager::getCharArea in attachAffineMapToBg); charAreaAdd places characters in it. Was unk_58.
    u8 unk_5C[0x15];
    u8 dirty;    // the screen is to be copied  // EVIDENCE: drawAffineMap copies the screen and palette while set, then clears it. Was unk_71.
    u8 flipped;    // flipped  // EVIDENCE: the element's flipped. Was unk_72.
    u8 forSprites;    // made for a sprite  // EVIDENCE: the constructor's third argument (GraphicsManager::addSpriteToAffineLayer passes 1): no screen resource, an empty screen addSpriteToAffineMap fills. Was unk_73.
    s32 nextFreeChar;   // the next free character of the area  // EVIDENCE: starts at 1; the next character addSpriteToAffineMap uses. Was unk_74.
    u8* spriteChars;   // which character each sprite got (0xff: none)  // EVIDENCE: 0x100 bytes of 0xff when forSprites. Was unk_78.
    Visual2dMap* map;  // EVIDENCE: the layer element (Visual2dMap) it draws, the constructor's second argument. Was unk_7C, then element.

    Visual2dTileMapContextAffine(void* screenName, void* map_, int forSprites_);
    virtual ~Visual2dTileMapContextAffine();

    static void operator delete(void* p, size_t size) { poolFree(&affineMapContextPool, p, size, size); }
};

// EVIDENCE: makes (once) the element's Visual2dTileMapContextAffine (forSprites: 1), as
//   Visual2dSprite::getContext. Was getUnk0C.
inline Visual2dTileMapContextAffine* Visual2dMap::getContext() {
    Visual2dTileMapContextAffine* context_ = static_cast<Visual2dTileMapContextAffine*>(context);
    if (context_ == 0) {
        context_ = new (affineMapContextPool) Visual2dTileMapContextAffine(&screenName, this, 1);
        context = context_;
    }
    return context_;
}

#endif
