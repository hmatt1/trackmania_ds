// 0x020935ac..0x02093890 (.text): one translation unit, ARM code, no data.
//
// func_020935ac, which sets Unk_02093554 (src/unk_0209342c.cpp) up and switches to it, and the functions of
// Unk_02093828 (src/unk_02042600.h). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"
#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_0203df5c.h"
#include "unk_020935ac.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// The console's owner settings (src/unk_0207a998.cpp).
struct Unk_020f3630 {
    virtual ~Unk_020f3630();
    virtual u32 vf2() = 0;
    virtual void vf3(u32 language) = 0;
    virtual u16* vf4() = 0;
    virtual u8* vf5() = 0;
    virtual void vf6(u32* year, u32* month, u32* day) = 0;
    virtual void vf7(u32* hour, u32* minute, u32* second) = 0;
};
extern Unk_020f3630* data_020f3630;

// src/unk_0209342c.cpp has the class.
struct Unk_02093554 : Unk_02042750 {
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;
};

// ---- the unit ----

Unk_02093828::Unk_02093828()
    : unk_00(1), unk_01(0), unk_02(0xff), unk_03(0), unk_04((Unk_02093828_04)0), unk_08(1), unk_0C(0), unk_10(0), unk_2C(0),
      unk_30(0), unk_34(0), unk_38(0), unk_3C(0), unk_40(0), unk_44(0), unk_48(0), unk_4C(0), unk_50(0xff),
      unk_51(0xff), unk_52(0xff) {
    unk_14[0] = 0;
    unk_20[0] = 0;
}

void Unk_02093828::func_02093808(u8 a, u8 b, s32 c, s32 d, s32 e) {
    unk_00 = a;
    unk_03 = b;
    unk_04 = (Unk_02093828_04)c;
    unk_08 = d;
    unk_0C = e;
}

// Member by member, the two names with memcpy: the implicit copy (`*this = other`) copies them with the source
// address in the first register, the ROM with the destination's, as memcpy does.
void Unk_02093828::func_02093718(const Unk_02093828& other) {
    unk_00 = other.unk_00;
    unk_01 = other.unk_01;
    unk_02 = other.unk_02;
    unk_03 = other.unk_03;
    unk_04 = other.unk_04;
    unk_08 = other.unk_08;
    unk_0C = other.unk_0C;
    unk_10 = other.unk_10;
    memcpy(unk_14, other.unk_14, sizeof(unk_14));
    memcpy(unk_20, other.unk_20, sizeof(unk_20));
    unk_2C = other.unk_2C;
    unk_30 = other.unk_30;
    unk_34 = other.unk_34;
    unk_38 = other.unk_38;
    unk_3C = other.unk_3C;
    unk_40 = other.unk_40;
    unk_44 = other.unk_44;
    unk_48 = other.unk_48;
    unk_4C = other.unk_4C;
    unk_50 = other.unk_50;
    unk_51 = other.unk_51;
    unk_52 = other.unk_52;
}

BOOL Unk_02093828::func_020936dc() {
    if (unk_01 == 0 && unk_10 != 0) {
        return TRUE;
    }
    if (unk_01 == 1 && unk_02 != 0xff) {
        return TRUE;
    }
    return FALSE;
}

void Unk_02093828::func_0209368c() {
    data_020f3630->vf6(&unk_2C, &unk_30, &unk_34);
    data_020f3630->vf7(&unk_38, &unk_3C, &unk_40);
}

void Unk_02093828::func_02093648(s32 v) {
    unk_10 = v;
    if (unk_10 == 0) {
        unk_44 = 0;
        unk_48 = 0;
        unk_4C = 0;
        return;
    }
    unk_44 = unk_10 + 0x2000;
    unk_48 = unk_44 + 0x3000;
    unk_4C = unk_48 + 0x5000;
}

void Unk_02093828::func_020935fc(u8 v) {
    if (v != 0xff) {
        if (v > 250) {
            v = 250;
        }
        unk_50 = v + 1;
        unk_51 = unk_50 + 1;
        unk_52 = unk_51 + 1;
    } else {
        unk_50 = 0xff;
        unk_51 = 0xff;
        unk_52 = 0xff;
    }
    unk_02 = v;
}

extern "C" void func_020935ac(int a, int b, int c) {
    Unk_02093554* s = (Unk_02093554*)data_020f3634->func_020429f4(0x23);
    s->unk_10 = s->unk_14;
    s->unk_14 = a;
    s->unk_18 = b;
    s->unk_20 = c;
    data_020f3634->func_020429e8(s->unk_04);
}
