// 0x020b536c..0x020b7f00 (.text), 0x020e3024..0x020e30c0 (.data): one translation unit, Thumb code then ARM code
// (between nitro/code32.h and the end of the file, where the std::sort and std::vector copies are made).
//
// Unk_020b7068: the hot seat panel at data_ov002_0212e5c0 + 0x298 (overlay 2 constructs and destroys it; the in-race
// HUD, 0x020b31e4, calls the rest). func_020b6408 sets it up for unk_1B0 players ("HotSeatPlayer"), up to four rows
// (unk_24C) of a name text, an overlay 2 counter and two sprites ("HUD/Cell/updownsprites"), two arrows (unk_1A0,
// unk_1A4) and the texts "HotSeatStart", "HotSeatTime" and "HotSeatNoTries". func_020b5b8c sorts the players by
// unk_1D8 and fills the rows. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_0208a344.h"
#include "unk_0208a960.h"
#include "unk_02046e5c.h"
#include "unk_020ffbe0.h"

#include <algorithm>
#include <vector>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct Unk_ov002_0210f04c {
    u8 unk_00[0x54];

    Unk_ov002_0210f04c();
    ~Unk_ov002_0210f04c();
    void func_0210e8e0(s32 v);
    void func_0210eb34(u8 show);
    void func_0210ec5c();
    void func_0210ed60(const Unk_Vec2& pos, int a, int b, int c, int d, int e);
};

extern "C" {
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
void func_ov002_0210e938(Unk_ov002_0210f04c* p);
void func_ov002_0210e974(Unk_ov002_0210f04c* p, int v);
}

// ---- the unit ----

// A player and the value the rows are sorted by (func_020b5b8c).
struct Unk_020b536c_Entry {
    s32 unk_00;
    s32 unk_04;  // the player

    bool operator<(const Unk_020b536c_Entry& o) const { return unk_00 < o.unk_00; }
};

struct Unk_020b7068 {
    typedef Unk_020069b8_T<Unk_020f3610> H;

    u8 unk_000;
    Unk_Ptr<Unk_02090a08> unk_004;
    Unk_Ptr<Unk_02090a08> unk_008;
    Unk_ov002_0210f04c unk_00C[4];
    Unk_Ptr<Unk_0208fd8c> unk_15C[4];
    Unk_Ptr<Unk_0208fd8c> unk_16C;
    Unk_Ptr<Unk_0208fd8c> unk_170;
    Unk_Ptr<Unk_0208fd8c> unk_174;
    Unk_Ptr<Unk_0208fd8c> unk_178;
    Unk_Ptr<Unk_0208fd8c> unk_17C;
    Unk_0203fb84_T<Unk_02070894> unk_180[4];
    Unk_0203fb84_T<Unk_02070894> unk_190[4];
    Unk_0203fb84_T<Unk_02070894> unk_1A0;
    Unk_0203fb84_T<Unk_02070894> unk_1A4;
    s32 unk_1A8;
    s32 unk_1AC;
    s32 unk_1B0;  // the players
    s32 unk_1B4;  // the player shown selected
    s32 unk_1B8[8];
    s32 unk_1D8[8];
    fx32 unk_1F8;
    s32 unk_1FC[8];
    s32 unk_21C[8];  // each player's row, -1 for none
    s32 unk_23C[4];  // each row's player
    s32 unk_24C;     // the rows
    u8 unk_250;

    Unk_020b7068();
    ~Unk_020b7068();
    void func_020b536c(int i);
    void func_020b554c(s32 v);
    void func_020b55a4(s32 v);
    void func_020b55cc();
    void func_020b561c(int i);
    void func_020b5774(int i);
    void func_020b58cc(int i);
    void func_020b5a10();
    void func_020b5b00();
    void func_020b5b30(int i, s32 v);
    void func_020b5b3c(int i, s32 v);
    void func_020b5b48(int i, s32 v);
    void func_020b5b8c(int sel);
    void func_020b5fc4();
    void func_020b5ffc();
    void func_020b6048();
    void func_020b6408(s32 count);

    void hideTexts() {
        if (unk_16C.ptr != 0) {
            unk_16C->func_0208c4d8(0);
            unk_170->func_0208c4d8(0);
            unk_174->func_0208c4d8(0);
            unk_178->func_0208c4d8(0);
            unk_17C->func_0208c4d8(0);
        }
    }
    void setName(int i);
};

static inline const char* Unk_020b536c_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

static inline const char* Unk_020b536c_name(int i) {
    Unk_02042600* t = data_020f361c;
    return ((Unk_020b00a4*)t->unk_04[t->unk_02 * 3].unk_00)->unk_38[i];
}

static inline fx32 Unk_020b536c_div(fx32 a, fx32 b) {
    if (b == 0) {
        return 0;
    }
    return FX_Div(a, b);
}

Unk_020b7068::Unk_020b7068()
    : unk_000(1), unk_1A8(0), unk_1AC(0), unk_1B0(0), unk_1B4(-1), unk_1F8(0), unk_24C(0), unk_250(1) {
}

Unk_020b7068::~Unk_020b7068() {
    func_020b6048();
}

void Unk_020b7068::func_020b6408(s32 count) {
    Unk_020ffc08* fonts = data_020ffc08;
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    unk_004 = new Unk_02090a08(layer, 0);
    unk_008 = new Unk_02090a08(layer, 1);
    unk_1B0 = count;
    fx32 step;
    Unk_Vec2 pos;
    pos.x = 0x60000;
    pos.y = 0x64000;
    Unk_Vec2 textPos;
    textPos.y = 0x62000;
    Unk_Vec2 spritePos;
    spritePos.y = 0x5a000;
    step = 0x14000;
    unk_24C = unk_1B0 >= 4 ? 4 : unk_1B0;
    if (unk_24C == 2) {
        pos.y += 0xe000;
        textPos.y += 0xe000;
        spritePos.y += 0xe000;
        step = 0x20000;
    } else if (unk_24C == 3) {
        pos.y += 0x8000;
        textPos.y += 0x8000;
        spritePos.y += 0x8000;
        step = 0x16000;
    }
    for (int i = 0; i < unk_24C; i++) {
        unk_00C[i].func_0210ed60(pos, 1, 0, 0, 0, 1);
        unk_15C[i] = func_02091010(fonts, "", 0x1b000, textPos.y, 0, 0, 0, 0xfc000);
        unk_008->func_0209073c(func_0208f868(unk_15C[i].ptr));
        unk_180[i] = new (data_020fbef4) Unk_02070894();
        unk_180[i]->func_0203e46c(H("HUD/Cell/updownsprites"));
        unk_180[i]->func_0203e450(H("HUD/Cell/updownsprites"));
        unk_180[i]->func_0203e434(H("HUD/Cell/hud_ui_palette"));
        unk_180[i]->setUnk2C(0xa8000, spritePos.y);
        unk_180[i]->unk_4C = 1;
        unk_180[i]->setUnk46(4);
        unk_180[i]->unk_4A = 8;
        layer->func_02057ba4(unk_180[i].ptr);
        unk_190[i] = new (data_020fbef4) Unk_02070894();
        unk_190[i]->func_0203e46c(H("HUD/Cell/updownsprites"));
        unk_190[i]->func_0203e450(H("HUD/Cell/updownsprites"));
        unk_190[i]->func_0203e434(H("HUD/Cell/hud_ui_palette"));
        unk_190[i]->setUnk2C(0xa8000, spritePos.y);
        unk_190[i]->unk_4C = 1;
        unk_190[i]->setUnk46(4);
        unk_190[i]->unk_10 = 0;
        unk_190[i]->unk_4A = 4;
        layer->func_02057ba4(unk_190[i].ptr);
        pos.y += step;
        textPos.y += step;
        spritePos.y += step;
    }
    for (int i = 0; i < unk_1B0; i++) {
        unk_1B8[i] = 0;
        unk_1D8[i] = 0;
        unk_1FC[i] = 0;
    }
    unk_1A0 = new (data_020fbef4) Unk_02070894();
    unk_1A0->func_0203e46c(H("HUD/Cell/updownsprites"));
    unk_1A0->func_0203e450(H("HUD/Cell/updownsprites"));
    unk_1A0->func_0203e434(H("HUD/Cell/hud_ui_palette"));
    unk_1A0->setUnk2C(0x80000, 0x4a000);
    unk_1A0->unk_4C = 1;
    unk_1A0->setUnk46(3);
    layer->func_02057ba4(unk_1A0.ptr);
    unk_1A4 = new (data_020fbef4) Unk_02070894();
    unk_1A4->func_0203e46c(H("HUD/Cell/updownsprites"));
    unk_1A4->func_0203e450(H("HUD/Cell/updownsprites"));
    unk_1A4->func_0203e434(H("HUD/Cell/hud_ui_palette"));
    unk_1A4->setUnk2C(0x80000, 0xaf000);
    unk_1A4->unk_4C = 1;
    unk_1A4->setUnk46(2);
    layer->func_02057ba4(unk_1A4.ptr);
    unk_16C = func_02091010(fonts, "", 0xf7000, 0x2a000, 3, 2, 0, 0xfc000);
    unk_004->func_0209073c(func_0208f868(unk_16C.ptr));
    unk_170 = func_02091010(fonts, "", 0xf7000, 0x2a000, 2, 2, 0, 0xfc000);
    unk_004->func_0209073c(func_0208f868(unk_170.ptr));
    s32 w;
    w = func_0208a960(func_020910a4(data_020ffc08, 1).ptr, Unk_020b536c_text("HotSeatStart"));
    unk_174 = func_02091010(fonts, "HotSeatStart", 0xf7000, 0x4e000, w < 0xf8000, 2, 0, 0xfc000);
    unk_004->func_0209073c(func_0208f868(unk_174.ptr));
    w = func_0208a960(func_020910a4(data_020ffc08, 1).ptr, Unk_020b536c_text("HotSeatTime"));
    unk_178 = func_02091010(fonts, "HotSeatTime", 0xf7000, 0x4e000, w < 0xf8000, 2, 0, 0xfc000);
    unk_004->func_0209073c(func_0208f868(unk_178.ptr));
    w = func_0208a960(func_020910a4(data_020ffc08, 1).ptr, Unk_020b536c_text("HotSeatNoTries"));
    unk_17C = func_02091010(fonts, "HotSeatNoTries", 0xf7000, 0x4e000, w < 0xf8000, 2, 0, 0xfc000);
    unk_004->func_0209073c(func_0208f868(unk_17C.ptr));
    unk_250 = 1;
    hideTexts();
}

void Unk_020b7068::func_020b6048() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    unk_004 = 0;
    unk_008 = 0;
    for (int i = 0; i < 4; i++) {
        unk_00C[i].func_0210ec5c();
    }
    for (int i = 0; i < 4; i++) {
        unk_15C[i] = 0;
    }
    unk_16C = 0;
    unk_170 = 0;
    unk_174 = 0;
    unk_178 = 0;
    unk_17C = 0;
    for (int i = 0; i < 4; i++) {
        if (unk_180[i].ptr != 0) {
            layer->func_02057a10(unk_180[i].ptr);
        }
        unk_180[i] = 0;
        if (unk_190[i].ptr != 0) {
            layer->func_02057a10(unk_190[i].ptr);
        }
        unk_190[i] = 0;
    }
    if (unk_1A0.ptr != 0) {
        layer->func_02057a10(unk_1A0.ptr);
    }
    unk_1A0 = 0;
    if (unk_1A4.ptr != 0) {
        layer->func_02057a10(unk_1A4.ptr);
    }
    unk_1A4 = 0;
    unk_000 = 0;
    unk_1B0 = 0;
    unk_1A8 = 0;
    unk_1AC = 0;
    unk_1B4 = -1;
    unk_1F8 = 0;
    unk_24C = 0;
}

#include <nitro/code32.h>

void Unk_020b7068::func_020b5ffc() {
    for (int i = 0; i < unk_1B0; i++) {
        unk_1B8[i] = 0;
        unk_1D8[i] = 0;
        unk_1FC[i] = 0;
        func_020b536c(i);
    }
}

void Unk_020b7068::func_020b5fc4() {
    if (unk_1B0 != 0 && unk_000) {
        func_020b536c(unk_1B4);
    }
}

void Unk_020b7068::func_020b5b8c(int sel) {
    for (int i = 0; i < unk_24C; i++) {
        func_ov002_0210e938(&unk_00C[i]);
    }
    unk_1B4 = sel;
    std::vector<Unk_020b536c_Entry> v(unk_1B0);
    for (int i = 0; i < unk_1B0; i++) {
        v[i].unk_04 = i;
        v[i].unk_00 = unk_1D8[i];
    }
    std::sort(v.begin(), v.end());
    s32 pos = 0;
    for (int i = 0; i < unk_1B0; i++) {
        unk_21C[i] = -1;
        if (sel == v[i].unk_04) {
            pos = i;
        }
    }
    s32 n = unk_1B0;
    s32 below = n - pos - 1;
    s32 first = 0;
    if (pos >= unk_24C) {
        first = pos - unk_24C + 1;
    }
    s32 last = first + n;
    if (last > first + unk_24C) {
        last = first + unk_24C;
    }
    if (last > n) {
        last = n;
    }
    s32 row = 0;
    Unk_02042600* t = data_020f361c;
    Unk_020b00a4* rec = (Unk_020b00a4*)t->unk_04[t->unk_02 * 3].unk_00;
    for (; first < last; first++) {
        unk_23C[row] = v[first].unk_04;
        unk_21C[v[first].unk_04] = row;
        unk_15C[row]->func_0208c494(sel == v[first].unk_04 ? (u8)4 : (u8)0);
        unk_15C[row]->func_0208c4d8(1);
        char buf[64];
        func_0208a388(buf, rec->unk_38[v[first].unk_04]);
        u32 len = func_0208a390(buf);
        char* end = buf + len;
        while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, buf) > 0x42000) {
            if (len == 1) {
                break;
            }
            *--end = 0;
            len--;
        }
        unk_15C[row]->func_0208fbfc(buf);
        if (sel == v[first].unk_04) {
            func_ov002_0210e974(&unk_00C[row], 0);
        }
        unk_00C[row].func_0210eb34(1);
        unk_00C[row].func_0210e8e0(unk_1D8[v[first].unk_04]);
        func_020b536c(v[first].unk_04);
        row++;
    }
    if (unk_1A4.ptr != 0) {
        unk_1A4->unk_10 = below != 0 && unk_1B0 > 4;
    }
    if (unk_1A0.ptr != 0) {
        unk_1A0->unk_10 = pos != 0 && unk_1B0 > 4;
    }
}

void Unk_020b7068::func_020b5b48(int i, s32 v) {
    s32 row = unk_21C[i];
    if (row != -1) {
        unk_00C[row].func_0210e8e0(v);
    }
    unk_1D8[i] = v;
}

void Unk_020b7068::func_020b5b3c(int i, s32 v) {
    unk_1B8[i] = v;
}

void Unk_020b7068::func_020b5b30(int i, s32 v) {
    unk_1FC[i] = v;
}

void Unk_020b7068::func_020b5b00() {
    unk_250 = 1;
    if (unk_1B4 != -1) {
        func_020b5b8c(unk_1B4);
    }
}

void Unk_020b7068::func_020b5a10() {
    for (int i = 0; i < unk_24C; i++) {
        unk_00C[i].func_0210eb34(0);
        if (unk_15C[i].ptr != 0) {
            unk_15C[i]->func_0208c4d8(0);
        }
        if (unk_180[i].ptr != 0) {
            unk_180[i]->unk_10 = 0;
        }
        if (unk_190[i].ptr != 0) {
            unk_190[i]->unk_10 = 0;
        }
    }
    if (unk_1A4.ptr != 0) {
        unk_1A4->unk_10 = 0;
    }
    if (unk_1A0.ptr != 0) {
        unk_1A0->unk_10 = 0;
    }
    unk_250 = 0;
    hideTexts();
}

void Unk_020b7068::setName(int i) {
    char buf[256];
    const char* name = Unk_020b536c_name(i);
    func_0208a344(buf, sizeof(buf), Unk_020b536c_text("HotSeatPlayer"), name);
    unk_16C->func_0208fbfc(buf);
    unk_170->func_0208fbfc(buf);
    bool wide = func_0208a960(func_020910a4(data_020ffc08, 3).ptr, buf) > 0xf2000;
    unk_16C->func_0208c4d8(!wide);
    unk_170->func_0208c4d8(wide);
}

void Unk_020b7068::func_020b58cc(int i) {
    char buf[256];
    Unk_02042600* t = data_020f361c;
    Unk_020b00a4* rec = (Unk_020b00a4*)t->unk_04[t->unk_02 * 3].unk_00;
    func_0208a344(buf, sizeof(buf), Unk_020b536c_text("HotSeatPlayer"), rec->unk_38[i]);
    unk_16C->func_0208fbfc(buf);
    unk_170->func_0208fbfc(buf);
    bool wide = func_0208a960(func_020910a4(data_020ffc08, 3).ptr, buf) > 0xf2000;
    unk_16C->func_0208c4d8(!wide);
    unk_170->func_0208c4d8(wide);
    unk_174->func_0208c4d8(1);
    unk_178->func_0208c4d8(0);
    unk_17C->func_0208c4d8(0);
}

void Unk_020b7068::func_020b5774(int i) {
    setName(i);
    unk_174->func_0208c4d8(1);
    unk_178->func_0208c4d8(0);
    unk_17C->func_0208c4d8(0);
    unk_174->func_0208c4d8(0);
    unk_178->func_0208c4d8(1);
}

void Unk_020b7068::func_020b561c(int i) {
    setName(i);
    unk_174->func_0208c4d8(1);
    unk_178->func_0208c4d8(0);
    unk_17C->func_0208c4d8(0);
    unk_174->func_0208c4d8(0);
    unk_17C->func_0208c4d8(1);
}

void Unk_020b7068::func_020b55cc() {
    hideTexts();
}

void Unk_020b7068::func_020b55a4(s32 v) {
    unk_1A8 = v;
    unk_1AC = 0;
    unk_1F8 = FX_Div(unk_1A8, 0x48000);
}

void Unk_020b7068::func_020b554c(s32 v) {
    unk_1AC = v;
    unk_1A8 = 0;
    fx32 d = (fx32)((unk_1AC << FX32_SHIFT) + 0.5);
    unk_1F8 = d == 0 ? 0 : FX_Div(0x48000, d);
}

void Unk_020b7068::func_020b536c(int i) {
    // REVISIT: y and q declared first, C style: a long-lived local declared at the top takes a higher callee-saved
    // register than one declared where it is assigned (row r7, q r8, y r9 as in the ROM).
    fx32 y;
    Unk_Vec2* q;
    s32 w;
    if (unk_1AC != 0) {
        fx32 a = (fx32)((unk_1AC << FX32_SHIFT) + 0.5);
        fx32 b = (fx32)((unk_1FC[i] << FX32_SHIFT) + 0.5);
        w = FX_Mul(unk_1F8, a - b) >> FX32_SHIFT;
    } else {
        w = (0x48000 - Unk_020b536c_div(unk_1B8[i], unk_1F8)) >> FX32_SHIFT;
    }
    s32 hi = w / 8;
    s32 lo = w % 8;
    if (hi > 9) {
        hi = 9;
    }
    s32 row = unk_21C[i];
    if (hi < 0) {
        hi = 0;
    }
    if (lo < 0) {
        lo = 0;
    }
    s32 f1 = 13 - hi;
    s32 f2 = 22 - lo;
    if (row == -1) {
        return;
    }
    unk_180[row]->setUnk46(f1);
    unk_180[row]->unk_10 = unk_250;
    unk_180[row]->unk_4D = i == unk_1B4 ? 2 : 0;
    unk_190[row]->setUnk46(f2);
    unk_190[row]->unk_10 = lo != 0 && unk_250 ? 1 : 0;
    Unk_02070894* a = unk_180[row].ptr;
    Unk_02070894* b = unk_190[row].ptr;
    // REVISIT: the position read and written through pointers to the two words (the ROM's add #44 / ldr [rX, #4]).
    Unk_Vec2* p = (Unk_Vec2*)&a->unk_2C;
    q = (Unk_Vec2*)&b->unk_2C;
    y = p->y;
    q->x = p->x + (fx32)((hi << 15) + 0.5);
    q->y = y;
    unk_190[row]->unk_4D = i == unk_1B4 ? 2 : 0;
}
