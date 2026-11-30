// 0x02041c40..0x02042750 (.text), 0x020dd2e0..0x020dd310 (.data): one translation unit, Thumb with ARM regions.
//
// Unk_02042600 holds ten objects derived from Unk_02042710 (entries 3i, 3i + 1, 3i + 2 for i = 0..2, and 9) and
// creates the one Unk_02042720 (data_020ffdc8). Its functions write each object's data through Unk_02041e40 to
// the object behind data_020f362c, and read it back through Unk_0204228c. Both put the bits through a shift
// register with the polynomial 0x04c11db7 (unk_04), and a 16-bit word (unk_10 / unk_14) at the start of every
// unk_14 / unk_18 bytes. The object's functions come in the reverse of their order here; the destructors of
// Unk_02042710 and Unk_02042720 are copies of inline functions their vtables need.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <string.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020f362c {
    virtual ~Unk_020f362c();
    virtual u32 vf2();
    virtual u32 vf3(u32 a, void* buf, u32 n);
    virtual int vf4(u32 a, void* buf, u32 n);
};

struct Unk_020ffd2c {
    u32 unk_00;
    u32 unk_04;
};

extern Unk_020f362c* data_020f362c;
extern Unk_020ffd2c* data_020ffd2c;

struct Unk_02042720;
extern Unk_02042720* data_020ffdc8;

extern "C" {
int func_020d147c(Unk_02042720* p);
int func_020d1af4(Unk_02042720* p);
}

// ---- Unk_02041e40, Unk_0204228c ----

struct Unk_02041e40 {
    u8* unk_00;
    u32 unk_04;
    u32 unk_08;  // bits written into unk_00
    u32 unk_0C;  // unk_00's size in bits
    u16 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 unk_20;
    u32 unk_24;
    u32 unk_28;

    Unk_02041e40(u32 c, u32 d) : unk_00(NULL), unk_04(0x04c11db7) { init(0x200, 0x3a44, 0x100, c, d); }
    void init(u32 size, u16 a, u32 b, u32 c, u32 d) {
        delete[] unk_00;
        unk_08 = 0;
        unk_0C = size << 3;
        unk_10 = a;
        unk_14 = b;
        unk_1C = c;
        unk_20 = 0;
        unk_24 = 1;
        unk_28 = 0;
        unk_18 = d;
        unk_00 = new u8[size];
        memset(unk_00, 0, size);
    }
    BOOL func_02041e40();
    void func_02041f34(u32 value, u32 n);
    void func_02041fcc(u8 value, u32 n);
};

struct Unk_0204228c {
    u8* unk_00;
    u32 unk_04;
    u32 unk_08;  // bits read from unk_00
    u32 unk_0C;  // unk_00's size in bits
    u32 unk_10;
    u16 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u8 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;

    Unk_0204228c() : unk_00(NULL), unk_04(0x04c11db7) {}
    void func_0204245c(u32 size, u16 a, u32 b, u32 c, u32 d);
    void func_02042354();
    u32 func_0204228c(u32 n);
};

// ---- Unk_02042720 and the objects of Unk_02042600 (vtables 0x020dd2e0, 0x020dd2f0) ----

#include <nitro/code32.h>

// Its vtable has four empty (pure) slots after the destructors; the classes built on it fill them.
struct Unk_02042710 {
    virtual ~Unk_02042710() {}
    virtual void vf2() = 0;
    virtual void vf3(Unk_0204228c* r) = 0;
    virtual void vf4(Unk_02041e40* w) = 0;
    virtual u32 vf5() = 0;

    u8 unk_04;
    u8 unk_05;
};

struct Unk_02093828 {
    Unk_02093828();
    u8 unk_00[0x54];
};

struct Unk_02042720 {
    Unk_02042720() : unk_444(0) {}
    virtual ~Unk_02042720() {}

    u8 unk_004[0x440];
    u8 unk_444;
    u8 unk_445[0xb];
    Unk_02093828 unk_450[60];
    u32 unk_1800;
};

#include <nitro/codereset.h>

#define UNK_02042710_CLASS(name, size)              \
    struct name : Unk_02042710 {                    \
        name();                                     \
        virtual void vf2();                         \
        virtual void vf3(Unk_0204228c* r);          \
        virtual void vf4(Unk_02041e40* w);          \
        virtual u32 vf5();                          \
        u8 unk_08[(size) - 8];                      \
    }

UNK_02042710_CLASS(Unk_020b00a4, 0xa8);
UNK_02042710_CLASS(Unk_020cc8b0, 0x474);
UNK_02042710_CLASS(Unk_020c5cdc, 0x128);
UNK_02042710_CLASS(Unk_020b5344, 0x80);

struct Unk_02042600_Entry {
    Unk_02042710* unk_00;
    u32 unk_04;  // where its data starts
    u32 unk_08;  // its data's size
    u32 unk_0C;  // the size of unk_00's object
    Unk_02042600_Entry() : unk_00(NULL), unk_04(0), unk_08(0), unk_0C(0) {}
};

struct Unk_02042600 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_02042600_Entry unk_04[10];

    Unk_02042600();
    ~Unk_02042600();
    void func_02042568(int a, int b);
    int func_020420f8();
    int func_02041d50();
    BOOL func_02041cf0();
    BOOL func_02041cc8();
    BOOL func_02041c78();
    BOOL func_02041c40();
};

Unk_02042600::Unk_02042600() : unk_01(0), unk_02(0) {
    for (int i = 0; i < 3; i++) {
        unk_04[i * 3].unk_00 = new Unk_020b00a4;
        unk_04[i * 3].unk_0C = sizeof(Unk_020b00a4);
        unk_04[i * 3 + 2].unk_00 = new Unk_020cc8b0;
        unk_04[i * 3 + 2].unk_0C = sizeof(Unk_020cc8b0);
    }
    for (int i = 0; i < 3; i++) {
        unk_04[i * 3 + 1].unk_00 = new Unk_020c5cdc;
        unk_04[i * 3 + 1].unk_0C = sizeof(Unk_020c5cdc);
    }
    unk_04[9].unk_00 = new Unk_020b5344;
    unk_04[9].unk_0C = sizeof(Unk_020b5344);
    if (data_020ffdc8 == NULL) {
        data_020ffdc8 = new Unk_02042720;
    }
    for (u32 i = 0; i < 10; i++) {
        if (unk_04[i].unk_00 != NULL) {
            unk_04[i].unk_00->vf2();
        }
    }
}

// Nothing calls this, so the link drops it; it is here because the ROM has what it makes the compiler emit: the
// vtable of Unk_02042710 with copies of its destructors (0x020425e0, 0x02042710), placed around the constructor.
Unk_02042600::~Unk_02042600() {
    for (u32 i = 0; i < 10; i++) {
        delete unk_04[i].unk_00;
    }
}

void Unk_02042600::func_02042568(int a, int b) {
    if (data_020ffd2c->unk_04 != 0) {
        return;
    }
    int s = b * 3;
    int d = a * 3;
    memcpy(unk_04[d].unk_00, unk_04[s].unk_00, unk_04[s].unk_0C);
    unk_04[d].unk_00->unk_04 = 1;
    memcpy(unk_04[d + 1].unk_00, unk_04[s + 1].unk_00, unk_04[s + 1].unk_0C);
    unk_04[d + 1].unk_00->unk_04 = 1;
    memcpy(unk_04[d + 2].unk_00, unk_04[s + 2].unk_00, unk_04[s + 2].unk_0C);
    unk_04[d + 2].unk_00->unk_04 = 1;
}

#include <nitro/code32.h>

void Unk_0204228c::func_0204245c(u32 size, u16 a, u32 b, u32 c, u32 d) {
    delete[] unk_00;
    unk_08 = 0;
    unk_0C = size << 3;
    unk_10 = 0;
    unk_14 = a;
    unk_18 = b;
    unk_1C = 0;
    unk_24 = c;
    unk_28 = 0;
    unk_2C = 1;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_20 = d;
    unk_00 = new u8[size];
    memset(unk_00, 0, size);
    u32 r = unk_24 % unk_18;
    if (r != 0) {
        u32 n = unk_18 - r;
        u32 got = data_020f362c->vf3(unk_24, unk_00, n);
        if (got != n) {
            unk_28 = 1;
        }
        unk_24 += n;
        unk_10 = n;
        unk_20 -= n;
        unk_08 = 0;
        unk_1C = n << 3;
    }
}

void Unk_0204228c::func_02042354() {
    if ((unk_08 >> 3) >= unk_10) {
        u32 n = unk_0C >> 3;
        if (n > unk_20) {
            n = unk_20;
        }
        if (n == 0) {
            unk_28 = 1;
        } else {
            u32 got = data_020f362c->vf3(unk_24, unk_00, n);
            if (got != n) {
                unk_28 = 1;
            }
        }
        unk_24 += n;
        unk_10 = n;
        unk_20 -= n;
        unk_08 = 0;
    }
    u16 v = (unk_00[(unk_08 >> 3) + 1] << 8) | unk_00[unk_08 >> 3];
    unk_1C = unk_18 * 8 - 16;
    unk_08 += 16;
    unk_38 += 16;
    unk_30++;
    if (v == unk_14) {
        unk_34++;
    }
}

u32 Unk_0204228c::func_0204228c(u32 n) {
    u32 v = 0;
    unk_38 += n;
    for (u32 i = 0; i < n; i++) {
        if (unk_1C == 0) {
            func_02042354();
        }
        unk_1C--;
        u32 s = unk_08 & 7;
        u32 bit = unk_00[unk_08 >> 3] & (1 << s);
        unk_2C <<= 1;
        unk_2C |= bit >> s;
        if (unk_2C & 0x80000000) {
            unk_2C ^= unk_04;
        }
        v |= (bit >> s) << i;
        unk_08++;
    }
    return v;
}

#include <nitro/codereset.h>

int Unk_02042600::func_020420f8() {
    u32 a = 0;
    u32 b = 0;
    BOOL c = FALSE;
    BOOL d = FALSE;
    u32 size = data_020f362c->vf2();
    u32 pos = 0;
    for (u32 i = 0; i < 10; i++) {
        if (unk_04[i].unk_00 != NULL) {
            Unk_0204228c r;
            r.func_0204245c(0x200, 0x3a44, 0x100, pos, size - pos);
            unk_04[i].unk_04 = pos;
            unk_04[i].unk_00->vf3(&r);
            a += r.unk_30;
            b += r.unk_34;
            u32 x = r.unk_2C;
            u32 y = r.func_0204228c(32);
            if (r.unk_28) {
                c = TRUE;
            } else if (x != y) {
                d = TRUE;
            }
            pos += r.unk_38 >> 3;
            if (r.unk_38 & 7) {
                pos++;
            }
            unk_04[i].unk_08 = pos - unk_04[i].unk_04;
            delete[] r.unk_00;
        }
    }
    if (c) {
        for (u32 i = 0; i < 10; i++) {
            if (unk_04[i].unk_00 != NULL) {
                unk_04[i].unk_00->vf2();
            }
        }
        for (u32 i = 0; i < 10; i++) {
            if (unk_04[i].unk_00 != NULL) {
                unk_04[i].unk_00->unk_04 = 1;
            }
        }
        return 2;
    }
    if (d) {
        if (b * 100 / a < 40) {
            for (u32 i = 0; i < 10; i++) {
                if (unk_04[i].unk_00 != NULL) {
                    unk_04[i].unk_00->vf2();
                }
            }
            for (u32 i = 0; i < 10; i++) {
                if (unk_04[i].unk_00 != NULL) {
                    unk_04[i].unk_00->unk_04 = 1;
                }
            }
            return 0;
        }
        for (u32 i = 0; i < 10; i++) {
            if (unk_04[i].unk_00 != NULL) {
                unk_04[i].unk_00->vf2();
            }
        }
        for (u32 i = 0; i < 10; i++) {
            if (unk_04[i].unk_00 != NULL) {
                unk_04[i].unk_00->unk_04 = 1;
            }
        }
        return 3;
    }
    for (u32 i = 0; i < 10; i++) {
        if (unk_04[i].unk_00 != NULL) {
            unk_04[i].unk_00->unk_04 = 0;
        }
    }
    return func_020d1af4(data_020ffdc8);
}

#include <nitro/code32.h>

void Unk_02041e40::func_02041fcc(u8 value, u32 n) {
    unk_28 += n;
    for (u32 i = 0; i < n; i++) {
        if (unk_08 >= unk_0C) {
            func_02041e40();
        }
        if ((unk_1C + (unk_08 >> 3)) % unk_14 == 0) {
            unk_00[unk_08 >> 3] = unk_10;
            unk_00[(unk_08 >> 3) + 1] = (unk_10 & 0xff00) >> 8;
            unk_08 += 16;
            unk_28 += 16;
        }
        u8 bit = (value & (1 << i)) >> i;
        unk_00[unk_08 >> 3] |= bit << (unk_08 & 7);
        unk_24 <<= 1;
        unk_24 |= bit;
        if (unk_24 & 0x80000000) {
            unk_24 ^= unk_04;
        }
        unk_08++;
    }
}

// 0x02041d50 calls this; the compiler would inline it there
#pragma auto_inline off
void Unk_02041e40::func_02041f34(u32 value, u32 n) {
    func_02041fcc(value & 0xff, n >= 8 ? 8 : n);
    if (n > 8) {
        func_02041fcc((value & 0xff00) >> 8, n >= 16 ? 8 : n - 8);
    }
    if (n > 16) {
        func_02041fcc((value & 0xff0000) >> 16, n >= 24 ? 8 : n - 16);
    }
    if (n > 24) {
        func_02041fcc((value & 0xff000000) >> 24, n - 24);
    }
}
#pragma auto_inline reset

BOOL Unk_02041e40::func_02041e40() {
    if (unk_08 & 7) {
        unk_08 |= 7;
        unk_08++;
    }
    Unk_020f362c* p = data_020f362c;
    u32 bits = unk_08;
    int n = bits >> 3;
    if (unk_1C + (bits >> 3) >= p->vf2()) {
        n = p->vf2() - unk_1C;
    }
    if (n <= 0) {
        unk_20 = 1;
    } else if (p->vf4(unk_1C, unk_00, n) == 0) {
        unk_20 = 1;
    }
    unk_1C += unk_08 >> 3;
    unk_18 -= unk_08 >> 3;
    memset(unk_00, 0, unk_08 >> 3);
    unk_08 = 0;
    return unk_20 == 0;
}

#include <nitro/codereset.h>

int Unk_02042600::func_02041d50() {
    if (func_020d147c(data_020ffdc8) == 1) {
        return 1;
    }
    if (data_020ffd2c->unk_04 != 0) {
        return 0;
    }
    for (u32 i = 0; i < 10; i++) {
        Unk_02042710* p = unk_04[i].unk_00;
        if (p != NULL && p->unk_05 && p->unk_04) {
            Unk_02041e40 w(unk_04[i].unk_04, unk_04[i].unk_08);
            p->vf4(&w);
            w.func_02041f34(w.unk_24, 32);
            w.func_02041e40();
            if (w.unk_20) {
                delete[] w.unk_00;
                return 1;
            }
            p->unk_04 = 0;
            delete[] w.unk_00;
        }
    }
    return 0;
}

BOOL Unk_02042600::func_02041cf0() {
    u32 size = data_020f362c->vf2();
    u8* buf = new u8[size];
    memset(buf, 0, size);
    if (data_020f362c->vf4(0, buf, size) == 0) {
        delete[] buf;
        return TRUE;
    }
    delete[] buf;
    for (u32 i = 0; i < 10; i++) {
        if (unk_04[i].unk_00 != NULL) {
            unk_04[i].unk_00->unk_04 = 1;
        }
    }
    return FALSE;
}

BOOL Unk_02042600::func_02041cc8() {
    u8 b;
    if (data_020f362c->vf3(0, &b, 1) == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02042600::func_02041c78() {
    u32 n = 0;
    if (data_020ffd2c->unk_04 != 0) {
        return FALSE;
    }
    for (u32 i = 0; i < 10; i++) {
        Unk_02042710* p = unk_04[i].unk_00;
        if (p != NULL && p->unk_05 && p->unk_04) {
            n += p->vf5();
        }
    }
    if (n >= 400) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02042600::func_02041c40() {
    if (data_020ffd2c->unk_04 != 0) {
        return FALSE;
    }
    for (u32 i = 0; i < 10; i++) {
        Unk_02042710* p = unk_04[i].unk_00;
        if (p != NULL && p->unk_05 && p->unk_04) {
            return TRUE;
        }
    }
    return FALSE;
}
