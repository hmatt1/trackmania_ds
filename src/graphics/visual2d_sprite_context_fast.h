// Visual2dSpriteContextFast (src/graphics/visual2d_sprite_context_fast.cpp): what Visual2dSprite::getContext makes for a
// 2D sprite, and getContext itself. Reads graphics_manager.h's resource tables (ResourceHandle, the sprite tables,
// spriteContextPool). Was declared twice: a light view in src/graphics/graphics_manager.h and the whole class in the .cpp.
#ifndef VISUAL2D_SPRITE_CONTEXT_FAST_H
#define VISUAL2D_SPRITE_CONTEXT_FAST_H

#include "graphics_manager.h"
#include "visual_context.h"

// The loaded resources and NitroSystem G2D data, by pointer only (their parts are in src/graphics/visual2d_sprite_context_fast.cpp).
struct SpriteCellBankView;
struct SpriteCharactersView;
struct NNSG2dCellAnimation;
struct NNSG2dCellData;
struct NNSG2dCellDataWithBR;

// EVIDENCE: the class of the pool spriteContextPool, named "dsVisual2dSpriteContextFast" here; what
//   Visual2dSprite::getContext makes: it loads the sprite's "animation", "cells", "char" and "palette" resources and
//   writes its OAM entries (drawSprite). Was Unk_02084368.
struct Visual2dSpriteContextFast : VisualContext {
    typedef Resource<SpriteNames> Obj;

    ResourceHandle<SpriteAnimTable> animationHandle;  // "animation"  // EVIDENCE: ResourceTable<SpriteAnimTable>::get of animationName. Was unk_04.
    ResourceHandle<SpriteCellTable> cellsHandle;  // "cells"  // EVIDENCE: ResourceTable<SpriteCellTable>::get of cellsName. Was unk_08.
    ResourceHandle<SpriteCharTable> charsHandle;  // "char"  // EVIDENCE: ResourceTable<SpriteCharTable>::get of charsName. Was unk_0C.
    ResourceHandle<SpritePaletteTable> paletteHandle;  // "palette"  // EVIDENCE: ResourceTable<SpritePaletteTable>::get of paletteName. Was unk_10.
    Obj* animation;  // EVIDENCE: the loaded animation bank (loadAnimation). Was unk_14.
    SpriteCellBankView* cells;  // EVIDENCE: the loaded cell bank (loadCells; NNS_G2dGetCellDataByIdx's bank). Was unk_18.
    SpriteCharactersView* chars;  // EVIDENCE: the loaded characters (loadChars; the DMA source). Was unk_1C.
    Obj* palette;  // EVIDENCE: the loaded palette (loadPalette; copied to the OBJ palette). Was unk_20.
    ObjVramAllocator* objVram;  // EVIDENCE: graphicsManager's getObjVram(screen) (allocVram); objVramAlloc / objVramFree on it. Was unk_24.
    PaletteSlots* objPalette;  // EVIDENCE: getObjPalette(screen); loadPalette takes all its slots and copies the palette into it. Was unk_28.
    NNSG2dCellAnimation* cellAnimation;  // EVIDENCE: NNS_G2dInitCellAnimation's object (drawAnimation). Was unk_2C.
    s32 lastX;  // EVIDENCE: the sprite's x when last drawn; drawSprite reuses the OAM entries while unchanged. Was unk_30.
    s32 lastY;  // EVIDENCE: as lastX. Was unk_34.
    u32 vramOffset;  // EVIDENCE: the OBJ VRAM byte offset allocVram got (-1: none; freeVram gives it back). Was unk_38.
    u16 firstOam;  // EVIDENCE: the first OAM entry written this frame. Was unk_3C.
    u16 oamCount;  // EVIDENCE: the number of OAM entries written. Was unk_3E.
    u16 shownCell;  // EVIDENCE: the cell whose characters are in VRAM (drawCell compares the sprite's cell). Was unk_40.
    u16 shownSequence;  // EVIDENCE: the sequence drawAnimation set up last. Was unk_42.
    u16 transferredCell;  // EVIDENCE: the animation element whose characters were last queued. Was unk_44.
    u16 vramTiles;  // EVIDENCE: the size allocVram allocated, in tiles. Was unk_46.
    u8 screen;  // EVIDENCE: the sprite's screen (0 main, 1 sub) copied by allocVram. Was unk_48.
    u8 lastPaletteOffset : 8;  // EVIDENCE: the paletteOffset when last drawn (as lastX). Was unk_49.
    u8 lastFlip : 8;  // EVIDENCE: the flip when last drawn (as lastX). Was unk_4A.
    u8 paletteLoaded : 1;  // EVIDENCE: this context copied the screen's OBJ palette (the destructor clears the screen's flag). Was unk_4B_0.
    Visual2dSprite* sprite;  // EVIDENCE: the Visual2dSprite it draws (the constructor's second argument). Was unk_4C.

    Visual2dSpriteContextFast(void* cellsName, void* sprite_);
    virtual ~Visual2dSpriteContextFast();
    void drawSprite();
    void drawCell();
    void drawAnimation();
    NNSG2dCellDataWithBR* getCell();
    void getCellChars(u8** chr, u32* size_);
    void stampCell(const fx32* position, u16* screen_, u8* chars_);
    BOOL isOffScreen(const NNSG2dCellData* cell);
    void freeVram();
    void allocVram(u32 vramTiles_);
    void loadAnimation();
    void loadCells();
    void loadChars();
    void loadPalette();
    void reportMissing(const char* prefix);

    static void operator delete(void* p, size_t size) { poolFree(&spriteContextPool, p, size, size); }
};

inline Visual2dSpriteContextFast* Visual2dSprite::getContext() {
    Visual2dSpriteContextFast* context_ = (Visual2dSpriteContextFast*)context;  // the base's context holds what the graphics manager made
    if (context_ == 0) {
        context_ = new (spriteContextPool) Visual2dSpriteContextFast(&cellsName, this);
        context = (VisualContext*)context_;
    }
    return context_;
}

#endif
