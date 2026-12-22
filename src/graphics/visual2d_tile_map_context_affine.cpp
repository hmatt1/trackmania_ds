// 0x02088bc4..0x0208a048 (.text), 0x020d3f44..0x020d3fb4 (.init), 0x020db644..0x020db648 (.ctor),
// 0x020e0fa8..0x020e100c (.data), 0x020ff9a0..0x020ffadc (.bss): one translation unit, ARM
// (docs/2026-12-07_object_02088bc4_notes.md).
//
// Visual2dTileMapContextAffine, the affine 2D map context of a layer element of type 3 (0x80 bytes from the pool affineMapContextPool,
// named "dsVisual2dTileMapContextAffine"): the element's 32x32 affine screen (placed, one byte a tile) whose
// characters it places in a character area (charArea), drawn in the sub engine's BG2 through window 0. Made with
// forSprites set (GraphicsManager::addSpriteToAffineLayer), it starts empty and addSpriteToAffineMap copies a 2D sprite's characters into
// it. The functions come in the reverse of their order here.
// REVISIT: src/graphics/graphics_manager.h has a view of Visual2dTileMapContextAffine (what the graphics manager uses); this file renames it with a
// #define while including the header.
#include <nitro.h>
#include <string.h>
#include <vector>
#include <new>

#define Visual2dTileMapContextAffine Visual2dTileMapContextAffineView
#include "graphics_manager.h"
#undef Visual2dTileMapContextAffine
#include "resource_table_impl.h"
#include "visual_context.h"
#include "visual2d_map.h"
#include "char_area.h"

extern "C" GraphicsManager* graphicsManagerObject;

struct Visual2dSpriteContextFast;

#include <nitro/code32.h>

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

// The parts of NitroSystem's 2D cell data these functions use (nnsys/g2d is not in the include path).
// EVIDENCE: a view of NitroSystem's GXOamAttr (attr0..attr2). Was Unk_02088bc4_Oam.
struct OamAttrView {
    u16 attr0;
    u16 attr1;
    u16 attr2;
};
// EVIDENCE: a view of NitroSystem's NNSG2dCellData (numOAMAttrs, cellAttr, pOamAttrArrayHead). Was Unk_02088bc4_Cell.
struct CellDataView {
    u16 numOAMAttrs;
    u16 cellAttr;
    const OamAttrView* pOamAttrArrayHead;
};

extern "C" {
void addSpriteToAffineMap(Visual2dTileMapContextAffine* self, Visual2dSpriteContextFast* sprite, const FxVec2* pos, u8 id);
void drawAffineMap(Visual2dTileMapContextAffine* self);
void queueAffineMap(Visual2dTileMapContextAffine* self);
void attachAffineMapToBg(Visual2dTileMapContextAffine* self, int bg);
void hideAffineMap(Visual2dTileMapContextAffine* self);
extern s16 objWidths[16];
extern s16 objHeights[16];
}

// EVIDENCE: the pool of Visual2dTileMapContextAffine, named "dsVisual2dTileMapContextAffine". Was data_020ff9b0.
ObjectPool affineMapContextPool(2, "dsVisual2dTileMapContextAffine");

// EVIDENCE: which of charConvertBuffers' four slots the next converted character uses (0..3, stepped after each DMA).
//   Was data_020ff9a0.
static u8 charConvertIndex;
// EVIDENCE: the slots a sprite character is converted into (each nibble | 0x90) before MI_DmaCopy16 to the affine
//   map's VRAM. Was data_020ff9dc.
static u8 charConvertBuffers[0x100];

// Whether the screen table entry holds a loaded screen.
static inline bool isScreenLoaded(const ResourceHandle<MapScreenTable>& handle) {
    bool ok = false;
    if (handle.p.ptr != 0 && handle.p.ptr->loaded != 0) {
        ok = true;
    }
    return ok;
}

Visual2dTileMapContextAffine::Visual2dTileMapContextAffine(void* screenName, void* map_, int forSprites_)
    : screen(0), chars(0), palette(0), unk_20(0xfffff), unk_24(0xffffe), vramScreen(0), vramChars(0), offsetReg(0), placed(0),
      charArea(0), flipped(0), forSprites(forSprites_), nextFreeChar(1), spriteChars(0), map((Visual2dMap*)map_) {
    Visual2dMap* e = map;
    u32 bg = e->bgLayer;
    screen = 0;
    chars = 0;
    palette = 0;
    if (!forSprites) {
        if (e->hasScreen) {
            screenHandle = ResourceTable<MapScreenTable>::Single::getInstance()->get(e->screenName, 0);
            if (screenHandle.p.ptr != 0) {
                screen = (MapScreen*)screenHandle.p.ptr;
            } else {
                screen = 0;
            }
        }
        if (e->hasChars) {
            charHandle = ResourceTable<MapCharTable>::Single::getInstance()->get(e->charsName, 0);
            if (charHandle.p.ptr != 0) {
                chars = (MapCharacters*)charHandle.p.ptr;
            } else {
                chars = 0;
            }
        }
    } else {
        spriteChars = new u8[0x100];
        for (int i = 0; i < 0x100; i++) {
            spriteChars[i] = 0xff;
        }
    }
    if (e->hasPalette) {
        paletteHandle = ResourceTable<MapPaletteTable>::Single::getInstance()->get(e->paletteName, 0);
        if (paletteHandle.p.ptr != 0) {
            palette = (MapPalette*)paletteHandle.p.ptr;
        } else {
            palette = 0;
        }
    }
    if (forSprites || isScreenLoaded(screenHandle)) {
        attachAffineMapToBg(this, bg);
    }
}

Visual2dTileMapContextAffine::~Visual2dTileMapContextAffine() {
    if (vramScreen != 0) {
        MI_CpuClear16(vramScreen, 0x400);
    }
    if (!forSprites && placed != 0) {
        for (u32 i = 0; i < placedSize; i++) {
            if (placed[i] != 0xff) {
                charAreaRelease(charArea, placed[i], 0);
            }
            placed[i] = 0xff;
        }
    }
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    if (offsetReg != 0) {
        *offsetReg = 0;
    }
    delete[] spriteChars;
    spriteChars = 0;
    delete[] placed;
    placed = 0;
}

// EVIDENCE: clears the element's BG from GX(S)_SetVisiblePlane and window 0 and marks the context dirty. Was
//   func_0208953c.
void hideAffineMap(Visual2dTileMapContextAffine* self) {
    self->dirty = 1;
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    u32 bg = self->map->bgLayer;
    if (bg <= 3) {
        GX_SetVisiblePlane(GX_GetVisiblePlane() & ~(1 << bg));
    } else {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~(1 << (bg - 4)));
    }
}

// EVIDENCE: reads the BG's control register (screenBase, charBase), sets the VRAM addresses and offset register of BG
//   bg (0..3 main, 4..7 sub) and fills the placed screen. Was func_020892a0.
void attachAffineMapToBg(Visual2dTileMapContextAffine* self, int bg) {
    volatile GXBg01Control* cnt;
    if (bg <= 3) {
        cnt = (volatile GXBg01Control*)&reg_G2_BG0CNT + bg;
    } else {
        cnt = (volatile GXBg01Control*)&reg_G2S_DB_BG0CNT + (bg - 4);
    }
    self->screenBase = cnt->screenBase;
    self->charBase = cnt->charBase;
    int w = (u16)(self->forSprites ? 0x100 : self->screen->screenData.width);
    int h = (u16)(self->forSprites ? 0x100 : self->screen->screenData.height);
    self->width = w;
    self->height = h;
    self->widthTiles = w >> 3;
    self->heightTiles = h >> 3;
    GraphicsManager* gm = graphicsManagerObject;
    if (bg <= 3) {
        self->vramScreen = (u8*)(HW_BG_VRAM + self->screenBase * 0x800);
        self->offsetReg = (u32*)&reg_G2_BG0OFS + bg;
        self->vramChars = (void*)(HW_BG_VRAM + self->charBase * 0x4000);
        self->charArea = gm->getCharArea(0, bg);
        self->subScreen = 0;
    } else {
        self->vramScreen = (u8*)(HW_DB_BG_VRAM + self->screenBase * 0x800);
        self->offsetReg = (u32*)&reg_G2S_DB_BG0OFS + (bg - 4);
        self->vramChars = (void*)(HW_DB_BG_VRAM + self->charBase * 0x4000);
        self->charArea = gm->getCharArea(1, bg - 4);
        self->subScreen = 1;
    }
    MI_CpuClear16(self->vramChars, 0x20);
    MI_CpuClear16(self->vramScreen, 0x400);
    if (!self->forSprites) {
        self->screen->unk_11 = 1;
    }
    self->flipped = self->map->flipped;
    self->placedSize = 0x400;
    u32 n = self->placedSize;
    if (n & 1) {
        n++;
    }
    if (self->placed == 0) {
        self->placed = new u8[n];
        for (int i = 0; i < 0x400; i++) {
            self->placed[i] = self->forSprites ? 0 : 0xff;
        }
    }
    if (!self->forSprites) {
        u8* src = (u8*)self->screen->screenData.entries;
        u8* dst = self->placed;
        for (int y = 0; y < 32; y++) {
            for (int x = 0; x < 32; x++) {
                int i = x + y * 32;
                u16 charIndex = self->chars->charSlots[self->subScreen][src[i]];
                if (charIndex == 0xffff) {
                    charIndex = charAreaAdd(self->charArea, self->chars, src[i]);
                } else {
                    self->charArea->counts[charIndex]++;
                }
                dst[i] = charIndex;
            }
        }
    } else {
        MI_CpuClear16(self->charArea->vram, 0x40);
    }
    self->dirty = 1;
}

// EVIDENCE: queues a placed context's map for the frame's end (graphicsManager's queueAffineMapDraw); the frame code
//   calls it for each layer element of type 3 drawn affine. Was func_02089244.
void queueAffineMap(Visual2dTileMapContextAffine* self) {
    if (!self->forSprites && self->screen == 0) {
        return;
    }
    if (self->placed == 0) {
        return;
    }
    Visual2dMap* map = self->map;
    graphicsManagerObject->queueAffineMapDraw((u32)self);
    map->wasVisible = map->visible;
}

// EVIDENCE: outside the display lines: shows the BG, copies palette and screen (dirty), sets window 0 and
//   G2S_SetBG2Affine. Was func_02089010.
void drawAffineMap(Visual2dTileMapContextAffine* self) {
    Visual2dMap* map = self->map;
    int vcount = GX_GetVCount();
    if (vcount >= 0 && vcount < 192) {
        return;
    }
    if (self->dirty) {
        u32 bg = map->bgLayer;
        if (bg <= 3) {
            GX_SetVisiblePlane(1 << bg | GX_GetVisiblePlane());
        } else {
            GXS_SetVisiblePlane(1 << (bg - 4) | GXS_GetVisiblePlane());
        }
        u16* pal = self->palette->paletteData->pRawData;
        PaletteSlots* bgPalette = graphicsManagerObject->getBgPalette(self->subScreen);
        DC_FlushRange(pal, 0x200);
        MI_DmaCopy16(3, pal, bgPalette->paletteMemory, 0x200);
        FxVec2 a;
        FxVec2 b;
        map->getWindow(&a, &b);
        G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG3 |
                                   GX_WND_PLANEMASK_OBJ,
                               FALSE);
        G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_OBJ, TRUE);
        G2S_SetWnd0Position(a.x >> 12, a.y >> 12, b.x >> 12, b.y >> 12);
        GXS_SetVisibleWnd(GX_WNDMASK_W0);
        DC_FlushRange(self->placed, 0x400);
        MI_DmaCopy16(3, self->placed, self->vramScreen, 0x400);
        self->dirty = 0;
    }
    s32 y = 0;
    s32 x = 0;
    FxVec2 c;
    FxVec2 d;
    map->getAffine(&x, &y, &c, &d);
    MtxFx22 m;
    m._00 = x;
    m._01 = y;
    m._10 = -y;
    m._11 = x;
    G2S_SetBG2Affine(&m, c.x, c.y, d.x, d.y);
}

// Sets a tile of the screen as placed, if it is inside.
// REVISIT: an inline function for addSpriteToAffineMap's cell loop: with xx and yy as locals of the loop its inner `for`
// tests w / 8 twice (8 bytes more than the ROM).
static inline void setPlacedTile(Visual2dTileMapContextAffine* self, int xx, int yy, u8 tile) {
    if (xx >= 0 && xx < 32 && yy >= 0 && yy < 32) {
        self->placed[xx + yy * 32] = tile;
    }
}

// Whether a 4-bit character (32 bytes at off) is all 0.
// REVISIT: the copy of the parameter after `empty` gives the characters r4 and the flag r6, as in the ROM (without
// it they swap); the index assigned twice keeps `c + off` from being hoisted out of the loop.
static inline bool isCharacterEmpty(const u8* c_, u32 off) {
    bool empty = true;
    const u8* c = c_;
    for (int j = 0; j < 32 && empty; j++) {
        u32 k = j;
        k += off;
        if (c[k] != 0) {
            empty = false;
        }
    }
    return empty;
}

// EVIDENCE: copies a Visual2dSpriteContextFast's cell characters into the context's screen
//   (GraphicsManager::addSpriteToAffineLayer calls it with an element's sprite). Was func_02088bc4.
void addSpriteToAffineMap(Visual2dTileMapContextAffine* self, Visual2dSpriteContextFast* sprite, const FxVec2* pos, u8 id) {
    int tx = (u8)((pos->x >> 12) / 8);
    u8 ty = (pos->y >> 12) / 8;
    u8* chr = 0;
    u32 size = 0;
    sprite->getCellChars(&chr, &size);
    u8 used[0x40];
    for (u32 i = 0; i < size; i += 32) {
        if (isCharacterEmpty(chr, i)) {
            used[i / 32] = 0;
        } else {
            used[i / 32] = 1;
        }
    }
    u8* sp = &self->spriteChars[id];
    u8 slot = *sp;
    if (slot == 0xff) {
        u8* vram = self->charArea->vram;
        vram += self->nextFreeChar * 64;
        slot = self->nextFreeChar;
        *sp = slot;
        for (u32 k = 0; k < size >> 5; k++) {
            if (used[k]) {
                u8* buf = &charConvertBuffers[charConvertIndex * 32];
                // REVISIT: a copy of chr so the loop loads it once (chr's address is taken, so read directly it is
                // reloaded on every pass, and the ROM's spill of the second 0 and its frame do not come out).
                // The source index is m / 2, not a counter of its own.
                u8* src = chr;
                for (int m = 0; m < 64; m += 2) {
                    u8 pixels = src[m / 2];
                    int lo = pixels & 0xf;
                    int hi = (pixels >> 4) & 0xf;
                    buf[m] = lo | (lo ? 0x90 : 0);
                    buf[m + 1] = hi | (hi ? 0x90 : 0);
                }
                MI_DmaCopy16(3, buf, vram, 64);
                charConvertIndex = (charConvertIndex + 1) % 4;
                vram += 64;
                self->nextFreeChar++;
                if (self->nextFreeChar > 223) {
                    self->nextFreeChar = 223;
                    for (u32 q = k; q < size >> 5; q++) {
                        used[q] = 0;
                    }
                }
            }
            chr += 32;
        }
    }
    CellDataView* cell = (CellDataView*)sprite->getCell();
    const u16* oam = (const u16*)cell->pOamAttrArrayHead;
    int charNo = 0;
    for (u16 n = cell->numOAMAttrs; n != 0; n--, oam += 3) {
        int k = (oam[1] >> 14) | ((oam[0] & 0xc000) >> 12);
        int w = objWidths[k];
        int objHeight = objHeights[k];
        s16 oy = oam[0] & 0xff;
        s16 ox = oam[1] & 0x1ff;
        if (oy & 0x80) {
            oy |= 0xff00;
        }
        if (ox & 0x100) {
            ox |= 0xfe00;
        }
        for (int ry = 0; ry < objHeight / 8; ry++) {
            for (int rx = 0; rx < w / 8; rx++) {
                u8 tile = 0;
                if (used[charNo]) {
                    tile = slot;
                    slot++;
                }
                setPlacedTile(self, (ox >> 3) + (tx + rx), (oy >> 3) + (ty + ry), tile);
                charNo++;
            }
        }
    }
    self->dirty = 1;
}
