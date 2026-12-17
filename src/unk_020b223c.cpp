// 0x020b223c..0x020b2570 (.text), 0x020e2f64..0x020e2f78 (.data): one translation unit, Thumb. The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// Unk_020b2548 (race + 0x1ac): the texts "TargetText" and "BestText" and two overlay 2 counters.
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

// ---- Unk_020b2548 ----

Unk_020b2548::Unk_020b2548() : unk_00(1), unk_01(0) {
}

Unk_020b2548::~Unk_020b2548() {
}

void Unk_020b2548::func_020b22a8(int mode) {
    Unk_020ffc08* fonts = data_020ffc08;
    Unk_0203fb84_T<Unk_02057d90> unused = data_020f35e0->func_0203dc64(0);
    bool second = mode == 1;
    Unk_Ptr<Unk_02090a08> layer = second ? func_020b21ac(data_ov002_0212e5c0) : func_020b218c(data_ov002_0212e5c0);
    Unk_Vec2 size = func_ov002_0210eb0c(1);
    fx32 x = 0x80000 - size.x / 2;
    unk_04 = func_02091010(fonts, "TargetText", 0x80000, 0x78000, 0, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_04.ptr));
    unk_08.func_0210ed60(Unk_Vec2(x, 0x8b000), second, 0x12, 0, 0, 1);
    unk_5C = func_02091010(fonts, "BestText", 0x80000, 0xa5000, 0, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_5C.ptr));
    unk_60.func_0210ed60(Unk_Vec2(x, 0xb8000), second, 0x12, 0, 0, 1);
    unk_01 = 1;
}

void Unk_020b2548::func_020b2294() {
    unk_08.func_0210ec5c();
    unk_60.func_0210ec5c();
}

void Unk_020b2548::func_020b2290() {
}

void Unk_020b2548::func_020b2258(u8 show) {
    if (unk_01) {
        unk_00 = show;
        unk_04->func_0208c4d8(show);
        unk_08.func_0210eb34(show);
        unk_5C->func_0208c4d8(show);
        unk_60.func_0210eb34(show);
    }
}

void Unk_020b2548::func_020b223c(s32 v) {
    unk_08.func_0210e9ac(v);
    unk_60.func_0210e9ac(v);
}
