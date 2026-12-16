// 0x020d0da0..0x020d1bdc (.text): one translation unit, all ARM code.
//
// Unk_02042720 (src/unk_02042600.h, data_020ffdc8): 60 records (Unk_02093828) and two save buffers. The slot table at
// data_020f361c->unk_04[9] (Unk_020b5344) gives a record's index and a buffer's size. The functions come in the
// reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042600.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020f362c;
extern "C" {
u32 func_020b5214(Unk_02042710* p, u8 a);
u16 func_020b5258(Unk_02042710* p, u8 a);
void func_020b5268(Unk_02042710* p, u8 a);
u32 func_020b5280(Unk_02042710* p, u8 a, u16 n);
u32 func_020b529c(Unk_02042710* p);
}

// ---- the unit ----

// The one Unk_02042720, made on first use by src/unk_02041e40.cpp (.bss 0x020ffdc8..0x020ffdcc). Defined here, with
// the class's own functions; the link order of .bss allows any unit from src/unk_020cdb94.cpp to src/unk_020d2f14.cpp.
Unk_02042720* data_020ffdc8;

// REVISIT: the ROM inlines none of the unit's functions into another (only the inline readBits and readBit); auto_inline off is a
// stand-in for whatever kept them apart.
#pragma auto_inline off

int Unk_02042720::func_020d1af4() {
    int n;
    int i;
    Unk_02042710* t;
    s32 error;
    unk_444 = 0;
    t = data_020f361c->unk_04[9].unk_00;
    error = 0;
    n = func_020b529c(data_020f361c->unk_04[9].unk_00);
    for (i = 0; i < n; i++) {
        u32 idx = func_020b5214(t, i);
        u16 size;
        u8* p = func_020d18e8(i, &size, &error);
        if (error == 0) {
            func_020d0ec8(p, &unk_450[idx]);
        } else if (error == 3) {
            error = 0;
            n--;
            i--;
        } else {
            return error;
        }
        if (unk_444) {
            error = func_020d147c();
            if (error) {
                return error;
            }
        }
    }
    return error;
}

int Unk_02042720::func_020d1ad8() {
    return func_020b529c(data_020f361c->unk_04[9].unk_00);
}

u32 Unk_02042720::func_020d1ab0() {
    return 60 - func_020b529c(data_020f361c->unk_04[9].unk_00);
}

BOOL Unk_02042720::func_020d1a80() {
    return func_020b529c(data_020f361c->unk_04[9].unk_00) < 60;
}

s32 Unk_02042720::func_020d1a30(int a) {
    Unk_02093828 r;
    r.func_02093718(unk_450[func_020b5214(data_020f361c->unk_04[9].unk_00, a)]);
    return r.unk_04;
}

u8 Unk_02042720::func_020d19e0(int a) {
    Unk_02093828 r;
    r.func_02093718(unk_450[func_020b5214(data_020f361c->unk_04[9].unk_00, a)]);
    return r.unk_03;
}

void Unk_02042720::func_020d199c(int a, Unk_02093828* out) {
    out->func_02093718(unk_450[func_020b5214(data_020f361c->unk_04[9].unk_00, a)]);
}

u8* Unk_02042720::func_020d18e8(int a, u16* size, s32* error) {
    unk_444 = 0;
    u8* p = func_020d17bc(a, size, error, FALSE);
    if (*error == 3) {
        p = func_020d17bc(a, size, error, TRUE);
        if (*error == 0) {
            unk_444 = 1;
            unk_448 = a;
            unk_44C = *size;
            memcpy(unk_220, p, *size);
        } else {
            func_020b5268(data_020f361c->unk_04[9].unk_00, a);
        }
    }
    return p;
}

u8* Unk_02042720::func_020d17bc(int a, u16* size, s32* error, u8 second) {
    BOOL c = FALSE;
    BOOL d = FALSE;
    u32 off = func_020b5214(data_020f361c->unk_04[9].unk_00, a) * 0x1fc;
    u32 pos = off + 0xd00;
    if (second) {
        pos = off + 0x8500;
    }
    u32 total = data_020f362c->vf2();
    Unk_0204228c r;
    r.func_0204245c(0x200, 0x3a44, 0x100, pos, total - pos);
    u16 n = func_020b5258(data_020f361c->unk_04[9].unk_00, a);
    r.func_020cc728(n, unk_004);
    u32 x = r.unk_2C;
    u32 y = r.func_0204228c(32);
    if (r.unk_28) {
        c = TRUE;
    } else if (x != y) {
        d = TRUE;
    }
    *size = n;
    *error = 0;
    if (c) {
        *error = 2;
    } else if (d) {
        *error = 3;
    }
    delete[] r.unk_00;
    return unk_004;
}

void Unk_02042720::func_020d174c(int a, u32 n, const u8* src) {
    u32 idx = func_020b5280(data_020f361c->unk_04[9].unk_00, a, n);
    func_020d0ec8(src, &unk_450[idx]);
    memcpy(unk_004, src, n);
    unk_43C = idx;
    unk_440 = n;
}

int Unk_02042720::func_020d1584() {
    int r = func_020d147c();
    if (r) {
        return r;
    }
    Unk_02041e40 w(unk_43C * 0x1fc + 0xd00, unk_440);
    w.func_020cc4f4(unk_004, unk_440);
    w.func_02041f34(w.unk_24, 32);
    w.func_02041e40();
    if (w.unk_20) {
        delete[] w.unk_00;
        return 1;
    }
    Unk_02041e40 w2(unk_43C * 0x1fc + 0x8500, unk_440);
    w2.func_020cc4f4(unk_004, unk_440);
    w2.func_02041f34(w2.unk_24, 32);
    w2.func_02041e40();
    if (w2.unk_20) {
        delete[] w2.unk_00;
        delete[] w.unk_00;
        return 1;
    }
    delete[] w2.unk_00;
    delete[] w.unk_00;
    return 0;
}

int Unk_02042720::func_020d147c() {
    if (!unk_444) {
        return 0;
    }
    unk_444 = 0;
    Unk_02041e40 w(unk_448 * 0x1fc + 0xd00, unk_44C);
    w.func_020cc4f4(unk_220, unk_44C);
    w.func_02041f34(w.unk_24, 32);
    w.func_02041e40();
    if (w.unk_20) {
        delete[] w.unk_00;
        return 1;
    }
    delete[] w.unk_00;
    return 0;
}

void Unk_02042720::func_020d145c(int a) {
    func_020b5268(data_020f361c->unk_04[9].unk_00, a);
}

void Unk_02042720::func_020d1434(u8* dst, const u8* src) {
    u8 i = 0;
    for (int j = 0; j < 24; j += 2) {
        dst[j] = src[i++];
    }
}

void Unk_02042720::func_020d0ec8(const u8* buf, Unk_02093828* out) {
    unk_1800 = 0;
    for (int i = 0; i < 12; i++) {
        out->unk_14[i] = readBits(buf, 8);
        out->unk_20[i] = readBits(buf, 8);
    }
    out->unk_14[11] = 0;
    out->unk_20[11] = 0;
    out->unk_00 = readBits(buf, 8);
    out->unk_01 = readBits(buf, 1);
    out->unk_02 = readBits(buf, 8);
    out->unk_04 = (Unk_02093828_04)readBits(buf, 2);
    out->unk_08 = readBits(buf, 2);
    out->unk_0C = readBits(buf, 4);
    out->unk_2C = readBits(buf, 7);
    out->unk_30 = readBits(buf, 4);
    out->unk_34 = readBits(buf, 5);
    out->unk_38 = readBits(buf, 5);
    out->unk_3C = readBits(buf, 6);
    out->unk_40 = readBits(buf, 6);
    out->unk_10 = func_020d0da0(buf);
    out->unk_44 = func_020d0da0(buf);
    out->unk_48 = func_020d0da0(buf);
    out->unk_4C = func_020d0da0(buf);
    out->unk_50 = readBits(buf, 8);
    out->unk_51 = readBits(buf, 8);
    out->unk_52 = readBits(buf, 8);
    out->unk_03 = readBits(buf, 7);
}

u32 Unk_02042720::func_020d0da0(const u8* buf) {
    u32 v = readBits(buf, 8) << 24;
    v |= readBits(buf, 8) << 16;
    v |= readBits(buf, 8) << 8;
    return v | readBits(buf, 8);
}

#pragma auto_inline reset

#include <nitro/codereset.h>
