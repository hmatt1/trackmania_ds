// 0x0207eacc..0x02080cf4 (.text), 0x020d3d98 (.init), 0x020db630 (.ctor), 0x020e0dd0..0x020e0e2c (.data),
// 0x020fc3a8..0x020fc3e0 (.bss): one translation unit, ARM.
//
// Visual2dTileMapContext (src/unk_02080778.h), the 2D map context of a layer element of type 3, and its pool mapContextPool
// ("dsVisual2dTileMapContext"). The functions come in the reverse of their order here, then the copies of the tables'
// release (0x02080c4c, 0x02080ca0).
// REVISIT: unk_02046e5c.h has a view of Visual2dTileMapContext (what the graphics manager uses); this file renames it with a
// #define while including the header.
#include <nitro.h>
#include <string.h>
#include <vector>
#include <new>

#define Visual2dTileMapContext Unk_02080778_View
#include "unk_02046e5c.h"
#undef Visual2dTileMapContext
#include "unk_0204c114_impl.h"
#include "unk_02080778.h"

extern "C" GraphicsManager* graphicsManagerObject;

#include <nitro/code32.h>

extern "C" {
void clearTileMap(Visual2dTileMapContext* p);
void flushTileMap(Visual2dTileMapContext* p);
void updateTileMap(Visual2dTileMapContext* p);
void placeTiles(Visual2dTileMapContext* p, Unk_0207179c_18* scr, int sx, int sy, int dx, int dy, int w, int h);
void releaseTiles(Visual2dTileMapContext* p, int x, int y, int w, int h);
BOOL wrapRect(Visual2dTileMapContext* p, Unk_02080778_R* r);
BOOL wrapPosition(Visual2dTileMapContext* p, Unk_02080778_P* pt);
int getUpdateRects(Visual2dTileMapContext* p, Unk_02080778_R* r);
int splitRect(Visual2dTileMapContext* p, Unk_02080778_R* r);
BOOL clampPosition(Visual2dTileMapContext* p);
void setTileMapColor(Visual2dTileMapContext* p, int i, u16 v);
void hideTileMap(Visual2dTileMapContext* p);
void showTileMap(Visual2dTileMapContext* p);
void initTileMap(Visual2dTileMapContext* p, int bg);
}

// A BG offset register's value.
static inline u32 Unk_bgOfs(int h, int v) { return (h & 0x1ff) | (v & 0x1ff) << 16; }

// EVIDENCE: the pool of Visual2dTileMapContext, named "dsVisual2dTileMapContext". Was data_020fc3b4.
ObjectPool mapContextPool(4, "dsVisual2dTileMapContext");

Visual2dTileMapContext::Visual2dTileMapContext(void* a, Visual2dMap* p)
    : screen(0), chars(0), palette(0), lastX(0xfffff), lastY(0xffffe), vramScreen(0), vramChars(0), offsetReg(0), placed(0),
      changedPalette(0), charArea(0), paletteDirty(0), flipped(0), extendedPalette(0), map(p) {
    Visual2dMap* e = map;
    u32 bg = e->bgLayer;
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
    if (e->hasPalette) {
        paletteHandle = ResourceTable<MapPaletteTable>::Single::getInstance()->get(e->paletteName, 0);
        if (paletteHandle.p.ptr != 0) {
            palette = (MapPalette*)paletteHandle.p.ptr;
        } else {
            palette = 0;
        }
    }
    bool ok = false;
    if (screenHandle.p.ptr != 0 && screenHandle.p.ptr->loaded != 0) {
        ok = true;
    }
    if (ok) {
        initTileMap(this, bg);
    }
}

Visual2dTileMapContext::~Visual2dTileMapContext() {
    map->visible = 0;
    hideTileMap(this);
    if (offsetReg != 0) {
        *offsetReg = 0;
    }
    delete[] placed;
    placed = 0;
    delete[] changedPalette;
    changedPalette = 0;
}

// EVIDENCE: reads the BG's control register (screen and character base), sets the VRAM addresses, offset
//   register, character area and palette mode, clears the BG and allocates placed. Was func_020800b4.
void initTileMap(Visual2dTileMapContext* p, int bg) {
    volatile GXBg01Control* cnt;
    if (bg <= 3) {
        cnt = (volatile GXBg01Control*)&reg_G2_BG0CNT + bg;
    } else {
        cnt = (volatile GXBg01Control*)&reg_G2S_DB_BG0CNT + (bg - 4);
    }
    p->screenBase = cnt->screenBase;
    p->charBase = cnt->charBase;
    int w = (u16)p->screen->screenData.width;
    int h = (u16)p->screen->screenData.height;
    p->width = w;
    p->height = h;
    p->widthTiles = w >> 3;
    p->heightTiles = h >> 3;
    GraphicsManager* gm = graphicsManagerObject;
    if (bg <= 3) {
        p->vramScreen = (u16*)(HW_BG_VRAM + p->screenBase * 0x800);
        p->offsetReg = (u32*)&reg_G2_BG0OFS + bg;
        p->vramChars = (void*)(HW_BG_VRAM + p->charBase * 0x4000);
        p->charArea = gm->getCharArea(0, bg);
        p->subScreen = 0;
        p->extendedPalette = gm->isExtendedBg(0) && (bg == 2 || bg == 3);
    } else {
        p->vramScreen = (u16*)(HW_DB_BG_VRAM + p->screenBase * 0x800);
        p->offsetReg = (u32*)&reg_G2S_DB_BG0OFS + (bg - 4);
        p->vramChars = (void*)(HW_DB_BG_VRAM + p->charBase * 0x4000);
        p->charArea = gm->getCharArea(1, bg - 4);
        p->subScreen = 1;
        p->extendedPalette = gm->isExtendedBg(1) && (bg == 6 || bg == 7);
    }
    MI_CpuClear16(p->vramChars, 0x20);
    MI_CpuClear16(p->vramScreen, 0x600);
    p->screen->unk_11 = 1;
    p->flipped = p->map->flipped;
    p->placedSize = p->map->fullScreen ? 0x400 : 0x35a;
    if (p->screen->screenData.wordEntries != 0) {
        p->placedSize *= 2;
    }
    u32 n = p->placedSize;
    if (n & 1) {
        n++;
    }
    if (p->placed != 0) {
        return;
    }
    p->placed = new u16[n];
    for (int i = 0; i < (int)n; i++) {
        p->placed[i] = 0xffff;
    }
}

// EVIDENCE: when the map becomes visible: takes BG palettes for its palette (or marks the palette for loading).
//   Was func_0207ff9c.
void showTileMap(Visual2dTileMapContext* p) {
    Visual2dMap* e = p->map;
    if (e->visible != 1) {
        return;
    }
    if (e->wasVisible) {
        return;
    }
    GraphicsManager* gm = graphicsManagerObject;
    if (e->unk_6C == 0xff && !p->extendedPalette) {
        PaletteSlots* s = gm->getBgPalette(p->subScreen);
        MapPalette* q = p->palette;
        for (int i = 0; i < q->usedPalettes; i++) {
            if (q->paletteSlots[p->subScreen][i] == -1) {
                p->palette->paletteSlots[p->subScreen][i] = paletteSlotsAcquire(s, q, i, 1);
            }
            q = p->palette;
        }
    } else if (e->unk_6D_0 || p->extendedPalette) {
        p->paletteDirty = 1;
    }
    e->wasVisible = e->visible;
}

// EVIDENCE: when the map is hidden: clearTileMap and gives its BG palettes back. Was func_0207fec0.
void hideTileMap(Visual2dTileMapContext* p) {
    Visual2dMap* e = p->map;
    if (e->visible != 0) {
        return;
    }
    if (e->wasVisible != 1) {
        return;
    }
    clearTileMap(p);
    if (e->unk_6C == 0xff && !p->extendedPalette) {
        PaletteSlots* s = graphicsManagerObject->getBgPalette(p->subScreen);
        MapPalette* q = p->palette;
        for (int i = 0; i < q->usedPalettes; i++) {
            if (q->paletteSlots[p->subScreen][i] != -1) {
                paletteSlotsRelease(s, q->paletteSlots[p->subScreen][i]);
                p->palette->paletteSlots[p->subScreen][i] = -1;
            }
            q = p->palette;
        }
    }
    e->wasVisible = e->visible;
}

// EVIDENCE: colour i of the map's palette set to v (a changed copy of the palette), loaded at the next flush.
//   Was func_0207fe4c.
void setTileMapColor(Visual2dTileMapContext* p, int i, u16 v) {
    if (p->changedPalette == 0) {
        p->changedPalette = new u16[0x100];
        if (p->palette != 0) {
            memcpy(p->changedPalette, p->palette->paletteData->unk_0C, 0x200);
        } else {
            memset(p->changedPalette, 0, 0x200);
        }
    }
    p->changedPalette[i] = v;
    p->paletteDirty = 1;
}

// EVIDENCE: for an axis in mode 2 (the map's wrapX / wrapY) clamps the position to the map; FALSE when both
//   were clamped. Was func_0207fd98.
BOOL clampPosition(Visual2dTileMapContext* p) {
    int n = 0;
    Visual2dMap* e = p->map;
    Unk_02080778_P* q = (Unk_02080778_P*)&e->posX;
    s32 x = q->unk_00;
    s32 y = q->unk_04;
    if (e->wrapX == 2) {
        if (x <= 0) {
            n++;
            x = 0;
        } else {
            s32 lim = (p->width - 0x100) * 0x1000;
            if (x >= lim) {
                n++;
                x = lim;
            }
        }
    }
    if (e->wrapY == 2) {
        if (y <= 0) {
            n++;
            y = 0;
        } else {
            s32 lim = (p->height - 0xc0) * 0x1000;
            if (y >= lim) {
                n++;
                y = lim;
            }
        }
    }
    if (n != 0) {
        Unk_02080778_P* q2 = (Unk_02080778_P*)&e->posX;
        q2->unk_00 = x;
        q2->unk_04 = y;
        if (n == 2) {
            return FALSE;
        }
    }
    return TRUE;
}

// EVIDENCE: splits the view rectangle r[1] where it crosses the map r[0]'s edges into r[2..] (edge flags 1, 2, 4,
//   8); returns the rectangle count. Was func_0207fba0.
int splitRect(Visual2dTileMapContext* p, Unk_02080778_R* r) {
    Unk_02080778_R* v = &r[1];
    Unk_02080778_R* q = &r[2];
    int n = 1;
    if (v->unk_10 <= r->unk_08) {
        return n;
    }
    if (v->unk_08 >= r->unk_10) {
        return n;
    }
    if (v->unk_0C <= r->unk_04) {
        return n;
    }
    if (v->unk_04 >= r->unk_0C) {
        return n;
    }
    int m = 0;
    if (v->unk_10 > r->unk_10 + 0x7000) {
        q->unk_00 = 8;
        q->unk_04 = v->unk_04;
        q->unk_08 = r->unk_10;
        q->unk_0C = v->unk_0C;
        q->unk_10 = v->unk_10;
        q++;
        v->unk_10 = r->unk_10;
        m++;
        n += 2;
    } else if (v->unk_08 < r->unk_08) {
        q->unk_00 = 4;
        q->unk_04 = v->unk_04;
        q->unk_08 = v->unk_08;
        q->unk_0C = v->unk_0C;
        q->unk_10 = r->unk_08 - 0x1000;
        q++;
        v->unk_08 = r->unk_08;
        m++;
        n += 2;
    }
    if (v->unk_04 < r->unk_04) {
        q->unk_00 = 1;
        q->unk_04 = v->unk_04;
        q->unk_08 = v->unk_08;
        q->unk_0C = r->unk_04;
        q->unk_10 = v->unk_10;
        q++;
        v->unk_04 = r->unk_04;
        if (m != 0) {
            r[2].unk_04 = r->unk_04 - 0x1000;
        }
        m++;
        n += 2;
    } else if (v->unk_0C > r->unk_0C) {
        q->unk_00 = 2;
        q->unk_04 = r->unk_0C;
        q->unk_08 = v->unk_08;
        q->unk_0C = v->unk_0C;
        q->unk_10 = v->unk_10;
        q++;
        v->unk_0C = r->unk_0C;
        if (m != 0) {
            r[2].unk_0C = r->unk_0C;
        }
        m++;
        n += 2;
    }
    if (m > 1) {
        q->unk_00 = r[2].unk_00 | r[3].unk_00;
        r[4].unk_04 = r[3].unk_04;
        r[4].unk_08 = r[2].unk_08;
        r[4].unk_0C = r[3].unk_0C;
        r[4].unk_10 = r[2].unk_10;
    }
    return n;
}

// EVIDENCE: the map and the view's rectangles (r[0], r[1], split by splitRect) from the clamped and wrapped
//   position. Was func_0207faa8.
int getUpdateRects(Visual2dTileMapContext* p, Unk_02080778_R* r) {
    Visual2dMap* e = p->map;
    BOOL in = clampPosition(p);
    // REVISIT: the element's position read through a pointer to it (unk_14/unk_18 are probably one struct)
    Unk_02080778_P* q = (Unk_02080778_P*)&e->posX;
    Unk_02080778_P pt(*q);
    Unk_02080778_R* v = &r[1];
    if (in) {
        wrapPosition(p, &pt);
        r[0].unk_00 = 0;
        r[0].unk_04 = 0;
        r[0].unk_08 = 0;
        r[0].unk_0C = p->width << 12;
        r[0].unk_10 = p->height << 12;
        v->unk_00 = 0;
        v->unk_04 = pt.unk_00 & ~0x7fff;
        v->unk_08 = pt.unk_04 & ~0x7fff;
        v->unk_0C = v->unk_04 + 0x108000;
        v->unk_10 = v->unk_08 + 0xc8000;
        return splitRect(p, r);
    }
    v->unk_00 = 0;
    v->unk_04 = pt.unk_00;
    v->unk_08 = pt.unk_04;
    v->unk_0C = v->unk_04 + 0x108000;
    v->unk_10 = v->unk_08 + 0xc8000;
    return 2;
}

// EVIDENCE: for an axis in mode 1 wraps the position into the map (modulo its size); TRUE when it did.
//   Was func_0207f99c.
BOOL wrapPosition(Visual2dTileMapContext* p, Unk_02080778_P* pt) {
    Visual2dMap* e = p->map;
    s32 w = p->width;
    s32 h = p->height;
    s32 W = w * 0x1000;
    s32 H = h * 0x1000;
    BOOL r = FALSE;
    if (e->wrapX == 1) {
        if (pt->unk_00 >= W) {
            r = TRUE;
            while (pt->unk_00 >= W) {
                pt->unk_00 -= W;
            }
        }
        if (pt->unk_00 < 0) {
            r = TRUE;
            while (pt->unk_00 < 0) {
                pt->unk_00 += W;
            }
        }
    }
    if (e->wrapY == 1) {
        if (pt->unk_04 >= H) {
            r = TRUE;
            while (pt->unk_04 >= H) {
                pt->unk_04 -= H;
            }
        }
        if (pt->unk_04 < 0) {
            r = TRUE;
            while (pt->unk_04 < 0) {
                pt->unk_04 += H;
            }
        }
    }
    return r;
}

// EVIDENCE: moves a rectangle past an edge to the map's other side (mode 1); TRUE when it is off a non-wrapping
//   map (mode 0), which flushTileMap then clears. Was func_0207f8c4.
BOOL wrapRect(Visual2dTileMapContext* p, Unk_02080778_R* r) {
    Visual2dMap* e = p->map;
    s32 dx = r->unk_0C - r->unk_04;
    s32 dy = r->unk_10 - r->unk_08;
    s32 w = p->width * 0x1000;
    s32 h = p->height * 0x1000;
    if (e->wrapX == 0) {
        if (r->unk_00 & 3) {
            return TRUE;
        }
    } else if (e->wrapX == 1) {
        if (r->unk_00 & 2) {
            r->unk_04 = 0;
            r->unk_0C = dx;
        } else if (r->unk_00 & 1) {
            r->unk_04 = w - dx;
            r->unk_0C = w;
        }
    }
    if (e->wrapY == 0) {
        if (r->unk_00 & 0xc) {
            return TRUE;
        }
    } else if (e->wrapY == 1) {
        if (r->unk_00 & 8) {
            r->unk_08 = 0;
            r->unk_10 = dy;
        } else if (r->unk_00 & 4) {
            r->unk_08 = h - dy;
            r->unk_10 = h;
        }
    }
    return FALSE;
}

// EVIDENCE: frees the characters of the placed tiles in the rectangle (charAreaRelease) and empties them.
//   Was func_0207f6f8.
void releaseTiles(Visual2dTileMapContext* p, int x, int y, int w, int h) {
    if (p->screen->screenData.wordEntries != 0) {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                int k = i < 32 ? i + (j << 5) : j + 0x340;
                k = k * 2 + 1;
                u16 v = p->placed[k];
                if (v != 0xffff) {
                    charAreaRelease(p->charArea, p->chars->charSlots[p->subScreen][v], 0);
                    p->placed[k] = 0xffff;
                }
            }
        }
    } else {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                int k = i < 32 ? i + (j << 5) : j + 0x340;
                u16 v = p->placed[k];
                u16 c = v & 0x3ff;
                if (v != 0xffff) {
                    charAreaRelease(p->charArea, c, 0);
                }
                p->placed[k] = 0xffff;
            }
        }
    }
}

// EVIDENCE: copies a rectangle of the map's screen into placed, allocating each new tile's character in the
//   character area (charAreaAdd) and freeing the replaced one, with palette and flip. Was func_0207f288.
void placeTiles(Visual2dTileMapContext* p, Unk_0207179c_18* scr, int sx, int sy, int dx, int dy, int w, int h) {
    u32 sw = (u32)scr->width >> 3;
    u32 sh = (u32)scr->height >> 3;
    int skip = sw - w;
    // REVISIT: volatile load keeps scr->entries hoisted before the wide-screen branch as in the ROM.
    u16* src = *(u16* volatile*)&scr->entries;
    int flip = p->flipped ? 0x400 : 0;
    u32 pal = p->map->unk_6C;
    if (scr->wordEntries != 0) {
        src += sy * sw + sx * 2;
        skip *= 2;
    } else {
        src += sy * sw + sx;
    }
    if (h != 0) {
        u16 c, k, t, cur;
        int row = dy << 5;
        u32 n = sw * sh;
        do {
            for (int x = dx; x < dx + w; x++) {
                if (scr->wordEntries == 0) {
                    if (flip != 0) {
                        int tmp;
                        if (x > 31 || dy > 23) {
                            tmp = 0x340;
                        } else {
                            tmp = (31 - x) + row;
                        }
                        k = tmp;
                    } else {
                        k = x < 32 ? x + row : dy + 0x340;
                    }
                    t = *src++;
                    cur = p->placed[k];
                    if (t != cur) {
                        u16 ti = t & 0x3ff;
                        c = p->chars->charSlots[p->subScreen][ti];
                        if (c == 0xffff) {
                            c = charAreaAdd(p->charArea, p->chars, ti);
                        } else {
                            p->charArea->counts[c]++;
                        }
                        if (cur != 0xffff) {
                            charAreaRelease(p->charArea, cur & 0x3ff, 1);
                        }
                        if (pal == 0xff && !p->extendedPalette) {
                            u32 m = p->palette->paletteSlots[p->subScreen][t >> 12] & 0xf;
                            p->placed[k] = c | ((t & 0xc00 ^ flip) | m << 12);
                        } else {
                            int pi = t >> 12;
                            u32 m = p->extendedPalette ? 0 : pi + pal & 0xf;
                            p->placed[k] = c | ((t & 0xc00 ^ flip) | m << 12);
                        }
                    }
                } else {
                    k = (x < 32 ? x + row : dy + 0x340) * 2;
                    int k1 = k + 1;
                    u16 t = src[0];
                    u16 cur = p->placed[k1];
                    u16 a = src[1];
                    src += 2;
                    if (t != cur) {
                        u16* tbl = p->chars->charSlots[p->subScreen];
                        u16 c = tbl[t];
                        if (c == 0xffff) {
                            if (cur != 0xffff) {
                                charAreaRelease(p->charArea, tbl[cur], 1);
                            }
                            c = charAreaAdd(p->charArea, p->chars, t);
                        } else {
                            p->charArea->counts[c]++;
                            if (cur != 0xffff) {
                                charAreaRelease(p->charArea, p->chars->charSlots[p->subScreen][cur], 1);
                            }
                        }
                        u32 pi = a & 0xf;
                        u32 m;
                        if (pal == 0xff && !p->extendedPalette) {
                            m = p->palette->paletteSlots[p->subScreen][pi] & 0xf;
                        } else {
                            m = p->extendedPalette ? 0 : pi + pal & 0xf;
                        }
                        p->placed[k] = (a & 0xc00 | m << 12) | (u16)(c & 0x3ff);
                        p->placed[k1] = t;
                    }
                }
                if ((u32)(src - (u16*)scr->entries) >= n) {
                    src = (u16*)scr->entries;
                }
            }
            dy++;
            src += skip;
            if ((u32)(src - (u16*)scr->entries) >= n) {
                src = (u16*)scr->entries;
            }
            row += 32;
        } while (--h != 0);
    }
    charAreaFlushReleases(p->charArea);
}

// EVIDENCE: what drawFrame calls for each visible map element of type 3: when shown or moved, computes the
//   rectangles to redo and the BG offset and queues the flush (queueTileMapCopy). Was func_0207f000.
void updateTileMap(Visual2dTileMapContext* p) {
    BOOL dirty = FALSE;
    if (p->screen == 0) {
        return;
    }
    if (p->placed != 0) {
        Visual2dMap* e = p->map;
        if (e->visible == 1 && !e->wasVisible) {
            showTileMap(p);
            dirty = TRUE;
        }
        Unk_02080778_P* q = (Unk_02080778_P*)&p->map->posX;
        Unk_02080778_P pos(*q);
        BOOL moved;
        if (pos.unk_00 >> 12 != p->lastX >> 12) {
            moved = TRUE;
        } else if (pos.unk_04 >> 12 != p->lastY >> 12) {
            moved = TRUE;
        } else {
            moved = FALSE;
        }
        if (moved && p->screen != 0) {
            dirty = TRUE;
            p->screen->unk_11 = 1;
        }
        if (p->screen == 0 || p->chars == 0 || p->palette == 0) {
            dirty = FALSE;
        }
        if (dirty) {
            p->unk_D4 = 0;
            if (p->map->fullScreen) {
                p->rectCount = 2;
                p->rects[0].unk_08 = 0;
                p->rects[0].unk_04 = 0;
                p->rects[0].unk_0C = 0x100000;
                p->rects[0].unk_10 = 0x100000;
                p->rects[1].unk_08 = 0;
                p->rects[1].unk_04 = 0;
                p->rects[1].unk_0C = 0x100000;
                p->rects[1].unk_10 = 0x100000;
                p->tileX = p->tileY = 0;
                p->bgOffset = 0;
            } else {
                p->rectCount = getUpdateRects(p, p->rects);
                if (p->rectCount == 1) {
                    p->rectCount++;
                    p->unk_D4 = (p->rects[1].unk_10 > p->rects[0].unk_08 && p->rects[1].unk_08 < p->rects[0].unk_10 &&
                                 p->rects[1].unk_0C > p->rects[0].unk_04 && p->rects[1].unk_04 < p->rects[0].unk_0C)
                                    ? 0
                                    : 1;
                }
                Unk_02080778_P* q2 = (Unk_02080778_P*)&e->posX;
                Unk_02080778_P pt(*q2);
                wrapPosition(p, &pt);
                s32 x = pt.unk_00;
                s32 y = pt.unk_04;
                int ox = x >> 12 & 7;
                int oy = y >> 12 & 7;
                p->tileX = x >> 15;
                p->tileY = pt.unk_04 >> 15;
                p->bgOffset = Unk_bgOfs(ox, oy);
            }
            graphicsManagerObject->queueTileMapCopy((u32)p);
            p->screenDirty = 1;
        } else if (p->paletteDirty) {
            graphicsManagerObject->queueTileMapCopy((u32)p);
        }
        if (e->fullScreen) {
            graphicsManagerObject->queueTileMapCopy((u32)p);
        }
        e->wasVisible = e->visible;
    }
}

// EVIDENCE: run for each queued context at the frame's end: the BG offset, the palette, then each rectangle placed
//   or released and placed copied to the BG screen in VRAM; makes the BG visible. Was func_0207ebf8.
void flushTileMap(Visual2dTileMapContext* p) {
    Visual2dMap* e = p->map;
    GraphicsManager* gm = graphicsManagerObject;
    if (e->fullScreen) {
        Unk_02080778_P* o = (Unk_02080778_P*)&e->scrollX;
        *p->offsetReg = Unk_bgOfs(o->unk_00 >> 12, o->unk_04 >> 12);
    } else {
        *p->offsetReg = p->bgOffset;
    }
    if (p->paletteDirty) {
        u16* pal = p->changedPalette;
        if (pal == 0) {
            pal = p->palette->paletteData->unk_0C;
        }
        PaletteSlots* s = gm->getBgPalette(p->subScreen);
        DC_FlushRange(pal, 0x200);
        if (gm->waitForVBlank) {
            int v = GX_GetVCount();
            if (v > 0 && v < 192) {
                OS_WaitVBlankIntr();
            }
        }
        if (p->extendedPalette) {
            if ((int)e->bgLayer <= 3) {
                GX_BeginLoadBGExtPltt();
                GX_LoadBGExtPltt(pal, e->bgLayer << 13, 0x200);
                GX_EndLoadBGExtPltt();
            } else {
                GXS_BeginLoadBGExtPltt();
                GXS_LoadBGExtPltt(pal, (e->bgLayer - 4) << 13, 0x200);
                GXS_EndLoadBGExtPltt();
            }
        } else {
            MI_DmaCopy16(3, pal, s->paletteMemory, 0x200);
        }
        p->paletteDirty = 0;
    }
    if (p->placed == 0) {
        return;
    }
    if (!p->screenDirty) {
        return;
    }
    p->screenDirty = 0;
    Unk_0207179c_18* sd = &p->screen->screenData;
    for (u32 i = 1; i < p->rectCount; i++) {
        // REVISIT: the rectangles' address as a byte offset, only so that it is computed after the loop's guard as in
        // the ROM (p->rects or &p->rects[0] there is computed before it or folded).
        Unk_02080778_R* rs = (Unk_02080778_R*)((u8*)p + 0x68);
        int dx = (p->rects[i].unk_04 >> 15) - p->tileX;
        int dy = (p->rects[i].unk_08 >> 15) - p->tileY;
        int w = (p->rects[i].unk_0C - p->rects[i].unk_04) >> 15;
        int h = (p->rects[i].unk_10 - p->rects[i].unk_08) >> 15;
        if (wrapRect(p, &rs[i]) || p->unk_D4) {
            releaseTiles(p, dx, dy, w, h);
        } else {
            placeTiles(p, sd, p->rects[i].unk_04 >> 15, p->rects[i].unk_08 >> 15, dx, dy, w, h);
        }
    }
    if (gm->waitForVBlank) {
        int v = GX_GetVCount();
        if (v > 0 && v < 192) {
            OS_WaitVBlankIntr();
        }
    }
    if (sd->wordEntries != 0) {
        u16* dst = p->vramScreen;
        u16* src = p->placed;
        for (int i = 0; i < 800; i++) {
            *dst++ = *src;
            src += 2;
        }
        dst = p->vramScreen + 0x400;
        src = p->placed + 0x680;
        for (int i = 0; i < 25; i++) {
            *dst = *src;
            dst += 32;
            src += 2;
        }
    } else if (!e->fullScreen) {
        DC_FlushRange(p->placed, 0x640);
        MI_DmaCopy16(3, p->placed, p->vramScreen, 0x640);
        u16* dst = p->vramScreen + 0x400;
        u16* src = p->placed + 0x340;
        for (int i = 0; i < 25; i++) {
            *dst = *src;
            dst += 32;
            src++;
        }
    } else {
        DC_FlushRange(p->placed, 0x800);
        MI_DmaCopy16(3, p->placed, p->vramScreen, 0x800);
    }
    Unk_02080778_P* q = (Unk_02080778_P*)&e->posX;
    p->lastX = q->unk_00;
    p->lastY = q->unk_04;
    int bg = e->bgLayer;
    if (bg <= 3) {
        GX_SetVisiblePlane(1 << bg | GX_GetVisiblePlane());
    } else {
        GXS_SetVisiblePlane(1 << (bg - 4) | GXS_GetVisiblePlane());
    }
}

// EVIDENCE: clears the BG screen in VRAM and frees every placed tile's character. Was func_0207eacc.
void clearTileMap(Visual2dTileMapContext* p) {
    if (p->map->visualType != 3) {
        return;
    }
    if (p->vramScreen == 0) {
        return;
    }
    MI_CpuClear16(p->vramScreen, 0x600);
    if (p->placed == 0) {
        return;
    }
    if (p->screen->screenData.wordEntries != 0) {
        for (u32 i = 1; i < p->placedSize; i += 2) {
            u16 v = p->placed[i];
            if (v != 0xffff) {
                charAreaRelease(p->charArea, p->chars->charSlots[p->subScreen][v], 0);
                p->placed[i] = 0xffff;
            }
        }
    } else {
        for (u32 i = 0; i < p->placedSize; i++) {
            u16 v = p->placed[i];
            if (v != 0xffff) {
                charAreaRelease(p->charArea, v & 0x3ff, 0);
            }
            p->placed[i] = 0xffff;
        }
    }
}
