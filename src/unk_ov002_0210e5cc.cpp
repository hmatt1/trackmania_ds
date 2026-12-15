// Overlay 2, 0x0210e5cc..0x0210f0e8 (.text), 0x0212d210..0x0212d254 (.data): one translation unit, ARM code (the
// counter's small functions, after nitro/code32.h) then Thumb code (the functions before it).
//
// Unk_ov002_0210f04c: the HUD's time counter (84 bytes; src/unk_020b1454.h, src/unk_020b536c.cpp, src/unk_020c6010.cpp
// and the hot seat race hold them). unk_00 are its eight digit sprites (minutes, ':', seconds, ':', hundredths; font
// "Fonts/Cell/Font40" or "Fonts/Cell/Font28", palette "HUD/cell/HUD_UI_palette"), put in the layer unk_24 by
// func_0210ed60. unk_28 is the time (counting down when its unk_04 is set); unk_4C set shows dashes instead.
// func_0210e9ac runs it a frame: the time, the highlight (unk_3C frames of unk_30/unk_34 other than 15/25) and the
// blinking (unk_44 frames, every 10th toggles the sprites). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>

// The object has no -1 temporaries of func_02044db4 (src/unk_020069b8.h).
#define UNK_020069B8_NO_FUNC_02044DB4

#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_02070894.h"
#include "unk_vec2.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// src/unk_020437a0.cpp: a time in fx32 seconds that func_020437a0 moves on by a number of frames (down while unk_04
// is set, not below 0).
struct Unk_020437a0 {
    fx32 unk_00;
    u8 unk_04;
    void func_020437a0(u32 a);
    // REVISIT: the two shapes of 0x0210e8ac/0x0210e8c4/0x0210eb60 (a store of the value just read); their real form
    // is not known.
    void countDown(fx32 t) {
        unk_00 = t;
        unk_04 = 1;
    }
    void countUp() {
        unk_00 = 0;
        unk_04 = 0;
    }
};

// ---- the unit ----

struct Unk_ov002_0210f04c {
    typedef Unk_02070894::H H;

    Unk_0203fb84_T<Unk_02070894> unk_00[8];
    Unk_0203fb84_T<Unk_02070894> unk_20;
    Unk_0203fb84_T<Unk_02057d90> unk_24;
    Unk_020437a0 unk_28;
    s32 unk_30;  // the digits' first cell
    s32 unk_34;  // the separators' cell
    u8 unk_38;   // shown
    u8 unk_39;   // the time runs
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    u8 unk_4C;
    s32 unk_50;

    Unk_ov002_0210f04c();
    ~Unk_ov002_0210f04c();
    void func_0210e5cc();
    void func_0210e8e0(s32 v);
    void func_0210e918(int v);
    void func_0210e9ac(s32 v);
    void func_0210eb34(u8 show);
    void func_0210ebb4(const Unk_0203fb84_T<Unk_02057d90>& layer);
    void func_0210ec5c();
    // c and e are read as bytes from the stack (ldrb); b is not used. The callers (src/unk_020b1454.h,
    // src/unk_020b536c.cpp, src/unk_020bdbf0.cpp, src/unk_020c6010.cpp) still declare them int.
    void func_0210ed60(const Unk_Vec2& pos, int a, int b, u8 c, int d, u8 e);
};

extern "C" {
void func_ov002_0210e894(Unk_ov002_0210f04c* p);
void func_ov002_0210e8a0(Unk_ov002_0210f04c* p);
void func_ov002_0210e8ac(Unk_ov002_0210f04c* p);
void func_ov002_0210e8c4(Unk_ov002_0210f04c* p);
void func_ov002_0210e908(Unk_ov002_0210f04c* p);
void func_ov002_0210e930(Unk_ov002_0210f04c* p, int v);
void func_ov002_0210e938(Unk_ov002_0210f04c* p);
void func_ov002_0210e974(Unk_ov002_0210f04c* p, int v);
Unk_Vec2 func_ov002_0210eb0c(int a);
void func_ov002_0210eb60(Unk_ov002_0210f04c* p);
}

static const char* data_ov002_0212d214 = "Fonts/Cell/Font28";
static const char* data_ov002_0212d210 = "Fonts/Cell/Font40";

Unk_ov002_0210f04c::Unk_ov002_0210f04c() {
    unk_28.unk_00 = 0;
    unk_28.unk_04 = 0;
    unk_30 = 15;
    unk_34 = 25;
    unk_38 = 0;
    unk_39 = 0;
    unk_3C = 0;
    unk_40 = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_4C = 0;
    unk_50 = 0;
    data_020e54c4->vf38(H(data_ov002_0212d214));
    data_020e54c4->vf38(H(data_ov002_0212d210));
}

Unk_ov002_0210f04c::~Unk_ov002_0210f04c() {
    if (unk_24) {
        func_0210ebb4(Unk_0203fb84_T<Unk_02057d90>((Unk_02057d90*)0));
    }
}

void Unk_ov002_0210f04c::func_0210ed60(const Unk_Vec2& pos, int a, int b, u8 c, int d, u8 e) {
    int flag;
    if (a) {
        flag = 1;
    } else {
        flag = 0;
    }
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    fx32 x = pos.x;
    fx32 y = pos.y;
    H pal("HUD/cell/HUD_UI_palette");
    H font;
    if (e) {
        font.func_020443bc(data_ov002_0212d214);
    } else {
        font.func_020443bc(data_ov002_0212d210);
    }
    for (int i = 0; i < 8; i++) {
        Unk_0203fb84_T<Unk_02070894> s = new (data_020fbef4) Unk_02070894();
        unk_00[i] = s;
        s->func_0203e46c(font);
        s->func_0203e450(font);
        s->func_0203e434(pal);
        s->setUnk2C(x, y);
        s->unk_4C = flag;
        if (i == 2 || i == 5) {
            s->setUnk46(unk_34);
            if (e) {
                x += 0x5000;
            } else {
                x += 0x8000;
            }
        } else {
            s->setUnk46(unk_30);
            if (e) {
                x += 0xa000;
            } else {
                x += 0xf000;
            }
        }
        s->unk_10 = 1;
        if (layer) {
            layer->func_02057ba4(s);
        }
    }
    unk_24 = layer;
    unk_38 = 1;
    unk_39 = 0;
    unk_4C = c;
    unk_50 = d;
}

void Unk_ov002_0210f04c::func_0210ec5c() {
    for (int i = 0; i < 8; i++) {
        if (unk_00[i]) {
            if (unk_24) {
                unk_24->func_02057a10(unk_00[i]);
            }
            unk_00[i] = (Unk_02070894*)0;
        }
    }
    if (unk_20) {
        if (unk_24) {
            unk_24->func_02057a10(unk_20);
        }
    }
    unk_20 = (Unk_02070894*)0;
    unk_24 = (Unk_02057d90*)0;
    unk_38 = 0;
    unk_39 = 0;
}

void Unk_ov002_0210f04c::func_0210ebb4(const Unk_0203fb84_T<Unk_02057d90>& layer) {
    if (unk_24.ptr != layer.ptr) {
        if (unk_24) {
            for (int i = 0; i < 8; i++) {
                if (unk_00[i]) {
                    unk_24->func_02057a10(unk_00[i]);
                }
            }
            if (unk_20) {
                unk_24->func_02057a10(unk_20);
            }
        }
        unk_24 = layer;
        if (unk_24) {
            for (int i = 0; i < 8; i++) {
                if (unk_00[i]) {
                    unk_24->func_02057ba4(unk_00[i]);
                }
            }
            if (unk_20) {
                unk_24->func_02057ba4(unk_20);
            }
        }
    }
}

void func_ov002_0210eb60(Unk_ov002_0210f04c* p) {
    p->unk_30 = 15;
    p->unk_34 = 25;
    p->unk_38 = 1;
    p->unk_39 = 0;
    p->unk_3C = 0;
    p->unk_40 = 0;
    p->unk_44 = 0;
    if (p->unk_4C) {
        p->unk_28.countDown(p->unk_50);
    } else {
        p->unk_28.countUp();
        p->unk_28.unk_00 = p->unk_50;
    }
    if (p->unk_00[0]) {
        p->func_0210e5cc();
    }
}

void Unk_ov002_0210f04c::func_0210eb34(u8 show) {
    for (int i = 0; i < 8; i++) {
        if (unk_00[i]) {
            unk_00[i]->unk_10 = show;
        }
    }
    if (unk_20) {
        unk_20->unk_10 = show;
    }
    unk_38 = show;
}

Unk_Vec2 func_ov002_0210eb0c(int a) {
    if (a) {
        return Unk_Vec2(0x46000, 0xc000);
    }
    return Unk_Vec2(0x6a000, 0x12000);
}

#include <nitro/code32.h>

void Unk_ov002_0210f04c::func_0210e9ac(s32 v) {
    if (unk_39) {
        unk_28.func_020437a0(v);
    }
    if (unk_3C > 0) {
        unk_3C--;
        if (unk_3C == 0) {
            unk_30 = 15;
            unk_34 = 25;
        }
    }
    if (unk_40 > 0) {
        unk_40--;
    }
    if (unk_44 != 0) {
        unk_44--;
        if (unk_44 == 0) {
            func_0210eb34(unk_38);
        } else if (unk_38 && unk_44 % 10 == 0) {
            for (int i = 0; i < 8; i++) {
                if (unk_00[i]) {
                    unk_00[i]->unk_10 = !unk_00[i]->unk_10;
                }
            }
            if (unk_20) {
                unk_20->unk_10 = !unk_20->unk_10;
            }
        }
    }
    if (unk_00[0] && unk_40 == 0) {
        func_0210e5cc();
    }
}

void func_ov002_0210e974(Unk_ov002_0210f04c* p, int v) {
    p->unk_3C = v;
    p->unk_30 = 15;
    p->unk_34 = 25;
    if (p->unk_40 == 0) {
        p->func_0210e5cc();
    }
}

void func_ov002_0210e938(Unk_ov002_0210f04c* p) {
    p->unk_3C = 0;
    p->unk_30 = 15;
    p->unk_34 = 25;
    if (p->unk_40 == 0) {
        p->func_0210e5cc();
    }
}

void func_ov002_0210e930(Unk_ov002_0210f04c* p, int v) {
    p->unk_44 = v;
}

void Unk_ov002_0210f04c::func_0210e918(int v) {
    unk_39 = 0;
    unk_4C = v;
    func_0210e5cc();
}

void func_ov002_0210e908(Unk_ov002_0210f04c* p) {
    p->unk_44 = 0;
    p->unk_40 = 0;
}

void Unk_ov002_0210f04c::func_0210e8e0(s32 v) {
    unk_28.unk_00 = v;
    if (unk_40 == 0) {
        func_0210e5cc();
    }
}

void func_ov002_0210e8c4(Unk_ov002_0210f04c* p) {
    fx32 t = p->unk_28.unk_00;
    p->unk_28.countUp();
    p->unk_28.unk_00 = t;
    p->unk_4C = 0;
}

void func_ov002_0210e8ac(Unk_ov002_0210f04c* p) {
    fx32 t = p->unk_28.unk_00;
    // REVISIT: volatile keeps the store of the value just read (the ROM has it).
    *(volatile fx32*)&p->unk_28.unk_00 = t;
    p->unk_28.unk_04 = 1;
    p->unk_4C = 1;
}

void func_ov002_0210e8a0(Unk_ov002_0210f04c* p) {
    p->unk_39 = 1;
}

void func_ov002_0210e894(Unk_ov002_0210f04c* p) {
    p->unk_39 = 0;
}

void Unk_ov002_0210f04c::func_0210e5cc() {
    if (unk_4C) {
        unk_00[0]->setUnk46(12);
        unk_00[1]->setUnk46(12);
        unk_00[2]->setUnk46(25);
        unk_00[3]->setUnk46(12);
        unk_00[4]->setUnk46(12);
        unk_00[5]->setUnk46(25);
        unk_00[6]->setUnk46(12);
        unk_00[7]->setUnk46(12);
    } else {
        fx32 time = unk_28.unk_00;
        if (time < 0) {
            time = 0;
        } else if (time >= 0x176ffd7) {
            time = 0x176ffd7;
        }
        s32 seconds = time >> FX32_SHIFT;
        time -= seconds << FX32_SHIFT;
        s32 minutes = seconds / 60;
        seconds -= minutes * 60;
        s32 hundredths = FX_Mul(time, FX32_CONST(100)) >> FX32_SHIFT;
        unk_00[0]->setUnk46(unk_30 + (minutes / 10 >= 10 ? 9 : minutes / 10));
        unk_00[1]->setUnk46(unk_30 + minutes % 10);
        unk_00[2]->setUnk46(unk_34);
        unk_00[3]->setUnk46(unk_30 + seconds / 10);
        unk_00[4]->setUnk46(unk_30 + seconds % 10);
        unk_00[5]->setUnk46(unk_34);
        unk_00[6]->setUnk46(unk_30 + hundredths / 10);
        unk_00[7]->setUnk46(unk_30 + hundredths % 10);
    }
    for (int i = 0; i < 8; i++) {
        unk_00[i]->unk_4D = unk_48;
    }
}
