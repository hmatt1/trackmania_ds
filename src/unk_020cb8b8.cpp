// 0x020cb8b8..0x020cc8d8 (.text), 0x020e47ac..0x020e47cc (.data): one translation unit, Thumb except vf5 and the
// copies of the byte reader and writer (src/unk_02042600.h).
//
// Unk_020cc8b0, the third of the save tables' objects (src/unk_02042600.h; Unk_02042600's constructor makes three):
// counters and best values by track and mode. vf2 clears them, vf3 reads them, vf4 writes them, vf5 gives 0x84; the
// setters mark the object changed (unk_04). The functions come in the reverse of their order here, after the copies
// of the destructor the vtable needs.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042600.h"

struct Unk_020ffd2c;
extern "C" BOOL func_020bc484(Unk_020ffd2c* p, int n);
// REVISIT: C linkage only until the object at 0x020d0da0 (ARM) is linked and gives it its C++ name.
extern "C" void func_020d199c(Unk_02042720* p, s32 a, Unk_02093828* out);

// The mapping of a mode to 0..4 every function taking a mode starts with.
static inline int modeIndex(int mode) {
    if (mode == 1) {
        return 0;
    } else if (mode == 3) {
        return 0;
    } else if (mode == 7) {
        return 1;
    } else if (mode == 8) {
        return 2;
    } else if (mode == 2) {
        return 4;
    } else if (mode == 9) {
        return 3;
    }
    return 0;
}

// The index into the 90-entry tables.
static inline u32 index90(int a, int b, int c) {
    u32 n = b * 15 + a * 5 + c;
    if (n >= 90) {
        n = 0;
    }
    return n;
}

Unk_020cc8b0::Unk_020cc8b0() {
    vf2();
}

void Unk_020cc8b0::vf2() {
    unk_58 = 0;
    unk_48 = 0;
    unk_4C = 0;
    unk_50 = 0;
    unk_54 = 0;
    memset(unk_5C, 0, sizeof(unk_5C));
    for (int i = 0; i < 5; i++) {
        unk_08[i] = 0;
        unk_28[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        unk_1C[i] = 0;
        unk_3C[i] = 0;
    }
    memset(unk_8C, 0, sizeof(unk_8C));
    memset(unk_1F4, 0xff, sizeof(unk_1F4));
    memset(unk_204, 0, sizeof(unk_204));
    memset(unk_240, 0, sizeof(unk_240));
    memset(unk_29A, 0, sizeof(unk_29A));
    memset(unk_2A9, 0, sizeof(unk_2A9));
    memset(unk_2B8, 0, sizeof(unk_2B8));
    memset(unk_36C, 0, sizeof(unk_36C));
    memset(unk_38A, 0, sizeof(unk_38A));
    memset(unk_3A8, 0, sizeof(unk_3A8));
    unk_45C = 0;
    memset(unk_460, 0, sizeof(unk_460));
    unk_46C = 0;
    unk_470 = 0;
}

// Unk_0204228c's and Unk_02041e40's n bytes, 8 bits each: ARM code between vf2, vf3 and vf4 (the object at
// 0x020d0da0 calls them too).
// REVISIT: auto_inline off only so vf3 and vf4 call them, as the ROM does; how the original kept them out is not known.
#include <nitro/code32.h>
#pragma auto_inline off
void Unk_0204228c::func_020cc728(u32 n, void* p) {
    u8* q = (u8*)p;
    for (u32 i = 0; i < n; i++) {
        q[i] = func_0204228c(8);
    }
}
#pragma auto_inline reset
#include <nitro/codereset.h>

void Unk_020cc8b0::vf3(Unk_0204228c* r) {
    unk_58 = r->func_0204228c(20);
    unk_48 = r->func_0204228c(20);
    unk_4C = r->func_0204228c(20);
    unk_50 = r->func_0204228c(20);
    unk_54 = r->func_0204228c(20);
    for (int i = 0; i < 3; i++) {
        unk_5C[i][2] = r->func_0204228c(10);
        unk_5C[i][1] = r->func_0204228c(10);
        unk_5C[i][0] = r->func_0204228c(10);
        unk_5C[i][3] = r->func_0204228c(10);
    }
    unk_45C = r->func_0204228c(1) ? 1 : 0;
    r->func_020cc728(sizeof(unk_08), unk_08);
    for (int i = 0; i < 5; i++) {
        unk_28[i] = r->func_0204228c(10);
    }
    for (int i = 0; i < 3; i++) {
        unk_1C[i] = r->func_0204228c(10);
        unk_3C[i] = r->func_0204228c(10);
    }
    for (int i = 0; i < 90; i++) {
        unk_8C[i] = r->func_0204228c(32);
        unk_240[i] = r->func_0204228c(4);
        unk_2B8[i] = r->func_0204228c(11);
        unk_3A8[i] = r->func_0204228c(11);
    }
    for (int i = 0; i < 15; i++) {
        unk_1F4[i] = r->func_0204228c(8);
        unk_29A[i] = r->func_0204228c(4);
        unk_36C[i] = r->func_0204228c(11);
    }
    for (int i = 0; i < 15; i++) {
        unk_204[i] = r->func_0204228c(32);
        unk_2A9[i] = r->func_0204228c(4);
        unk_38A[i] = r->func_0204228c(11);
    }
    for (int i = 0; i < 3; i++) {
        unk_460[i] = r->func_0204228c(20);
    }
    unk_46C = r->func_0204228c(20);
    unk_470 = r->func_0204228c(20);
}

#include <nitro/code32.h>
#pragma auto_inline off
void Unk_02041e40::func_020cc4f4(const void* p, u32 n) {
    const u8* q = (const u8*)p;
    for (u32 i = 0; i < n; i++) {
        func_02041fcc(q[i], 8);
    }
}
#pragma auto_inline reset
#include <nitro/codereset.h>

void Unk_020cc8b0::vf4(Unk_02041e40* w) {
    w->func_02041f34(unk_58, 20);
    w->func_02041f34(unk_48, 20);
    w->func_02041f34(unk_4C, 20);
    w->func_02041f34(unk_50, 20);
    w->func_02041f34(unk_54, 20);
    for (int i = 0; i < 3; i++) {
        w->func_02041f34(unk_5C[i][2], 10);
        w->func_02041f34(unk_5C[i][1], 10);
        w->func_02041f34(unk_5C[i][0], 10);
        w->func_02041f34(unk_5C[i][3], 10);
    }
    w->func_02041fcc(unk_45C, 1);
    w->func_020cc4f4(unk_08, sizeof(unk_08));
    for (int i = 0; i < 5; i++) {
        w->func_02041f34(unk_28[i], 10);
    }
    for (int i = 0; i < 3; i++) {
        w->func_02041f34(unk_1C[i], 10);
        w->func_02041f34(unk_3C[i], 10);
    }
    for (int i = 0; i < 90; i++) {
        w->func_02041f34(unk_8C[i], 32);
        w->func_02041fcc(unk_240[i], 4);
        w->func_02041f34(unk_2B8[i], 11);
        w->func_02041f34(unk_3A8[i], 11);
    }
    for (int i = 0; i < 15; i++) {
        w->func_02041fcc(unk_1F4[i], 8);
        w->func_02041fcc(unk_29A[i], 4);
        w->func_02041f34(unk_36C[i], 11);
    }
    for (int i = 0; i < 15; i++) {
        w->func_02041f34(unk_204[i], 32);
        w->func_02041fcc(unk_2A9[i], 4);
        w->func_02041f34(unk_38A[i], 11);
    }
    for (int i = 0; i < 3; i++) {
        w->func_02041f34(unk_460[i], 20);
    }
    w->func_02041f34(unk_46C, 20);
    w->func_02041f34(unk_470, 20);
}

u32 Unk_020cc8b0::func_020cc2a4(u32 kind) {
    if (func_020bc484(data_020ffd2c, 4)) {
        return 99999;
    }
    switch (kind) {
    case 0:
        return unk_48;
    case 1:
        return unk_50;
    case 2:
        return unk_4C;
    case 4:
        return unk_54;
    case 3:
        return unk_58;
    }
    return unk_58;
}

u32 Unk_020cc8b0::func_020cc200(u32 v, u32 kind) {
    unk_58 += v;
    if (unk_58 > 0xfffff) {
        unk_58 = 0xfffff;
    }
    unk_04 = 1;
    switch (kind) {
    case 1:
    case 3:
        unk_48 += v;
        if (unk_48 > 0xfffff) {
            unk_48 = 0xfffff;
        }
        break;
    case 8:
        unk_4C += v;
        if (unk_4C > 0xfffff) {
            unk_4C = 0xfffff;
        }
        break;
    case 7:
        unk_50 += v;
        if (unk_50 > 0xfffff) {
            unk_50 = 0xfffff;
        }
        break;
    case 2:
        unk_54 += v;
        if (unk_54 > 0xfffff) {
            unk_54 = 0xfffff;
        }
        break;
    }
    if (func_020bc484(data_020ffd2c, 4)) {
        unk_58 = 99999;
    }
    return unk_58;
}

u32 Unk_020cc8b0::func_020cc1c0(u32 v) {
    if (!func_020bc484(data_020ffd2c, 4)) {
        unk_58 = (v <= unk_58) ? unk_58 - v : 0;
    } else {
        return 99999;
    }
    unk_04 = 1;
    return unk_58;
}

u32 Unk_020cc8b0::func_020cc164(u32 a, int mode) {
    int m = modeIndex(mode);
    if (m == 4 || m == 5) {
        m = 3;
    }
    if (m == 3) {
        u32 s = unk_5C[0][a];
        s += unk_5C[1][a];
        s += unk_5C[2][a];
        return s;
    }
    return unk_5C[m][a];
}

u32 Unk_020cc8b0::func_020cc070(u32 a, int mode, u32 b, u32 c, u8 d) {
    if (mode == 2) {
        return 0;
    }
    u32 m = modeIndex(mode);
    u32* p = &unk_5C[m][a];
    (*p)++;
    if (*p > 0x7ff) {
        *p = 0x7ff;
    }
    u8 flag = 8;
    if (a == 0) {
        flag = 2;
    } else if (a == 1) {
        flag = 4;
    } else if (a == 3) {
        flag = 1;
    }
    switch (m) {
    case 0:
        unk_240[index90(b, c, d)] |= flag;
        break;
    case 1: {
        u32 n = d + c * 3;
        unk_2A9[n] |= flag;
        break;
    }
    case 2: {
        u32 n = d + c * 3;
        unk_29A[n] |= flag;
        break;
    }
    }
    unk_04 = 1;
    return *p;
}

u8 Unk_020cc8b0::func_020cbfa8(int mode, u32 a, u32 b, u8 c) {
    if (mode == 2) {
        return 0;
    }
    int m = modeIndex(mode);
    if (m == 5 || m == 3) {
        m = 0;
    }
    switch (m) {
    case 0:
        return unk_240[index90(a, b, c)];
    case 1:
        u32 n = c + b * 3;
        return unk_2A9[n];
    case 2: {
        u32 n2 = c + b * 3;
        return unk_29A[n2];
    }
    }
    return 0;
}

s32 Unk_020cc8b0::func_020cbf78(u32 a, u32 b, u8 c) {
    if (b != 6) {
        return unk_8C[index90(a, b, c)];
    }
    return 0;
}

BOOL Unk_020cc8b0::func_020cbf18(u32 a, u32 b, u32 c, s32 v) {
    if (b != 6) {
        u32 n = index90(a, b, c);
        unk_2B8[n]++;
        if (unk_2B8[n] > 0xfff) {
            unk_2B8[n] = 0xfff;
        }
        if (unk_8C[n] > v || unk_8C[n] == 0) {
            unk_8C[n] = v;
            unk_04 = 1;
            return TRUE;
        }
    }
    return FALSE;
}

u8 Unk_020cc8b0::func_020cbed0(int mode, u32 a, u32 b) {
    if (a != 6) {
        u32 n = a * 3 + b;
        if (mode == 8) {
            return unk_1F4[n];
        }
        return 99;
    }
    Unk_02093828 r;
    func_020d199c(data_020ffdc8, b, &r);
    return r.unk_02;
}

BOOL Unk_020cc8b0::func_020cbe6c(int mode, u32 a, u32 b, u8 v) {
    if (mode == 8 && a != 6) {
        if (b > 2) {
            b = 0;
        }
        u32 n = a * 3 + b;
        unk_36C[n]++;
        if (unk_36C[n] > 0xfff) {
            unk_36C[n] = 0xfff;
        }
        if (unk_1F4[n] > v) {
            unk_1F4[n] = v;
            unk_04 = 1;
            return TRUE;
        }
    }
    return FALSE;
}

s32 Unk_020cc8b0::func_020cbe50(u32 a, u32 b) {
    if (b > 2) {
        b = 0;
    }
    return unk_204[a * 3 + b];
}

BOOL Unk_020cc8b0::func_020cbdf4(u32 a, u32 b, s32 v) {
    if (b > 2) {
        b = 0;
    }
    u32 n = a * 3 + b;
    unk_38A[n]++;
    if (unk_38A[n] > 0xfff) {
        unk_38A[n] = 0xfff;
    }
    if (unk_204[n] > v || unk_204[n] == 0) {
        unk_204[n] = v;
        unk_04 = 1;
        return TRUE;
    }
    return FALSE;
}

void Unk_020cc8b0::func_020cbd98(int mode, s32 v) {
    int m = modeIndex(mode);
    if (m < 5) {
        if (unk_08[m] < 0x0fffffff) {
            unk_08[m] += v;
            unk_04 = 1;
        }
    }
}

void Unk_020cc8b0::func_020cbd44(int mode) {
    u32 m = modeIndex(mode);
    if (m < 3) {
        if (unk_1C[m] < 0x7fe) {
            unk_1C[m]++;
            unk_04 = 1;
        }
    }
}

void Unk_020cc8b0::func_020cbcf0(int mode) {
    u32 m = modeIndex(mode);
    if (m < 5) {
        if (unk_28[m] < 0x7fe) {
            unk_28[m]++;
            unk_04 = 1;
        }
    }
}

void Unk_020cc8b0::func_020cbc9c(int mode) {
    u32 m = modeIndex(mode);
    if (m < 3) {
        if (unk_3C[m] < 0x7fe) {
            unk_3C[m]++;
            unk_04 = 1;
        }
    }
}

BOOL Unk_020cc8b0::func_020cbc14() {
    u32 sum[3];
    sum[0] = 0;
    sum[1] = 0;
    sum[2] = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            for (u8 k = 0; k < 5; k++) {
                sum[i] += unk_2B8[index90(i, j, k)];
            }
        }
    }
    if (sum[0] != 0 && sum[1] != 0 && sum[2] != 0) {
        return TRUE;
    }
    return FALSE;
}

u32 Unk_020cc8b0::func_020cbb68() {
    u32 sum[3];
    sum[0] = 0;
    sum[1] = 0;
    sum[2] = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            for (u8 k = 0; k < 5; k++) {
                sum[i] += unk_2B8[index90(i, j, k)];
            }
        }
    }
    if (sum[0] == 0 && sum[1] == 0 && sum[2] == 0) {
        return 3;
    }
    if (sum[0] >= sum[1] && sum[0] >= sum[2]) {
        return 0;
    }
    if (sum[1] >= sum[0] && sum[1] >= sum[2]) {
        return 1;
    }
    return 2;
}

BOOL Unk_020cc8b0::func_020cba44(u32 kind, u32* p3, u32* p4, u8* p5) {
    u8 best = 0;
    u16 max = 0;
    switch (kind) {
    case 0:
        for (u8 i = 0; i < 90; i++) {
            if (unk_2B8[i] > max) {
                max = unk_2B8[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        func_020cb8f0(kind, best, p3, p4, p5);
        return TRUE;
    case 2:
        for (u8 i = 0; i < 15; i++) {
            if (unk_36C[i] > max) {
                max = unk_36C[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        func_020cb8f0(kind, best, p3, p4, p5);
        return TRUE;
    case 1:
        for (u8 i = 0; i < 15; i++) {
            if (unk_38A[i] > max) {
                max = unk_38A[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        func_020cb8f0(kind, best, p3, p4, p5);
        return TRUE;
    case 4:
        for (u8 i = 0; i < 90; i++) {
            if (unk_3A8[i] > max) {
                max = unk_3A8[i];
                best = i;
            }
        }
        if (max == 0) {
            return FALSE;
        }
        func_020cb8f0(kind, best, p3, p4, p5);
        return TRUE;
    }
    return FALSE;
}

void Unk_020cc8b0::func_020cba28(u32 i) {
    if (i < 3) {
        unk_460[i]++;
        unk_04 = 1;
    }
}

u32 Unk_020cc8b0::func_020cb9d4() {
    if (unk_460[0] == 0 && unk_460[1] == 0 && unk_460[2] == 0) {
        return 0xffff;
    }
    if (unk_460[0] > unk_460[1] && unk_460[0] > unk_460[2]) {
        return 0;
    }
    if (unk_460[1] > unk_460[0] && unk_460[1] > unk_460[2]) {
        return 1;
    }
    return 2;
}

void Unk_020cc8b0::func_020cb9c0() {
    unk_46C++;
    unk_04 = 1;
}

void Unk_020cc8b0::func_020cb9ac() {
    unk_470++;
    unk_04 = 1;
}

void Unk_020cc8b0::func_020cb994() {
    if (unk_45C == 0) {
        unk_45C = 1;
        unk_04 = 1;
    }
}

void Unk_020cc8b0::func_020cb8f0(u32 kind, u32 n, u32* p3, u32* p4, u8* p5) {
    switch (kind) {
    case 0:
    case 4:
        if (n >= 90) {
            n = 0;
        }
        *p4 = n / 15;
        n %= 15;
        *p3 = n / 5;
        *p5 = n % 5;
        return;
    case 2:
        if (n >= 15) {
            n = 0;
        }
        *p4 = n / 3;
        *p5 = n % 3;
        return;
    case 1:
        if (n >= 15) {
            n = 0;
        }
        *p4 = n / 3;
        *p5 = n % 3;
        return;
    }
    *p3 = 0;
    *p4 = 0;
    *p5 = 0;
}

#include <nitro/code32.h>

u32 Unk_020cc8b0::vf5() {
    return 0x84;
}

#include <nitro/codereset.h>
