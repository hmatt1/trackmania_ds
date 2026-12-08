// 0x020ca350..0x020ca6cc (.text), 0x020e443c..0x020e44d8 (.data): Unk_020ca698, one of the classes 0x02042b70
// creates (src/unk_02042a10.cpp, its index 0x72), derived from Unk_020c846c (src/unk_020c846c.h). Its vf26 adds the
// title "CustomDataSaveGhostTitle"; vf9 and vf3 hand the entry chosen to Unk_020cdfa4 (src/unk_020cde64.cpp) and go on
// to the screens 0x77 and 0x73. All ARM code (the whole file is read in ARM mode): the copies of its inline
// destructors first, then its functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_020c846c.h"
#include "unk_02042aa4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
BOOL func_020bd698();
}

// The overwrite screen (src/unk_020cd1b0.cpp) and Unk_020cdfa4 (src/unk_020cde64.cpp): only their static functions.
struct Unk_020cdb4c {
    static void func_020cd4f4(u8 v);
    static s32 func_020cd50c();
};
struct Unk_020cdfa4 {
    static void func_020cdf80(s32 v);
};

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_020ca698 : Unk_020c846c {
    Unk_020ca698();
    virtual ~Unk_020ca698() {}
    virtual void vf3(int arg);
    virtual BOOL vf9(u32 i);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual s32 vf29();
};

Unk_020ca698::Unk_020ca698() : Unk_020c846c(0x72) {
    unk_C8 = 0x73;
    unk_CC = 0x77;
}

void Unk_020ca698::vf3(int arg) {
    Unk_02042720* d = data_020ffdc8;
    Unk_020cdfa4::func_020cdf80(-1);
    if (arg == 0x51 && func_020bd698()) {
        switch (Unk_020cdb4c::func_020cd50c()) {
        case 0:
            if (unk_C4 == 0) {
                d->func_020d145c(unk_C0);
            }
            break;
        case 1:
            if (unk_C4 == 0) {
                data_020f3634->func_020429e8(0x73);
            } else if (unk_C4 == 1) {
                Unk_020cdfa4::func_020cdf80(unk_C0);
                data_020f3634->func_020429e8(0x73);
            }
            break;
        }
    }
    Unk_020c846c::vf3(arg);
}

BOOL Unk_020ca698::vf9(u32 i) {
    if (unk_B4 != 0 && i == 0) {
        Unk_020cdfa4::func_020cdf80(vf29());
    } else {
        Unk_020cdb4c::func_020cd4f4(1);
        data_020f3634->func_020429e8(0x77);
        return 0;
    }
    return 1;
}

void Unk_020ca698::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020c846c::vf26(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "CustomDataSaveGhostTitle"));
}

s32 Unk_020ca698::vf29() {
    return 0;
}
