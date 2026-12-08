// 0x020b5208..0x020b536c (.text), 0x020e3004..0x020e3024 (.data): one translation unit, Thumb except vf5.
//
// Unk_020b5344, the fourth of the save tables' objects (src/unk_02042600.h; Unk_02042600's constructor makes it as
// data_020f361c->unk_04[9]): 60 slots of a 10-bit number each. The n-th used slot is found by counting the non-zero
// ones (func_020b5214, which gives the first free slot when there are fewer); the setters mark the object changed
// (unk_04). vf2 clears the slots, vf3 reads them, vf4 writes them, vf5 gives 410. The functions come in the reverse of
// their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"

// Plain functions, as the first save table's (src/unk_020af860.cpp); the record object (src/unk_020d0da0.cpp) calls
// them by these names.
extern "C" {
u8 func_020b5214(Unk_020b5344* p, u8 a);
u16 func_020b5258(Unk_020b5344* p, u8 a);
void func_020b5268(Unk_020b5344* p, u8 a);
u8 func_020b5280(Unk_020b5344* p, u8 a, u16 n);
u8 func_020b529c(Unk_020b5344* p);
}

Unk_020b5344::Unk_020b5344() {
    vf2();
}

// Out of line: its copies (D0, then D1) come just before the constructor.
Unk_020b5344::~Unk_020b5344() {}

void Unk_020b5344::vf2() {
    memset(unk_06, 0, sizeof(unk_06));
    unk_04 = 1;
}

void Unk_020b5344::vf3(Unk_0204228c* r) {
    for (int i = 0; i < 60; i++) {
        unk_06[i] = r->func_0204228c(10);
    }
}

void Unk_020b5344::vf4(Unk_02041e40* w) {
    for (int i = 0; i < 60; i++) {
        w->func_02041f34(unk_06[i], 10);
    }
}

u8 func_020b529c(Unk_020b5344* p) {
    u8 n = 0;
    for (int i = 0; i < 60; i++) {
        if (p->unk_06[i] != 0) {
            n++;
        }
    }
    return n;
}

u8 func_020b5280(Unk_020b5344* p, u8 a, u16 n) {
    u8 i = func_020b5214(p, a);
    p->unk_06[i] = n;
    p->unk_04 = 1;
    return i;
}

void func_020b5268(Unk_020b5344* p, u8 a) {
    p->unk_06[func_020b5214(p, a)] = 0;
    p->unk_04 = 1;
}

u16 func_020b5258(Unk_020b5344* p, u8 a) {
    return p->unk_06[func_020b5214(p, a)];
}

// The a-th used slot, or the first free one when fewer than a + 1 are used.
// REVISIT: auto_inline off only so the three getters/setters call it, as the ROM does; what kept it out of line in the
// original is not known.
#pragma auto_inline off
u8 func_020b5214(Unk_020b5344* p, u8 a) {
    u8 n = 0;
    u32 free = (u32)-1;
    for (u8 i = 0; i < 60; i++) {
        if (p->unk_06[i] != 0) {
            if (n == a) {
                return i;
            }
            n++;
        } else if (free == (u32)-1) {
            free = i;
        }
    }
    return free;
}
#pragma auto_inline reset

#include <nitro/code32.h>

u32 Unk_020b5344::vf5() {
    return 410;
}
