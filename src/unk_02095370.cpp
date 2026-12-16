// 0x02095370..0x020957d0 (.text), 0x020ffc5c (.bss, data_020ffc5c): one translation unit. All of it is ARM code.
//
// Unk_020ffc5c (data_020ffc5c, created by Unk_020f35e0::vf0 in unk_0203df5c.cpp) is the layer the game sends and
// receives its messages through (see unk_0203ff90.cpp). It has two backends: while unk_00 is 0 it forwards every
// call to the object behind data_020f35ec (through its vtable); while unk_00 is set it calls functions on
// data_020ffadc instead (0x0208a048.., each a few bytes) and keeps per-player bits and timers itself.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_020f35ec.h"
#include "unk_020ffadc.h"

#include <nitro/code32.h>

extern "C" {
Unk_020ffc5c* data_020ffc5c;
}

Unk_020ffc5c::Unk_020ffc5c() {
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0C = 0;
    unk_20 = 0;
    for (int i = 0; i < 4; i++) {
        unk_10[i] = 0;
    }
}

// The size is written as a halfword (callers' variables are words; unk_0203ff90.cpp reads them whole).
void* Unk_020ffc5c::func_02095678(u32* from, u32* size) {
    if (unk_00 != 0) {
        u8 aid = 0;
        u32 len = 0;
        void* msg = func_0208a04c(data_020ffadc, &len, &aid);
        if (msg != 0) {
            *from = aid;
            *(u16*)size = len;
            unk_10[aid & 3] = 0x438;
            return msg;
        }
        for (int i = 0; i < 4; i++) {
            u32 bit = 1 << i;
            if (!(bit & unk_04) && (bit & unk_08)) {
                if (unk_10[i] != 0) {
                    unk_10[i]--;
                }
                if (unk_10[i] == 0) {
                    unk_0C &= ~bit;
                }
            }
        }
        return msg;
    }
    u32 n = 0;
    void* msg = data_020f35ec->vf20(&n);
    if (msg != 0) {
        *from = n;
    }
    *(u16*)size = 0;
    return msg;
}

void Unk_020ffc5c::func_02095640() {
    if (unk_00 == 0) {
        data_020f35ec->vf21();
    }
}

void Unk_020ffc5c::func_020955d8(void* buf, u32 size, int a) {
    if (unk_00 != 0) {
        Unk_020ffadc* q = data_020ffadc;
        if (a == 0) {
            func_0208a050(q, buf, size, a);
        } else {
            func_0208a054(q, buf, size, a);
        }
        return;
    }
    data_020f35ec->vf19(buf, size, a);
}

BOOL Unk_020ffc5c::func_02095580() {
    if (unk_00 != 0) {
        return data_020f3618->func_020410f4() == 0;
    }
    return data_020f35ec->vf15();
}

BOOL Unk_020ffc5c::func_02095484() {
    if (unk_00 != 0) {
        Unk_020ffadc* p = data_020ffadc;
        BOOL r = FALSE;
        if (p->unk_2B53 == 0) {
            return r;
        }
        if (p->unk_2B55 == 0) {
            r = TRUE;
        }
        return r;
    }
    if (func_02095370() == 0) {
        unk_20++;
    } else {
        unk_20 = 0;
    }
    if (data_020f35ec->vf17() != 2 && data_020f35ec->vf17() != 3 && data_020f35ec->vf39() != 0 && unk_20 <= 0x2d) {
        return TRUE;
    }
    return FALSE;
}

u16 Unk_020ffc5c::func_02095428() {
    if (unk_00 != 0) {
        return unk_0C & func_0208a058(data_020ffadc);
    }
    return data_020f35ec->vf34();
}

void Unk_020ffc5c::func_020953c0(int a) {
    if (unk_00 != 0) {
        if (a != 0) {
            func_0208a05c(data_020ffadc);
        } else {
            func_0208a064(data_020ffadc);
        }
        return;
    }
    data_020f35ec->vf18();
}

int Unk_020ffc5c::func_02095370() {
    if (unk_00 != 0) {
        return func_0208a048(data_020ffadc) + 9;
    }
    return data_020f35ec->vf30();
}
