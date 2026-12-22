// 0x0207eacc..0x02080cf4 (.text), 0x020d3d98 (.init), 0x020db630 (.ctor), 0x020e0dd0..0x020e0e2c (.data),
// 0x020fc3a8..0x020fc3e0 (.bss): one translation unit, ARM.
//
// Visual2dTileMapContext (src/graphics/visual2d_tile_map_context.h), the 2D map context of a layer element of type 3, and its pool mapContextPool
// ("dsVisual2dTileMapContext"). The functions come in the reverse of their order here, then the copies of the tables'
// release (0x02080c4c, 0x02080ca0).
// REVISIT: unk_02046e5c.h has a view of Visual2dTileMapContext (what the graphics manager uses); this file renames it with a
// #define while including the header.
#include <nitro.h>
#include <string.h>
#include <vector>
#include <new>

#define Visual2dTileMapContext Visual2dTileMapContextView
#include "graphics_manager.h"
#undef Visual2dTileMapContext
#include "resource_table_impl.h"
#include "visual2d_tile_map_context.h"

extern "C" GraphicsManager* graphicsManagerObject;

#include <nitro/code32.h>

extern "C" {
void clearTileMap(Visual2dTileMapContext* self);
void flushTileMap(Visual2dTileMapContext* self);
void updateTileMap(Visual2dTileMapContext* self);
void placeTiles(Visual2dTileMapContext* self, MapScreenData* scr, int sx, int sy, int dx, int dy, int w, int h);
void releaseTiles(Visual2dTileMapContext* self, int x, int y, int w, int h);
BOOL wrapRectOrOffMap(Visual2dTileMapContext* self, MapRect* rect);
BOOL wrapPosition(Visual2dTileMapContext* self, MapPoint* pt);
int getUpdateRects(Visual2dTileMapContext* self, MapRect* rects);
int splitRect(Visual2dTileMapContext* self, MapRect* rects);
BOOL clampPosition(Visual2dTileMapContext* self);
void setTileMapColor(Visual2dTileMapContext* self, int colorIndex, u16 color);
void hideTileMap(Visual2dTileMapContext* self);
void showTileMap(Visual2dTileMapContext* self);
void initTileMap(Visual2dTileMapContext* self, int bg);
}

// A BG offset register's value.
static inline u32 packBgOffset(int hofs, int vofs) { return (hofs & 0x1ff) | (vofs & 0x1ff) << 16; }

// EVIDENCE: the pool of Visual2dTileMapContext, named "dsVisual2dTileMapContext". Was data_020fc3b4.
ObjectPool mapContextPool(4, "dsVisual2dTileMapContext");

Visual2dTileMapContext::Visual2dTileMapContext(void* unused, Visual2dMap* map_)
    : screen(0), chars(0), palette(0), lastX(0xfffff), lastY(0xffffe), vramScreen(0), vramChars(0), offsetReg(0), placed(0),
      changedPalette(0), charArea(0), paletteDirty(0), flipped(0), extendedPalette(0), map(map_) {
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
void initTileMap(Visual2dTileMapContext* self, int bg) {
    volatile GXBg01Control* cnt;
    if (bg <= 3) {
        cnt = (volatile GXBg01Control*)&reg_G2_BG0CNT + bg;
    } else {
        cnt = (volatile GXBg01Control*)&reg_G2S_DB_BG0CNT + (bg - 4);
    }
    self->screenBase = cnt->screenBase;
    self->charBase = cnt->charBase;
    int w = (u16)self->screen->screenData.width;
    int h = (u16)self->screen->screenData.height;
    self->width = w;
    self->height = h;
    self->widthTiles = w >> 3;
    self->heightTiles = h >> 3;
    GraphicsManager* gm = graphicsManagerObject;
    if (bg <= 3) {
        self->vramScreen = (u16*)(HW_BG_VRAM + self->screenBase * 0x800);
        self->offsetReg = (u32*)&reg_G2_BG0OFS + bg;
        self->vramChars = (void*)(HW_BG_VRAM + self->charBase * 0x4000);
        self->charArea = gm->getCharArea(0, bg);
        self->subScreen = 0;
        self->extendedPalette = gm->isExtendedBg(0) && (bg == 2 || bg == 3);
    } else {
        self->vramScreen = (u16*)(HW_DB_BG_VRAM + self->screenBase * 0x800);
        self->offsetReg = (u32*)&reg_G2S_DB_BG0OFS + (bg - 4);
        self->vramChars = (void*)(HW_DB_BG_VRAM + self->charBase * 0x4000);
        self->charArea = gm->getCharArea(1, bg - 4);
        self->subScreen = 1;
        self->extendedPalette = gm->isExtendedBg(1) && (bg == 6 || bg == 7);
    }
    MI_CpuClear16(self->vramChars, 0x20);
    MI_CpuClear16(self->vramScreen, 0x600);
    self->screen->unk_11 = 1;
    self->flipped = self->map->flipped;
    self->placedSize = self->map->fullScreen ? 0x400 : 0x35a;
    if (self->screen->screenData.wordEntries != 0) {
        self->placedSize *= 2;
    }
    u32 n = self->placedSize;
    if (n & 1) {
        n++;
    }
    if (self->placed != 0) {
        return;
    }
    self->placed = new u16[n];
    for (int i = 0; i < (int)n; i++) {
        self->placed[i] = 0xffff;
    }
}

// EVIDENCE: when the map becomes visible: takes BG palettes for its palette (or marks the palette for loading).
//   Was func_0207ff9c.
void showTileMap(Visual2dTileMapContext* self) {
    Visual2dMap* map = self->map;
    if (map->visible != 1) {
        return;
    }
    if (map->wasVisible) {
        return;
    }
    GraphicsManager* gm = graphicsManagerObject;
    if (map->unk_6C == 0xff && !self->extendedPalette) {
        PaletteSlots* bgPalette = gm->getBgPalette(self->subScreen);
        MapPalette* palette = self->palette;
        for (int i = 0; i < palette->usedPalettes; i++) {
            if (palette->paletteSlots[self->subScreen][i] == -1) {
                self->palette->paletteSlots[self->subScreen][i] = paletteSlotsAcquire(bgPalette, palette, i, 1);
            }
            palette = self->palette;
        }
    } else if (map->unk_6D_0 || self->extendedPalette) {
        self->paletteDirty = 1;
    }
    map->wasVisible = map->visible;
}

// EVIDENCE: when the map is hidden: clearTileMap and gives its BG palettes back. Was func_0207fec0.
void hideTileMap(Visual2dTileMapContext* self) {
    Visual2dMap* map = self->map;
    if (map->visible != 0) {
        return;
    }
    if (map->wasVisible != 1) {
        return;
    }
    clearTileMap(self);
    if (map->unk_6C == 0xff && !self->extendedPalette) {
        PaletteSlots* bgPalette = graphicsManagerObject->getBgPalette(self->subScreen);
        MapPalette* palette = self->palette;
        for (int i = 0; i < palette->usedPalettes; i++) {
            if (palette->paletteSlots[self->subScreen][i] != -1) {
                paletteSlotsRelease(bgPalette, palette->paletteSlots[self->subScreen][i]);
                self->palette->paletteSlots[self->subScreen][i] = -1;
            }
            palette = self->palette;
        }
    }
    map->wasVisible = map->visible;
}

// EVIDENCE: colour colorIndex of the map's palette set to color (a changed copy of the palette), loaded at the next flush.
//   Was func_0207fe4c.
void setTileMapColor(Visual2dTileMapContext* self, int colorIndex, u16 color) {
    if (self->changedPalette == 0) {
        self->changedPalette = new u16[0x100];
        if (self->palette != 0) {
            memcpy(self->changedPalette, self->palette->paletteData->pRawData, 0x200);
        } else {
            memset(self->changedPalette, 0, 0x200);
        }
    }
    self->changedPalette[colorIndex] = color;
    self->paletteDirty = 1;
}

// EVIDENCE: for an axis in mode 2 (the map's wrapX / wrapY) clamps the position to the map; FALSE when both
//   were clamped. Was func_0207fd98.
BOOL clampPosition(Visual2dTileMapContext* self) {
    int n = 0;
    Visual2dMap* map = self->map;
    MapPoint* mapPos = (MapPoint*)&map->posX;
    s32 x = mapPos->x;
    s32 y = mapPos->y;
    if (map->wrapX == 2) {
        if (x <= 0) {
            n++;
            x = 0;
        } else {
            s32 lim = (self->width - 0x100) * 0x1000;
            if (x >= lim) {
                n++;
                x = lim;
            }
        }
    }
    if (map->wrapY == 2) {
        if (y <= 0) {
            n++;
            y = 0;
        } else {
            s32 lim = (self->height - 0xc0) * 0x1000;
            if (y >= lim) {
                n++;
                y = lim;
            }
        }
    }
    if (n != 0) {
        MapPoint* mapPos = (MapPoint*)&map->posX;
        mapPos->x = x;
        mapPos->y = y;
        if (n == 2) {
            return FALSE;
        }
    }
    return TRUE;
}

// EVIDENCE: splits the view rectangle rects[1] where it crosses the map rects[0]'s edges into rects[2..] (edge flags 1, 2, 4,
//   8); returns the rectangle count. Was func_0207fba0.
int splitRect(Visual2dTileMapContext* self, MapRect* rects) {
    MapRect* view = &rects[1];
    MapRect* out = &rects[2];
    int n = 1;
    if (view->bottom <= rects->top) {
        return n;
    }
    if (view->top >= rects->bottom) {
        return n;
    }
    if (view->right <= rects->left) {
        return n;
    }
    if (view->left >= rects->right) {
        return n;
    }
    int m = 0;
    if (view->bottom > rects->bottom + 0x7000) {
        out->edges = 8;
        out->left = view->left;
        out->top = rects->bottom;
        out->right = view->right;
        out->bottom = view->bottom;
        out++;
        view->bottom = rects->bottom;
        m++;
        n += 2;
    } else if (view->top < rects->top) {
        out->edges = 4;
        out->left = view->left;
        out->top = view->top;
        out->right = view->right;
        out->bottom = rects->top - 0x1000;
        out++;
        view->top = rects->top;
        m++;
        n += 2;
    }
    if (view->left < rects->left) {
        out->edges = 1;
        out->left = view->left;
        out->top = view->top;
        out->right = rects->left;
        out->bottom = view->bottom;
        out++;
        view->left = rects->left;
        if (m != 0) {
            rects[2].left = rects->left - 0x1000;
        }
        m++;
        n += 2;
    } else if (view->right > rects->right) {
        out->edges = 2;
        out->left = rects->right;
        out->top = view->top;
        out->right = view->right;
        out->bottom = view->bottom;
        out++;
        view->right = rects->right;
        if (m != 0) {
            rects[2].right = rects->right;
        }
        m++;
        n += 2;
    }
    if (m > 1) {
        out->edges = rects[2].edges | rects[3].edges;
        rects[4].left = rects[3].left;
        rects[4].top = rects[2].top;
        rects[4].right = rects[3].right;
        rects[4].bottom = rects[2].bottom;
    }
    return n;
}

// EVIDENCE: the map and the view's rectangles (rects[0], rects[1], split by splitRect) from the clamped and wrapped
//   position. Was func_0207faa8.
int getUpdateRects(Visual2dTileMapContext* self, MapRect* rects) {
    Visual2dMap* map = self->map;
    BOOL in = clampPosition(self);
    // REVISIT: the element's position read through a pointer to it (unk_14/unk_18 are probably one struct)
    MapPoint* q = (MapPoint*)&map->posX;
    MapPoint pt(*q);
    MapRect* rect = &rects[1];
    if (in) {
        wrapPosition(self, &pt);
        rects[0].edges = 0;
        rects[0].left = 0;
        rects[0].top = 0;
        rects[0].right = self->width << 12;
        rects[0].bottom = self->height << 12;
        rect->edges = 0;
        rect->left = pt.x & ~0x7fff;
        rect->top = pt.y & ~0x7fff;
        rect->right = rect->left + 0x108000;
        rect->bottom = rect->top + 0xc8000;
        return splitRect(self, rects);
    }
    rect->edges = 0;
    rect->left = pt.x;
    rect->top = pt.y;
    rect->right = rect->left + 0x108000;
    rect->bottom = rect->top + 0xc8000;
    return 2;
}

// EVIDENCE: for an axis in mode 1 wraps the position into the map (modulo its size); TRUE when it did.
//   Was func_0207f99c.
BOOL wrapPosition(Visual2dTileMapContext* self, MapPoint* pt) {
    Visual2dMap* map = self->map;
    s32 w = self->width;
    s32 height = self->height;
    s32 W = w * 0x1000;
    s32 H = height * 0x1000;
    BOOL wrapped = FALSE;
    if (map->wrapX == 1) {
        if (pt->x >= W) {
            wrapped = TRUE;
            while (pt->x >= W) {
                pt->x -= W;
            }
        }
        if (pt->x < 0) {
            wrapped = TRUE;
            while (pt->x < 0) {
                pt->x += W;
            }
        }
    }
    if (map->wrapY == 1) {
        if (pt->y >= H) {
            wrapped = TRUE;
            while (pt->y >= H) {
                pt->y -= H;
            }
        }
        if (pt->y < 0) {
            wrapped = TRUE;
            while (pt->y < 0) {
                pt->y += H;
            }
        }
    }
    return wrapped;
}

// EVIDENCE: moves a rectangle past an edge to the map's other side (mode 1); TRUE when it is off a non-wrapping
//   map (mode 0), which flushTileMap then clears. Was func_0207f8c4.
// NOTE: the return is NOT "wrapped" (unlike wrapPosition): TRUE means the rect is past an edge of a non-wrapping axis
//   (off the map) and the caller releases its tiles; FALSE (wrapped or inside) means place them. REVISIT: rename
//   (e.g. wrapRectOrOffMap); the name is a dsd-config symbol.
BOOL wrapRectOrOffMap(Visual2dTileMapContext* self, MapRect* rect) {
    Visual2dMap* map = self->map;
    s32 dx = rect->right - rect->left;
    s32 dy = rect->bottom - rect->top;
    s32 w = self->width * 0x1000;
    s32 h = self->height * 0x1000;
    if (map->wrapX == 0) {
        if (rect->edges & 3) {
            return TRUE;
        }
    } else if (map->wrapX == 1) {
        if (rect->edges & 2) {
            rect->left = 0;
            rect->right = dx;
        } else if (rect->edges & 1) {
            rect->left = w - dx;
            rect->right = w;
        }
    }
    if (map->wrapY == 0) {
        if (rect->edges & 0xc) {
            return TRUE;
        }
    } else if (map->wrapY == 1) {
        if (rect->edges & 8) {
            rect->top = 0;
            rect->bottom = dy;
        } else if (rect->edges & 4) {
            rect->top = h - dy;
            rect->bottom = h;
        }
    }
    return FALSE;
}

// EVIDENCE: frees the characters of the placed tiles in the rectangle (charAreaRelease) and empties them.
//   Was func_0207f6f8.
void releaseTiles(Visual2dTileMapContext* self, int x, int y, int w, int h) {
    if (self->screen->screenData.wordEntries != 0) {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                int k = i < 32 ? i + (j << 5) : j + 0x340;
                k = k * 2 + 1;
                u16 entry = self->placed[k];
                if (entry != 0xffff) {
                    charAreaRelease(self->charArea, self->chars->charSlots[self->subScreen][entry], 0);
                    self->placed[k] = 0xffff;
                }
            }
        }
    } else {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                int k = i < 32 ? i + (j << 5) : j + 0x340;
                u16 entry = self->placed[k];
                u16 charIndex = entry & 0x3ff;
                if (entry != 0xffff) {
                    charAreaRelease(self->charArea, charIndex, 0);
                }
                self->placed[k] = 0xffff;
            }
        }
    }
}

// EVIDENCE: copies a rectangle of the map's screen into placed, allocating each new tile's character in the
//   character area (charAreaAdd) and freeing the replaced one, with palette and flip. Was func_0207f288.
void placeTiles(Visual2dTileMapContext* self, MapScreenData* scr, int sx, int sy, int dx, int dy, int w, int h) {
    u32 sw = (u32)scr->width >> 3;
    u32 sh = (u32)scr->height >> 3;
    int skip = sw - w;
    // REVISIT: volatile load keeps scr->entries hoisted before the wide-screen branch as in the ROM.
    u16* src = *(u16* volatile*)&scr->entries;
    int flip = self->flipped ? 0x400 : 0;
    u32 pal = self->map->unk_6C;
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
                    cur = self->placed[k];
                    if (t != cur) {
                        u16 ti = t & 0x3ff;
                        c = self->chars->charSlots[self->subScreen][ti];
                        if (c == 0xffff) {
                            c = charAreaAdd(self->charArea, self->chars, ti);
                        } else {
                            self->charArea->counts[c]++;
                        }
                        if (cur != 0xffff) {
                            charAreaRelease(self->charArea, cur & 0x3ff, 1);
                        }
                        if (pal == 0xff && !self->extendedPalette) {
                            u32 m = self->palette->paletteSlots[self->subScreen][t >> 12] & 0xf;
                            self->placed[k] = c | ((t & 0xc00 ^ flip) | m << 12);
                        } else {
                            int pi = t >> 12;
                            u32 m = self->extendedPalette ? 0 : pi + pal & 0xf;
                            self->placed[k] = c | ((t & 0xc00 ^ flip) | m << 12);
                        }
                    }
                } else {
                    k = (x < 32 ? x + row : dy + 0x340) * 2;
                    int k1 = k + 1;
                    u16 t = src[0];
                    u16 cur = self->placed[k1];
                    u16 a = src[1];
                    src += 2;
                    if (t != cur) {
                        u16* tbl = self->chars->charSlots[self->subScreen];
                        u16 c = tbl[t];
                        if (c == 0xffff) {
                            if (cur != 0xffff) {
                                charAreaRelease(self->charArea, tbl[cur], 1);
                            }
                            c = charAreaAdd(self->charArea, self->chars, t);
                        } else {
                            self->charArea->counts[c]++;
                            if (cur != 0xffff) {
                                charAreaRelease(self->charArea, self->chars->charSlots[self->subScreen][cur], 1);
                            }
                        }
                        u32 pi = a & 0xf;
                        u32 m;
                        if (pal == 0xff && !self->extendedPalette) {
                            m = self->palette->paletteSlots[self->subScreen][pi] & 0xf;
                        } else {
                            m = self->extendedPalette ? 0 : pi + pal & 0xf;
                        }
                        self->placed[k] = (a & 0xc00 | m << 12) | (u16)(c & 0x3ff);
                        self->placed[k1] = t;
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
    charAreaFlushReleases(self->charArea);
}

// EVIDENCE: what drawFrame calls for each visible map element of type 3: when shown or moved, computes the
//   rectangles to redo and the BG offset and queues the flush (queueTileMapCopy). Was func_0207f000.
void updateTileMap(Visual2dTileMapContext* self) {
    BOOL dirty = FALSE;
    if (self->screen == 0) {
        return;
    }
    if (self->placed != 0) {
        Visual2dMap* map = self->map;
        if (map->visible == 1 && !map->wasVisible) {
            showTileMap(self);
            dirty = TRUE;
        }
        MapPoint* mapPos = (MapPoint*)&self->map->posX;
        MapPoint pos(*mapPos);
        BOOL moved;
        if (pos.x >> 12 != self->lastX >> 12) {
            moved = TRUE;
        } else if (pos.y >> 12 != self->lastY >> 12) {
            moved = TRUE;
        } else {
            moved = FALSE;
        }
        if (moved && self->screen != 0) {
            dirty = TRUE;
            self->screen->unk_11 = 1;
        }
        if (self->screen == 0 || self->chars == 0 || self->palette == 0) {
            dirty = FALSE;
        }
        if (dirty) {
            self->offMap = 0;
            if (self->map->fullScreen) {
                self->rectCount = 2;
                self->rects[0].top = 0;
                self->rects[0].left = 0;
                self->rects[0].right = 0x100000;
                self->rects[0].bottom = 0x100000;
                self->rects[1].top = 0;
                self->rects[1].left = 0;
                self->rects[1].right = 0x100000;
                self->rects[1].bottom = 0x100000;
                self->tileX = self->tileY = 0;
                self->bgOffset = 0;
            } else {
                self->rectCount = getUpdateRects(self, self->rects);
                if (self->rectCount == 1) {
                    self->rectCount++;
                    self->offMap = (self->rects[1].bottom > self->rects[0].top && self->rects[1].top < self->rects[0].bottom &&
                                 self->rects[1].right > self->rects[0].left && self->rects[1].left < self->rects[0].right)
                                    ? 0
                                    : 1;
                }
                MapPoint* mapPos = (MapPoint*)&map->posX;
                MapPoint pt(*mapPos);
                wrapPosition(self, &pt);
                s32 x = pt.x;
                s32 y = pt.y;
                int ox = x >> 12 & 7;
                int oy = y >> 12 & 7;
                self->tileX = x >> 15;
                self->tileY = pt.y >> 15;
                self->bgOffset = packBgOffset(ox, oy);
            }
            graphicsManagerObject->queueTileMapCopy((u32)self);
            self->screenDirty = 1;
        } else if (self->paletteDirty) {
            graphicsManagerObject->queueTileMapCopy((u32)self);
        }
        if (map->fullScreen) {
            graphicsManagerObject->queueTileMapCopy((u32)self);
        }
        map->wasVisible = map->visible;
    }
}

// EVIDENCE: run for each queued context at the frame's end: the BG offset, the palette, then each rectangle placed
//   or released and placed copied to the BG screen in VRAM; makes the BG visible. Was func_0207ebf8.
void flushTileMap(Visual2dTileMapContext* self) {
    Visual2dMap* map = self->map;
    GraphicsManager* gm = graphicsManagerObject;
    if (map->fullScreen) {
        MapPoint* scroll = (MapPoint*)&map->scrollX;
        *self->offsetReg = packBgOffset(scroll->x >> 12, scroll->y >> 12);
    } else {
        *self->offsetReg = self->bgOffset;
    }
    if (self->paletteDirty) {
        u16* pal = self->changedPalette;
        if (pal == 0) {
            pal = self->palette->paletteData->pRawData;
        }
        PaletteSlots* palettes = gm->getBgPalette(self->subScreen);
        DC_FlushRange(pal, 0x200);
        if (gm->waitForVBlank) {
            int vcount = GX_GetVCount();
            if (vcount > 0 && vcount < 192) {
                OS_WaitVBlankIntr();
            }
        }
        if (self->extendedPalette) {
            if ((int)map->bgLayer <= 3) {
                GX_BeginLoadBGExtPltt();
                GX_LoadBGExtPltt(pal, map->bgLayer << 13, 0x200);
                GX_EndLoadBGExtPltt();
            } else {
                GXS_BeginLoadBGExtPltt();
                GXS_LoadBGExtPltt(pal, (map->bgLayer - 4) << 13, 0x200);
                GXS_EndLoadBGExtPltt();
            }
        } else {
            MI_DmaCopy16(3, pal, palettes->paletteMemory, 0x200);
        }
        self->paletteDirty = 0;
    }
    if (self->placed == 0) {
        return;
    }
    if (!self->screenDirty) {
        return;
    }
    self->screenDirty = 0;
    MapScreenData* sd = &self->screen->screenData;
    for (u32 i = 1; i < self->rectCount; i++) {
        // REVISIT: the rectangles' address as a byte offset, only so that it is computed after the loop's guard as in
        // the ROM (p->rects or &p->rects[0] there is computed before it or folded).
        MapRect* rs = (MapRect*)((u8*)self + 0x68);
        int dx = (self->rects[i].left >> 15) - self->tileX;
        int dy = (self->rects[i].top >> 15) - self->tileY;
        int w = (self->rects[i].right - self->rects[i].left) >> 15;
        int h = (self->rects[i].bottom - self->rects[i].top) >> 15;
        if (wrapRectOrOffMap(self, &rs[i]) || self->offMap) {
            releaseTiles(self, dx, dy, w, h);
        } else {
            placeTiles(self, sd, self->rects[i].left >> 15, self->rects[i].top >> 15, dx, dy, w, h);
        }
    }
    if (gm->waitForVBlank) {
        int vcount = GX_GetVCount();
        if (vcount > 0 && vcount < 192) {
            OS_WaitVBlankIntr();
        }
    }
    if (sd->wordEntries != 0) {
        u16* dst = self->vramScreen;
        u16* src = self->placed;
        for (int i = 0; i < 800; i++) {
            *dst++ = *src;
            src += 2;
        }
        dst = self->vramScreen + 0x400;
        src = self->placed + 0x680;
        for (int i = 0; i < 25; i++) {
            *dst = *src;
            dst += 32;
            src += 2;
        }
    } else if (!map->fullScreen) {
        DC_FlushRange(self->placed, 0x640);
        MI_DmaCopy16(3, self->placed, self->vramScreen, 0x640);
        u16* dst = self->vramScreen + 0x400;
        u16* src = self->placed + 0x340;
        for (int i = 0; i < 25; i++) {
            *dst = *src;
            dst += 32;
            src++;
        }
    } else {
        DC_FlushRange(self->placed, 0x800);
        MI_DmaCopy16(3, self->placed, self->vramScreen, 0x800);
    }
    MapPoint* pos = (MapPoint*)&map->posX;
    self->lastX = pos->x;
    self->lastY = pos->y;
    int bg = map->bgLayer;
    if (bg <= 3) {
        GX_SetVisiblePlane(1 << bg | GX_GetVisiblePlane());
    } else {
        GXS_SetVisiblePlane(1 << (bg - 4) | GXS_GetVisiblePlane());
    }
}

// EVIDENCE: clears the BG screen in VRAM and frees every placed tile's character. Was func_0207eacc.
void clearTileMap(Visual2dTileMapContext* self) {
    if (self->map->visualType != 3) {
        return;
    }
    if (self->vramScreen == 0) {
        return;
    }
    MI_CpuClear16(self->vramScreen, 0x600);
    if (self->placed == 0) {
        return;
    }
    if (self->screen->screenData.wordEntries != 0) {
        for (u32 i = 1; i < self->placedSize; i += 2) {
            u16 entry = self->placed[i];
            if (entry != 0xffff) {
                charAreaRelease(self->charArea, self->chars->charSlots[self->subScreen][entry], 0);
                self->placed[i] = 0xffff;
            }
        }
    } else {
        for (u32 i = 0; i < self->placedSize; i++) {
            u16 entry = self->placed[i];
            if (entry != 0xffff) {
                charAreaRelease(self->charArea, entry & 0x3ff, 0);
            }
            self->placed[i] = 0xffff;
        }
    }
}
