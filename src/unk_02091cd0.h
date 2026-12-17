#ifndef UNK_02091CD0_H
#define UNK_02091CD0_H

// The Rumble Pak interface (its object, 0x02091b64..0x02091d48, is the draft docs/drafts/unk_02091b64.cpp.txt):
// only what other units use. The base keeps the instance in rumblePak.
// EVIDENCE for the names: see src/unk_02091b64.cpp (NitroSDK VIB calls). Were Unk_02091d34 (RumblePakHolder),
//   Unk_02091cd0 (RumblePakBase), Unk_02091cd0_Pulses (RumblePulses), Unk_02091cd0_get (getRumblePak),
//   data_020ffc50 (rumblePak); slots startRumble/stopRumble/isInserted were vf2/vf3/vf4.
#include <nitro/types.h>

struct RumblePakHolder;

extern "C" RumblePakHolder* rumblePak;

struct RumblePakHolder {
    virtual ~RumblePakHolder();
};

// A rumble: pulses of on and off times, how many times to repeat them (0: no end) and a rest after them.
struct RumblePulses {
    u32 unk_00;  // how many pulses
    struct {
        u32 unk_00;  // on
        u32 unk_04;  // off
    } unk_04[6];
    u32 unk_34;  // repeat
    u32 unk_38;  // rest
};

struct RumblePakBase : RumblePakHolder {
    virtual void startRumble(const RumblePulses* p) = 0;  // starts a rumble
    virtual void stopRumble() = 0;                               // stops it
    virtual u8 isInserted() = 0;                                 // a Rumble Pak is in
};

// REVISIT: rumblePak is declared as the base (the base's constructor stores it); the calls go through the
// interface, so this casts. The original's declared type is not known.
static inline RumblePakBase* getRumblePak() { return static_cast<RumblePakBase*>(rumblePak); }

#endif
