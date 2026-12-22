// raceHud: overlay 2's race HUD (src/overlay2/ov002_race_hud.cpp has the whole class). Only the members the main program
// uses are known: unk_03C (the HudMessages, passed to showMessage with a text) and unk_128 (the race clock, a HudTimer, passed to
// overlay 2's hudTimerStart, hudTimerSetCountUp and hudTimerReset).
#ifndef UNK_OV002_0212E5C0_H
#define UNK_OV002_0212E5C0_H

#include <nitro/types.h>

#include "hud/retries_panel.h"

// 0x710 bytes; its constructor, load, unload and destructor are overlay 2's (src/core/in_game_mode.cpp creates it).
// EVIDENCE: see src/overlay2/ov002_race_hud.cpp. Was Unk_0212e5c0.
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
    // EVIDENCE: the "Retries" texts (src/hud/retries_panel.h; src/overlay2/ov002_race_hud.cpp). Was unk_264. The
    //   header is light (no src/menus/ui_nodes.h, which changed src/race/race_state.cpp's code).
    RetriesPanel retriesPanel;
    u8 unk_294[0x6f0 - 0x294];
    u8 topShown;     // read by overlay 2's pause screen (src/overlay2/ov002_pause_screen.cpp). See src/overlay2/ov002_race_hud.cpp.
                     //   Was unk_6F0.
    u8 bottomShown;  // See src/overlay2/ov002_race_hud.cpp. Was unk_6F1.
    u8 unk_6F2[0x710 - 0x6f2];

    RaceHud();
};

#include "ov002_race_hud_decls.h"

#endif
