// 0x02095370..0x020957d0 (.text, no data): one translation unit. All of it is ARM code.
//
// Unk_020ffc5c (data_020ffc5c, created by Unk_020f35e0::vf0 in unk_0203df5c.cpp) is the layer the game sends and
// receives its messages through (see unk_0203ff90.cpp). It has two backends: while unk_00 is 0 it forwards every
// call to the object behind data_020f35ec (through its vtable); while unk_00 is set it calls functions on
// data_020ffadc instead (0x0208a048.., each a few bytes) and keeps per-player bits and timers itself.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_020416bc.h"

#include <nitro/code32.h>

// The backend behind data_020f35ec (only its vtable slots are used here).
struct Unk_020f35ec {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual BOOL vf15();
    virtual int vf16();
    virtual int vf17();
    virtual void vf18();
    virtual void vf19(void* buf, u16 size, int a);
    virtual void* vf20(u32* size);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual int vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual u32 vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual int vf39();
};

struct Unk_020f3618;

extern "C" {
extern Unk_020f35ec* data_020f35ec;
extern void* data_020ffadc;
extern Unk_020f3618* data_020f3618;

int func_0208a048(void* p);
void* func_0208a04c(void* p, u32* size, u8* aid);
void func_0208a050(void* p, void* buf, u32 size, int a);
void func_0208a054(void* p, void* buf, u32 size, int a);
u32 func_0208a058(void* p);
void func_0208a05c(void* p);
void func_0208a064(void* p);
}

struct Unk_020f3618 {
    u32 func_020410f4();
};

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
        void* q = data_020ffadc;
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
        u8* p = (u8*)data_020ffadc;
        BOOL r = FALSE;
        if (p[0x2b53] == 0) {
            return r;
        }
        if (p[0x2b55] == 0) {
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
