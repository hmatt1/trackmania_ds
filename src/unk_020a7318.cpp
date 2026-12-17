// 0x020a7318..0x020a759c (.text), 0x020e2064..0x020e2074 (.data): one translation unit, ARM.
//
// Unk_027e0ba4 (data_027e0ba4, made and deleted in src/unk_02091efc.cpp): seven words it fills from a table of two
// modes (func_020a7338) and three bytes it sets from them each frame through inputDevice's vf2 (func_020a743c,
// called from ITCM). The eight empty functions before it are called only from overlay 2; their parameters are not
// known. The functions come in the reverse of their order here. Names are placeholders.
// DTCM .bss 0x027e0ba4: data_027e0ba4 itself (2026-12-10, docs/2026-12-10_dtcm_notes.md).
#include <nitro/types.h>

#include "unk_020e54c0.h"

struct Unk_027e0ba4 {
    u8 unk_04;
    u8 unk_05;
    s8 unk_06;
    s32 unk_08;
    u8 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 unk_30;
    s32 unk_34;

    Unk_027e0ba4();
    virtual ~Unk_027e0ba4();
};

// The one Unk_027e0ba4 (src/unk_02091efc.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order, not shown: each singleton pointer of
// 0x027e0ba4..0x027e0c04 stands where its class's file stands in the link (docs/2026-12-10_dtcm_notes.md).
#include <nitro/dtcm_begin.h>
Unk_027e0ba4* data_027e0ba4;
#include <nitro/dtcm_end.h>

extern "C" {
void func_020a7318(void);
void func_020a731c(void);
void func_020a7320(void);
void func_020a7324(void);
void func_020a7328(void);
void func_020a732c(void);
void func_020a7330(void);
void func_020a7334(void);
void func_020a7338(Unk_027e0ba4* p, int a, int b);
void func_020a743c(Unk_027e0ba4* p);
void func_020a7518(Unk_027e0ba4* p);
}

#include <nitro/code32.h>

Unk_027e0ba4::Unk_027e0ba4() {
    unk_04 = 0;
    unk_05 = 0;
    unk_06 = 0;
    unk_08 = 0;
    unk_0C = 0;
    unk_2C = 0;
    unk_30 = 0;
    unk_34 = 0;
}

Unk_027e0ba4::~Unk_027e0ba4() {}

void func_020a7518(Unk_027e0ba4* p) {
    p->unk_04 = 0;
    p->unk_05 = 0;
    p->unk_06 = 0;
    p->unk_08 = 0;
    p->unk_0C = 0;
    p->unk_34 = 0;
}

void func_020a743c(Unk_027e0ba4* p) {
    Input* in = inputDevice;
    p->unk_04 = 0;
    p->unk_05 = 0;
    p->unk_06 = 0;
    if (p->unk_14 != 0x800000 && in->isHeld(p->unk_14)) {
        p->unk_05 = 0xff;
    }
    if (p->unk_10 != 0x800000 && in->isHeld(p->unk_10)) {
        p->unk_04 = 0xff;
    }
    if (p->unk_1C != 0x800000 && in->isHeld(p->unk_1C)) {
        p->unk_06 = 0x7f;
        return;
    }
    if (p->unk_20 != 0x800000 && in->isHeld(p->unk_20)) {
        p->unk_06 = -0x7f;
    }
}

void func_020a7338(Unk_027e0ba4* p, int a, int b) {
    p->unk_2C = a;
    p->unk_30 = b;
    switch (a) {
    case 0:
        p->unk_10 = b ? 0x20 : 1;
        p->unk_14 = b ? 0x80 : 2;
        p->unk_18 = b ? 0x20 : 0x800;
        p->unk_1C = b ? 0x800 : 0x20;
        p->unk_20 = b ? 1 : 0x10;
        p->unk_24 = b ? 0x200 : 0x100;
        p->unk_28 = b ? 0x100 : 0x200;
        break;
    case 1:
        p->unk_10 = b ? 0x200 : 0x100;
        p->unk_14 = b ? 0x100 : 0x200;
        p->unk_18 = b ? 0x20 : 0x800;
        p->unk_1C = b ? 0x800 : 0x20;
        p->unk_20 = b ? 1 : 0x10;
        p->unk_24 = b ? 0x10 : 1;
        p->unk_28 = b ? 0x80 : 2;
        break;
    }
}

void func_020a7334(void) {}
void func_020a7330(void) {}
void func_020a732c(void) {}
void func_020a7328(void) {}
void func_020a7324(void) {}
void func_020a7320(void) {}
void func_020a731c(void) {}
void func_020a7318(void) {}
