// 0x020a759c..0x020a7a0c (.text), 0x020e2074..0x020e2084 (.data), 0x020ffca4 (.bss): one translation unit, ARM.
//
// Unk_020a79ac (data_020ffca4): the rumbles the game asks of the Rumble Pak (src/unk_02091cd0.h). It keeps one
// pulse set, which it fills and hands to the Rumble Pak's vf2. The functions come in the reverse of their order
// here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042600.h"
#include "unk_02091cd0.h"

// The save tables' record of the current profile (SaveTables::tables[profile * 3]); only what this file reads.
struct Unk_020a759c_Rec {
    u8 unk_00[0xf];
    u8 rumble;  // See src/unk_02042600.h (Profile). Was unk_0F.
};

struct Unk_020a79ac {
    Unk_02091cd0_Pulses unk_04;
    s32 unk_40;  // counts down
    u8 unk_44;   // off
    u8 unk_45;
    u8 unk_46;

    Unk_020a79ac();
    virtual ~Unk_020a79ac();
};

// Made on first use by unk_020052cc.cpp and unk_01fff43c.cpp.
extern "C" {
Unk_020a79ac* data_020ffca4;
}

extern "C" {
void func_020a759c(Unk_020a79ac* p);
void func_020a75d0(Unk_020a79ac* p);
void func_020a7614(Unk_020a79ac* p, s32 a);
void func_020a76c8(Unk_020a79ac* p);
void func_020a7704(Unk_020a79ac* p, s32 a, u8 b, u8 c, u8 d);
void func_020a78ac(Unk_020a79ac* p, s32 a);
void func_020a78cc(Unk_020a79ac* p, s32 a);
void func_020a78ec(Unk_020a79ac* p, s32 a);
}

#include <nitro/code32.h>

Unk_020a79ac::Unk_020a79ac() {
    unk_40 = 0;
    unk_44 = 0;
    unk_45 = 0;
    unk_04.unk_00 = 2;
    unk_04.unk_38 = 50000;
    unk_04.unk_34 = 1;
    for (u32 i = 0; i < 6; i++) {
        unk_04.unk_04[i].unk_00 = unk_04.unk_04[i].unk_04 = 1500;
    }
}

Unk_020a79ac::~Unk_020a79ac() {
    func_020a76c8(this);
}

void func_020a78ec(Unk_020a79ac* p, s32 a) {
    func_020a7704(p, a, 1, 0, 0);
}

void func_020a78cc(Unk_020a79ac* p, s32 a) {
    func_020a7704(p, a, 0, 1, 0);
}

void func_020a78ac(Unk_020a79ac* p, s32 a) {
    func_020a7704(p, a, 0, 1, 1);
}

void func_020a7704(Unk_020a79ac* p, s32 a, u8 b, u8 c, u8 d) {
    if (p->unk_44 != 0) {
        return;
    }
    if (!Unk_02091cd0_get()->vf4()) {
        return;
    }
    if (a < 0) {
        a = -a;
    }
    a -= 0x2000;
    if (a < 0) {
        a = 0;
    }
    if (a > 0x1ffff) {
        a = 0x1ffff;
    }
    if (a > 0 && p->unk_40 == 0) {
        // REVISIT: one variable for both shifts (a >> 13, then t >> 14) gives the ROM's registers; two locals do not.
        s32 n = a >> 13;
        s32 k = n + ((b != 0 || d != 0) ? 9 : 1);
        s32 t = 0x20000 - a;
        n = t >> 14;
        if (b == 0 && k > 4) {
            k = 4;
        }
        if (c != 0 && k > 3) {
            k = 3;
        }
        if (k > 15) {
            k = 15;
        }
        p->unk_04.unk_04[0].unk_00 = k * 100;
        p->unk_04.unk_04[1].unk_00 = b != 0 ? 1500 : (c != 0 ? 200 : 300);
        p->unk_04.unk_04[1].unk_04 = p->unk_04.unk_04[0].unk_04 = 1500;
        p->unk_04.unk_38 = (b != 0 ? t >> 24 : t >> 16) + 50000;
        if (d != 0) {
            p->unk_40 = n + 4;
        } else if (b != 0) {
            p->unk_40 = n + 5;
        } else if (c != 0) {
            p->unk_40 = 1;
        } else {
            p->unk_40 = 2;
        }
        Unk_02091cd0_get()->vf2(&p->unk_04);
        p->unk_45 = 1;
        p->unk_46 = 0;
    }
    if (p->unk_40 != 0) {
        p->unk_40--;
    }
}

void func_020a76c8(Unk_020a79ac* p) {
    Unk_02091cd0_get()->vf3();
    p->unk_45 = 0;
    if (p->unk_40 != 0) {
        p->unk_40--;
    }
}

void func_020a7614(Unk_020a79ac* p, s32 a) {
    if (p->unk_44 != 0) {
        return;
    }
    if (!Unk_02091cd0_get()->vf4()) {
        return;
    }
    if (a < 0) {
        a = -a;
    }
    if (a < 64) {
        return;
    }
    p->unk_04.unk_04[0].unk_00 = p->unk_04.unk_04[0].unk_04 = 1500;
    p->unk_04.unk_04[1].unk_00 = p->unk_04.unk_04[0].unk_04 = 1500;
    p->unk_04.unk_38 = 50000;
    Unk_02091cd0_get()->vf2(&p->unk_04);
    p->unk_46 = 1;
    p->unk_40 = 2;
}

void func_020a75d0(Unk_020a79ac* p) {
    func_020a76c8(p);
    p->unk_44 = 1;
}

void func_020a759c(Unk_020a79ac* p) {
    SaveTables* t = saveTables;
    if (((Unk_020a759c_Rec*)t->tables[t->profile * 3].table)->rumble != 0) {
        p->unk_44 = 0;
    }
}
