// 0x020b1e1c..0x020b223c (.text), 0x020e2f60..0x020e2f64 (.data), 0x020ffd1c..0x020ffd24 (.bss), __sinit
// 0x020d41d4: one translation unit, Thumb (0x020b218c and 0x020b21ac ARM, between nitro/code32.h and nitro/codereset.h). The race object's HUD parts are four
// units in a row (src/unk_020b1454.cpp, src/unk_020b179c.cpp, src/unk_020b1e1c.cpp, src/unk_020b223c.cpp), each
// with its own string pool; see src/unk_020b1454.h. The functions come in the reverse of their order here.
// Unk_020b2228 (race + 0x3c): three texts; func_020b1e1c shows a text for unk_04 frames.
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

s32 raceTrackGetFollowedPlayer(RaceTrack* p);
Unk_Vec2 func_ov002_0210eb0c(int a);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
}

// ---- the unit ----

// The third text's offset; built by the file's __sinit (0x020d41d4).
static Unk_Vec2 data_020ffd1c(0x2000, 0x2000);

// REVISIT: the race object's parts are reached through these casts (src/unk_ov002_0212e5c0.h keeps them as bytes).
static inline Unk_Ptr<Unk_02090a08>& Unk_020b1454_layer(Unk_0212e5c0* race, int off) {
    return *(Unk_Ptr<Unk_02090a08>*)((u8*)race + off);
}

// ---- Unk_020b2228 ----

Unk_020b2228::Unk_020b2228() : unk_00(1), unk_01(0), unk_04(0), unk_08(0) {
}

Unk_020b2228::~Unk_020b2228() {
}

#include <nitro/code32.h>

extern "C" Unk_Ptr<Unk_02090a08> func_020b21ac(Unk_0212e5c0* p) {
    return Unk_020b1454_layer(p, 0x6f8);
}

extern "C" Unk_Ptr<Unk_02090a08> func_020b218c(Unk_0212e5c0* p) {
    return Unk_020b1454_layer(p, 0x6f4);
}

#include <nitro/codereset.h>

void Unk_020b2228::func_020b1f04(int mode) {
    Unk_020ffc08* fonts = data_020ffc08;
    Unk_0203fb84_T<Unk_02057d90> unused = data_020f35e0->func_0203dc64(0);
    bool second = mode == 1;
    Unk_Ptr<Unk_02090a08> layer = second ? func_020b21ac(data_ov002_0212e5c0) : func_020b218c(data_ov002_0212e5c0);
    unk_0C = func_02091010(fonts, "", 0x80000, 0x70000, 0, 1, 0, 0xfc000);
    unk_0C->func_0208c494(7);
    layer->func_0209073c(func_0208f868(unk_0C.ptr));
    unk_10 = func_02091010(fonts, "", 0x80000, 0x70000, 3, 1, 0, 0xfc000);
    unk_10->func_0208c494(7);
    layer->func_0209073c(func_0208f868(unk_10.ptr));
    unk_14 = func_02091010(fonts, "", data_020ffd1c.x + 0x80000, data_020ffd1c.y + 0x70000, 3, 1, 0, 0xfc000);
    unk_14->unk_4C = 1;
    layer->func_0209073c(func_0208f868(unk_14.ptr));
    unk_01 = 1;
}

void Unk_020b2228::func_020b1f00() {
}

void Unk_020b2228::func_020b1efc() {
}

void Unk_020b2228::func_020b1eb0() {
    if (unk_04 > 0) {
        unk_04--;
        if (unk_04 == 0) {
            unk_0C->func_0208fbfc("");
            unk_0C->func_0208c4d8(0);
            unk_10->func_0208fbfc("");
            unk_10->func_0208c4d8(0);
            unk_14->func_0208fbfc("");
            unk_14->func_0208c4d8(0);
        }
    }
}

void Unk_020b2228::func_020b1e8c(u8 show) {
    unk_00 = show;
    unk_0C->func_0208c4d8(show);
    unk_10->func_0208c4d8(show);
    unk_14->func_0208c4d8(show);
}

void Unk_020b2228::func_020b1e1c(const char* text, u8 flag, s32 frames) {
    if (stateMachine->current != 0 && stateMachine->current->index == 0x2a) {
        unk_0C->func_0208c7bc(0x80000, 0x2b000);
    }
    unk_0C->func_0208fbfc(text);
    unk_0C->func_0208c4d8(1);
    unk_10->func_0208fbfc("");
    unk_10->func_0208c4d8(0);
    unk_14->func_0208fbfc("");
    unk_14->func_0208c4d8(0);
    unk_04 = frames;
    unk_08 = flag;
}
