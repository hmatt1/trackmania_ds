// 0x02081fd0..0x020850e0 (.text, ARM), ITCM 0x01ffd97c..0x01ffe64c, .init 0x020d3e54, .data 0x020e0e84,
// .bss 0x020fc41c..0x020fcc60, DTCM 0x027e0284..0x027e0310 and 0x027e08a8..0x027e08d0: the pool
// "dsVisual2dSpriteContextFast" (spriteContextPool) and its class Visual2dSpriteContextFast, what Visual2dSprite::getContext makes for a
// layer element of type 2 (docs/2026-12-05_object_02081fd0_notes.md).
// Linked; all 51 functions match from C.
#include <nitro.h>
#include <string.h>

#include <vector>
#include <list>

#include "ref_counted.h"
#include "name_table.h"

#include <nitro/code32.h>

// REVISIT: the light Visual2dSpriteContextFast of src/graphics/graphics_manager.h and this file's whole class are two declarations of one class;
// the guard hides the light one here. The class belongs in a header of its own.
#define UNK_02084368_FULL
#include "graphics_manager.h"
#include "resource_table_impl.h"
#include "visual_context.h"

extern "C" {
extern GraphicsManager* graphicsManagerObject;
extern u32 subObjPaletteState;
extern u32 mainObjPaletteState;
}

// The tables' objects, as far as this file reads them (their classes are in src/resources/sprite_anim_bank.cpp,
// src/resources/sprite_cell_bank.cpp, src/resources/sprite_characters.cpp and src/resources/sprite_palette.cpp).
struct NNSG2dCellData;
struct NNSG2dCellDataWithBR;
struct NNSG2dCellVramTransferData {
    u32 srcDataOffset;
    u32 szByte;
};
struct NNSG2dVramTransferData {
    u32 szByteMax;
    NNSG2dCellVramTransferData* pCellTransferDataArray;
};
struct NNSG2dCellDataBank {
    u16 numCells;
    u16 cellBankAttr;
    NNSG2dCellDataWithBR* pCellDataArrayHead;
    u32 mappingMode;
    NNSG2dVramTransferData* pVramTransferData;
};
static inline const NNSG2dCellVramTransferData* NNSi_G2dGetCellVramTransferData(const NNSG2dCellDataBank* pCellBank,
                                                                                u16 cellIdx) {
    const NNSG2dVramTransferData* pTransferData = pCellBank->pVramTransferData;
    return &pTransferData->pCellTransferDataArray[cellIdx];
}
struct NNSG2dCharacterData {
    u8 unk_00[0x14];
    u8* pRawData;
};
extern "C" const NNSG2dCellData* NNS_G2dGetCellDataByIdx(const NNSG2dCellDataBank* pCellData, u16 idx);

// REVISIT: local views of the cells and char objects (classes of src/resources/sprite_cell_bank.cpp and src/resources/sprite_characters.cpp);
// they should come from those files' headers.
// EVIDENCE: a view of SpriteCellBank (src/resources/sprite_cell_bank.cpp). Was Unk_02084368_Cells.
struct SpriteCellBankView {
    u8 unk_00[0x14];
    u32 transferTiles;  // See src/resources/sprite_cell_bank.cpp (SpriteCellBank). Was unk_14.
    NNSG2dCellDataBank* cellBank;  // See src/resources/sprite_cell_bank.cpp (SpriteCellBank). Was unk_18.
};
// EVIDENCE: a view of SpriteCharacters (src/resources/sprite_characters.cpp). Was Unk_02084368_Char.
struct SpriteCharactersView {
    u8 unk_00[0x14];
    NNSG2dCharacterData* characterData;  // See src/resources/sprite_characters.cpp (SpriteCharacters). Was unk_14.
};
struct NNSG2dPaletteData {
    u32 fmt;
    BOOL bExtendedPlt;
    u32 szByte;
    u8* pRawData;
};
// EVIDENCE: a view of SpritePalette (src/resources/sprite_palette.cpp). Was Unk_02084368_Pal.
struct SpritePaletteDataView {
    u8 unk_00[0x14];
    NNSG2dPaletteData* paletteData;  // See src/resources/sprite_palette.cpp (SpritePalette). Was unk_14.
};
// NitroSystem G2D's animations (nnsys/g2d/fmt/g2d_Anim_data.h, g2d_Animation.h, g2d_CellAnimation.h), the parts
// used here.
struct NNSG2dAnimSequence {
    u16 numFrames;
};
struct NNSG2dAnimBankData {
    u16 numSequences;
};
struct NNSG2dAnimController {
    u8 unk_00[0x1c];
    const NNSG2dAnimSequence* pAnimSequence;
    u8 unk_20[0x10];
};
struct NNSG2dCellAnimation {
    NNSG2dAnimController animCtrl;
    const NNSG2dCellData* pCurrentCell;
    const NNSG2dCellDataBank* pCellDataBank;
    u32 cellTransferStateHandle;
    u8 srtCtrl[0x1c];
};
extern "C" {
const NNSG2dAnimSequence* NNS_G2dGetAnimSequenceByIdx(const NNSG2dAnimBankData* pAnimBank, u16 idx);
void* NNS_G2dGetAnimCtrlCurrentElement(NNSG2dAnimController* pAnimCtrl);
void NNS_G2dInitCellAnimation(NNSG2dCellAnimation* pCellAnim, const NNSG2dAnimSequence* pAnimSeq,
                              const NNSG2dCellDataBank* pCellDataBank);
void NNS_G2dTickCellAnimation(NNSG2dCellAnimation* pCellAnim, fx32 frames);
void NNS_G2dSetCellAnimationCurrentFrame(NNSG2dCellAnimation* pCellAnim, u16 frameIndex);
}
static inline BOOL NNS_G2dCellDataBankHasVramTransferData(const NNSG2dCellDataBank* pCellBank) {
    return (BOOL)(pCellBank->pVramTransferData != NULL);
}
// EVIDENCE: a view of SpriteAnimBank (src/resources/sprite_anim_bank.cpp). Was Unk_02084368_Anim.
struct SpriteAnimBankView {
    u8 unk_00[0x14];
    NNSG2dAnimBankData* animBank;  // See src/resources/sprite_anim_bank.cpp (SpriteAnimBank). Was unk_14.
};

// NitroSystem G2D's cell data (nnsys/g2d/fmt/g2d_Cell_data.h; that include path is not in the build), the parts
// used here.
struct NNSG2dCellData {
    u16 numOAMAttrs;
    u16 cellAttr;
    void* pOamAttrArray;
};
struct NNSG2dCellBoundingRectS16 {
    s16 maxX;
    s16 maxY;
    s16 minX;
    s16 minY;
};
struct NNSG2dCellDataWithBR {
    NNSG2dCellData cellData;
    NNSG2dCellBoundingRectS16 boundingRect;
};
static inline BOOL NNS_G2dCellHasBR(const NNSG2dCellData* pCell) { return (BOOL)((pCell->cellAttr >> 11) & 0x1); }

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

// EVIDENCE: the pool of Visual2dSpriteContextFast, named "dsVisual2dSpriteContextFast". Was data_020fc428.
ObjectPool spriteContextPool(0x118, "dsVisual2dSpriteContextFast");

// EVIDENCE: one queued copy of vramTransfers: flushOam DMAs size bytes from src to dst (MI_DmaCopy16Async) after
//   loading the OAM; func_push queues a cell's characters. Was Unk_027e08b8_E.
struct VramTransfer {
    void* src;  // EVIDENCE: DC_FlushRange'd and the DMA's source. Was unk_00.
    void* dst;  // EVIDENCE: the DMA's destination (the OBJ VRAM address). Was unk_04.
    u32 size;  // EVIDENCE: the DMA's byte count. Was unk_08.
    // A user default constructor (no copy constructor): the ROM's vector copies fill with fill_n (trivial copy) and
    // move element by element with a null-checked placement new.
    VramTransfer() {}
};

extern "C" {
extern u32 oamCountSub;
extern u32 oamCountMain;
extern s16 objWidths[16];
extern s16 objHeights[16];
extern u32 affineCountSub;
extern u32 affineCountMain;
extern u32 objCharShift[2];
}

#include <nitro/dtcm_begin.h>
// REVISIT: the order of these definitions is a searched one. Items of one size come out in an order that depends on
// the order and number of the definitions, not simply the source's. With this one .dtcm is 0x027e0284, 0x027e0288, the
// two tables, and .dtcm.bss is 0x027e08a8, 0x027e08ac, 0x027e08b0, the vector and then its destructor record, as in
// the ROM. What the original's order was is not known.
// EVIDENCE: by OBJ shape and size: 8,16,32,64 / 8,8,16,32 / 16,32,32,64, the GX OBJ heights; read with (attr1 >> 14)
//   | ((attr0 & 0xc000) >> 12). Was data_027e02ac.
s16 objHeights[16] = {8, 16, 32, 64, 8, 8, 16, 32, 16, 32, 32, 64, 0, 0, 0, 0};
// EVIDENCE: the GX OBJ widths by shape and size (8,16,32,64 / 16,32,32,64 / 8,8,16,32). Was data_027e028c.
s16 objWidths[16] = {8, 16, 32, 64, 16, 32, 32, 64, 8, 8, 16, 32, 0, 0, 0, 0};
// EVIDENCE: the next free entry of oamBufferSub this frame (beginOamFrame resets it). Was data_027e0284.
u32 oamCountSub = (u32)-1;
// EVIDENCE: the next free entry of oamBufferMain this frame. Was data_027e0288.
u32 oamCountMain = (u32)-1;
// EVIDENCE: the next free OBJ affine parameter of the main screen (drawCell's G2_SetOBJAffine). Was data_027e08ac.
u32 affineCountMain;
// EVIDENCE: the queued (source, destination, size) copies flushOam DMAs to VRAM after loading the OAM. Was
//   data_027e08b8.
std::vector<VramTransfer> vramTransfers;
// EVIDENCE: as affineCountMain, sub screen. Was data_027e08a8.
u32 affineCountSub;
// EVIDENCE: per screen, the shift between OAM character names and 32-byte tiles (VRAM offset = index * (32 <<
//   shift)). Was data_027e08b0.
u32 objCharShift[2];
#include <nitro/dtcm_end.h>

static void dmaCallback(void* arg);

// REVISIT: an inline only so that the frame count's stack slot comes after the declared locals' (a value an inline
// returns is slotted after them), as in the ROM's 0x020824a4; what the original called here is not known.
static inline u16 func_numFrames(const NNSG2dCellAnimation* anim) { return anim->animCtrl.pAnimSequence->numFrames; }

static inline void func_push(void* src, void* dst, u32 size) {
    VramTransfer transfer;
    transfer.dst = dst;
    transfer.src = src;
    transfer.size = size;
    vramTransfers.push_back(transfer);
}

// The OBJ VRAM address of a tile offset, main or sub screen (drawAnimation's DMA destination).
// REVISIT: a searched shape. The ROM selects the base into the register the sum ends in and loads the offset into
// another; that comes only from an inline function that adds the base to its offset parameter in place. Written in
// the call (`unk_38 + (unk_48 != 0 ? ... : ...)`), through a local, or with `return (void*)(offset + base)` the two
// registers are swapped or the base goes to r5. What the original called here is not known.
static inline void* func_objVramAddr(u8 sub, u32 offset) {
    offset += sub != 0 ? HW_DB_OBJ_VRAM : HW_OBJ_VRAM;
    return (void*)offset;
}

// EVIDENCE: the sub screen's 128 OAM entries (GXS_LoadOAM in flushOam). Was data_020fc460.
GXOamAttr oamBufferSub[128] ATTRIBUTE_ALIGN(32);
// EVIDENCE: the main screen's 128 OAM entries (GX_LoadOAM in flushOam). Was data_020fc860.
GXOamAttr oamBufferMain[128] ATTRIBUTE_ALIGN(32);

// The .text functions, highest address first: the compiler writes them out in reverse order.
// EVIDENCE: returns the first queued VRAM copy of vramTransfers (zeros when empty). Was func_02084470.
extern "C" void getFirstVramTransfer(void** src, void** dst, u32* size) {
    if (!vramTransfers.empty()) {
        VramTransfer& vramTransfer = vramTransfers[0];
        *src = vramTransfer.src;
        *dst = vramTransfer.dst;
        *size = vramTransfer.size;
    } else {
        *size = 0;
        *dst = (void*)*size;
        *src = *dst;
    }
}

Visual2dSpriteContextFast::Visual2dSpriteContextFast(void* cellsName, void* sprite_)
    : animation(0), cells(0), chars(0), palette(0), cellAnimation(0), lastX(-1), lastY(-1), vramOffset(-1), firstOam(0xffff),
      oamCount(0xffff), shownCell(0xffff), shownSequence(0xffff), transferredCell(0xffff), vramTiles(0), lastPaletteOffset(0xff), lastFlip(0xff), paletteLoaded(0),
      sprite((Visual2dSprite*)sprite_) {
    loadPalette();
    loadChars();
    loadCells();
    if (sprite->animated) {
        loadAnimation();
    }
    if (sprite->hasCells && cells != 0) {
        sprite->cellCount = cells->cellBank->numCells;
    }
}

Visual2dSpriteContextFast::~Visual2dSpriteContextFast() {
    ::operator delete(cellAnimation);
    freeVram();
    if (paletteLoaded && screen != 0 && subObjPaletteState == 1) {
        subObjPaletteState = 0;
    } else if (paletteLoaded && mainObjPaletteState == 1) {
        mainObjPaletteState = 0;
    }
}

// REVISIT: the ROM's function only walks the four flags and calls c_str for the first one set; the result
// is unused. The OS_Printf lines (format guessed, nothing in the ROM shows it) stand for debug output the FINALROM
// build strips: without such code-free statements the function is inlined into its four callers.
// EVIDENCE: called with "animation", "cells", "char" or "palette" when that resource is off or not loaded; only reads
//   the sprite's names (debug output stripped). Was func_02083d10.
void Visual2dSpriteContextFast::reportMissing(const char* prefix) {
    Visual2dSprite* sprite_ = sprite;
    if (sprite_ == 0) {
        return;
    }
    if (sprite_->hasCells) {
        const char* name = sprite_->cellsName.c_str();
        OS_Printf("%s %s\n", prefix, name);
        return;
    }
    if (sprite_->hasChars) {
        const char* name = sprite_->charsName.c_str();
        OS_Printf("%s %s\n", prefix, name);
        return;
    }
    if (sprite_->hasAnimation) {
        const char* name = sprite_->animationName.c_str();
        OS_Printf("%s %s\n", prefix, name);
        return;
    }
    if (sprite_->hasPalette) {
        const char* name = sprite_->paletteName.c_str();
        OS_Printf("%s %s\n", prefix, name);
    }
}

// EVIDENCE: gets paletteName from ResourceTable<SpritePaletteTable> into palette, else reportMissing("palette"). Was
//   func_02083b2c.
void Visual2dSpriteContextFast::loadPalette() {
    Visual2dSprite* sprite_ = sprite;
    if (!sprite_->hasPalette) {
        reportMissing("palette");
        return;
    }
    paletteHandle = ResourceTable<SpritePaletteTable>::Single::getInstance()->get(sprite_->paletteName, 0);
    if (paletteHandle.p != 0) {
        palette = paletteHandle.p;
        return;
    }
    reportMissing("palette");
}

// EVIDENCE: gets charsName from ResourceTable<SpriteCharTable> into chars, else reportMissing("char"). Was
//   func_02083930.
void Visual2dSpriteContextFast::loadChars() {
    Visual2dSprite* sprite_ = sprite;
    if (!sprite_->hasChars) {
        reportMissing("char");
        return;
    }
    charsHandle = ResourceTable<SpriteCharTable>::Single::getInstance()->get(sprite_->charsName, 0);
    if (charsHandle.p == 0 || !(charsHandle.p.ptr != 0 && charsHandle.p.ptr->loaded)) {
        reportMissing("char");
        return;
    }
    chars = (SpriteCharactersView*)(Obj*)charsHandle.p;
}

// EVIDENCE: gets cellsName from ResourceTable<SpriteCellTable> into cells, else reportMissing("cells"). Was
//   func_02083734.
void Visual2dSpriteContextFast::loadCells() {
    Visual2dSprite* sprite_ = sprite;
    if (!sprite_->hasCells) {
        reportMissing("cells");
        return;
    }
    cellsHandle = ResourceTable<SpriteCellTable>::Single::getInstance()->get(sprite_->cellsName, 0);
    if (cellsHandle.p == 0 || !(cellsHandle.p.ptr != 0 && cellsHandle.p.ptr->loaded)) {
        reportMissing("cells");
        return;
    }
    cells = (SpriteCellBankView*)(Obj*)cellsHandle.p;
}

// EVIDENCE: gets animationName from ResourceTable<SpriteAnimTable> into animation, else reportMissing("animation").
//   Was func_02083178.
void Visual2dSpriteContextFast::loadAnimation() {
    Visual2dSprite* sprite_ = sprite;
    if (!sprite_->hasAnimation) {
        reportMissing("animation");
        return;
    }
    animationHandle = ResourceTable<SpriteAnimTable>::Single::getInstance()->get(sprite_->animationName, 0);
    if (animationHandle.p != 0) {
        animation = animationHandle.p;
        return;
    }
    reportMissing("animation");
}

// EVIDENCE: takes vramTiles_ tiles from the screen's OBJ VRAM allocator (objVramAlloc) into vramOffset. Was func_020830b8.
void Visual2dSpriteContextFast::allocVram(u32 vramTiles_) {
    if (chars == 0) {
        return;
    }
    if (cells == 0) {
        return;
    }
    // REVISIT: code-free statements so the function is not inlined into drawAnimation and drawCell (the ROM
    // calls it), as in freeVram; what the source had here is unknown.
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    screen = sprite->screen;
    objVram = graphicsManagerObject->getObjVram(screen);
    objPalette = graphicsManagerObject->getObjPalette(screen);
    if (vramTiles_ == 0) {
        vramTiles_ = cells->transferTiles;
    }
    u16 i = objVramAlloc(objVram, vramTiles_);
    if (i == 0xffff) {
        return;
    }
    vramOffset = i * (32 << objCharShift[screen]);
    vramTiles = vramTiles_;
}

// EVIDENCE: gives vramOffset back (objVramFree) and resets it to -1. Was func_02083018.
void Visual2dSpriteContextFast::freeVram() {
    if (chars == 0) {
        return;
    }
    if (cells == 0) {
        return;
    }
    // REVISIT: six code-free statements so the function is not inlined into the destructor and isOffScreen (the
    // ROM calls it); what the source had here (asserts, debug output) is unknown, and so is the least count needed.
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    SDK_ASSERT(sprite);
    sprite->width = 0;
    sprite->height = 0;
    if (vramOffset != (u32)-1 && vramOffset != 0xffff) {
        objVramFree(objVram, (u16)(vramOffset >> (objCharShift[screen] + 5)));
    }
    vramTiles = 0;
    vramOffset = -1;
    shownCell = 0xffff;
    shownSequence = 0xffff;
    transferredCell = 0xffff;
}

// EVIDENCE: TRUE when the cell's bounding rectangle, scaled and placed at the sprite's x/y, is outside 256x192 (then
//   frees the VRAM). Was func_02082eec.
BOOL Visual2dSpriteContextFast::isOffScreen(const NNSG2dCellData* cell) {
    if (!NNS_G2dCellHasBR(cell)) {
        return FALSE;
    }
    Visual2dSprite* sprite_;
    const NNSG2dCellBoundingRectS16* br;
    s32 x;
    const fx32* scale;
    s32 y;
    fx32 sx;
    BOOL out;
    s32 t;
    s32 t2;
    fx32 sy;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;
    sprite_ = sprite;
    br = &((const NNSG2dCellDataWithBR*)cell)->boundingRect;
    x = sprite_->x >> FX32_SHIFT;
    y = sprite_->y >> FX32_SHIFT;
    scale = &sprite_->scaleX;
    sx = scale[0];
    sy = scale[1];
    if (!(sprite_->flip & 1)) {
        x1 = br->maxX;
        x0 = br->minX;
    } else {
        x0 = -br->maxX;
        x1 = -br->minX;
    }
    if (!(sprite_->flip & 2)) {
        y1 = br->maxY;
        y0 = br->minY;
    } else {
        y0 = -br->maxY;
        y1 = -br->minY;
    }
    out = FALSE;
    if (x + ((x0 * sx) >> FX32_SHIFT) >= 256) {
        out = TRUE;
    } else {
        t = (x1 * sx) >> FX32_SHIFT;
        if (t + x < 0) {
            out = TRUE;
        } else if (y + ((y0 * sy) >> FX32_SHIFT) >= 192) {
            out = TRUE;
        } else {
            t2 = (y1 * sy) >> FX32_SHIFT;
            if (t2 + y < 0) {
                out = TRUE;
            }
        }
    }
    if (out) {
        if (vramOffset != (u32)-1) {
            freeVram();
        }
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: draws the sprite's animation sequence (NNS_G2dInitCellAnimation, NNS_G2dGetAnimCtrlCurrentElement) into
//   the OAM buffer, queueing its characters. Was func_020824a4.
void Visual2dSpriteContextFast::drawAnimation() {
    const u16* oam;
    BOOL flag;
    const u16* el;
    s32 flip;
    u32 aff;
    u32 tileBase;
    s32 prio;
    const NNSG2dCellData* cell;
    s16 sy;
    NNSG2dCellDataBank* bank;
    s16 y;
    s16 sx;
    s16 x;
    s16 bw;
    s16 yy;
    u32 k;
    Visual2dSprite* sprite_;
    s16 bh;
    u16 prioBits;
    GXOamAttr* buf;
    u16 n;
    s32 fh;
    s32 fv;
    NNSG2dAnimBankData* anims;
    u32 pal;
    u16 chr;
    const s32* pos;
    const u16* attrs;
    s32 j;
    u16 attr0;
    u16 attr1;
    s16 by;
    s32 idx;
    s32 bwd;
    s16 bx;
    s32 bht;
    s32 seq = sprite->sequence;
    if (seq == -1) {
        return;
    }
    if (cells == 0) {
        return;
    }
    if (animation == 0) {
        return;
    }
    anims = ((SpriteAnimBankView*)animation)->animBank;
    if (sprite->restartAnimation) {
        if (cellAnimation->pCurrentCell != 0) {
            NNS_G2dSetCellAnimationCurrentFrame(cellAnimation, 0);
        }
        sprite->restartAnimation = 0;
    }
    if (seq != shownSequence) {
        if (seq > anims->numSequences || seq < 0) {
            Visual2dSprite* sprite_ = sprite;
            sprite_->animated = 1;
            sprite_->sequence = 0xffff;
            shownSequence = 0xffff;
            if (vramOffset != (u32)-1) {
                freeVram();
            }
        } else {
            NNSG2dCellDataBank* bank1 = cells->cellBank;
            if (cellAnimation == 0) {
                cellAnimation = new NNSG2dCellAnimation;
            }
            NNS_G2dInitCellAnimation(cellAnimation, NNS_G2dGetAnimSequenceByIdx(anims, seq), bank1);
            if (isOffScreen(cellAnimation->pCurrentCell) == TRUE) {
                return;
            }
            if (sprite->cell != -1) {
                freeVram();
                sprite->cell = 0xffff;
                shownCell = 0xffff;
            }
            if (vramOffset == (u32)-1) {
                allocVram(0);
            }
            s32 maxW = 0;
            s32 maxH = 0;
            u16 nf = func_numFrames(cellAnimation);
            const fx32* scale = &sprite->scaleX;
            for (s32 f = 0; f < nf; f++) {
                NNS_G2dSetCellAnimationCurrentFrame(cellAnimation, f);
                const NNSG2dCellDataWithBR* cb = (const NNSG2dCellDataWithBR*)cellAnimation->pCurrentCell;
                s32 w = scale[0] * (cb->boundingRect.maxX - cb->boundingRect.minX);
                s32 h = scale[1] * (cb->boundingRect.maxY - cb->boundingRect.minY);
                if (w > maxW) {
                    maxW = w;
                }
                if (h > maxH) {
                    maxH = h;
                }
                u32* loaded = screen != 0 ? &subObjPaletteState : &mainObjPaletteState;
                if (*loaded == 0) {
                    *loaded = 1;
                    paletteLoaded = 1;
                    paletteSlotsTakeAll(objPalette, 1);
                    MIi_CpuCopy16(((SpritePaletteDataView*)palette)->paletteData->pRawData, objPalette->paletteMemory, 512);
                    break;
                }
            }
            NNS_G2dSetCellAnimationCurrentFrame(cellAnimation, 0);
            shownSequence = seq;
        }
    }
    if (isOffScreen(cellAnimation->pCurrentCell) == TRUE) {
        freeVram();
        shownSequence = 0xffff;
        return;
    }
    bank = cells->cellBank;
    if (NNS_G2dCellDataBankHasVramTransferData(bank)) {
        el = (const u16*)NNS_G2dGetAnimCtrlCurrentElement(&cellAnimation->animCtrl);
        if (*el != transferredCell) {
            const NNSG2dCellVramTransferData* transfer = NNSi_G2dGetCellVramTransferData(bank, *el);
            void* srcp = (void*)((u32)chars->characterData->pRawData + transfer->srcDataOffset);
            func_push(srcp, func_objVramAddr(screen, vramOffset), transfer->szByte);
            transferredCell = *el;
            if (shownSequence != -1) {
                const NNSG2dCellDataWithBR* cb = (const NNSG2dCellDataWithBR*)cellAnimation->pCurrentCell;
                Visual2dSprite* sprite_ = sprite;
                const fx32* scale = &sprite_->scaleX;
                s32 w = scale[0] * (cb->boundingRect.maxX - cb->boundingRect.minX);
                s32 h = scale[1] * (cb->boundingRect.maxY - cb->boundingRect.minY);
                sprite_->width = w;
                sprite->height = h;
            }
        }
    }

    flag = TRUE;
    if (!sprite->unk_4E_5 && !sprite->unk_4E_4) {
        flag = FALSE;
    }
    pos = &sprite->x;
    flip = sprite->flip;
    if (screen != 0) {
        buf = oamBufferSub;
    } else {
        buf = oamBufferMain;
    }
    k = screen != 0 ? oamCountSub : oamCountMain;
    aff = (screen != 0 ? affineCountSub : affineCountMain) & 31;
    if (screen != 0) {
        oamCountSub++;
    } else {
        oamCountMain++;
    }
    oamCount = 1;
    firstOam = k;
    lastPaletteOffset = sprite->paletteOffset;
    if (k < 128) {
    prio = (sprite->depth >> 6) & 3;
    cell = cellAnimation->pCurrentCell;
    tileBase = vramOffset >> (objCharShift[screen] + 5);
    oam = (const u16*)cell->pOamAttrArray;
    sy = pos[1] >> FX32_SHIFT;
    n = cell->numOAMAttrs;
    bw = 0;
    sx = pos[0] >> FX32_SHIFT;
    bh = 0;
    prioBits = prio << 10;
    if (flip != 0) {
        s16 minY;
        s16 minX;
        s16 maxY;
        s16 maxX;
        minY = 255;
        minX = 255;
        maxY = -255;
        maxX = -255;
        attrs = oam;
        for (j = 0; j < n; j++, attrs += 3) {
            attr0 = attrs[0];
            attr1 = attrs[1];
            by = attr0 & 0xff;
            bx = attr1 & 0x1ff;
            if (by & 0x80) {
                by |= 0xff00;
            }
            if (bx & 0x100) {
                bx |= 0xfe00;
            }
            idx = (attr1 >> 14) | ((attr0 & 0xc000) >> 12);
            bwd = objWidths[idx];
            bht = objHeights[idx];
            if (bx < minX) {
                minX = bx;
            }
            if (bx + bwd > maxX) {
                maxX = bx + bwd;
            }
            if (by < minY) {
                minY = by;
            }
            if (by + bht > maxY) {
                maxY = by + bht;
            }
        }
        bw = maxX - minX;
        bh = maxY - minY;
    }
    fh = flip & 1;
    fv = flip & 2;
    while (n != 0 && k < 127) {
        pal = ((sprite->paletteOffset + (oam[2] >> 12)) << 12) & 0xf000;
        chr = (oam[2] & 0x3ff) >> objCharShift[screen];
        y = oam[0] & 0xff;
        x = oam[1] & 0x1ff;
        if (y & 0x80) {
            y |= 0xff00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        if (!flag) {
            if (fh) {
                x = bw - x - objWidths[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
            if (fv) {
                y = bh - y - objHeights[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
        }
        yy = sy + y;
        if (yy > 192 || yy + objHeights[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)] < 0) {
            y = -(sy - 192);
        }
        buf[k].attr0 = (oam[0] & 0xfe00) | ((sy + y) & 0xff);
        buf[k].attr1 = (oam[1] & 0xfe00) | ((sx + x) & 0x1ff);
        buf[k].attr2 = pal | prioBits | ((tileBase + chr) & 0x3ff);
        if (flag) {
            buf[k].attr0 |= 0x300;
            buf[k].attr1 |= (aff & 31) << 9;
        } else {
            if (fh) {
                buf[k].attr1 ^= 0x1000;
            }
            if (fv) {
                buf[k].attr1 ^= 0x2000;
            }
        }
        n--;
        if (n != 0) {
            if (screen != 0) {
                oamCountSub = oamCountSub + 1;
            } else {
                oamCountMain = oamCountMain + 1;
            }
            k++;
            oam += 3;
            oamCount++;
        }
    }
    if (flag) {
    // REVISIT: searched shape (af declared first, the element through a local, the sine stored before the cosine is
    // read); it gives the ROM's registers in the tail, in drawAnimation too.
    MtxFx22 mtx;
    GXOamAffine* af;
    Visual2dSprite* sprite_ = sprite;
    const fx32* scale = &sprite_->scaleX;
    u16 rot = sprite_->rotation;
    GXOamAttr* base = screen != 0 ? oamBufferSub : oamBufferMain;
    fx16 sinv = FX_SinIdx(rot);
    mtx._01 = sinv;
    fx16 cosv = FX_CosIdx(rot);
    mtx._00 = cosv;
    mtx._10 = -sinv;
    mtx._11 = cosv;
    af = (GXOamAffine*)&base[aff * 4];
    fx32 iy = scale[1] == 0 ? 0 : FX_Div(FX32_ONE, scale[1]);
    fx32 ix = scale[0] == 0 ? 0 : FX_Div(FX32_ONE, scale[0]);
    MTX_ScaleApply22(&mtx, &mtx, ix, iy);
    G2_SetOBJAffine(af, &mtx);
    if (screen != 0) {
        affineCountSub++;
    } else {
        affineCountMain++;
    }
    }
    }
    NNS_G2dTickCellAnimation(cellAnimation, FX32_ONE);
}

// EVIDENCE: copies the sprite's cell, tile by tile (MI_DmaCopy16Async), into a 64x64-tile screen and characters
//   (GraphicsManager::stampSpriteOnCanvas's canvas). Was func_02082070.
void Visual2dSpriteContextFast::stampCell(const fx32* position, u16* screen_, u8* chars_) {
    s32 i = sprite->cell;
    if (i == -1) {
        return;
    }
    if (cells == 0) {
        return;
    }
    NNSG2dCellDataBank* bank = cells->cellBank;
    NNS_G2dGetCellDataByIdx(bank, i);
    const NNSG2dCellVramTransferData* transfer = NNSi_G2dGetCellVramTransferData(bank, i);
    u8* src = (u8*)(transfer->srcDataOffset + (u32)chars->characterData->pRawData);
    MIi_CpuCopy16(((SpritePaletteDataView*)palette)->paletteData->pRawData + 2, (void*)0x05000402, 0x1fe);
    BOOL flag = TRUE;
    Visual2dSprite* sprite_ = sprite;
    if (!sprite_->unk_4E_5 && !sprite_->unk_4E_4) {
        flag = FALSE;
    }
    u8 flip = sprite_->flip;
    const NNSG2dCellData* cell = &cells->cellBank->pCellDataArrayHead[i].cellData;
    const u16* oam;
    u16 n;
    n = cell->numOAMAttrs;
    oam = (const u16*)cell->pOamAttrArray;
    while (n != 0) {
        s32 w;
        s32 h;
        s16 y;
        s16 x;
        s32 idx;
        idx = (oam[1] >> 14) | ((oam[0] & 0xc000) >> 12);
        y = (oam[0] & 0x1ff) - 256;
        w = objWidths[idx];
        h = objHeights[idx];
        x = oam[1] & 0x1ff;
        if (y & 0x100) {
            y |= 0xfe00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        s32 col;
        s32 m;
        s16 ty;
        u8* tile;
        s32 px;
        s32 py;
        s32 pal = oam[2] >> 12;
        if (!flag) {
            if (flip & 1) {
                x = -(x + w);
            }
            if (flip & 2) {
                y = -(y + h);
            }
        }
        s16 tx = x / 8;
        ty = y / 8;
        s32 bx = position[0] >> FX32_SHIFT;
        s32 by = position[1] >> FX32_SHIFT;
        tx += bx / 8;
        ty += 32;
        ty += by / 8;
        for (s32 j = 0; j < h / 8; j++) {
            for (col = 0; col < w / 8; col++) {
                px = col + tx;
                if (px >= 0 && j + ty >= 0 && px < 64 && j + ty < 64) {
                    py = ty + j;
                    s32 base = 0;
                    if (px > 31 && py > 31) {
                        base = 0xc00;
                    } else if (px > 31) {
                        base = 0x400;
                    } else if (py > 31) {
                        base = 0x800;
                    }
                    m = base + px % 32 + (py % 32) * 32;
                    tile = (u8*)((u32)src + j * (w / 8) * 32);
                    tile += col * 32;
                    DC_FlushRange(tile, 32);
                    MI_DmaCopy16Async(3, tile, chars_ + m * 32, 32, dmaCallback, 0);
                    screen_[m] = pal << 12;
                }
            }
        }
        n--;
        if (n != 0) {
            oam += 3;
            src += (w / 8) * ((h / 8) * 32);
        }
    }
}

// ---- ITCM ----
extern "C" {
void beginOamFrame(void);
void flushOam(int waitForVBlank);
void drawSprite(Visual2dSpriteContextFast* p);
}

// REVISIT: a searched shape (2026-12-16); what matters is how it is compiled, not what the original wrote. The ROM's
// registers need the offset's load to stay a statement of its own: the optimizer moves a local that is read once into
// its use, unless the types differ, hence the local enum type (a `volatile` read of the offset does the same). They
// also need the entry's address made twice, once per field, so `transfers[k]` is written out and not kept in a pointer
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "Reading the allocator's state").
// EVIDENCE: returns the cell's characters (pRawData + its VRAM transfer offset) and their size. Was func_02081ff4.
void Visual2dSpriteContextFast::getCellChars(u8** chr, u32* size_) {
    enum Offset { OFFSET_MAX = 0x7fffffff };
    s32 i = sprite->cell;
    if (i == -1) {
        return;
    }
    if (cells == 0) {
        return;
    }
    NNSG2dCellDataBank* bank = cells->cellBank;
    NNS_G2dGetCellDataByIdx(bank, i);
    const NNSG2dCellVramTransferData* transfers = bank->pVramTransferData->pCellTransferDataArray;
    u16 k = i;
    Offset offset = (Offset)transfers[k].srcDataOffset;
    u32 size = transfers[k].szByte;
    *chr = (u8*)((u32)offset + (u32)chars->characterData->pRawData);
    *size_ = size;
}

// EVIDENCE: returns the cell bank's cell of the sprite's cell index. Was func_02081fd0.
NNSG2dCellDataWithBR* Visual2dSpriteContextFast::getCell() {
    if (cells == 0) {
        return 0;
    }
    return &cells->cellBank->pCellDataArrayHead[sprite->cell];
}

#include <nitro/itcm_begin.h>

// EVIDENCE: resets the OAM and affine counts of both screens (clearing both buffers the first time). Was
//   func_01ffe5a8.
void beginOamFrame(void) {
    if (oamCountMain == (u32)-1) {
        vramTransfers.reserve(192);
        MI_DmaFill32(3, oamBufferMain, 192, sizeof(oamBufferMain));
        MI_DmaFill32(3, oamBufferSub, 192, sizeof(oamBufferSub));
    }
    oamCountMain = 0;
    oamCountSub = 0;
    affineCountMain = 0;
    affineCountSub = 0;
}

// Was func_01ffe5a4.
static void dmaCallback(void* arg) {}

// EVIDENCE: hides the unused OAM entries, loads both OAM buffers (GX_LoadOAM, GXS_LoadOAM) and runs the queued VRAM
//   copies. Was func_01ffe380.
void flushOam(int waitForVBlank) {
    DC_FlushRange(oamBufferMain, sizeof(oamBufferMain));
    DC_FlushRange(oamBufferSub, sizeof(oamBufferSub));
    if (oamCountMain > 127) {
        oamCountMain = 127;
    }
    if (oamCountSub > 127) {
        oamCountSub = 127;
    }
    if (affineCountMain != 0) {
        u32 n = oamCountMain;
        u32 affineSlots = (affineCountMain & 31) << 2;
        if (n <= affineSlots) {
            n = affineSlots;
        }
        MI_DmaFill32(3, &oamBufferMain[n], 192, (128 - n) * sizeof(GXOamAttr));
    } else {
        MI_DmaFill32(3, &oamBufferMain[oamCountMain], 192, (128 - oamCountMain) * sizeof(GXOamAttr));
    }
    if (affineCountSub != 0) {
        u32 n = oamCountSub;
        u32 affineSlots = (affineCountSub & 31) << 2;
        if (n <= affineSlots) {
            n = affineSlots;
        }
        MI_DmaFill32(3, &oamBufferSub[n], 192, (128 - n) * sizeof(GXOamAttr));
    } else {
        MI_DmaFill32(3, &oamBufferSub[oamCountSub], 192, (128 - oamCountSub) * sizeof(GXOamAttr));
    }
    int line = GX_GetVCount();
    if (waitForVBlank != 0 && line > 0 && line < 192) {
        OS_WaitVBlankIntr();
    }
    GX_LoadOAM(oamBufferMain, 0, sizeof(oamBufferMain));
    GXS_LoadOAM(oamBufferSub, 0, sizeof(oamBufferSub));
    u32 n = vramTransfers.size();
    for (u32 i = 0; i < n; i++) {
        VramTransfer& vramTransfer = vramTransfers[i];
        DC_FlushRange(vramTransfer.src, vramTransfer.size);
        MI_DmaCopy16Async(3, vramTransfer.src, vramTransfer.dst, vramTransfer.size, dmaCallback, 0);
    }
    line = GX_GetVCount();
    vramTransfers.clear();
}

// EVIDENCE: draws the sprite's cell: queues its characters to VRAM, writes one OAM entry per OBJ (position, flip,
//   priority, palette; affine matrix from scale/rotation). Was func_01ffdab4.
void Visual2dSpriteContextFast::drawCell() {
    u32 offset;
    s16 y;
    s32 i;
    s16 x;
    NNSG2dCellDataBank* bank2;
    NNSG2dCellDataBank* bank;
    u32 size;
    NNSG2dCharacterData* chr;
    const s32* pos;
    const u16* oam;
    GXOamAttr* buf;
    u32 k;
    const NNSG2dCellData* cell;
    s32 prio;
    u16 n;
    const u16* attrs;
    s32 fh;
    s32 fv;
    const NNSG2dCellVramTransferData* transfer;
    u32 nTiles;
    const NNSG2dCellDataWithBR* cb;
    u32* loaded;
    Visual2dSprite* o2;
    const fx32* scale1;
    s32 w;
    s32 h;
    s16 yy;
    u16 attr0;
    u16 attr1;
    s16 by;
    s32 idx;
    s32 bwd;
    s16 bx;
    s32 bht;
    BOOL flag;
    s32 flip;
    u32 aff;
    u32 tileBase;
    s16 sy;
    s16 sx;
    s32 j;
    s16 bw;
    s16 bh;
    u16 prioBits;
    u32 pal;
    u16 chr2;
    s16 minY;
    s16 maxY;
    s16 maxX;
    s16 minX;
    i = sprite->cell;
    if (i == -1) {
        return;
    }
    if (cells == 0) {
        return;
    }
    bank = cells->cellBank;
    if (isOffScreen(NNS_G2dGetCellDataByIdx(bank, i)) == TRUE) {
        return;
    }
    if (i != shownCell) {
        if (i > bank->numCells || i < 0) {
            if (vramOffset != (u32)-1) {
                freeVram();
            }
            Visual2dSprite* sprite_ = sprite;
            sprite_->animated = 0;
            sprite_->cell = 0xffff;
            shownCell = 0xffff;
        } else {
            bank2 = cells->cellBank;
            chr = chars->characterData;
            if (sprite->sequence != 0xffff) {
                freeVram();
                sprite->sequence = 0xffff;
                shownSequence = 0xffff;
            }
            // REVISIT: the index through a local assigned twice gives the ROM's registers (array r1, index r2); written
            // in the subscript they are swapped. What the source had is not known.
            u32 kk = i;
            kk = (u16)kk;
            transfer = &bank2->pVramTransferData->pCellTransferDataArray[kk];
            size = transfer->szByte;
            nTiles = size >> 5;
            offset = transfer->srcDataOffset;
            if (nTiles != vramTiles) {
                freeVram();
            }
            if (vramOffset == (u32)-1) {
                allocVram(nTiles);
            }
            if (vramOffset == (u32)-1) {
                return;
            }
            func_push((void*)(offset + (u32)chr->pRawData), (void*)((screen << 21) + 0x6400000 + vramOffset), size);
            cb = &bank2->pCellDataArrayHead[i];
            loaded = screen != 0 ? &subObjPaletteState : &mainObjPaletteState;
            if (*loaded == 0) {
                *loaded = 1;
                paletteLoaded = 1;
                paletteSlotsTakeAll(objPalette, 1);
                MIi_CpuCopy16(((SpritePaletteDataView*)palette)->paletteData->pRawData, objPalette->paletteMemory, 512);
            }
            o2 = sprite;
            scale1 = &o2->scaleX;
            w = scale1[0] * (cb->boundingRect.maxX - cb->boundingRect.minX);
            h = scale1[1] * (cb->boundingRect.maxY - cb->boundingRect.minY);
            o2->width = w;
            sprite->height = h;
            shownCell = i;
        }
    }
    flag = TRUE;
    if (!sprite->unk_4E_5 && !sprite->unk_4E_4) {
        flag = FALSE;
    }
    pos = &sprite->x;
    flip = sprite->flip;
    if (screen != 0) {
        buf = oamBufferSub;
    } else {
        buf = oamBufferMain;
    }
    k = screen != 0 ? oamCountSub : oamCountMain;
    aff = (screen != 0 ? affineCountSub : affineCountMain) & 31;
    if (screen != 0) {
        oamCountSub++;
    } else {
        oamCountMain++;
    }
    oamCount = 1;
    firstOam = k;
    if (k >= 128) {
        return;
    }
    // REVISIT: the pointer assigned twice gives the ROM's registers (shownCell r6, the array r7); `&array[shownCell]` in one
    // expression swaps them.
    cb = cells->cellBank->pCellDataArrayHead;
    cb += shownCell;
    cell = &cb->cellData;
    oam = (const u16*)cell->pOamAttrArray;
    prio = (sprite->depth >> 6) & 3;
    sy = pos[1] >> FX32_SHIFT;
    sx = pos[0] >> FX32_SHIFT;
    n = cell->numOAMAttrs;
    bw = 0;
    prioBits = prio << 10;
    tileBase = vramOffset >> (objCharShift[screen] + 5);
    bh = 0;
    if (flip != 0) {
        minY = 255;
        minX = 255;
        maxY = -255;
        maxX = -255;
        attrs = oam;
        for (j = 0; j < n; j++, attrs += 3) {
            attr0 = attrs[0];
            attr1 = attrs[1];
            by = attr0 & 0xff;
            bx = attr1 & 0x1ff;
            if (by & 0x80) {
                by |= 0xff00;
            }
            if (bx & 0x100) {
                bx |= 0xfe00;
            }
            idx = (attr1 >> 14) | ((attr0 & 0xc000) >> 12);
            bwd = objWidths[idx];
            bht = objHeights[idx];
            if (bx < minX) {
                minX = bx;
            }
            if (bx + bwd > maxX) {
                maxX = bx + bwd;
            }
            if (by < minY) {
                minY = by;
            }
            if (by + bht > maxY) {
                maxY = by + bht;
            }
        }
        bw = maxX - minX;
        bh = maxY - minY;
    }
    fh = flip & 1;
    fv = flip & 2;
    while (n != 0 && k < 127) {
        pal = ((sprite->paletteOffset + (oam[2] >> 12)) << 12) & 0xf000;
        chr2 = (oam[2] & 0x3ff) >> objCharShift[screen];
        y = oam[0] & 0xff;
        x = oam[1] & 0x1ff;
        if (y & 0x80) {
            y |= 0xff00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        if (!flag) {
            if (fh) {
                x = bw - x - objWidths[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
            if (fv) {
                y = bh - y - objHeights[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)];
            }
        }
        yy = sy + y;
        if (yy > 192 || yy + objHeights[(oam[1] >> 14) | ((oam[0] & 0xc000) >> 12)] < 0) {
            y = -(sy - 192);
        }
        buf[k].attr0 = (oam[0] & 0xfe00) | ((sy + y) & 0xff);
        buf[k].attr1 = (oam[1] & 0xfe00) | ((sx + x) & 0x1ff);
        buf[k].attr2 = pal | prioBits | ((tileBase + chr2) & 0x3ff);
        if (flag) {
            buf[k].attr0 |= 0x300;
            buf[k].attr1 |= (aff & 31) << 9;
        } else {
            if (fh) {
                buf[k].attr1 ^= 0x1000;
            }
            if (fv) {
                buf[k].attr1 ^= 0x2000;
            }
        }
        n--;
        if (n != 0) {
            if (screen != 0) {
                oamCountSub = oamCountSub + 1;
            } else {
                oamCountMain = oamCountMain + 1;
            }
            k++;
            oam += 3;
            oamCount++;
        }
    }
    if (!flag) {
        return;
    }
    // REVISIT: searched shape (af declared first, the element through a local, the sine stored before the cosine is
    // read); it gives the ROM's registers in the tail, in drawAnimation too.
    MtxFx22 mtx;
    GXOamAffine* af;
    Visual2dSprite* sprite_ = sprite;
    const fx32* scale = &sprite_->scaleX;
    u16 rot = sprite_->rotation;
    GXOamAttr* base = screen != 0 ? oamBufferSub : oamBufferMain;
    fx16 sinv = FX_SinIdx(rot);
    mtx._01 = sinv;
    fx16 cosv = FX_CosIdx(rot);
    mtx._00 = cosv;
    mtx._10 = -sinv;
    mtx._11 = cosv;
    af = (GXOamAffine*)&base[aff * 4];
    fx32 iy = scale[1] == 0 ? 0 : FX_Div(FX32_ONE, scale[1]);
    fx32 ix = scale[0] == 0 ? 0 : FX_Div(FX32_ONE, scale[0]);
    MTX_ScaleApply22(&mtx, &mtx, ix, iy);
    G2_SetOBJAffine(af, &mtx);
    if (screen != 0) {
        affineCountSub++;
    } else {
        affineCountMain++;
    }
}

// EVIDENCE: the frame's draw (the graphics manager calls it for each of its sprites, src/graphics/graphics_manager.cpp):
//   drawAnimation if animated, else drawCell, or only counts the OAM entries again when nothing changed. Was
//   func_01ffd97c.
void Visual2dSpriteContextFast::drawSprite() {
    Visual2dSprite* sprite_ = sprite;
    if (!sprite_->animated && !sprite_->unk_4E_5 && !sprite_->unk_4E_4 && shownCell == sprite_->cell) {
        const s32* pos = &sprite_->x;
        if (pos[0] == lastX && pos[1] == lastY && lastFlip == sprite_->flip && lastPaletteOffset == sprite_->paletteOffset) {
            u32 n = screen != 0 ? oamCountSub : oamCountMain;
            if (n == firstOam) {
                if (screen != 0) {
                    oamCountSub += oamCount;
                } else {
                    oamCountMain += oamCount;
                }
                return;
            }
        }
    }
    if (sprite_->animated) {
        drawAnimation();
        return;
    }
    drawCell();
    const s32* pos = &sprite->x;
    lastX = pos[0];
    lastY = pos[1];
    lastFlip = sprite->flip;
    lastPaletteOffset = sprite->paletteOffset;
}

#include <nitro/itcm_end.h>
