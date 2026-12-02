// The two random number generators of src/unk_0205d1ac.cpp (0x0205d1ac..0x0205d438).
//
// Unk_0205d3d4 is a Mersenne Twister (MT19937, the reference code's "faster" variant with a count of words left
// and a pointer to the next one: the constants 0x6c078965, 0x9908b0df, 624 and 397, the default seed 5489).
// Unk_0205d338 is a smaller generator: a multiply by 39, an add and a 13-bit rotation of one word.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#ifndef UNK_0205D1AC_H
#define UNK_0205D1AC_H

#include <nitro/types.h>

struct Unk_0205d3d4 {
    s32 unk_00;   // words left before the next refill
    s32 unk_04;   // seeded
    u32* unk_08;  // the next word
    u32* unk_0C;  // the 624 words
    u32 unk_10;

    Unk_0205d3d4(u32 seed);
    ~Unk_0205d3d4();
    void func_0205d388(u32 seed);
    u32 func_0205d33c(u32 lo, u32 hi);
    void func_0205d1ac();
};

struct Unk_0205d338 {
    s32 unk_00;

    void func_0205d338(u32 seed);
    s32 func_0205d2dc(s32 lo, s32 hi);
    s32 func_0205d2ac();
};

#endif
