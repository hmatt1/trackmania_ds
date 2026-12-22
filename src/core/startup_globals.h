// The frame timing globals of src/core/startup_globals.cpp.
#ifndef STARTUP_GLOBALS_H
#define STARTUP_GLOBALS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

extern "C" {
// the frame time: 1 / refreshRate (the timers and the physics add it, or a multiple, once a frame)
extern fx32 frameTime;
// 60 (CarPhysics turns per-second wheel rolls into per-frame steps with it)
extern s32 framesPerSecond;
// the display's refresh rate in fx32 (0x3bd38: 59.83 Hz)
extern s32 refreshRate;
}

#endif
