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
void func_0207eacc(Visual2dTileMapContext* p);
void func_0207ebf8(Visual2dTileMapContext* p);
void func_0207f000(Visual2dTileMapContext* p);
void func_0207f288(Visual2dTileMapContext* p, Unk_0207179c_18* scr, int sx, int sy, int dx, int dy, int w, int h);
void func_0207f6f8(Visual2dTileMapContext* p, int x, int y, int w, int h);
BOOL func_0207f8c4(Visual2dTileMapContext* p, Unk_02080778_R* r);
BOOL func_0207f99c(Visual2dTileMapContext* p, Unk_02080778_P* pt);
int func_0207faa8(Visual2dTileMapContext* p, Unk_02080778_R* r);
int func_0207fba0(Visual2dTileMapContext* p, Unk_02080778_R* r);
BOOL func_0207fd98(Visual2dTileMapContext* p);
void func_0207fe4c(Visual2dTileMapContext* p, int i, u16 v);
void func_0207fec0(Visual2dTileMapContext* p);
void func_0207ff9c(Visual2dTileMapContext* p);
void func_020800b4(Visual2dTileMapContext* p, int bg);
}

// A BG offset register's value.
static inline u32 Unk_bgOfs(int h, int v) { return (h & 0x1ff) | (v & 0x1ff) << 16; }

// EVIDENCE: the pool of Visual2dTileMapContext, named "dsVisual2dTileMapContext". Was data_020fc3b4.
Unk_020fbef4 mapContextPool(4, "dsVisual2dTileMapContext");

Visual2dTileMapContext::Visual2dTileMapContext(void* a, Visual2dMap* p)
    : unk_14(0), unk_18(0), unk_1C(0), unk_20(0xfffff), unk_24(0xffffe), unk_44(0), unk_48(0), unk_4C(0), unk_50(0),
      unk_58(0), unk_5C(0), unk_D6(0), unk_D7(0), unk_D8(0), unk_DC(p) {
    Visual2dMap* e = unk_DC;
    u32 bg = e->unk_34;
    if (e->unk_6D_2) {
        unk_08 = ResourceTable<MapScreenTable>::Single::getInstance()->get(e->unk_38, 0);
        if (unk_08.p.ptr != 0) {
            unk_14 = (MapScreen*)unk_08.p.ptr;
        } else {
            unk_14 = 0;
        }
    }
    if (e->unk_6D_3) {
        unk_0C = ResourceTable<MapCharTable>::Single::getInstance()->get(e->unk_3C, 0);
        if (unk_0C.p.ptr != 0) {
            unk_18 = (MapCharacters*)unk_0C.p.ptr;
        } else {
            unk_18 = 0;
        }
    }
    if (e->unk_6D_4) {
        unk_10 = ResourceTable<MapPaletteTable>::Single::getInstance()->get(e->unk_40, 0);
        if (unk_10.p.ptr != 0) {
            unk_1C = (MapPalette*)unk_10.p.ptr;
        } else {
            unk_1C = 0;
        }
    }
    bool ok = false;
    if (unk_08.p.ptr != 0 && unk_08.p.ptr->loaded != 0) {
        ok = true;
    }
    if (ok) {
        func_020800b4(this, bg);
    }
}

Visual2dTileMapContext::~Visual2dTileMapContext() {
    unk_DC->unk_10 = 0;
    func_0207fec0(this);
    if (unk_4C != 0) {
        *unk_4C = 0;
    }
    delete[] unk_50;
    unk_50 = 0;
    delete[] unk_58;
    unk_58 = 0;
}

void func_020800b4(Visual2dTileMapContext* p, int bg) {
    volatile GXBg01Control* cnt;
    if (bg <= 3) {
        cnt = (volatile GXBg01Control*)&reg_G2_BG0CNT + bg;
    } else {
        cnt = (volatile GXBg01Control*)&reg_G2S_DB_BG0CNT + (bg - 4);
    }
    p->unk_3C = cnt->screenBase;
    p->unk_40 = cnt->charBase;
    int w = (u16)p->unk_14->unk_18.unk_04;
    int h = (u16)p->unk_14->unk_18.unk_08;
    p->unk_28 = w;
    p->unk_2C = h;
    p->unk_30 = w >> 3;
    p->unk_34 = h >> 3;
    GraphicsManager* gm = graphicsManagerObject;
    if (bg <= 3) {
        p->unk_44 = (u16*)(HW_BG_VRAM + p->unk_3C * 0x800);
        p->unk_4C = (u32*)&reg_G2_BG0OFS + bg;
        p->unk_48 = (void*)(HW_BG_VRAM + p->unk_40 * 0x4000);
        p->unk_5C = gm->func_0204ac04(0, bg);
        p->unk_38 = 0;
        p->unk_D8 = gm->func_02047d24(0) && (bg == 2 || bg == 3);
    } else {
        p->unk_44 = (u16*)(HW_DB_BG_VRAM + p->unk_3C * 0x800);
        p->unk_4C = (u32*)&reg_G2S_DB_BG0OFS + (bg - 4);
        p->unk_48 = (void*)(HW_DB_BG_VRAM + p->unk_40 * 0x4000);
        p->unk_5C = gm->func_0204ac04(1, bg - 4);
        p->unk_38 = 1;
        p->unk_D8 = gm->func_02047d24(1) && (bg == 6 || bg == 7);
    }
    MI_CpuClear16(p->unk_48, 0x20);
    MI_CpuClear16(p->unk_44, 0x600);
    p->unk_14->unk_11 = 1;
    p->unk_D7 = p->unk_DC->unk_6D_6;
    p->unk_54 = p->unk_DC->unk_6D_1 ? 0x400 : 0x35a;
    if (p->unk_14->unk_18.unk_0C != 0) {
        p->unk_54 *= 2;
    }
    u32 n = p->unk_54;
    if (n & 1) {
        n++;
    }
    if (p->unk_50 != 0) {
        return;
    }
    p->unk_50 = new u16[n];
    for (int i = 0; i < (int)n; i++) {
        p->unk_50[i] = 0xffff;
    }
}

void func_0207ff9c(Visual2dTileMapContext* p) {
    Visual2dMap* e = p->unk_DC;
    if (e->unk_10 != 1) {
        return;
    }
    if (e->unk_6D_5) {
        return;
    }
    GraphicsManager* gm = graphicsManagerObject;
    if (e->unk_6C == 0xff && !p->unk_D8) {
        Unk_0207841c* s = gm->func_0204abf0(p->unk_38);
        MapPalette* q = p->unk_1C;
        for (int i = 0; i < q->unk_20; i++) {
            if (q->unk_24[p->unk_38][i] == -1) {
                p->unk_1C->unk_24[p->unk_38][i] = func_02078394(s, q, i, 1);
            }
            q = p->unk_1C;
        }
    } else if (e->unk_6D_0 || p->unk_D8) {
        p->unk_D6 = 1;
    }
    e->unk_6D_5 = e->unk_10;
}

void func_0207fec0(Visual2dTileMapContext* p) {
    Visual2dMap* e = p->unk_DC;
    if (e->unk_10 != 0) {
        return;
    }
    if (e->unk_6D_5 != 1) {
        return;
    }
    func_0207eacc(p);
    if (e->unk_6C == 0xff && !p->unk_D8) {
        Unk_0207841c* s = graphicsManagerObject->func_0204abf0(p->unk_38);
        MapPalette* q = p->unk_1C;
        for (int i = 0; i < q->unk_20; i++) {
            if (q->unk_24[p->unk_38][i] != -1) {
                func_020782bc(s, q->unk_24[p->unk_38][i]);
                p->unk_1C->unk_24[p->unk_38][i] = -1;
            }
            q = p->unk_1C;
        }
    }
    e->unk_6D_5 = e->unk_10;
}

void func_0207fe4c(Visual2dTileMapContext* p, int i, u16 v) {
    if (p->unk_58 == 0) {
        p->unk_58 = new u16[0x100];
        if (p->unk_1C != 0) {
            memcpy(p->unk_58, p->unk_1C->unk_18->unk_0C, 0x200);
        } else {
            memset(p->unk_58, 0, 0x200);
        }
    }
    p->unk_58[i] = v;
    p->unk_D6 = 1;
}

BOOL func_0207fd98(Visual2dTileMapContext* p) {
    int n = 0;
    Visual2dMap* e = p->unk_DC;
    Unk_02080778_P* q = (Unk_02080778_P*)&e->unk_14;
    s32 x = q->unk_00;
    s32 y = q->unk_04;
    if (e->unk_24 == 2) {
        if (x <= 0) {
            n++;
            x = 0;
        } else {
            s32 lim = (p->unk_28 - 0x100) * 0x1000;
            if (x >= lim) {
                n++;
                x = lim;
            }
        }
    }
    if (e->unk_28 == 2) {
        if (y <= 0) {
            n++;
            y = 0;
        } else {
            s32 lim = (p->unk_2C - 0xc0) * 0x1000;
            if (y >= lim) {
                n++;
                y = lim;
            }
        }
    }
    if (n != 0) {
        Unk_02080778_P* q2 = (Unk_02080778_P*)&e->unk_14;
        q2->unk_00 = x;
        q2->unk_04 = y;
        if (n == 2) {
            return FALSE;
        }
    }
    return TRUE;
}

int func_0207fba0(Visual2dTileMapContext* p, Unk_02080778_R* r) {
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

int func_0207faa8(Visual2dTileMapContext* p, Unk_02080778_R* r) {
    Visual2dMap* e = p->unk_DC;
    BOOL in = func_0207fd98(p);
    // REVISIT: the element's position read through a pointer to it (unk_14/unk_18 are probably one struct)
    Unk_02080778_P* q = (Unk_02080778_P*)&e->unk_14;
    Unk_02080778_P pt(*q);
    Unk_02080778_R* v = &r[1];
    if (in) {
        func_0207f99c(p, &pt);
        r[0].unk_00 = 0;
        r[0].unk_04 = 0;
        r[0].unk_08 = 0;
        r[0].unk_0C = p->unk_28 << 12;
        r[0].unk_10 = p->unk_2C << 12;
        v->unk_00 = 0;
        v->unk_04 = pt.unk_00 & ~0x7fff;
        v->unk_08 = pt.unk_04 & ~0x7fff;
        v->unk_0C = v->unk_04 + 0x108000;
        v->unk_10 = v->unk_08 + 0xc8000;
        return func_0207fba0(p, r);
    }
    v->unk_00 = 0;
    v->unk_04 = pt.unk_00;
    v->unk_08 = pt.unk_04;
    v->unk_0C = v->unk_04 + 0x108000;
    v->unk_10 = v->unk_08 + 0xc8000;
    return 2;
}

BOOL func_0207f99c(Visual2dTileMapContext* p, Unk_02080778_P* pt) {
    Visual2dMap* e = p->unk_DC;
    s32 w = p->unk_28;
    s32 h = p->unk_2C;
    s32 W = w * 0x1000;
    s32 H = h * 0x1000;
    BOOL r = FALSE;
    if (e->unk_24 == 1) {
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
    if (e->unk_28 == 1) {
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

BOOL func_0207f8c4(Visual2dTileMapContext* p, Unk_02080778_R* r) {
    Visual2dMap* e = p->unk_DC;
    s32 dx = r->unk_0C - r->unk_04;
    s32 dy = r->unk_10 - r->unk_08;
    s32 w = p->unk_28 * 0x1000;
    s32 h = p->unk_2C * 0x1000;
    if (e->unk_24 == 0) {
        if (r->unk_00 & 3) {
            return TRUE;
        }
    } else if (e->unk_24 == 1) {
        if (r->unk_00 & 2) {
            r->unk_04 = 0;
            r->unk_0C = dx;
        } else if (r->unk_00 & 1) {
            r->unk_04 = w - dx;
            r->unk_0C = w;
        }
    }
    if (e->unk_28 == 0) {
        if (r->unk_00 & 0xc) {
            return TRUE;
        }
    } else if (e->unk_28 == 1) {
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

void func_0207f6f8(Visual2dTileMapContext* p, int x, int y, int w, int h) {
    if (p->unk_14->unk_18.unk_0C != 0) {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                int k = i < 32 ? i + (j << 5) : j + 0x340;
                k = k * 2 + 1;
                u16 v = p->unk_50[k];
                if (v != 0xffff) {
                    func_02077a34(p->unk_5C, p->unk_18->unk_20[p->unk_38][v], 0);
                    p->unk_50[k] = 0xffff;
                }
            }
        }
    } else {
        for (int j = y; j < y + h; j++) {
            for (int i = x; i < x + w; i++) {
                int k = i < 32 ? i + (j << 5) : j + 0x340;
                u16 v = p->unk_50[k];
                u16 c = v & 0x3ff;
                if (v != 0xffff) {
                    func_02077a34(p->unk_5C, c, 0);
                }
                p->unk_50[k] = 0xffff;
            }
        }
    }
}

void func_0207f288(Visual2dTileMapContext* p, Unk_0207179c_18* scr, int sx, int sy, int dx, int dy, int w, int h) {
    u32 sw = (u32)scr->unk_04 >> 3;
    u32 sh = (u32)scr->unk_08 >> 3;
    int skip = sw - w;
    // REVISIT: volatile load keeps scr->unk_1C hoisted before the wide-screen branch as in the ROM.
    u16* src = *(u16* volatile*)&scr->unk_1C;
    int flip = p->unk_D7 ? 0x400 : 0;
    u32 pal = p->unk_DC->unk_6C;
    if (scr->unk_0C != 0) {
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
                if (scr->unk_0C == 0) {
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
                    cur = p->unk_50[k];
                    if (t != cur) {
                        u16 ti = t & 0x3ff;
                        c = p->unk_18->unk_20[p->unk_38][ti];
                        if (c == 0xffff) {
                            c = func_02077ae0(p->unk_5C, p->unk_18, ti);
                        } else {
                            p->unk_5C->unk_04[c]++;
                        }
                        if (cur != 0xffff) {
                            func_02077a34(p->unk_5C, cur & 0x3ff, 1);
                        }
                        if (pal == 0xff && !p->unk_D8) {
                            u32 m = p->unk_1C->unk_24[p->unk_38][t >> 12] & 0xf;
                            p->unk_50[k] = c | ((t & 0xc00 ^ flip) | m << 12);
                        } else {
                            int pi = t >> 12;
                            u32 m = p->unk_D8 ? 0 : pi + pal & 0xf;
                            p->unk_50[k] = c | ((t & 0xc00 ^ flip) | m << 12);
                        }
                    }
                } else {
                    k = (x < 32 ? x + row : dy + 0x340) * 2;
                    int k1 = k + 1;
                    u16 t = src[0];
                    u16 cur = p->unk_50[k1];
                    u16 a = src[1];
                    src += 2;
                    if (t != cur) {
                        u16* tbl = p->unk_18->unk_20[p->unk_38];
                        u16 c = tbl[t];
                        if (c == 0xffff) {
                            if (cur != 0xffff) {
                                func_02077a34(p->unk_5C, tbl[cur], 1);
                            }
                            c = func_02077ae0(p->unk_5C, p->unk_18, t);
                        } else {
                            p->unk_5C->unk_04[c]++;
                            if (cur != 0xffff) {
                                func_02077a34(p->unk_5C, p->unk_18->unk_20[p->unk_38][cur], 1);
                            }
                        }
                        u32 pi = a & 0xf;
                        u32 m;
                        if (pal == 0xff && !p->unk_D8) {
                            m = p->unk_1C->unk_24[p->unk_38][pi] & 0xf;
                        } else {
                            m = p->unk_D8 ? 0 : pi + pal & 0xf;
                        }
                        p->unk_50[k] = (a & 0xc00 | m << 12) | (u16)(c & 0x3ff);
                        p->unk_50[k1] = t;
                    }
                }
                if ((u32)(src - (u16*)scr->unk_1C) >= n) {
                    src = (u16*)scr->unk_1C;
                }
            }
            dy++;
            src += skip;
            if ((u32)(src - (u16*)scr->unk_1C) >= n) {
                src = (u16*)scr->unk_1C;
            }
            row += 32;
        } while (--h != 0);
    }
    func_02077968(p->unk_5C);
}

void func_0207f000(Visual2dTileMapContext* p) {
    BOOL dirty = FALSE;
    if (p->unk_14 == 0) {
        return;
    }
    if (p->unk_50 != 0) {
        Visual2dMap* e = p->unk_DC;
        if (e->unk_10 == 1 && !e->unk_6D_5) {
            func_0207ff9c(p);
            dirty = TRUE;
        }
        Unk_02080778_P* q = (Unk_02080778_P*)&p->unk_DC->unk_14;
        Unk_02080778_P pos(*q);
        BOOL moved;
        if (pos.unk_00 >> 12 != p->unk_20 >> 12) {
            moved = TRUE;
        } else if (pos.unk_04 >> 12 != p->unk_24 >> 12) {
            moved = TRUE;
        } else {
            moved = FALSE;
        }
        if (moved && p->unk_14 != 0) {
            dirty = TRUE;
            p->unk_14->unk_11 = 1;
        }
        if (p->unk_14 == 0 || p->unk_18 == 0 || p->unk_1C == 0) {
            dirty = FALSE;
        }
        if (dirty) {
            p->unk_D4 = 0;
            if (p->unk_DC->unk_6D_1) {
                p->unk_64 = 2;
                p->unk_68[0].unk_08 = 0;
                p->unk_68[0].unk_04 = 0;
                p->unk_68[0].unk_0C = 0x100000;
                p->unk_68[0].unk_10 = 0x100000;
                p->unk_68[1].unk_08 = 0;
                p->unk_68[1].unk_04 = 0;
                p->unk_68[1].unk_0C = 0x100000;
                p->unk_68[1].unk_10 = 0x100000;
                p->unk_CC = p->unk_D0 = 0;
                p->unk_60 = 0;
            } else {
                p->unk_64 = func_0207faa8(p, p->unk_68);
                if (p->unk_64 == 1) {
                    p->unk_64++;
                    p->unk_D4 = (p->unk_68[1].unk_10 > p->unk_68[0].unk_08 && p->unk_68[1].unk_08 < p->unk_68[0].unk_10 &&
                                 p->unk_68[1].unk_0C > p->unk_68[0].unk_04 && p->unk_68[1].unk_04 < p->unk_68[0].unk_0C)
                                    ? 0
                                    : 1;
                }
                Unk_02080778_P* q2 = (Unk_02080778_P*)&e->unk_14;
                Unk_02080778_P pt(*q2);
                func_0207f99c(p, &pt);
                s32 x = pt.unk_00;
                s32 y = pt.unk_04;
                int ox = x >> 12 & 7;
                int oy = y >> 12 & 7;
                p->unk_CC = x >> 15;
                p->unk_D0 = pt.unk_04 >> 15;
                p->unk_60 = Unk_bgOfs(ox, oy);
            }
            graphicsManagerObject->func_0204ae7c((u32)p);
            p->unk_D5 = 1;
        } else if (p->unk_D6) {
            graphicsManagerObject->func_0204ae7c((u32)p);
        }
        if (e->unk_6D_1) {
            graphicsManagerObject->func_0204ae7c((u32)p);
        }
        e->unk_6D_5 = e->unk_10;
    }
}

void func_0207ebf8(Visual2dTileMapContext* p) {
    Visual2dMap* e = p->unk_DC;
    GraphicsManager* gm = graphicsManagerObject;
    if (e->unk_6D_1) {
        Unk_02080778_P* o = (Unk_02080778_P*)&e->unk_2C;
        *p->unk_4C = Unk_bgOfs(o->unk_00 >> 12, o->unk_04 >> 12);
    } else {
        *p->unk_4C = p->unk_60;
    }
    if (p->unk_D6) {
        u16* pal = p->unk_58;
        if (pal == 0) {
            pal = p->unk_1C->unk_18->unk_0C;
        }
        Unk_0207841c* s = gm->func_0204abf0(p->unk_38);
        DC_FlushRange(pal, 0x200);
        if (gm->unk_90E) {
            int v = GX_GetVCount();
            if (v > 0 && v < 192) {
                OS_WaitVBlankIntr();
            }
        }
        if (p->unk_D8) {
            if ((int)e->unk_34 <= 3) {
                GX_BeginLoadBGExtPltt();
                GX_LoadBGExtPltt(pal, e->unk_34 << 13, 0x200);
                GX_EndLoadBGExtPltt();
            } else {
                GXS_BeginLoadBGExtPltt();
                GXS_LoadBGExtPltt(pal, (e->unk_34 - 4) << 13, 0x200);
                GXS_EndLoadBGExtPltt();
            }
        } else {
            MI_DmaCopy16(3, pal, s->unk_108, 0x200);
        }
        p->unk_D6 = 0;
    }
    if (p->unk_50 == 0) {
        return;
    }
    if (!p->unk_D5) {
        return;
    }
    p->unk_D5 = 0;
    Unk_0207179c_18* sd = &p->unk_14->unk_18;
    for (u32 i = 1; i < p->unk_64; i++) {
        // REVISIT: the rectangles' address as a byte offset, only so that it is computed after the loop's guard as in
        // the ROM (p->unk_68 or &p->unk_68[0] there is computed before it or folded).
        Unk_02080778_R* rs = (Unk_02080778_R*)((u8*)p + 0x68);
        int dx = (p->unk_68[i].unk_04 >> 15) - p->unk_CC;
        int dy = (p->unk_68[i].unk_08 >> 15) - p->unk_D0;
        int w = (p->unk_68[i].unk_0C - p->unk_68[i].unk_04) >> 15;
        int h = (p->unk_68[i].unk_10 - p->unk_68[i].unk_08) >> 15;
        if (func_0207f8c4(p, &rs[i]) || p->unk_D4) {
            func_0207f6f8(p, dx, dy, w, h);
        } else {
            func_0207f288(p, sd, p->unk_68[i].unk_04 >> 15, p->unk_68[i].unk_08 >> 15, dx, dy, w, h);
        }
    }
    if (gm->unk_90E) {
        int v = GX_GetVCount();
        if (v > 0 && v < 192) {
            OS_WaitVBlankIntr();
        }
    }
    if (sd->unk_0C != 0) {
        u16* dst = p->unk_44;
        u16* src = p->unk_50;
        for (int i = 0; i < 800; i++) {
            *dst++ = *src;
            src += 2;
        }
        dst = p->unk_44 + 0x400;
        src = p->unk_50 + 0x680;
        for (int i = 0; i < 25; i++) {
            *dst = *src;
            dst += 32;
            src += 2;
        }
    } else if (!e->unk_6D_1) {
        DC_FlushRange(p->unk_50, 0x640);
        MI_DmaCopy16(3, p->unk_50, p->unk_44, 0x640);
        u16* dst = p->unk_44 + 0x400;
        u16* src = p->unk_50 + 0x340;
        for (int i = 0; i < 25; i++) {
            *dst = *src;
            dst += 32;
            src++;
        }
    } else {
        DC_FlushRange(p->unk_50, 0x800);
        MI_DmaCopy16(3, p->unk_50, p->unk_44, 0x800);
    }
    Unk_02080778_P* q = (Unk_02080778_P*)&e->unk_14;
    p->unk_20 = q->unk_00;
    p->unk_24 = q->unk_04;
    int bg = e->unk_34;
    if (bg <= 3) {
        GX_SetVisiblePlane(1 << bg | GX_GetVisiblePlane());
    } else {
        GXS_SetVisiblePlane(1 << (bg - 4) | GXS_GetVisiblePlane());
    }
}

void func_0207eacc(Visual2dTileMapContext* p) {
    if (p->unk_DC->unk_04 != 3) {
        return;
    }
    if (p->unk_44 == 0) {
        return;
    }
    MI_CpuClear16(p->unk_44, 0x600);
    if (p->unk_50 == 0) {
        return;
    }
    if (p->unk_14->unk_18.unk_0C != 0) {
        for (u32 i = 1; i < p->unk_54; i += 2) {
            u16 v = p->unk_50[i];
            if (v != 0xffff) {
                func_02077a34(p->unk_5C, p->unk_18->unk_20[p->unk_38][v], 0);
                p->unk_50[i] = 0xffff;
            }
        }
    } else {
        for (u32 i = 0; i < p->unk_54; i++) {
            u16 v = p->unk_50[i];
            if (v != 0xffff) {
                func_02077a34(p->unk_5C, v & 0x3ff, 0);
            }
            p->unk_50[i] = 0xffff;
        }
    }
}
