#ifndef UNK_02091CD0_H
#define UNK_02091CD0_H

// The Rumble Pak interface (its object, 0x02091b64..0x02091d48, is the draft docs/drafts/unk_02091b64.cpp.txt):
// only what other units use. The base keeps the instance in rumblePak.
// EVIDENCE for the names: see src/core/rumble_pak.cpp (NitroSDK VIB calls). Were Unk_02091d34 (RumblePakHolder),
//   Unk_02091cd0 (RumblePakBase), Unk_02091cd0_Pulses (RumblePulses), Unk_02091cd0_get (getRumblePak),
//   data_020ffc50 (rumblePak); slots startRumble/stopRumble/isInserted were vf2/vf3/vf4.
#include <nitro/types.h>

struct RumblePakHolder;

extern "C" RumblePakHolder* rumblePak;

// The Rumble Pak object (src/core/rumble_pak.cpp's RumblePak) NitroMain makes (src/core/nitro_main.cpp).
struct RumblePak;
extern "C" RumblePak* rumblePakInstance;

struct RumblePakHolder {
    virtual ~RumblePakHolder();
};

// A rumble: pulses of on and off times, how many times to repeat them (0: no end) and a rest after them.
struct RumblePulses {
    u32 pulseNum;  // EVIDENCE: VIBPulseState pulse_num (startRumble). Was unk_00.
    struct {
        u32 onTime;  // EVIDENCE: on_time * 100 (startRumble). Was unk_00.
        u32 offTime;  // EVIDENCE: off_time * 100. Was unk_04.
    } pulses[6];  // EVIDENCE: each pulse's on and off time (startRumble). Was unk_04.
    u32 repeatNum;  // EVIDENCE: VIBPulseState repeat_num (0: no end). Was unk_34.
    u32 restTime;  // EVIDENCE: rest_time * 100. Was unk_38.
};

struct RumblePakBase : RumblePakHolder {
    virtual void startRumble(const RumblePulses* pulses) = 0;  // starts a rumble
    virtual void stopRumble() = 0;                               // stops it
    virtual u8 isInserted() = 0;                                 // a Rumble Pak is in
};

// REVISIT: rumblePak is declared as the base (the base's constructor stores it); the calls go through the
// interface, so this casts. The original's declared type is not known.
static inline RumblePakBase* getRumblePak() { return static_cast<RumblePakBase*>(rumblePak); }

#endif
