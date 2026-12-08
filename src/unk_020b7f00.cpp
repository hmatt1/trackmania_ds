// 0x020b7f00..0x020b870c (.text), 0x020e30c0..0x020e30e8 (.data): one translation unit, Thumb.
//
// Unk_020b86ec: the object at data_ov002_0212e5c0's unk_264 (overlay 2 calls these functions; the race result
// screens read unk_04 through func_020b7f80). func_020b81cc makes six texts: "Retries" and a number (unk_04, "%d"),
// "TargetText" and a number (unk_08, "--" for 0xff), "BestTriesText" and a number (unk_0C, "--" for 0xff), on the
// layer race->unk_6F4 or, for 1, unk_6F8. unk_10 and unk_14 count down and blink the texts while they do.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0208a960.h"
#include "unk_020b7f00.h"
#include "unk_ov002_0212e5c0.h"

#include <stdio.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
// The race object's two layers (unk_6F4, unk_6F8), out of line in 0x020b1070..0x020b5208.
Unk_Ptr<Unk_02090a08> func_020b218c(Unk_0212e5c0* p);
Unk_Ptr<Unk_02090a08> func_020b21ac(Unk_0212e5c0* p);
}

// ---- the unit (src/unk_020b7f00.h) ----

Unk_020b86ec::Unk_020b86ec() : unk_00(1), unk_01(0), unk_04(0), unk_08(0), unk_0C(0), unk_10(0), unk_14(0) {
}

Unk_020b86ec::~Unk_020b86ec() {
}

void Unk_020b86ec::func_020b81cc(int mode) {
    Unk_020ffc08* fonts = data_020ffc08;
    Unk_0203fb84_T<Unk_02057d90> unused = data_020f35e0->func_0203dc64(0);
    // REVISIT: the condition as a select into a bool: the ROM computes it (0/1 in r0) before the ternary's
    // temporaries' flags are cleared; `mode == 1` written in the ternary or in a plain bool is tested after them.
    bool second = mode == 1 ? true : false;
    Unk_Ptr<Unk_02090a08> layer = second ? func_020b21ac(data_ov002_0212e5c0) : func_020b218c(data_ov002_0212e5c0);
    unk_18 = func_02091010(fonts, "Retries", 0x80000, 0x4b000, 0, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_18.ptr));
    unk_1C = func_02090fa4(fonts, "", 0x80000, 0x63000, 2, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_1C.ptr));
    unk_24 = func_02091010(fonts, "TargetText", 0x80000, 0x78000, 0, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_24.ptr));
    unk_20 = func_02090fa4(fonts, "", 0x80000, 0x8c000, 1, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_20.ptr));
    unk_2C = func_02091010(fonts, "BestTriesText", 0x80000, 0xa5000, 0, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_2C.ptr));
    unk_28 = func_02090fa4(fonts, "", 0x80000, 0xb9000, 1, 1, 0, 0xfc000);
    layer->func_0209073c(func_0208f868(unk_28.ptr));
    func_020b7f84(unk_04);
    func_020b7f40(unk_0C);
    func_020b7f00(unk_08);
    unk_01 = 1;
}

void Unk_020b86ec::func_020b80a4() {
    unk_18 = 0;
    unk_1C = 0;
    unk_20 = 0;
    unk_24 = 0;
    unk_28 = 0;
    unk_2C = 0;
}

void Unk_020b86ec::func_020b809c() {
    unk_10 = 0;
    unk_14 = 0;
}

void Unk_020b86ec::func_020b7ff8() {
    if (unk_10 != 0) {
        unk_10--;
        if (unk_10 == 0) {
            unk_2C->func_0208c4d8(unk_00);
            unk_28->func_0208c4d8(unk_00);
        } else if (unk_00 && unk_10 % 10 == 0) {
            unk_2C->func_0208c4d8(!unk_2C->unk_4F);
            unk_28->func_0208c4d8(!unk_28->unk_4F);
        }
    }
    if (unk_14 != 0) {
        unk_14--;
        if (unk_14 == 0) {
            unk_1C->func_0208c4d8(unk_00);
        } else if (unk_00 && unk_14 % 10 == 0) {
            unk_1C->func_0208c4d8(!unk_1C->unk_4F);
        }
    }
}

void Unk_020b86ec::func_020b7fb0(u8 v) {
    if (unk_01) {
        unk_00 = v;
        unk_18->func_0208c4d8(v);
        unk_1C->func_0208c4d8(v);
        unk_24->func_0208c4d8(v);
        unk_20->func_0208c4d8(v);
        if (unk_10 == 0) {
            unk_2C->func_0208c4d8(v);
            unk_28->func_0208c4d8(v);
        }
    }
}

void Unk_020b86ec::func_020b7f84(s32 v) {
    unk_04 = v;
    if (unk_1C.ptr != 0) {
        char buf[5];
        snprintf(buf, sizeof(buf), "%d", v);
        unk_1C->func_0208fbfc(buf);
    }
}

s32 Unk_020b86ec::func_020b7f80() {
    return unk_04;
}

void Unk_020b86ec::func_020b7f7c(s32 v) {
    unk_14 = v;
}

void Unk_020b86ec::func_020b7f40(s32 v) {
    unk_0C = v;
    if (unk_28.ptr != 0) {
        if (v == 0xff) {
            unk_28->func_0208fbfc("--");
        } else {
            char buf[5];
            snprintf(buf, sizeof(buf), "%d", v);
            unk_28->func_0208fbfc(buf);
        }
    }
}

void Unk_020b86ec::func_020b7f3c(s32 v) {
    unk_10 = v;
}

void Unk_020b86ec::func_020b7f00(s32 v) {
    unk_08 = v;
    if (unk_20.ptr != 0) {
        if (v == 0xff) {
            unk_20->func_0208fbfc("--");
        } else {
            char buf[5];
            snprintf(buf, sizeof(buf), "%d", v);
            unk_20->func_0208fbfc(buf);
        }
    }
}
