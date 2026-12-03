// 0x02078244..0x02078434 (.text): one translation unit, Thumb, no data.
//
// Unk_0207841c, the graphics manager's palette slots (src/unk_0207841c.h): a palette (one of the 16 of an
// Unk_020711d4) is copied into a free slot the first time it is asked for and shared by count after that. Slot 0 is
// kept back unless the caller allows it. The functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_0207841c.h"

Unk_0207841c::Unk_0207841c() : unk_108(0), unk_110(0) {}

Unk_0207841c::~Unk_0207841c() {}

extern "C" {

void func_020783e0(Unk_0207841c* p, void* pltt) {
    for (int i = 0; i < 16; i++) {
        p->unk_0C0[i] = i + 1;
    }
    p->unk_108 = (u16*)pltt;
    p->unk_104 = 0;
    p->unk_100 = 0;
    MI_CpuClearFast(p->unk_000, sizeof(p->unk_000));
}

void func_020783d4(Unk_0207841c* p) { p->unk_108 = 0; }

s32 func_02078394(Unk_0207841c* p, Unk_020711d4* q, int i, u8 b) {
    Unk_0207841c_E* e = p->unk_000;
    for (int k = 0; k < 16; e++, k++) {
        if (e->unk_00 == q && e->unk_04 == i) {
            e->unk_08++;
            return k;
        }
    }
    // REVISIT: assigned in two statements only so the address is computed before the byte argument is stored
    // (a local assigned once is folded into the call); the original may have had another shape.
    const u16* src = q->unk_18->unk_0C;
    src += i * 16;
    return func_02078308(p, q, i, src, b);
}

// REVISIT: the ROM calls this from func_02078394, its only caller, and a function called once is always inlined;
// the pragma stands for whatever kept it out of line in the original (another caller the link removed?).
#pragma auto_inline off
s32 func_02078308(Unk_0207841c* p, void* key, s32 id, const void* src, u8 any) {
    if (p->unk_104 == 16) {
        return -1;
    }
    s32 i = p->unk_100;
    if (any == 0 && i == 0) {
        i = p->unk_0C0[i];
        p->unk_0C0[0] = p->unk_0C0[i];
    } else {
        p->unk_100 = p->unk_0C0[i];
    }
    p->unk_104++;
    MI_CpuCopy16(src, p->unk_108 + i * 16, 0x20);
    p->unk_000[i].unk_00 = key;
    p->unk_000[i].unk_04 = id;
    p->unk_000[i].unk_08 = 1;
    return i;
}
#pragma auto_inline reset

void func_020782bc(Unk_0207841c* p, s32 i) {
    if (p->unk_000[i].unk_08 != 0) {
        if (--p->unk_000[i].unk_08 == 0) {
            p->unk_0C0[i] = p->unk_100;
            p->unk_100 = i;
            p->unk_104--;
            p->unk_000[i].unk_00 = 0;
        }
    }
}

BOOL func_02078244(Unk_0207841c* p, BOOL on) {
    BOOL r = FALSE;
    if (on) {
        r = p->unk_110 == 0;
        if (p->unk_110 == 0 && p->unk_104 != 0) {
            for (int i = 0; i < 16; i++) {
                p->unk_0C0[i] = i + 1;
            }
            p->unk_100 = 0;
            p->unk_104 = 0;
            MI_CpuClearFast(p->unk_000, sizeof(p->unk_000));
        }
        p->unk_110 = 1;
        p->unk_104 = 16;
    } else if (p->unk_110 == 1) {
        p->unk_110 = 0;
        p->unk_104 = 0;
    }
    return r;
}

}
