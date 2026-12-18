// raceHud: overlay 2's race HUD (src/unk_ov002_0211a91c.cpp has the whole class). Only the members the main program
// uses are known: unk_03C (the HudMessages, passed to showMessage with a text) and unk_128 (the race clock, a HudTimer, passed to
// overlay 2's hudTimerStart, hudTimerSetCountUp and hudTimerReset).
#ifndef UNK_OV002_0212E5C0_H
#define UNK_OV002_0212E5C0_H

#include <nitro/types.h>

// 0x710 bytes; its constructor, load, unload and destructor are overlay 2's (src/unk_02091efc.cpp creates it).
// EVIDENCE: see src/unk_ov002_0211a91c.cpp. Was Unk_0212e5c0.
struct RaceHud {
    virtual void load();
    virtual void unload();
    virtual ~RaceHud();
    u8 unk_004[0x38];
    u8 unk_03C[0x128 - 0x3c];
    u8 unk_128[0x28];
    s32 raceTime;  // EVIDENCE: the race clock's time (raceClock.time); the race states, the players' finish times and
                   //   the result screens read it. Was unk_150.
    u8 unk_154[0xd];
    u8 clockRunning;  // EVIDENCE: the race clock's running flag (HudTimer::running; hudTimerStart sets it). Was unk_161.
    u8 unk_162[0x264 - 0x162];
    // An RetriesPanel (src/unk_020b7f00.h), 0x30 bytes. REVISIT: kept as bytes: including that header here (it
    // needs src/unk_0208a960.h) changed the code of src/unk_020052cc.cpp, which includes this one in ARM mode.
    u8 unk_264[0x6f0 - 0x264];
    u8 topShown;     // read by overlay 2's pause screen (src/unk_ov002_020ffe00.cpp). See src/unk_ov002_0211a91c.cpp.
                     //   Was unk_6F0.
    u8 bottomShown;  // See src/unk_ov002_0211a91c.cpp. Was unk_6F1.
    u8 unk_6F2[0x710 - 0x6f2];

    RaceHud();
};

extern "C" RaceHud* raceHud;

#endif
