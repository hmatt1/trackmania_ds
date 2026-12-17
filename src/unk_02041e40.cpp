// 0x02041e40..0x02042750 (.text), 0x020dd2e0..0x020dd310 (.data), 0x020f361c..0x020f362c (.bss, data_020f361c,
// data_020f3620): one translation unit, Thumb with ARM regions.
//
// The save tables' constructor and load (src/unk_02042600.h), with the writer's and the reader's functions. The
// object's functions come in the reverse of their order here; the destructors of Unk_02042710 and Unk_02042720 are
// copies of inline functions their vtables need. src/unk_02041c40.cpp, which calls this file's writer functions, is
// a file of its own: the compiler would inline 0x02041f34 into 0x02041d50 if they were in one.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"

// The save tables, made by Unk_020f35e0::vf0 (src/unk_0203df5c.cpp).
Unk_02042600* data_020f361c;

// The buffer func_020aff40 (src/unk_020af860.cpp) reads a save text into through Unk_0204228c (10 characters and the
// terminator; the next object's .bss starts 4-aligned at 0x020f362c).
// REVISIT: owner picked, not shown: the only unit the link order allows between data_020f361c and 0x020f362c, and
// Unk_0204228c is this file's reader class. The size sort puts it after data_020f361c (4 bytes, then 11).
extern "C" {
char data_020f3620[11];
}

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
// REVISIT: the body is a guess. The link removed the original's, so only the copies it makes the compiler emit
// are checked; any body that asks for the same copies matches.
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
    return data_020ffdc8->func_020d1af4();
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
