// 0x020cdfec..0x020ce8c4 (.text), 0x020e4cf4..0x020e4d30 (.data): one translation unit, Thumb code except for the
// four ARM functions at its start (defined last here, between nitro/code32.h and nitro/codereset.h).
//
// Unk_020ce7e4: a time shown with nine sprites (Unk_02070894) of the cell "HUD/Cell/SplitTimeSprites", only used by
// overlay 2's code. unk_00[1], [2] are the minutes' digits, [4], [5] the seconds', [7], [8] the hundredths', [3] and
// [6] the separators and [0] a sign (frames: digit d is unk_34 + d, the separators unk_38, the sign unk_3C, which
// hides it when 37). func_020cdfec shows unk_2C (fx32 seconds, from 0 to 0x176ffd7) so. func_020ce538 makes the
// sprites at a position and adds them to the first layer (data_020f35e0's), func_020ce38c moves them to another
// layer, func_020ce434 takes them out and lets go of them.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02046e5c.h"

// The cells: data_020e4cf8 has the sprites, data_020e4cf4 the palette.
// REVISIT: the names are one object, defined after the two pointers, for the ROM's order in .data (the two pointers,
// the sprites' name, the palette's, with no padding between the names): as string literals the names come in the
// order the pointers are defined, and the ROM has them the other way round.
struct Unk_020e4cfc {
    char unk_00[26];
    char unk_1A[24];
};
extern "C" {
extern Unk_020e4cfc data_020e4cfc;
const char* data_020e4cf4 = data_020e4cfc.unk_1A;
const char* data_020e4cf8 = data_020e4cfc.unk_00;
Unk_020e4cfc data_020e4cfc = {"HUD/Cell/SplitTimeSprites", "HUD/Cell/HUD_UI_palette"};
}

struct Unk_020ce7e4 {
    typedef Unk_020069b8_T<Unk_020f3610> H;

    Unk_0203fb84_T<Unk_02070894> unk_00[9];
    Unk_0203fb84_T<Unk_020578d4> unk_24;
    Unk_0203fb84_T<Unk_02057d90> unk_28;  // the layer the sprites are in
    fx32 unk_2C;                          // the time shown
    u8 unk_30;
    s32 unk_34;  // the digits' first frame
    s32 unk_38;  // the separators' frame
    s32 unk_3C;  // the sign's frame (37: hidden)
    u8 unk_40;   // shown
    u8 unk_41;
    s32 unk_44;  // when not 0, setting the time or the frames does not redraw
    s32 unk_48;
    s32 unk_4C;
    u8 unk_50;
    s32 unk_54;

    Unk_020ce7e4();
    ~Unk_020ce7e4();
    void func_020ce538(const Unk_Vec2& pos, BOOL b, int unused, u8 e, s32 f);
    void func_020ce434();
    void func_020ce38c(const Unk_0203fb84_T<Unk_02057d90>& layer);
    void func_020ce338();
    void func_020ce2fc(u8 v);
    static void func_020ce2e8(Unk_Vec2* pos);
    void func_020ce2ac();
    void func_020ce270();
    void func_020ce248(fx32 t);
    void func_020cdfec();
};

Unk_020ce7e4::Unk_020ce7e4()
    : unk_24((Unk_020578d4*)0), unk_2C(0), unk_30(0), unk_34(26), unk_38(36), unk_3C(37), unk_40(0), unk_41(0), unk_44(0),
      unk_48(0), unk_4C(0), unk_50(0), unk_54(0) {
    {
        H h(data_020e4cf8);
        data_020e54c4->vf38(h);
    }
    for (int i = 0; i < 9; i++) {
        unk_00[i] = (Unk_02070894*)0;
    }
}

Unk_020ce7e4::~Unk_020ce7e4() {
    if (unk_28.ptr != 0) {
        func_020ce38c(Unk_0203fb84_T<Unk_02057d90>((Unk_02057d90*)0));
    }
}

void Unk_020ce7e4::func_020ce538(const Unk_Vec2& pos, BOOL b, int unused, u8 e, s32 f) {
    int flag = b ? 1 : 0;
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    fx32 x = pos.x;
    fx32 y = pos.y;
    H palette(data_020e4cf4);
    H cell(data_020e4cf8);
    for (int i = 0; i < 9; i++) {
        Unk_0203fb84_T<Unk_02070894> s = new (data_020fbef4) Unk_02070894();
        unk_00[i] = s;
        s->func_0203e46c(cell);
        s->func_0203e450(cell);
        s->func_0203e434(palette);
        s->setUnk2C(x, y);
        s->unk_4C = flag;
        if (i == 3 || i == 6) {
            s->setUnk46(unk_38);
            x += 0x5000;
        } else {
            s->setUnk46(unk_34);
            x += 0xa000;
        }
        s->unk_10 = 1;
        if (layer.ptr != 0) {
            layer->func_02057ba4(s.ptr);
        }
    }
    unk_28 = layer;
    unk_40 = 1;
    unk_41 = 0;
    unk_50 = e;
    unk_54 = f;
}

void Unk_020ce7e4::func_020ce434() {
    for (int i = 0; i < 9; i++) {
        if (unk_00[i].ptr != 0) {
            if (unk_28.ptr != 0) {
                unk_28->func_02057a10(unk_00[i].ptr);
            }
            unk_00[i] = (Unk_02070894*)0;
        }
    }
    if (unk_24.ptr != 0 && unk_28.ptr != 0) {
        unk_28->func_02057a10(unk_24.ptr);
    }
    unk_24 = (Unk_020578d4*)0;
    unk_28 = (Unk_02057d90*)0;
    unk_40 = 0;
    unk_41 = 0;
}

void Unk_020ce7e4::func_020ce38c(const Unk_0203fb84_T<Unk_02057d90>& layer) {
    if (unk_28.ptr == layer.ptr) {
        return;
    }
    if (unk_28.ptr != 0) {
        for (int i = 0; i < 9; i++) {
            if (unk_00[i].ptr != 0) {
                unk_28->func_02057a10(unk_00[i].ptr);
            }
        }
        if (unk_24.ptr != 0) {
            unk_28->func_02057a10(unk_24.ptr);
        }
    }
    unk_28 = layer;
    if (unk_28.ptr != 0) {
        for (int i = 0; i < 9; i++) {
            if (unk_00[i].ptr != 0) {
                unk_28->func_02057ba4(unk_00[i].ptr);
            }
        }
        if (unk_24.ptr != 0) {
            unk_28->func_02057ba4(unk_24.ptr);
        }
    }
}

void Unk_020ce7e4::func_020ce338() {
    unk_34 = 26;
    unk_38 = 36;
    unk_3C = 37;
    unk_40 = 1;
    unk_41 = 0;
    unk_44 = 0;
    unk_48 = 0;
    if (unk_50) {
        unk_2C = unk_54;
        unk_30 = 1;
    } else {
        unk_2C = 0;
        unk_30 = 0;
        unk_2C = unk_54;
    }
    if (unk_00[0].ptr != 0) {
        func_020cdfec();
    }
}

void Unk_020ce7e4::func_020ce2fc(u8 v) {
    if (v == 0 || unk_48 == 0) {
        for (int i = 0; i < 9; i++) {
            if (unk_00[i].ptr != 0 && (i != 0 || unk_3C != 37)) {
                unk_00[i]->unk_10 = v;
            }
        }
    }
    if (unk_24.ptr != 0) {
        unk_24->unk_10 = v;
    }
    unk_40 = v;
}

void Unk_020ce7e4::func_020ce2e8(Unk_Vec2* pos) {
    pos->x = 0x50000;
    pos->y = 0xb000;
}

#include <nitro/code32.h>

void Unk_020ce7e4::func_020ce2ac() {
    unk_34 = 0;
    unk_38 = 10;
    unk_3C = 12;
    if (unk_44 == 0) {
        func_020cdfec();
    }
}

void Unk_020ce7e4::func_020ce270() {
    unk_34 = 13;
    unk_38 = 23;
    unk_3C = 24;
    if (unk_44 == 0) {
        func_020cdfec();
    }
}

void Unk_020ce7e4::func_020ce248(fx32 t) {
    unk_2C = t;
    if (unk_44 == 0) {
        func_020cdfec();
    }
}

void Unk_020ce7e4::func_020cdfec() {
    fx32 time = unk_2C;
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
    unk_00[0]->setUnk46(unk_3C);
    unk_00[1]->setUnk46(unk_34 + (minutes / 10 >= 10 ? 9 : minutes / 10));
    unk_00[2]->setUnk46(unk_34 + minutes % 10);
    unk_00[3]->setUnk46(unk_38);
    unk_00[4]->setUnk46(unk_34 + seconds / 10);
    unk_00[5]->setUnk46(unk_34 + seconds % 10);
    unk_00[6]->setUnk46(unk_38);
    unk_00[7]->setUnk46(unk_34 + hundredths / 10);
    unk_00[8]->setUnk46(unk_34 + hundredths % 10);
    for (int i = 0; i < 9; i++) {
        unk_00[i]->unk_4D = unk_4C;
    }
    if (unk_00[0].ptr != 0) {
        unk_00[0]->unk_10 = (unk_40 && unk_3C != 37) ? 1 : 0;
    }
}

#include <nitro/codereset.h>
