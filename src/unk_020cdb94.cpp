// 0x020cdb94..0x020cde64 (.text), 0x020e4c68..0x020e4c9c (.data): one translation unit, Thumb code.
//
// Unk_020cde4c: one sprite (Unk_02070894) of the cell "HUD/cell/HUD_Small", only used by overlay 2's code.
// func_020cdd24 makes it and adds it to the first layer (data_020f35e0's), func_020cdc9c takes it out and lets go
// of it. func_020cdbac sets its frame (10 to 13) from the s32 at 0x150 of overlay 2's data_ov002_0212e5c0 when the
// byte at 0x174 is set. The functions come out in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02046e5c.h"
#include "unk_ov002_0212e5c0.h"

extern "C" {
const char* data_020e4c68 = "HUD/cell/HUD_Small";
const char* data_020e4c6c = "HUD/cell/HUD_UI_palette";
}

// REVISIT: what data_ov002_0212e5c0 has at 0x128 (its unk_128): the code takes its address once and reads 0x28 and
// 0x4c from it, as from a member struct. Only these two fields are known.
struct Unk_0212e5c0_128 {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C[0x20];
    u8 unk_4C;
};

struct Unk_020cde4c {
    typedef Unk_020069b8_T<Unk_020f3610> H;

    u8 unk_00;
    u8 unk_01;  // the sprite is made
    u8 unk_02;
    Unk_0203fb84_T<Unk_02070894> unk_04;
    s32 unk_08;
    s32 unk_0C;

    Unk_020cde4c();
    ~Unk_020cde4c();
    void func_020cdd24(BOOL b);
    void func_020cdc9c();
    void func_020cdc98();
    void func_020cdbac(s32 t);
    void func_020cdb94(u8 v);

    // REVISIT: a helper for the two places that set unk_00 and the sprite's unk_10 together; its real form is not
    // known.
    void func_set(u8 v) {
        if (unk_01 != 0) {
            unk_00 = v;
            unk_04->unk_10 = v;
        }
    }
};

Unk_020cde4c::Unk_020cde4c() : unk_00(0), unk_01(0), unk_02(1), unk_08(-1), unk_0C(60) {}

Unk_020cde4c::~Unk_020cde4c() {}

void Unk_020cde4c::func_020cdd24(BOOL b) {
    H cell(data_020e4c68);
    H palette(data_020e4c6c);
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    // REVISIT: a switch gives the ROM's order of the two values (0 first); b ? 1 : 0 and every if/else put 1 first.
    int flag;
    switch (b) {
    case 0:
        flag = 0;
        break;
    default:
        flag = 1;
        break;
    }
    unk_04 = new (data_020fbef4) Unk_02070894(cell, palette, flag, 50, 10);
    unk_04->setUnk2C(0x80000, 0x4b000);
    unk_04->unk_10 = 0;
    layer->func_02057ba4(unk_04.ptr);
    unk_01 = 1;
}

void Unk_020cde4c::func_020cdc9c() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    layer->func_02057a10(unk_04.ptr);
    unk_04 = (Unk_02070894*)0;
}

void Unk_020cde4c::func_020cdc98() {}

void Unk_020cde4c::func_020cdbac(s32 t) {
    if (unk_02 == 0) {
        return;
    }
    if (unk_08 == 0) {
        unk_0C -= t;
        if (unk_0C <= 0) {
            unk_08 = -1;
            func_set(0);
        }
    }
    Unk_0212e5c0_128* q = (Unk_0212e5c0_128*)data_ov002_0212e5c0->unk_128;
    if (q->unk_4C == 0) {
        return;
    }
    func_set(1);
    s32 v = q->unk_28;
    if (v > 0x2000) {
        unk_08 = 3;
        unk_04->setUnk46(12);
        return;
    }
    if (v > 0x1000) {
        unk_08 = 2;
        unk_04->setUnk46(11);
        return;
    }
    if (v > 0) {
        unk_08 = 1;
        unk_04->setUnk46(10);
        return;
    }
    if (v == 0) {
        unk_08 = 0;
        unk_0C = 60;
        unk_04->setUnk46(13);
    }
}

void Unk_020cde4c::func_020cdb94(u8 v) {
    unk_02 = v;
    if (v == 0) {
        func_set(0);
    }
}
