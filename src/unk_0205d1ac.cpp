// 0x0205d1ac..0x0205d438 (.text): one translation unit, Thumb, no data.
//
// The two random number generators of src/unk_0205d1ac.h: a Mersenne Twister (refill, a number in a range,
// seeding, constructor and destructor) and a small one-word generator (next, a number in a range, seeding). The
// startup singleton (src/unk_0203df5c.cpp) holds one of each and seeds them from the tick count. The object's
// functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_0205d1ac.h"

#define UNK_MT_N 624
#define UNK_MT_M 397
#define UNK_MT_MIXBITS(u, v) (((u) & 0x80000000) | ((v) & 0x7fffffff))
#define UNK_MT_TWIST(u, v) ((UNK_MT_MIXBITS(u, v) >> 1) ^ ((v) & 1 ? 0x9908b0df : 0))

Unk_0205d3d4::Unk_0205d3d4(u32 seed) : unk_00(1), unk_04(0), unk_08(0), unk_0C(0), unk_10(0x27a39eff) {
    unk_0C = new u32[UNK_MT_N];
    func_0205d388(seed);
}

Unk_0205d3d4::~Unk_0205d3d4() {
    delete[] unk_0C;
}

void Unk_0205d3d4::func_0205d388(u32 seed) {
    unk_0C[0] = seed;
    for (int j = 1; j < UNK_MT_N; j++) {
        unk_0C[j] = 1812433253 * (unk_0C[j - 1] ^ (unk_0C[j - 1] >> 30)) + j;
    }
    unk_00 = 1;
    unk_04 = 1;
}

u32 Unk_0205d3d4::func_0205d33c(u32 lo, u32 hi) {
    if (--unk_00 == 0) {
        func_0205d1ac();
    }
    u32 y = *unk_08++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return lo + y % (hi - lo + 1);
}

void Unk_0205d338::func_0205d338(u32 seed) {
    unk_00 = seed;
}

// REVISIT: FX_MulInline gives the ROM's inline 64-bit product; the game's other FX_Mul calls go to FX_MulFunc
// (SDK_FX_DYNAMIC_TABLE builds), so the original probably wrote its own product or macro here.
s32 Unk_0205d338::func_0205d2dc(s32 lo, s32 hi) {
    return lo + FX_MulInline(func_0205d2ac() & 0xfff, hi - lo);
}

s32 Unk_0205d338::func_0205d2ac() {
    unk_00 *= 39;
    unk_00 += 0x27a39e8f;
    s32 hi = (unk_00 >> 19) & 0x1fff;
    unk_00 <<= 13;
    unk_00 |= hi;
    return unk_00;
}

void Unk_0205d3d4::func_0205d1ac() {
    u32* p = unk_0C;
    int j;
    if (unk_04 == 0) {
        func_0205d388(5489);
    }
    unk_00 = UNK_MT_N;
    unk_08 = unk_0C;
    for (j = UNK_MT_N - UNK_MT_M + 1; --j; p++) {
        *p = p[UNK_MT_M] ^ UNK_MT_TWIST(p[0], p[1]);
    }
    for (j = UNK_MT_M; --j; p++) {
        *p = p[UNK_MT_M - UNK_MT_N] ^ UNK_MT_TWIST(p[0], p[1]);
    }
    *p = p[UNK_MT_M - UNK_MT_N] ^ UNK_MT_TWIST(p[0], unk_0C[0]);
}
