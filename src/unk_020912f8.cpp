// 0x020912f8..0x02091904 (.text), 0x020d400c (.init), 0x020db650 (.ctor), 0x020e1300..0x020e1334 (.data),
// 0x020ffc0c..0x020ffc44 (.bss): one translation unit, Thumb.
//
// Visual2dTileMapContextExtended (src/unk_020918c4.h), the bitmap BG of each screen, and its pool extendedMapContextPool
// ("dsVisual2dTileMapContextExtended"). The functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_020918c4.h"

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

// EVIDENCE: a view of SpritePalette (paletteData at 0x14, as src/unk_02081fd0.cpp's). Was Unk_020918c4_Pal.
struct SpritePaletteView {
    u8 unk_00[0x14];
    NNSG2dPaletteData* unk_14;
};
// REVISIT: a view of the sprite context Visual2dSpriteContextFast (src/unk_02081fd0.cpp), the parts
// read here; getCell and getCellChars are its member functions there.
struct Visual2dSpriteContextFast {
    NNSG2dCellData* getCell();
    void getCellChars(u8** chr, u32* size);
    u8 unk_00[0x20];
    SpritePaletteView* palette;  // See src/unk_02081fd0.cpp. Was unk_20.
};
typedef Visual2dSpriteContextFast Unk_020918c4_Sprite;

extern "C" {

// The OBJ sizes in pixels, by shape << 2 | size (src/unk_02081fd0's, in DTCM).
extern s16 objWidths[16];
extern s16 objHeights[16];

void bitmapBgInit(Visual2dTileMapContextExtended* p, int bg);
void bitmapBgFlush(Visual2dTileMapContextExtended* p);
void bitmapBgClear(Visual2dTileMapContextExtended* p);
void bitmapBgDrawSprite(Visual2dTileMapContextExtended* p, Unk_020918c4_Sprite* q, const VecFx32* pos, int pal);
void bitmapBgSetPixel(Visual2dTileMapContextExtended* p, int x, int y, u8 v);
void bitmapBgSetColor(Visual2dTileMapContextExtended* p, u32 paletteIndex, u16 v);
u8 bitmapBgGetPixel(Visual2dTileMapContextExtended* p, int x, int y);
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
    u16 extPltt : 1;
    u16 screenSize : 2;
};

// EVIDENCE: the constructor's work: the BG's screen and character bases from its BGxCNT, the VRAM and offset
//   register addresses, the screen (tiles in order), bitmap and palette buffers, then bitmapBgClear. Was
//   func_02091770.
void bitmapBgInit(Visual2dTileMapContextExtended* p, int bg) {
    volatile BgControl* cnt;
    if (bg <= 3) {
        cnt = (volatile BgControl*)REG_BG0CNT_ADDR + bg;
    } else {
        cnt = (volatile BgControl*)REG_DB_BG0CNT_ADDR + (bg - 4);
    }
    p->screenBase = cnt->screenBase;
    p->charBase = cnt->charBase;
    if (bg <= 3) {
        p->screenVram = (u16*)(p->screenBase * 0x800 + HW_BG_VRAM);
        p->scrollReg = (u32*)REG_BG0OFS_ADDR + bg;
        p->charVram = (void*)(p->charBase * 0x4000 + HW_BG_VRAM);
        p->subScreen = 0;
    } else {
        p->screenVram = (u16*)(p->screenBase * 0x800 + HW_DB_BG_VRAM);
        p->scrollReg = (u32*)REG_DB_BG0OFS_ADDR + (bg - 4);
        p->charVram = (void*)(p->charBase * 0x4000 + HW_DB_BG_VRAM);
        p->subScreen = 1;
    }
    p->screen = new u16[0x300];
    for (int i = 0; i < 0x300; i++) {
        p->screen[i] = i;
    }
    p->screenDirty = 1;
    p->bitmap = new u8[0xc000];
    p->palette = new u16[0x100];
    bitmapBgClear(p);
}

// EVIDENCE: copies what changed to VRAM (screen, bitmap, extended palette) and shows/hides BG 2; the graphics
//   manager's drawFrame calls it for each bitmap BG. Was func_02091624.
void bitmapBgFlush(Visual2dTileMapContextExtended* p) {
    if (p->hide) {
        if (p->subScreen == 0) {
            GX_SetVisiblePlane(GX_GetVisiblePlane() & ~GX_PLANEMASK_BG2);
        } else {
            GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~GX_PLANEMASK_BG2);
        }
        p->hide = 0;
    }
    if (p->screenDirty) {
        DC_FlushRange(p->screen, 0x600);
        MI_DmaCopy16(3, p->screen, p->screenVram, 0x600);
        p->screenDirty = 0;
    }
    if (p->bitmapDirty) {
        DC_FlushRange(p->bitmap, 0x1000);  // only the first 0x1000 bytes of the 0xc000 copied
        MI_DmaCopy16(3, p->bitmap, p->charVram, 0xc000);
        p->bitmapDirty = 0;
    }
    if (p->paletteDirty) {
        if (p->subScreen == 0) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(p->palette, 0x4000, 0x200);
            GX_EndLoadBGExtPltt();
        } else {
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(p->palette, 0x4000, 0x200);
            GXS_EndLoadBGExtPltt();
        }
        p->paletteDirty = 0;
    }
    if (p->show) {
        if (p->subScreen == 0) {
            GX_SetVisiblePlane(GX_GetVisiblePlane() | GX_PLANEMASK_BG2);
        } else {
            GXS_SetVisiblePlane(GXS_GetVisiblePlane() | GX_PLANEMASK_BG2);
        }
        p->show = 0;
    }
}

// Clears the bitmap and hides the BG.
// EVIDENCE: see the line above (MI_CpuClear16 of the bitmap, hide set). Was func_020915f4.
void bitmapBgClear(Visual2dTileMapContextExtended* p) {
    MI_CpuClear16(p->bitmap, 0xc000);
    p->bitmapDirty = 1;
    p->screenDirty = 1;
    p->show = 0;
    p->hide = 1;
}

// Draws the sprite's cell into the bitmap at pos (its pixels of colour 0 are left out), in palette pal for a 16-colour
// cell (0..15), and takes the sprite's palette.
// EVIDENCE: see the lines above (the cell's OAM entries' characters written into the bitmap). Was func_020913ac.
void bitmapBgDrawSprite(Visual2dTileMapContextExtended* p, Unk_020918c4_Sprite* q, const VecFx32* pos, int pal) {
    u8* chr = 0;
    u32 size = 0;
    q->getCellChars(&chr, &size);
    NNSG2dCellData* cell = q->getCell();
    const u16* oam = (const u16*)cell->pOamAttrArray;
    for (u16 n = cell->numOAMAttrs; n != 0; n--, oam += 3) {
        int idx = (oam[1] >> 14) | ((oam[0] & 0xc000) >> 12);
        int w = objWidths[idx];
        int h = objHeights[idx];
        s16 y = oam[0] & 0xff;
        s16 x = oam[1] & 0x1ff;
        s16 name = oam[2] & 0x3ff;
        if (y & 0x80) {
            y |= 0xff00;
        }
        if (x & 0x100) {
            x |= 0xfe00;
        }
        for (int row = 0; row < h; row++) {
            for (int col = 0; col < w; col++) {
                int dx = x + ((pos->x >> FX32_SHIFT) + col);
                int dy = y + ((pos->y >> FX32_SHIFT) + row);
                if (dx >= 0 && dx < 256 && dy >= 0 && dy < 192) {
                    u8* dst = p->bitmap + (dx / 8 + (dy / 8) * 32) * 64 + ((dx & 7) + (dy & 7) * 8);
                    int c = col / 8 + (row / 8) * (w / 8);  // the character in the cell's characters
                    if (pal >= 0 && pal < 16) {
                        c += name;
                        u8* s = chr;
                        s += c * 32;
                        s += (col & 7) / 2 + (row & 7) * 4;
                        u8 v;
                        if (col & 1) {
                            v = *s >> 4;
                        } else {
                            v = *s & 0xf;
                        }
                        if (v != 0) {
                            *dst = v | (pal << 4);
                        }
                    } else {
                        c += name >> 1;
                        u8* s = chr;
                        s += c * 64;
                        u8 v = s[(col & 7) + (row & 7) * 8];
                        if (v != 0) {
                            *dst = v;
                        }
                    }
                    p->bitmapDirty = 1;
                    p->show = 1;
                }
            }
        }
    }
    if (q->palette != 0) {
        NNSG2dPaletteData* d = q->palette->unk_14;
        void* raw = d->pRawData;
        DC_FlushRange(raw, d->szByte);
        MI_DmaCopy16(3, raw, p->palette, 0x200);
        p->paletteDirty = 1;
        p->show = 1;
    }
}

// EVIDENCE: writes v at pixel (x, y) of the bitmap (0..255, 0..191), marking it to be copied. Was func_02091354.
void bitmapBgSetPixel(Visual2dTileMapContextExtended* p, int x, int y, u8 v) {
    if (x < 0 || x > 255 || y < 0 || y > 191) {
        return;
    }
    int tx = x / 8;
    int ty = y / 8;
    u8* s = p->bitmap + tx * 64 + ty * 0x800;
    s += (y & 7) * 8;
    s[x & 7] = v;
    p->bitmapDirty = 1;
    p->show = 1;
}

// EVIDENCE: palette colour paletteIndex = v, marking the palette to be copied. Was func_02091344.
void bitmapBgSetColor(Visual2dTileMapContextExtended* p, u32 paletteIndex, u16 v) {
    p->palette[paletteIndex] = v;
    p->paletteDirty = 1;
}

// EVIDENCE: the bitmap's pixel at (x, y), 0 outside. Was func_020912f8.
u8 bitmapBgGetPixel(Visual2dTileMapContextExtended* p, int x, int y) {
    if (x < 0 || x > 255 || y < 0 || y > 191) {
        return 0;
    }
    int tx = x / 8;
    int ty = y / 8;
    u8* s = p->bitmap + tx * 64 + ty * 0x800;
    s += (y & 7) * 8;
    return s[x & 7];
}

}  // extern "C"
