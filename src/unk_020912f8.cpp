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

// REVISIT: a view of the sprite context Visual2dSpriteContextFast (src/unk_02081fd0.cpp), the parts
// read here; getCell and getCellChars are its member functions there.
struct Unk_020918c4_Pal {
    u8 unk_00[0x14];
    NNSG2dPaletteData* unk_14;
};
struct Visual2dSpriteContextFast {
    NNSG2dCellData* getCell();
    void getCellChars(u8** chr, u32* size);
    u8 unk_00[0x20];
    Unk_020918c4_Pal* unk_20;
};
typedef Visual2dSpriteContextFast Unk_020918c4_Sprite;

extern "C" {

// The OBJ sizes in pixels, by shape << 2 | size (src/unk_02081fd0's, in DTCM).
extern s16 objWidths[16];
extern s16 objHeights[16];

void func_02091770(Visual2dTileMapContextExtended* p, int bg);
void func_02091624(Visual2dTileMapContextExtended* p);
void func_020915f4(Visual2dTileMapContextExtended* p);
void func_020913ac(Visual2dTileMapContextExtended* p, Unk_020918c4_Sprite* q, const VecFx32* pos, int pal);
void func_02091354(Visual2dTileMapContextExtended* p, int x, int y, u8 v);
void func_02091344(Visual2dTileMapContextExtended* p, u32 i, u16 v);
u8 func_020912f8(Visual2dTileMapContextExtended* p, int x, int y);
}

// EVIDENCE: the pool of Visual2dTileMapContextExtended, named "dsVisual2dTileMapContextExtended". Was
//   data_020ffc18.
Unk_020fbef4 extendedMapContextPool(2, "dsVisual2dTileMapContextExtended");

Visual2dTileMapContextExtended::Visual2dTileMapContextExtended(int bg)
    : unk_10(0), unk_14(0), unk_18(0), unk_1C(0), unk_20(0), unk_24(0), unk_28(0), unk_29(0), unk_2A(0), unk_2B(0),
      unk_2C(0) {
    func_02091770(this, bg);
}

Visual2dTileMapContextExtended::~Visual2dTileMapContextExtended() {
    if (unk_18 != 0) {
        *unk_18 = 0;
    }
    delete[] unk_1C;
    delete[] unk_20;
    delete[] unk_24;
}

extern "C" {

// A BG control register (REG_BGxCNT).
struct Unk_020918c4_BgCnt {
    u16 priority : 2;
    u16 charBase : 4;
    u16 mosaic : 1;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 extPltt : 1;
    u16 screenSize : 2;
};

void func_02091770(Visual2dTileMapContextExtended* p, int bg) {
    volatile Unk_020918c4_BgCnt* cnt;
    if (bg <= 3) {
        cnt = (volatile Unk_020918c4_BgCnt*)REG_BG0CNT_ADDR + bg;
    } else {
        cnt = (volatile Unk_020918c4_BgCnt*)REG_DB_BG0CNT_ADDR + (bg - 4);
    }
    p->unk_08 = cnt->screenBase;
    p->unk_0C = cnt->charBase;
    if (bg <= 3) {
        p->unk_10 = (u16*)(p->unk_08 * 0x800 + HW_BG_VRAM);
        p->unk_18 = (u32*)REG_BG0OFS_ADDR + bg;
        p->unk_14 = (void*)(p->unk_0C * 0x4000 + HW_BG_VRAM);
        p->unk_04 = 0;
    } else {
        p->unk_10 = (u16*)(p->unk_08 * 0x800 + HW_DB_BG_VRAM);
        p->unk_18 = (u32*)REG_DB_BG0OFS_ADDR + (bg - 4);
        p->unk_14 = (void*)(p->unk_0C * 0x4000 + HW_DB_BG_VRAM);
        p->unk_04 = 1;
    }
    p->unk_1C = new u16[0x300];
    for (int i = 0; i < 0x300; i++) {
        p->unk_1C[i] = i;
    }
    p->unk_28 = 1;
    p->unk_20 = new u8[0xc000];
    p->unk_24 = new u16[0x100];
    func_020915f4(p);
}

void func_02091624(Visual2dTileMapContextExtended* p) {
    if (p->unk_2C) {
        if (p->unk_04 == 0) {
            GX_SetVisiblePlane(GX_GetVisiblePlane() & ~GX_PLANEMASK_BG2);
        } else {
            GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~GX_PLANEMASK_BG2);
        }
        p->unk_2C = 0;
    }
    if (p->unk_28) {
        DC_FlushRange(p->unk_1C, 0x600);
        MI_DmaCopy16(3, p->unk_1C, p->unk_10, 0x600);
        p->unk_28 = 0;
    }
    if (p->unk_29) {
        DC_FlushRange(p->unk_20, 0x1000);  // only the first 0x1000 bytes of the 0xc000 copied
        MI_DmaCopy16(3, p->unk_20, p->unk_14, 0xc000);
        p->unk_29 = 0;
    }
    if (p->unk_2A) {
        if (p->unk_04 == 0) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(p->unk_24, 0x4000, 0x200);
            GX_EndLoadBGExtPltt();
        } else {
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt(p->unk_24, 0x4000, 0x200);
            GXS_EndLoadBGExtPltt();
        }
        p->unk_2A = 0;
    }
    if (p->unk_2B) {
        if (p->unk_04 == 0) {
            GX_SetVisiblePlane(GX_GetVisiblePlane() | GX_PLANEMASK_BG2);
        } else {
            GXS_SetVisiblePlane(GXS_GetVisiblePlane() | GX_PLANEMASK_BG2);
        }
        p->unk_2B = 0;
    }
}

// Clears the bitmap and hides the BG.
void func_020915f4(Visual2dTileMapContextExtended* p) {
    MI_CpuClear16(p->unk_20, 0xc000);
    p->unk_29 = 1;
    p->unk_28 = 1;
    p->unk_2B = 0;
    p->unk_2C = 1;
}

// Draws the sprite's cell into the bitmap at pos (its pixels of colour 0 are left out), in palette pal for a 16-colour
// cell (0..15), and takes the sprite's palette.
void func_020913ac(Visual2dTileMapContextExtended* p, Unk_020918c4_Sprite* q, const VecFx32* pos, int pal) {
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
                    u8* dst = p->unk_20 + (dx / 8 + (dy / 8) * 32) * 64 + ((dx & 7) + (dy & 7) * 8);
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
                    p->unk_29 = 1;
                    p->unk_2B = 1;
                }
            }
        }
    }
    if (q->unk_20 != 0) {
        NNSG2dPaletteData* d = q->unk_20->unk_14;
        void* raw = d->pRawData;
        DC_FlushRange(raw, d->szByte);
        MI_DmaCopy16(3, raw, p->unk_24, 0x200);
        p->unk_2A = 1;
        p->unk_2B = 1;
    }
}

void func_02091354(Visual2dTileMapContextExtended* p, int x, int y, u8 v) {
    if (x < 0 || x > 255 || y < 0 || y > 191) {
        return;
    }
    int tx = x / 8;
    int ty = y / 8;
    u8* s = p->unk_20 + tx * 64 + ty * 0x800;
    s += (y & 7) * 8;
    s[x & 7] = v;
    p->unk_29 = 1;
    p->unk_2B = 1;
}

void func_02091344(Visual2dTileMapContextExtended* p, u32 i, u16 v) {
    p->unk_24[i] = v;
    p->unk_2A = 1;
}

u8 func_020912f8(Visual2dTileMapContextExtended* p, int x, int y) {
    if (x < 0 || x > 255 || y < 0 || y > 191) {
        return 0;
    }
    int tx = x / 8;
    int ty = y / 8;
    u8* s = p->unk_20 + tx * 64 + ty * 0x800;
    s += (y & 7) * 8;
    return s[x & 7];
}

}  // extern "C"
