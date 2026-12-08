#ifndef UNK_02091CD0_H
#define UNK_02091CD0_H

// The Rumble Pak interface (its object, 0x02091b64..0x02091d48, is the draft docs/drafts/unk_02091b64.cpp.txt):
// only what other units use. The base keeps the instance in data_020ffc50.
#include <nitro/types.h>

struct Unk_02091d34;

extern "C" Unk_02091d34* data_020ffc50;

struct Unk_02091d34 {
    virtual ~Unk_02091d34();
};

// A rumble: pulses of on and off times, how many times to repeat them (0: no end) and a rest after them.
struct Unk_02091cd0_Pulses {
    u32 unk_00;  // how many pulses
    struct {
        u32 unk_00;  // on
        u32 unk_04;  // off
    } unk_04[6];
    u32 unk_34;  // repeat
    u32 unk_38;  // rest
};

struct Unk_02091cd0 : Unk_02091d34 {
    virtual void vf2(const Unk_02091cd0_Pulses* p) = 0;  // starts a rumble
    virtual void vf3() = 0;                               // stops it
    virtual u8 vf4() = 0;                                 // a Rumble Pak is in
};

// REVISIT: data_020ffc50 is declared as the base (the base's constructor stores it); the calls go through the
// interface, so this casts. The original's declared type is not known.
static inline Unk_02091cd0* Unk_02091cd0_get() { return static_cast<Unk_02091cd0*>(data_020ffc50); }

#endif
