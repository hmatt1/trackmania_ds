// The two random number generators of src/core/random_generators.cpp (0x0205d1ac..0x0205d438).
//
// MersenneTwister is a Mersenne Twister (MT19937, the reference code's "faster" variant with a count of words left
// and a pointer to the next one: the constants 0x6c078965, 0x9908b0df, 624 and 397, the default seed 5489).
// SmallRandom is a smaller generator: a multiply by 39, an add and a 13-bit rotation of one word.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#ifndef UNK_0205D1AC_H
#define UNK_0205D1AC_H

#include <nitro/types.h>

// EVIDENCE: MT19937: the 624 words seeded with 1812433253 (0x6c078965), the twist with 0x9908b0df and 397, the
//   tempering masks 0x9d2c5680 / 0xefc60000, the default seed 5489 (src/core/random_generators.cpp). Was Unk_0205d3d4.
struct MersenneTwister {
    s32 wordsLeft;    // EVIDENCE: counted down by nextInRange; at 0 refill runs (reference "left"). Was unk_00.
    s32 seeded;       // EVIDENCE: set by setSeed; refill seeds with 5489 when clear (reference "initf"). Was unk_04.
    u32* nextWord;    // EVIDENCE: the next word nextInRange tempers; refill points it at words. Was unk_08.
    u32* words;       // EVIDENCE: the 624 words (new u32[624] in the constructor). Was unk_0C.
    u32 unk_10;

    MersenneTwister(u32 seed);
    ~MersenneTwister();
    // EVIDENCE: words[0] = seed, words[j] = 1812433253 * (w ^ w >> 30) + j (MT19937 init_genrand). Was func_0205d388.
    void setSeed(u32 seed);
    // EVIDENCE: the next tempered word as lo + y % (hi - lo + 1). Was func_0205d33c.
    u32 nextInRange(u32 lo, u32 hi);
    // EVIDENCE: makes the 624 words again (MT19937's twist, next_state). Was func_0205d1ac.
    void refill();
};

// EVIDENCE: a one-word random generator (state * 39 + 0x27a39e8f, rotated by 13); Application::random, the
//   game's random choices. Was Unk_0205d338.
struct SmallRandom {
    s32 state;  // EVIDENCE: the one word setSeed sets and next steps. Was unk_00.

    // EVIDENCE: state = seed. Was func_0205d338.
    void setSeed(u32 seed);
    // EVIDENCE: lo + (next() & 0xfff) * (hi - lo) / 4096. Was func_0205d2dc.
    s32 nextInRange(s32 lo, s32 hi);
    // EVIDENCE: steps state and returns it. Was func_0205d2ac.
    s32 next();
};

#endif
