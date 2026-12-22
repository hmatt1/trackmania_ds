// 0x020912f8..0x02091904 (.text), 0x020d400c (.init), 0x020db650 (.ctor), 0x020e1300..0x020e1334 (.data),
// 0x020ffc0c..0x020ffc44 (.bss): one translation unit, Thumb.
//
// Visual2dTileMapContextExtended (src/graphics/visual2d_tile_map_context_extended.h), the bitmap BG of each screen, and its pool extendedMapContextPool
// ("dsVisual2dTileMapContextExtended"). The functions come in the reverse of their order here.
#include <nitro.h>

#include "visual2d_tile_map_context_extended.h"
#include "vec2.h"

// NitroSystem G2D's cell and palette data (nnsys/g2d/fmt/g2d_Cell_data.h, g2d_Character_data.h), the parts used here.
struct NNSG2dCellData {
    u16 numOAMAttrs;
    u16 cellAttr;
    void* pOamAttrArray;
};
struct NNSG2dPaletteData {
    u32 fmt;
    BOOL bExtendedPlt;
    u32 szByte;
    void* pRawData;
};

// EVIDENCE: a view of SpritePalette (paletteData at 0x14, as src/graphics/visual2d_sprite_context_fast.cpp's). Was Unk_020918c4_Pal.
struct SpritePaletteView {
    u8 unk_00[0x14];
    NNSG2dPaletteData* nnsPaletteData;  // EVIDENCE: the sprite's palette data (read as sprite->palette->nnsPaletteData, used for pRawData/szByte). Was unk_14.
};
// REVISIT: a view of the sprite context Visual2dSpriteContextFast (src/graphics/visual2d_sprite_context_fast.cpp), the parts
// read here; getCell and getCellChars are its member functions there.
struct Visual2dSpriteContextFast {
    NNSG2dCellData* getCell();
    void getCellChars(u8** chr, u32* size);
    u8 unk_00[0x20];
    SpritePaletteView* palette;  // See src/graphics/visual2d_sprite_context_fast.cpp. Was unk_20.
};
typedef Visual2dSpriteContextFast SpriteContextFast;

extern "C" {

// The OBJ sizes in pixels, by shape << 2 | size (src/unk_02081fd0's, in DTCM).
extern s16 objWidths[16];
extern s16 objHeights[16];

void bitmapBgInit(Visual2dTileMapContextExtended* self, int bg);
void bitmapBgFlush(Visual2dTileMapContextExtended* self);
void bitmapBgClear(Visual2dTileMapContextExtended* self);
void bitmapBgDrawSprite(Visual2dTileMapContextExtended* self, SpriteContextFast* sprite, const FxVec2* pos, int pal);
void bitmapBgSetPixel(Visual2dTileMapContextExtended* self, int x, int y, u8 pixel);
void bitmapBgSetColor(Visual2dTileMapContextExtended* self, u32 paletteIndex, u16 color);
u8 bitmapBgGetPixel(Visual2dTileMapContextExtended* self, int x, int y);
}

// EVIDENCE: the pool of Visual2dTileMapContextExtended, named "dsVisual2dTileMapContextExtended". Was
//   data_020ffc18.
ObjectPool extendedMapContextPool(2, "dsVisual2dTileMapContextExtended");

Visual2dTileMapContextExtended::Visual2dTileMapContextExtended(int bg)
    : screenVram(0), charVram(0), scrollReg(0), screen(0), bitmap(0), palette(0), screenDirty(0), bitmapDirty(0), paletteDirty(0), show(0),
      hide(0) {
    bitmapBgInit(this, bg);
}

Visual2dTileMapContextExtended::~Visual2dTileMapContextExtended() {
    if (scrollReg != 0) {
        *scrollReg = 0;
    }
    delete[] screen;
    delete[] bitmap;
    delete[] palette;
}

extern "C" {

// A BG control register (REG_BGxCNT).
// EVIDENCE: a BG control register (REG_BGxCNT) by its bit fields. Was Unk_020918c4_BgCnt.
struct BgControl {
    u16 priority : 2;
    u16 charBase : 4;
    u16 mosaic : 1;
    u16 colorMode : 1;
    u16 screenBase : 5;
    // EVIDENCE: bit 13, the area-over flag on BG2/BG3 (it selects the extended palette slot only on BG0/BG1); the
    //   only contexts made are BG2 and BG6 (sub BG2, GraphicsManager). Nothing reads it. Was extPltt.
    u16 areaOver : 1;
    u16 screenSize : 2;
};

// EVIDENCE: the constructor's work: the BG's screen and character bases from its BGxCNT, the VRAM and offset
//   register addresses, the screen (tiles in order), bitmap and palette buffers, then bitmapBgClear. Was
//   func_02091770.
void bitmapBgInit(Visual2dTileMapContextExtended* self, int bg) {
    volatile BgControl* cnt;
    if (bg <= 3) {
        cnt = (volatile BgControl*)REG_BG0CNT_ADDR + bg;
    } else {
        cnt = (volatile BgControl*)REG_DB_BG0CNT_ADDR + (bg - 4);
    }
    self->screenBase = cnt->screenBase;
    self->charBase = cnt->charBase;
    if (bg <= 3) {
        self->screenVram = (u16*)(self->screenBase * 0x800 + HW_BG_VRAM);
        self->scrollReg = (u32*)REG_BG0OFS_ADDR + bg;
        self->charVram = (void*)(self->charBase * 0x4000 + HW_BG_VRAM);
        self->subScreen = 0;
    } else {
        self->screenVram = (u16*)(self->screenBase * 0x800 + HW_DB_BG_VRAM);
        self->scrollReg = (u32*)REG_DB_BG0OFS_ADDR + (bg - 4);
        self->charVram = (void*)(self->charBase * 0x4000 + HW_DB_BG_VRAM);
        self->subScreen = 1;
    }
    self->screen = new u16[0x300];
    for (int i = 0; i < 0x300; i++) {
        self->screen[i] = i;
    }
    self->screenDirty = 1;
    self->bitmap = new u8[0xc000];
    self->palette = new u16[0x100];
    bitmapBgClear(self);
}

// EVIDENCE: copies what changed to VRAM (screen, bitmap, extended palette) and shows/hides BG 2; the graphics
//   manager's drawFrame calls it for each bitmap BG. Was func_02091624.
void bitmapBgFlush(Visual2dTileMapContextExtended* self) {
    if (self->hide) {
        if (self->subScreen == 0) {
            GX_SetVisiblePlane(GX_GetVisiblePlane() & ~GX_PLANEMASK_BG2);
        } else {
            GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~GX_PLANEMASK_BG2);
        }
        self->hide = 0;
    }
    if (self->screenDirty) {
        DC_FlushRange(self->screen, 0x600);
        MI_DmaCopy16(3, self->screen, self->screenVram, 0x600);
        self->screenDirty = 0;
    }
    if (self->bitmapDirty) {
        DC_FlushRange(self->bitmap, 0x1000);  // only the first 0x1000 bytes of the 0xc000 copied
        MI_DmaCopy16(3, self->bitmap, self->charVram, 0xc000);
        self->bitmapDirty = 0;
    }
    if (self->paletteDirty) {
        if (self->subScreen == 0) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(self->palette, 0x4000, 0x200);
            GX_EndLoadBGExtPltt();
        } else {
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(self->palette, 0x4000, 0x200);
            GXS_EndLoadBGExtPltt();
        }
        self->paletteDirty = 0;
    }
    if (self->show) {
        if (self->subScreen == 0) {
            GX_SetVisiblePlane(GX_GetVisiblePlane() | GX_PLANEMASK_BG2);
        } else {
            GXS_SetVisiblePlane(GXS_GetVisiblePlane() | GX_PLANEMASK_BG2);
        }
        self->show = 0;
    }
}

// Clears the bitmap and hides the BG.
// EVIDENCE: see the line above (MI_CpuClear16 of the bitmap, hide set). Was func_020915f4.
void bitmapBgClear(Visual2dTileMapContextExtended* self) {
    MI_CpuClear16(self->bitmap, 0xc000);
    self->bitmapDirty = 1;
    self->screenDirty = 1;
    self->show = 0;
    self->hide = 1;
}

// Draws the sprite's cell into the bitmap at pos (its pixels of colour 0 are left out), in palette pal for a 16-colour
// cell (0..15), and takes the sprite's palette.
// EVIDENCE: see the lines above (the cell's OAM entries' characters written into the bitmap). Was func_020913ac.
void bitmapBgDrawSprite(Visual2dTileMapContextExtended* self, SpriteContextFast* sprite, const FxVec2* pos, int pal) {
    u8* chr = 0;
    u32 size = 0;
    sprite->getCellChars(&chr, &size);
    NNSG2dCellData* cell = sprite->getCell();
    const u16* oam = (const u16*)cell->pOamAttrArray;
    for (u16 n = cell->numOAMAttrs; n != 0; n--, oam += 3) {
        int idx = (oam[1] >> 14) | ((oam[0] & 0xc000) >> 12);
        int w = objWidths[idx];
        int objHeight = objHeights[idx];
        s16 y = oam[0] & 0xff;
        s16 x = oam[1] & 0x1ff;
        s16 name = oam[2] & 0x3ff;
        if (y & 0x80) {
            y |= 0xff00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        for (int row = 0; row < objHeight; row++) {
            for (int col = 0; col < w; col++) {
                int dx = x + ((pos->x >> FX32_SHIFT) + col);
                int dy = y + ((pos->y >> FX32_SHIFT) + row);
                if (dx >= 0 && dx < 256 && dy >= 0 && dy < 192) {
                    u8* dst = self->bitmap + (dx / 8 + (dy / 8) * 32) * 64 + ((dx & 7) + (dy & 7) * 8);
                    int charIndex = col / 8 + (row / 8) * (w / 8);  // the character in the cell's characters
                    if (pal >= 0 && pal < 16) {
                        charIndex += name;
                        u8* src = chr;
                        src += charIndex * 32;
                        src += (col & 7) / 2 + (row & 7) * 4;
                        u8 pixel;
                        if (col & 1) {
                            pixel = *src >> 4;
                        } else {
                            pixel = *src & 0xf;
                        }
                        if (pixel != 0) {
                            *dst = pixel | (pal << 4);
                        }
                    } else {
                        charIndex += name >> 1;
                        u8* src = chr;
                        src += charIndex * 64;
                        u8 pixel = src[(col & 7) + (row & 7) * 8];
                        if (pixel != 0) {
                            *dst = pixel;
                        }
                    }
                    self->bitmapDirty = 1;
                    self->show = 1;
                }
            }
        }
    }
    if (sprite->palette != 0) {
        NNSG2dPaletteData* paletteData = sprite->palette->nnsPaletteData;
        void* raw = paletteData->pRawData;
        DC_FlushRange(raw, paletteData->szByte);
        MI_DmaCopy16(3, raw, self->palette, 0x200);
        self->paletteDirty = 1;
        self->show = 1;
    }
}

// EVIDENCE: writes `pixel` at pixel (x, y) of the bitmap (0..255, 0..191), marking it to be copied. Was func_02091354.
void bitmapBgSetPixel(Visual2dTileMapContextExtended* self, int x, int y, u8 pixel) {
    if (x < 0 || x > 255 || y < 0 || y > 191) {
        return;
    }
    int tx = x / 8;
    int ty = y / 8;
    u8* row = self->bitmap + tx * 64 + ty * 0x800;
    row += (y & 7) * 8;
    row[x & 7] = pixel;
    self->bitmapDirty = 1;
    self->show = 1;
}

// EVIDENCE: palette colour paletteIndex = color, marking the palette to be copied. Was func_02091344.
void bitmapBgSetColor(Visual2dTileMapContextExtended* self, u32 paletteIndex, u16 color) {
    self->palette[paletteIndex] = color;
    self->paletteDirty = 1;
}

// EVIDENCE: the bitmap's pixel at (x, y), 0 outside. Was func_020912f8.
u8 bitmapBgGetPixel(Visual2dTileMapContextExtended* self, int x, int y) {
    if (x < 0 || x > 255 || y < 0 || y > 191) {
        return 0;
    }
    int tx = x / 8;
    int ty = y / 8;
    u8* row = self->bitmap + tx * 64 + ty * 0x800;
    row += (y & 7) * 8;
    return row[x & 7];
}

}  // extern "C"
