// 0x020b179c..0x020b1e1c (.text), 0x020e2f34..0x020e2f60 (.data), 0x020db52c..0x020db554 (.rodata): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// Unk_020b1de4 (race + 0x04): five digit sprites, unk_04 of unk_08 ("n/m", sprite 0xe between).
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_02042aa4.h"
#include "unk_0208a960.h"
#include "unk_02046e5c.h"
#include "unk_02070894.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"
#include "unk_020b1454.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e598_58 {
    u8 unk_00[0x1c];
    s32 unk_1C;
};

struct RaceTrack {
    u8 unk_00[0x58];
    Unk_ov002_0212e598_58* state;  // See src/unk_ov002_021134b8.cpp. Was unk_58.
};

extern "C" {
extern RaceTrack* raceTrack;
extern Unk_Vec2 data_020ffd1c;

s32 raceTrackGetFollowedPlayer(RaceTrack* p);
Unk_Vec2 func_ov002_0210eb0c(int a);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
}

// ---- the unit ----

static const s32 data_020db52c[10] = {10, 8, 11, 11, 12, 11, 11, 9, 10, 10};

// ---- Unk_020b1de4 ----

static inline fx32 Unk_020b1de4_width(int d) {
    return (fx32)((data_020db52c[d] << 12) + 0.5);
}

Unk_020b1de4::Unk_020b1de4() : unk_00(1), unk_01(0), unk_04(-1), unk_08(1), unk_0C(0) {
}

Unk_020b1de4::~Unk_020b1de4() {
}

void Unk_020b1de4::func_020b1bcc(int mode) {
    H palette("HUD/cell/HUD_UI_palette");
    H cell("HUD/cell/HUD_Small");
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    // REVISIT: a switch gives the ROM's order of the two values (0 first), as in src/unk_020cdb94.cpp.
    BOOL flag;
    switch (mode) {
    case 0:
        flag = FALSE;
        break;
    default:
        flag = TRUE;
        break;
    }
    unk_04 = -1;
    for (u32 i = 0; i < 5; i++) {
        unk_10[i] = new (data_020fbef4) Unk_02070894(cell, palette, flag, 0x32, 0);
        unk_10[i]->unk_10 = 0;
        layer->func_02057ba4(unk_10[i].ptr);
    }
    fx32 x = 0x21000;
    x -= Unk_020b1de4_width(0);
    unk_10[4]->setUnk46(0);
    unk_10[4]->setUnk2C(x, 0xb3000);
    unk_10[4]->unk_10 = 0;
    x -= Unk_020b1de4_width(0);
    unk_10[3]->setUnk46(0);
    unk_10[3]->setUnk2C(x, 0xb3000);
    x -= 0x6000;
    unk_0C = x;
    unk_10[2]->setUnk46(0xe);
    unk_10[2]->setUnk2C(x, 0xb3000);
    x -= Unk_020b1de4_width(0);
    unk_10[1]->setUnk46(0);
    unk_10[1]->setUnk2C(x, 0xb3000);
    x -= Unk_020b1de4_width(0);
    unk_10[0]->setUnk46(0);
    unk_10[0]->setUnk2C(x, 0xb3000);
    unk_10[0]->unk_10 = 0;
    unk_01 = 1;
}

void Unk_020b1de4::func_020b1b38() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    for (u32 i = 0; i < 5; i++) {
        if (unk_10[i].ptr != 0) {
            layer->func_02057a10(unk_10[i].ptr);
        }
        unk_10[i] = 0;
    }
}

void Unk_020b1de4::func_020b1aec(u8 show) {
    if (unk_01) {
        unk_00 = show;
        for (u32 i = 0; i < 5; i++) {
            if (unk_10[i].ptr != 0) {
                unk_10[i]->unk_10 = show;
            }
        }
        if (show) {
            if (unk_08 < 10 && unk_10[4].ptr != 0) {
                unk_10[4]->unk_10 = 0;
            }
            if (unk_04 < 10 && unk_10[0].ptr != 0) {
                unk_10[0]->unk_10 = 0;
            }
        }
    }
}

void Unk_020b1de4::func_020b1adc() {
    unk_04 = -1;
    func_020b179c(unk_08);
}

void Unk_020b1de4::func_020b19b8() {
    if (unk_01) {
        s32 n = unk_08;
        s32 v = n - raceTrack->state->unk_1C + 1;
        if (v > n) {
            v = n;
        }
        if (v != unk_04) {
            if (unk_04 < 10 && v >= 10) {
                unk_10[0]->unk_10 = 1;
            }
            fx32 x = unk_0C;
            if (v >= 10) {
                s32 d = v % 10;
                x -= Unk_020b1de4_width(d);
                unk_10[1]->setUnk46(d);
                unk_10[1]->setUnk2C(x, 0xb3000);
                d = v / 10;
                x -= Unk_020b1de4_width(d);
                unk_10[0]->setUnk46(d);
                unk_10[0]->setUnk2C(x, 0xb3000);
            } else {
                x -= Unk_020b1de4_width(v);
                unk_10[1]->setUnk46(v % 10);
                unk_10[1]->setUnk2C(x, 0xb3000);
            }
            unk_04 = v;
        }
    }
}

void Unk_020b1de4::func_020b179c(u32 n) {
    if (unk_01) {
        fx32 x = n > 9 ? 0x32000 : 0x21000;
        if (n >= 10) {
            u32 d = n % 10;
            x -= Unk_020b1de4_width(d);
            unk_10[4]->setUnk46(d);
            unk_10[4]->setUnk2C(x, 0xb3000);
            d = n / 10;
            x -= Unk_020b1de4_width(d);
            unk_10[3]->setUnk46(d);
            unk_10[3]->setUnk2C(x, 0xb3000);
        } else {
            x -= Unk_020b1de4_width(n);
            unk_10[4]->setUnk2C(x, 0xb3000);
            unk_10[4]->unk_10 = 0;
            unk_10[3]->setUnk46(n);
            unk_10[3]->setUnk2C(x, 0xb3000);
        }
        x -= 0x6000;
        unk_0C = x;
        unk_10[2]->setUnk46(0xe);
        unk_10[2]->setUnk2C(x, 0xb3000);
        if (unk_04 != -1) {
            if (unk_04 >= 10) {
                s32 d = unk_04 % 10;
                x -= Unk_020b1de4_width(d);
                unk_10[1]->setUnk46(d);
                unk_10[1]->setUnk2C(x, 0xb3000);
                d = unk_04 / 10;
                x -= Unk_020b1de4_width(d);
                unk_10[0]->setUnk46(d);
                unk_10[0]->setUnk2C(x, 0xb3000);
            } else {
                x -= Unk_020b1de4_width(unk_04);
                unk_10[1]->setUnk46(unk_04 % 10);
                unk_10[1]->setUnk2C(x, 0xb3000);
            }
        }
        unk_08 = n;
    }
}
