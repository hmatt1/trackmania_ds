// 0x02053314..0x0205383c (.text), 0x020dd8e8..0x020dd980 (.data), DTCM 0x027e0504 (.bss, since 2026-12-10,
// docs/2026-12-10_dtcm_notes.md): one translation unit, Thumb.
//
// Unk_02053780 implements Unk_020e54c0 (src/unk_020e54c0.h; NitroMain makes it, 0x020030ee, and calls
// func_020536c0): the buttons from PAD_Read (unk_04 this frame, unk_06 the last, unk_08 buttons held back until
// released) and the touch panel, sampled once a frame (mode 1) or automatically (mode 2: unk_14 samples a frame into
// unk_10, the calibrated points of this frame into unk_18, unk_1C of them). The object's functions come in the
// reverse of their order here, then the copies of the base classes' destructors.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_020e54c0.h"

struct Unk_02053780 : Unk_020e54c0 {
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    s32 unk_0C;
    TPData* unk_10;
    s32 unk_14;
    TPData* unk_18;
    s32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    u32 unk_24;
    u32 unk_28;

    Unk_02053780();
    virtual ~Unk_02053780();
    virtual BOOL vf2(int arg);
    virtual void vf3(int arg);
    virtual BOOL vf4(int arg);
    virtual BOOL vf5(int arg);
    virtual u16 vf6();
    virtual u16 vf7();
    virtual void vf8(int a, int b);
    virtual u8 vf9();
    virtual void vf10(int i, s32* x, s32* y);
    virtual s32 vf11();
    virtual BOOL vf12();
    virtual BOOL vf13();
    virtual void vf14();
    BOOL func_020536c0();
};

// The Unk_02053780 NitroMain makes (src/unk_02003000.cpp, 0x0200338c).
// REVISIT: that this object defines it is read from the DTCM order, not shown: it stands between
// unk_02046e5c's .dtcm.bss and unk_02060e30's, and this object is the one right after unk_02046e5c.o; NitroMain's
// other DTCM pointers stand with their classes' files too (docs/2026-12-10_dtcm_notes.md).
#include <nitro/dtcm_begin.h>
Unk_02053780* data_027e0504;
#include <nitro/dtcm_end.h>

Unk_02053780::Unk_02053780()
    : unk_04(0), unk_06(0), unk_08(0), unk_0C(0), unk_10(0), unk_14(0), unk_18(0), unk_1C(0), unk_20(0), unk_21(0),
      unk_24(0), unk_28(0) {}

Unk_02053780::~Unk_02053780() {
    delete[] unk_10;
    delete[] unk_18;
}

BOOL Unk_02053780::func_020536c0() {
    TPCalibrateParam param;
    OS_WaitVBlankIntr();
    unk_04 = PAD_Read();
    MI_CpuClearFast(&param, sizeof(param));
    TP_Init();
    if (TP_GetUserInfo(&param)) {
        TP_SetCalibrateParam(&param);
    }
    return TRUE;
}

void Unk_02053780::vf14() {
    unk_06 = unk_04;
    unk_04 = PAD_DetectFold() ? 0 : PAD_Read();
    unk_21 = unk_20;
    if ((unk_04 & PAD_KEY_UP) && (unk_04 & PAD_KEY_DOWN) && (unk_06 & PAD_KEY_UP) && !(unk_06 & PAD_KEY_DOWN)) {
        unk_04 &= ~PAD_KEY_DOWN;
    }
    if ((unk_04 & PAD_KEY_UP) && (unk_04 & PAD_KEY_DOWN) && !(unk_06 & PAD_KEY_UP) && (unk_06 & PAD_KEY_DOWN)) {
        unk_04 &= ~PAD_KEY_UP;
    }
    if ((unk_04 & PAD_KEY_UP) && (unk_04 & PAD_KEY_DOWN) && !(unk_06 & PAD_KEY_UP) && !(unk_06 & PAD_KEY_DOWN)) {
        unk_04 &= ~(PAD_KEY_UP | PAD_KEY_DOWN);
    }
    if ((unk_04 & PAD_KEY_LEFT) && (unk_04 & PAD_KEY_RIGHT) && (unk_06 & PAD_KEY_LEFT) && !(unk_06 & PAD_KEY_RIGHT)) {
        unk_04 &= ~PAD_KEY_RIGHT;
    }
    if ((unk_04 & PAD_KEY_LEFT) && (unk_04 & PAD_KEY_RIGHT) && !(unk_06 & PAD_KEY_LEFT) && (unk_06 & PAD_KEY_RIGHT)) {
        unk_04 &= ~PAD_KEY_LEFT;
    }
    if ((unk_04 & PAD_KEY_LEFT) && (unk_04 & PAD_KEY_RIGHT) && !(unk_06 & PAD_KEY_LEFT) && !(unk_06 & PAD_KEY_RIGHT)) {
        unk_04 &= ~(PAD_KEY_LEFT | PAD_KEY_RIGHT);
    }
    if (unk_08 != 0) {
        for (u32 bit = 1; bit < 0x10000; bit <<= 1) {
            if (unk_08 & bit) {
                if (unk_04 & bit) {
                    unk_04 &= ~bit;
                } else {
                    unk_08 &= ~bit;
                }
            }
        }
    }
    unk_1C = 0;
    unk_20 = 0;
    switch (unk_0C) {
    case 0:
        break;
    case 1: {
        TPData d;
        TP_RequestCalibratedSampling(&d);
        if (d.touch && d.validity == 0) {
            unk_24 = d.x;
            unk_28 = d.y;
            unk_1C = 1;
            unk_20 = 1;
        }
        break;
    }
    case 2: {
        u16 last = TP_GetLatestIndexInAuto();
        for (int i = 0; i < unk_14; i++) {
            int j = i + (last - unk_14) + 1;
            if (j < 0) {
                j += unk_14 + 1;
            }
            TPData* raw = &unk_10[j];
            if (raw->touch) {
                if (raw->validity == 0) {
                    TP_GetCalibratedPoint(&unk_18[unk_1C], raw);
                    unk_1C++;
                    unk_20 = 1;
                }
            } else {
                unk_20 = 0;
            }
        }
        break;
    }
    }
}

BOOL Unk_02053780::vf2(int arg) {
    if (unk_04 & arg) {
        return TRUE;
    }
    return FALSE;
}

void Unk_02053780::vf3(int arg) {
    unk_08 |= arg;
}

BOOL Unk_02053780::vf4(int arg) {
    if (((unk_04 & arg) != 0) & ((unk_06 & arg) == 0)) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02053780::vf5(int arg) {
    if (!(unk_04 & arg) && (unk_06 & arg)) {
        return TRUE;
    }
    return FALSE;
}

u16 Unk_02053780::vf6() {
    return unk_06;
}

u16 Unk_02053780::vf7() {
    return unk_04;
}

void Unk_02053780::vf8(int a, int b) {
    if (a == 2) {
        if (unk_0C == 2) {
            return;
        }
        unk_14 = b;
        delete[] unk_10;
        delete[] unk_18;
        unk_10 = new TPData[unk_14 + 1];
        unk_18 = new TPData[unk_14];
        if (TP_RequestAutoSamplingStart(0, (u16)unk_14, unk_10, (u16)(unk_14 + 1))) {
            return;
        }
    } else {
        delete[] unk_10;
        delete[] unk_18;
        unk_10 = 0;
        unk_18 = 0;
        if (unk_0C == 2) {
            TP_RequestAutoSamplingStop();
        }
    }
    unk_0C = a;
}

u8 Unk_02053780::vf9() {
    return unk_20;
}

void Unk_02053780::vf10(int i, s32* x, s32* y) {
    switch (unk_0C) {
    case 0:
        *x = -1;
        *y = -1;
        break;
    case 1:
        *x = unk_24;
        *y = unk_28;
        break;
    case 2:
        if (i < unk_1C) {
            const TPData& p = unk_18[i];
            *x = p.x;
            *y = p.y;
        }
        break;
    }
}

BOOL Unk_02053780::vf12() {
    if (unk_20 && !unk_21) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02053780::vf13() {
    if (!unk_20 && unk_21) {
        return TRUE;
    }
    return FALSE;
}

s32 Unk_02053780::vf11() {
    return unk_1C;
}
