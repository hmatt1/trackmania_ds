// 0x020b1454..0x020b179c (.text), 0x020e2f00..0x020e2f34 (.data), 0x020db504..0x020db52c (.rodata): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// Unk_020b1770 (race + 0x2c): three digit sprites showing a player's unk_A0 times 3.6.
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

extern "C" {
const char* data_020e2f00 = "HUD/cell/HUD_Small";
const char* data_020e2f04 = "HUD/cell/HUD_UI_palette";
}

static const s32 data_020db504[10] = {11, 11, 11, 11, 11, 11, 11, 11, 11, 11};

// ---- Unk_020b1770 ----

Unk_020b1770::Unk_020b1770() : unk_00(0), unk_01(0) {
}

Unk_020b1770::~Unk_020b1770() {
}

void Unk_020b1770::func_020b1628(int mode) {
    H cell(data_020e2f00);
    H palette(data_020e2f04);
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
    for (u32 i = 0; i < 3; i++) {
        unk_04[i] = new (data_020fbef4) Unk_02070894(cell, palette, flag, 0x32, 0);
        unk_04[i]->setUnk2C(0xfc000, 0xb3000);
        unk_04[i]->unk_10 = 0;
        layer->func_02057ba4(unk_04[i].ptr);
    }
    data_020e54c4->vf38(H(data_020e2f00));
    unk_01 = 1;
}

void Unk_020b1770::func_020b1598() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    for (u32 i = 0; i < 3; i++) {
        layer->func_02057a10(unk_04[i].ptr);
        unk_04[i] = 0;
    }
}

void Unk_020b1770::func_020b1594() {
}

void Unk_020b1770::func_020b1574(u8 show) {
    if (unk_01) {
        unk_00 = show;
        if (!show) {
            for (u32 i = 0; i < 3; i++) {
                unk_04[i]->unk_10 = 0;
            }
        }
    }
}

void Unk_020b1770::func_020b1454() {
    if (unk_01 && unk_00) {
        s32 i = raceTrackGetFollowedPlayer(raceTrack);
        s32 v = (fx32)(((fx64)playerManager->players[i]->unk_A0 * FX32_CONST(3.6) + 0x800) >> FX32_SHIFT) >> FX32_SHIFT;
        s32 d[3];
        d[0] = v / 100;
        v -= d[0] * 100;
        d[1] = v / 10;
        d[2] = v - d[1] * 10;
        fx32 x = 0xfc000;
        for (int j = 2; j >= 0; j--) {
            if (j == 0 && d[0] == 0) {
                unk_04[j]->unk_10 = 0;
            } else if (j == 1 && d[1] == 0 && d[0] == 0) {
                unk_04[j]->unk_10 = 0;
            } else {
                if (d[j] > 9) {
                    d[j] = 9;
                } else if (d[j] < 0) {
                    d[j] = 0;
                }
                unk_04[j]->unk_10 = 1;
                unk_04[j]->setUnk46(d[j]);
                x -= (fx32)((data_020db504[d[j]] << 12) + 0.5);
                unk_04[j]->setUnk2C(x, 0xb3000);
            }
        }
    }
}
