// 0x0205d1ac..0x0205d438 (.text): one translation unit, Thumb, no data.
//
// The two random number generators of src/core/random_generators.h: a Mersenne Twister (refill, a number in a range,
// seeding, constructor and destructor) and a small one-word generator (next, a number in a range, seeding). The
// startup singleton (src/core/application.cpp) holds one of each and seeds them from the tick count. The object's
// functions come in the reverse of their order here.
// Names: see src/core/random_generators.h's EVIDENCE comments.
#include <nitro.h>

#include "random_generators.h"

#define UNK_MT_N 624
#define UNK_MT_M 397
#define UNK_MT_MIXBITS(u, v) (((u) & 0x80000000) | ((v) & 0x7fffffff))
#define UNK_MT_TWIST(u, v) ((UNK_MT_MIXBITS(u, v) >> 1) ^ ((v) & 1 ? 0x9908b0df : 0))

MersenneTwister::MersenneTwister(u32 seed) : wordsLeft(1), seeded(0), nextWord(0), words(0), unk_10(0x27a39eff) {
    words = new u32[UNK_MT_N];
    setSeed(seed);
}

MersenneTwister::~MersenneTwister() {
    delete[] words;
}

void MersenneTwister::setSeed(u32 seed) {
    words[0] = seed;
    for (int j = 1; j < UNK_MT_N; j++) {
        words[j] = 1812433253 * (words[j - 1] ^ (words[j - 1] >> 30)) + j;
    }
    wordsLeft = 1;
    seeded = 1;
}

u32 MersenneTwister::nextInRange(u32 lo, u32 hi) {
    if (--wordsLeft == 0) {
        refill();
    }
    u32 y = *nextWord++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return lo + y % (hi - lo + 1);
}

void SmallRandom::setSeed(u32 seed) {
    state = seed;
}

// REVISIT: FX_MulInline gives the ROM's inline 64-bit product; the game's other FX_Mul calls go to FX_MulFunc
// (SDK_FX_DYNAMIC_TABLE builds), so the original probably wrote its own product or macro here.
s32 SmallRandom::nextInRange(s32 lo, s32 hi) {
    return lo + FX_MulInline(next() & 0xfff, hi - lo);
}

s32 SmallRandom::next() {
    state *= 39;
    state += 0x27a39e8f;
    s32 hi = (state >> 19) & 0x1fff;
    state <<= 13;
    state |= hi;
    return state;
}

void MersenneTwister::refill() {
    u32* words_ = words;
    int j;
    if (seeded == 0) {
        setSeed(5489);
    }
    wordsLeft = UNK_MT_N;
    nextWord = words;
    for (j = UNK_MT_N - UNK_MT_M + 1; --j; words_++) {
        *words_ = words_[UNK_MT_M] ^ UNK_MT_TWIST(words_[0], words_[1]);
    }
    for (j = UNK_MT_M; --j; words_++) {
        *words_ = words_[UNK_MT_M - UNK_MT_N] ^ UNK_MT_TWIST(words_[0], words_[1]);
    }
    *words_ = words_[UNK_MT_M - UNK_MT_N] ^ UNK_MT_TWIST(words_[0], words[0]);
}
