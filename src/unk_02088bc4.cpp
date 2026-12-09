// 0x02088bc4..0x0208a048 (.text), 0x020d3f44..0x020d3fb4 (.init), 0x020db644..0x020db648 (.ctor),
// 0x020e0fa8..0x020e100c (.data), 0x020ff9a0..0x020ffadc (.bss): one translation unit, ARM
// (docs/2026-12-07_object_02088bc4_notes.md).
//
// Unk_02089b20, the affine 2D map context of a layer element of type 3 (0x80 bytes from the pool data_020ff9b0,
// named "dsVisual2dTileMapContextAffine"): the element's 32x32 affine screen (unk_50, one byte a tile) whose
// characters it places in a character area (unk_58), drawn in the sub engine's BG2 through window 0. Made with
// unk_73 set (the graphics manager's vf59), it starts empty and func_02088bc4 copies a 2D sprite's characters into
// it. The functions come in the reverse of their order here.
// REVISIT: unk_02046e5c.h has a view of Unk_02089b20 (what the graphics manager uses); this file renames it with a
// #define while including the header.
#include <nitro.h>
#include <string.h>
#include <vector>
#include <new>

#define Unk_02089b20 Unk_02089b20_View
#include "unk_02046e5c.h"
#undef Unk_02089b20
#include "unk_0204c114_impl.h"
#include "unk_020dd5b8.h"
#include "unk_02047bfc.h"
#include "unk_02077d68.h"

extern "C" Unk_020dd464* data_027e04a0;

struct Unk_02084368;

#include <nitro/code32.h>

struct Unk_02089b20 : Unk_020dd5b8 {
    Unk_020069b8_T<Unk_020f3600> unk_04;
    Unk_0204cc20_T<Unk_020f56d8> unk_08;
    Unk_0204cc20_T<Unk_020f56e4> unk_0C;
    Unk_0204cc20_T<Unk_020f56e0> unk_10;
    Unk_0207179c* unk_14;  // the screen
    Unk_02071cc4* unk_18;  // the characters
    Unk_020711d4* unk_1C;  // the palette
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;  // the screen's size in pixels
    s32 unk_2C;
    s32 unk_30;  // and in tiles
    s32 unk_34;
    s32 unk_38;    // 0 main screen, 1 sub screen
    u32 unk_3C;    // the BG's screen base
    u32 unk_40;    // and character base
    u8* unk_44;    // the BG screen in VRAM
    void* unk_48;  // the BG characters in VRAM
    u32* unk_4C;   // the BG offset register
    u8* unk_50;    // the screen as placed (0xff: empty)
    u32 unk_54;    // its size
    Unk_02077d68* unk_58;
    u8 unk_5C[0x15];
    u8 unk_71;    // the screen is to be copied
    u8 unk_72;    // flipped
    u8 unk_73;    // made for a sprite
    s32 unk_74;   // the next free character of the area
    u8* unk_78;   // which character each sprite got (0xff: none)
    Unk_02047bfc* unk_7C;

    Unk_02089b20(void* a, void* b, int c);
    virtual ~Unk_02089b20();

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020ff9b0, p, size, size); }
};

// The parts of NitroSystem's 2D cell data these functions use (nnsys/g2d is not in the include path).
struct Unk_02088bc4_Oam {
    u16 attr0;
    u16 attr1;
    u16 attr2;
};
struct Unk_02088bc4_Cell {
    u16 numOAMAttrs;
    u16 cellAttr;
    const Unk_02088bc4_Oam* pOamAttrArrayHead;
};

extern "C" {
void func_02088bc4(Unk_02089b20* p, Unk_02084368* s, const Unk_02047bfc_V* pos, u8 id);
void func_02089010(Unk_02089b20* p);
void func_02089244(Unk_02089b20* p);
void func_020892a0(Unk_02089b20* p, int bg);
void func_0208953c(Unk_02089b20* p);
void func_02081ff4(Unk_02084368* s, u8** chr, u32* size);
Unk_02088bc4_Cell* func_02081fd0(Unk_02084368* s);
extern s16 data_027e028c[16];
extern s16 data_027e02ac[16];
}

Unk_020fbef4 data_020ff9b0(2, "dsVisual2dTileMapContextAffine");

static u8 data_020ff9a0;
static u8 data_020ff9dc[0x100];

// Whether the screen table entry holds a loaded screen.
static inline bool Unk_02089b20_loaded(const Unk_0204cc20_T<Unk_020f56d8>& t) {
    bool ok = false;
    if (t.p.ptr != 0 && t.p.ptr->unk_08 != 0) {
        ok = true;
    }
    return ok;
}

Unk_02089b20::Unk_02089b20(void* a, void* b, int c)
    : unk_14(0), unk_18(0), unk_1C(0), unk_20(0xfffff), unk_24(0xffffe), unk_44(0), unk_48(0), unk_4C(0), unk_50(0),
      unk_58(0), unk_72(0), unk_73(c), unk_74(1), unk_78(0), unk_7C((Unk_02047bfc*)b) {
    Unk_02047bfc* e = unk_7C;
    u32 bg = e->unk_34;
    unk_14 = 0;
    unk_18 = 0;
    unk_1C = 0;
    if (!unk_73) {
        if (e->unk_6D_2) {
            unk_08 = Unk_0204c114_T<Unk_020f56d8>::Single::getInstance()->func_0204c114(e->unk_38, 0);
            if (unk_08.p.ptr != 0) {
                unk_14 = (Unk_0207179c*)unk_08.p.ptr;
            } else {
                unk_14 = 0;
            }
        }
        if (e->unk_6D_3) {
            unk_0C = Unk_0204c114_T<Unk_020f56e4>::Single::getInstance()->func_0204c114(e->unk_3C, 0);
            if (unk_0C.p.ptr != 0) {
                unk_18 = (Unk_02071cc4*)unk_0C.p.ptr;
            } else {
                unk_18 = 0;
            }
        }
    } else {
        unk_78 = new u8[0x100];
        for (int i = 0; i < 0x100; i++) {
            unk_78[i] = 0xff;
        }
    }
    if (e->unk_6D_4) {
        unk_10 = Unk_0204c114_T<Unk_020f56e0>::Single::getInstance()->func_0204c114(e->unk_40, 0);
        if (unk_10.p.ptr != 0) {
            unk_1C = (Unk_020711d4*)unk_10.p.ptr;
        } else {
            unk_1C = 0;
        }
    }
    if (unk_73 || Unk_02089b20_loaded(unk_08)) {
        func_020892a0(this, bg);
    }
}

Unk_02089b20::~Unk_02089b20() {
    if (unk_44 != 0) {
        MI_CpuClear16(unk_44, 0x400);
    }
    if (!unk_73 && unk_50 != 0) {
        for (u32 i = 0; i < unk_54; i++) {
            if (unk_50[i] != 0xff) {
                func_02077a34(unk_58, unk_50[i], 0);
            }
            unk_50[i] = 0xff;
        }
    }
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    if (unk_4C != 0) {
        *unk_4C = 0;
    }
    delete[] unk_78;
    unk_78 = 0;
    delete[] unk_50;
    unk_50 = 0;
}

void func_0208953c(Unk_02089b20* p) {
    p->unk_71 = 1;
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    u32 bg = p->unk_7C->unk_34;
    if (bg <= 3) {
        GX_SetVisiblePlane(GX_GetVisiblePlane() & ~(1 << bg));
    } else {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~(1 << (bg - 4)));
    }
}

void func_020892a0(Unk_02089b20* p, int bg) {
    volatile GXBg01Control* cnt;
    if (bg <= 3) {
        cnt = (volatile GXBg01Control*)&reg_G2_BG0CNT + bg;
    } else {
        cnt = (volatile GXBg01Control*)&reg_G2S_DB_BG0CNT + (bg - 4);
    }
    p->unk_3C = cnt->screenBase;
    p->unk_40 = cnt->charBase;
    int w = (u16)(p->unk_73 ? 0x100 : p->unk_14->unk_18.unk_04);
    int h = (u16)(p->unk_73 ? 0x100 : p->unk_14->unk_18.unk_08);
    p->unk_28 = w;
    p->unk_2C = h;
    p->unk_30 = w >> 3;
    p->unk_34 = h >> 3;
    Unk_020dd464* gm = data_027e04a0;
    if (bg <= 3) {
        p->unk_44 = (u8*)(HW_BG_VRAM + p->unk_3C * 0x800);
        p->unk_4C = (u32*)&reg_G2_BG0OFS + bg;
        p->unk_48 = (void*)(HW_BG_VRAM + p->unk_40 * 0x4000);
        p->unk_58 = gm->func_0204ac04(0, bg);
        p->unk_38 = 0;
    } else {
        p->unk_44 = (u8*)(HW_DB_BG_VRAM + p->unk_3C * 0x800);
        p->unk_4C = (u32*)&reg_G2S_DB_BG0OFS + (bg - 4);
        p->unk_48 = (void*)(HW_DB_BG_VRAM + p->unk_40 * 0x4000);
        p->unk_58 = gm->func_0204ac04(1, bg - 4);
        p->unk_38 = 1;
    }
    MI_CpuClear16(p->unk_48, 0x20);
    MI_CpuClear16(p->unk_44, 0x400);
    if (!p->unk_73) {
        p->unk_14->unk_11 = 1;
    }
    p->unk_72 = p->unk_7C->unk_6D_6;
    p->unk_54 = 0x400;
    u32 n = p->unk_54;
    if (n & 1) {
        n++;
    }
    if (p->unk_50 == 0) {
        p->unk_50 = new u8[n];
        for (int i = 0; i < 0x400; i++) {
            p->unk_50[i] = p->unk_73 ? 0 : 0xff;
        }
    }
    if (!p->unk_73) {
        u8* src = (u8*)p->unk_14->unk_18.unk_1C;
        u8* dst = p->unk_50;
        for (int y = 0; y < 32; y++) {
            for (int x = 0; x < 32; x++) {
                int i = x + y * 32;
                u16 c = p->unk_18->unk_20[p->unk_38][src[i]];
                if (c == 0xffff) {
                    c = func_02077ae0(p->unk_58, p->unk_18, src[i]);
                } else {
                    p->unk_58->unk_04[c]++;
                }
                dst[i] = c;
            }
        }
    } else {
        MI_CpuClear16(p->unk_58->unk_20, 0x40);
    }
    p->unk_71 = 1;
}

void func_02089244(Unk_02089b20* p) {
    if (!p->unk_73 && p->unk_14 == 0) {
        return;
    }
    if (p->unk_50 == 0) {
        return;
    }
    Unk_02047bfc* e = p->unk_7C;
    data_027e04a0->func_0204ae04((u32)p);
    e->unk_6D_5 = e->unk_10;
}

void func_02089010(Unk_02089b20* p) {
    Unk_02047bfc* e = p->unk_7C;
    int v = GX_GetVCount();
    if (v >= 0 && v < 192) {
        return;
    }
    if (p->unk_71) {
        u32 bg = e->unk_34;
        if (bg <= 3) {
            GX_SetVisiblePlane(1 << bg | GX_GetVisiblePlane());
        } else {
            GXS_SetVisiblePlane(1 << (bg - 4) | GXS_GetVisiblePlane());
        }
        u16* pal = p->unk_1C->unk_18->unk_0C;
        Unk_0207841c* s = data_027e04a0->func_0204abf0(p->unk_38);
        DC_FlushRange(pal, 0x200);
        MI_DmaCopy16(3, pal, s->unk_108, 0x200);
        Unk_02047bfc_V a;
        Unk_02047bfc_V b;
        e->func_02070a20(&a, &b);
        G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG3 |
                                   GX_WND_PLANEMASK_OBJ,
                               FALSE);
        G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_OBJ, TRUE);
        G2S_SetWnd0Position(a.unk_00 >> 12, a.unk_04 >> 12, b.unk_00 >> 12, b.unk_04 >> 12);
        GXS_SetVisibleWnd(GX_WNDMASK_W0);
        DC_FlushRange(p->unk_50, 0x400);
        MI_DmaCopy16(3, p->unk_50, p->unk_44, 0x400);
        p->unk_71 = 0;
    }
    s32 y = 0;
    s32 x = 0;
    Unk_02047bfc_V c;
    Unk_02047bfc_V d;
    e->func_02070a34(&x, &y, &c, &d);
    MtxFx22 m;
    m._00 = x;
    m._01 = y;
    m._10 = -y;
    m._11 = x;
    G2S_SetBG2Affine(&m, c.unk_00, c.unk_04, d.unk_00, d.unk_04);
}

// Sets a tile of the screen as placed, if it is inside.
// REVISIT: an inline function for func_02088bc4's cell loop: with xx and yy as locals of the loop its inner `for`
// tests w / 8 twice (8 bytes more than the ROM).
static inline void Unk_setTile(Unk_02089b20* p, int xx, int yy, u8 v) {
    if (xx >= 0 && xx < 32 && yy >= 0 && yy < 32) {
        p->unk_50[xx + yy * 32] = v;
    }
}

// Whether a 4-bit character (32 bytes at off) is all 0.
// REVISIT: the copy of the parameter after `empty` gives the characters r4 and the flag r6, as in the ROM (without
// it they swap); the index assigned twice keeps `c + off` from being hoisted out of the loop.
static inline bool Unk_isEmpty(const u8* c_, u32 off) {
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

void func_02088bc4(Unk_02089b20* p, Unk_02084368* s, const Unk_02047bfc_V* pos, u8 id) {
    int tx = (u8)((pos->unk_00 >> 12) / 8);
    u8 ty = (pos->unk_04 >> 12) / 8;
    u8* chr = 0;
    u32 size = 0;
    func_02081ff4(s, &chr, &size);
    u8 used[0x40];
    for (u32 i = 0; i < size; i += 32) {
        if (Unk_isEmpty(chr, i)) {
            used[i / 32] = 0;
        } else {
            used[i / 32] = 1;
        }
    }
    u8* sp = &p->unk_78[id];
    u8 slot = *sp;
    if (slot == 0xff) {
        u8* vram = p->unk_58->unk_20;
        vram += p->unk_74 * 64;
        slot = p->unk_74;
        *sp = slot;
        for (u32 k = 0; k < size >> 5; k++) {
            if (used[k]) {
                u8* buf = &data_020ff9dc[data_020ff9a0 * 32];
                // REVISIT: a copy of chr so the loop loads it once (chr's address is taken, so read directly it is
                // reloaded on every pass, and the ROM's spill of the second 0 and its frame do not come out).
                // The source index is m / 2, not a counter of its own.
                u8* src = chr;
                for (int m = 0; m < 64; m += 2) {
                    u8 v = src[m / 2];
                    int lo = v & 0xf;
                    int hi = (v >> 4) & 0xf;
                    buf[m] = lo | (lo ? 0x90 : 0);
                    buf[m + 1] = hi | (hi ? 0x90 : 0);
                }
                MI_DmaCopy16(3, buf, vram, 64);
                data_020ff9a0 = (data_020ff9a0 + 1) % 4;
                vram += 64;
                p->unk_74++;
                if (p->unk_74 > 223) {
                    p->unk_74 = 223;
                    for (u32 q = k; q < size >> 5; q++) {
                        used[q] = 0;
                    }
                }
            }
            chr += 32;
        }
    }
    Unk_02088bc4_Cell* cell = func_02081fd0(s);
    const u16* oam = (const u16*)cell->pOamAttrArrayHead;
    int c = 0;
    for (u16 n = cell->numOAMAttrs; n != 0; n--, oam += 3) {
        int k = (oam[1] >> 14) | ((oam[0] & 0xc000) >> 12);
        int w = data_027e028c[k];
        int h = data_027e02ac[k];
        s16 oy = oam[0] & 0xff;
        s16 ox = oam[1] & 0x1ff;
        if (oy & 0x80) {
            oy |= 0xff00;
        }
        if (ox & 0x100) {
            ox |= 0xfe00;
        }
        for (int ry = 0; ry < h / 8; ry++) {
            for (int rx = 0; rx < w / 8; rx++) {
                u8 v = 0;
                if (used[c]) {
                    v = slot;
                    slot++;
                }
                Unk_setTile(p, (ox >> 3) + (tx + rx), (oy >> 3) + (ty + ry), v);
                c++;
            }
        }
    }
    p->unk_71 = 1;
}
