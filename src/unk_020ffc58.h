// raceSetup: an object created by Application::start (0x98 bytes); its functions (0x02094c5c, 0x02094c78) are
// elsewhere. environment and timeOfDay are copied from the save tables' TrackInfo (see src/unk_02042600.h).
// EVIDENCE: this header's view of RaceSetup; see src/unk_02093890.cpp. Was Unk_020ffc58.
#ifndef UNK_020FFC58_H
#define UNK_020FFC58_H

#include <nitro/types.h>

struct RaceSetup {
    u8 unk_00[8];
    // EVIDENCE: the size word of RaceSetup::players (the vector at 0x04, src/unk_02093890.cpp): NetworkGame's setup
    //   loop calls raceSetupSetPlayerCar for i below it; Workbench sessions 20261217-142025 f11487 / -143041 f10791..
    //   f11387: raceSetupNextShuffledTrack (Quick Race) 1, 2, .. 5 as raceSetupAddPlayer adds players, raceSetupReset's
    //   players.clear() 0. Was unk_08.
    u32 playersSize;
    u8 unk_0C[4];
    s32 mode;  // See src/unk_02093890.cpp. Was unk_10.
    u8 unk_14[4];
    s32 authorTime;  // See src/unk_02093890.cpp. Was unk_18.
    u8 unk_1C[4];
    s32 environment;  // See src/unk_02093890.cpp. Was unk_20.
    s32 timeOfDay;  // See src/unk_02093890.cpp. Was unk_24.
    s32 difficulty;  // See src/unk_02093890.cpp. Was unk_28.
    s32 trackNumber;  // See src/unk_02093890.cpp. Was unk_2C.
    s32 timeLimit;  // See src/unk_02093890.cpp. Was unk_30.
    s32 tries;  // See src/unk_02093890.cpp. Was unk_34.
    s32 playerCount;  // See src/unk_02093890.cpp. Was unk_38.
    u8 unk_3C[0x98 - 0x3c];

    RaceSetup();
};

// EVIDENCE: see src/unk_02093890.cpp. Was data_020ffc58.
extern "C" RaceSetup* raceSetup;

#endif
