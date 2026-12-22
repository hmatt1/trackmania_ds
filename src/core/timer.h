// Timer: a time in fx32 seconds counted up or down by frames. src/core/startup_globals.cpp has advanceFrames;
// HudTimer (src/overlay2/ov002_hud_timer.h) and SplashScreen (src/overlay3/splash_screens.cpp) hold one.
#ifndef TIMER_H
#define TIMER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

// EVIDENCE: a time in fx32 seconds counted up or down by frames (advanceFrames); HudTimer's race time, SplashScreen's
//   shown time. Was Unk_020437a0.
struct Timer {
    fx32 seconds;  // EVIDENCE: fx32 seconds, moved by frames * frameTime (advanceFrames). Was unk_00.
    u8 countingDown;  // EVIDENCE: set: advanceFrames takes the time off (not below 0), else adds it. Was unk_04.
    void advanceFrames(u32 frames);
    // REVISIT: the two shapes of 0x0210e8ac/0x0210e8c4/0x0210eb60 (a store of the value just read); their real form
    // is not known.
    void countDown(fx32 seconds_) {
        seconds = seconds_;
        countingDown = 1;
    }
    void countUp() {
        seconds = 0;
        countingDown = 0;
    }
};

#endif
