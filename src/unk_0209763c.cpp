// 0x0209763c..0x02097eb0 (.text), 0x020e1a90..0x020e1afc (.data): one translation unit, Thumb.
//
// Unk_02097e6c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x55): the screen shown while
// the save tables are written, read or deleted ("savescreen", "Saving", "Deleting", "ErrorSaveFailed",
// "ErrorLoadFailed", "SaveCorrupt"). func_0209763c sets which job it does (unk_14) and where it goes afterwards
// (unk_10, unk_18). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_0208a960.h"
#include "unk_020ffc44.h"
#include "unk_020935ac.h"

// ---- what the unit uses from elsewhere ----

extern "C" Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                                       fx32 width);
extern "C" int func_020d1584(Unk_02042720* p);
extern Unk_020f35d8* data_020f35d8;

// ---- the unit ----

struct Unk_02097e6c : Unk_02042750 {
    s32 unk_10;  // the object to switch to when done
    s32 unk_14;  // the job: 0..5
    s32 unk_18;  // 3: switch with func_020429e8, else func_020935ac(unk_18, unk_10, 1)
    s32 unk_1C;
    s32 unk_20;  // the state
    s32 unk_24;  // frames in the state
    s32 unk_28;  // the job's result
    Unk_0203fb84_T<Unk_02090a08> unk_2C;
    Unk_0203fb84_T<Unk_02057d90> unk_30;
    u8 unk_34;
    u8 unk_35;

    Unk_02097e6c();
    virtual ~Unk_02097e6c();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
};

Unk_02097e6c::Unk_02097e6c()
    : Unk_02042750(0x55, -1), unk_10(0x98), unk_14(0), unk_18(3), unk_20(1), unk_24(0), unk_28(0), unk_34(0),
      unk_35(0) {
}

Unk_02097e6c::~Unk_02097e6c() {
}

void Unk_02097e6c::vf3(int arg) {
    unk_35 = data_020e54c4->vf5();
    data_020f362c->vf5(1);
    Unk_02042600* tables = data_020f361c;
    Unk_0203fb84_T<Unk_02057d90> a = data_020f35e0->func_0203dc64(0);
    Unk_0203fb84_T<Unk_02057d90> b = data_020f35e0->func_0203dc64(1);
    unk_34 = a->unk_2C;
    a->unk_2C = 0;
    if (b) {
        b->unk_2C = 0;
    }
    unk_30 = new Unk_02057d90(Unk_020069b8_T<Unk_020f35f8>("savescreen"), 0, 0x80);
    if (unk_14 == 1 && !tables->func_02041c78()) {
        unk_28 = tables->func_02041d50();
        unk_20 = 3;
        return;
    }
    if (unk_14 == 5) {
        unk_20 = 3;
    } else {
        unk_20 = 0;
    }
    data_020e54c4->vf4(0);
}

void Unk_02097e6c::vf4(int arg) {
    s32 choice;
    if (unk_2C) {
        choice = unk_2C->func_020901f8();
    } else {
        choice = -1;
    }
    unk_24++;
    switch (unk_20) {
    case 0: {
        unk_2C = new Unk_02090a08(unk_30, 1);
        const char* s = 0;
        switch (unk_14) {
        case 0:
            break;
        case 1:
            s = "Saving";
            break;
        case 2:
            s = "Saving";
            break;
        case 3:
            s = "Deleting";
            break;
        case 4:
            break;
        }
        if (s) {
            unk_2C->func_0209073c(func_02091010(data_020ffc08, s, 0x80000, 0x60000, 0, 1, 1, 0xf2000));
        }
        if (unk_14 != 4) {
            data_020f35e0->func_0203e19c(TRUE, 6, 1);
        }
        func_020919fc(data_020ffc44, 0, 0x3f, 0x3f, 0xf6);
        unk_24 = 0;
        unk_20 = 1;
        unk_28 = 0;
        return;
    }
    case 1: {
        if (unk_24 < 30) {
            return;
        }
        Unk_02042600* tables = data_020f361c;
        switch (unk_14) {
        case 0:
            unk_28 = tables->func_020420f8();
            unk_20 = 3;
            return;
        case 1:
            unk_28 = tables->func_02041d50();
            unk_20 = 2;
            return;
        case 2:
            unk_28 = func_020d1584(data_020ffdc8);
            if (unk_28 == 0) {
                unk_28 = tables->func_02041d50();
            }
            unk_20 = 2;
            return;
        case 3:
            unk_28 = tables->func_02041cf0();
            unk_20 = 2;
            return;
        case 4:
            if (!tables->func_02041cc8()) {
                unk_28 = 2;
            } else {
                unk_28 = 0;
            }
            unk_20 = 3;
            return;
        }
        return;
    }
    case 2:
        if (unk_24 >= 60) {
            unk_20 = 3;
        }
        return;
    case 3: {
        if (unk_14 != 4 && unk_14 != 5) {
            data_020f35e0->func_0203e19c(FALSE, 0, 1);
        }
        if (unk_28 == 0) {
            func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
            unk_20 = 6;
            return;
        }
        const char* s = 0;
        switch (unk_28) {
        case 1:
            s = "ErrorSaveFailed";
            break;
        case 2:
            s = "ErrorLoadFailed";
            break;
        case 3:
            s = "SaveCorrupt";
            break;
        }
        data_020f362c->vf5(0);
        func_02091a58(data_020ffc44, 0x10, 0x10, 0xf6);
        Unk_020ffc08* fonts = data_020ffc08;
        unk_2C = new Unk_02090a08(unk_30, 1);
        unk_2C->func_0209073c(func_02091010(fonts, s, 0x80000, 0x60000, 0, 1, 1, 0xf2000));
        if (unk_28 == 3) {
            Unk_Ptr<Unk_0208e034> n = new Unk_0208e034(0, 0, 0x100000, 0xc0000, 0);
            unk_2C->func_0209073c(n);
            unk_20 = 5;
        } else {
            data_020f35d8->vf13(0);
            unk_20 = 4;
        }
        return;
    }
    case 5:
        if (choice == 0) {
            unk_14 = 1;
            unk_20 = 0;
        }
        return;
    case 6:
        if (data_020ffc44->unk_1D) {
            return;
        }
        if (unk_18 == 3) {
            data_020f3634->func_020429e8(unk_10);
        } else {
            func_020935ac(unk_18, unk_10, 1);
        }
        return;
    }
}

void Unk_02097e6c::vf5(int arg) {
    data_020f362c->vf5(0);
    unk_2C = 0;
    unk_30 = 0;
    data_020e54c4->vf4(unk_35);
    Unk_0203fb84_T<Unk_02057d90> a = data_020f35e0->func_0203dc64(0);
    Unk_0203fb84_T<Unk_02057d90> b = data_020f35e0->func_0203dc64(1);
    a->unk_2C = unk_34;
    if (b) {
        b->unk_2C = unk_34;
    }
}

extern "C" void func_0209763c(s32 next, s32 job, BOOL now, s32 how) {
    Unk_02097e6c* p = (Unk_02097e6c*)data_020f3634->func_020429f4(0x55);
    p->unk_10 = next;
    p->unk_14 = job;
    p->unk_18 = how;
    if (now) {
        data_020f3634->func_020429e8(0x55);
    }
}
