// 0x020437a0..0x02043858 (.text), 0x020dd388..0x020dd390 (.data), 0x020f3638..0x020f3640 (.bss, frameTime,
// videoPlayer), __sinit
// 0x020d37b0 (.ctor 0x020db5ec): one translation unit, Thumb with an ARM region (at the end, so the __sinit is ARM).
//
// Four small functions and two globals other objects read (CarPhysics::applyDriveForce and the static initializer read
// framesPerSecond; overlay 3 and the static initializer refreshRate). 0x0204382c and 0x02043830 are in vtables of
// classes whose other functions are elsewhere (0x020de6e8, 0x020def80): members of those classes defined here.
// The object's functions come in the reverse of their order here.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/fx/fx_cp.h>

extern s32 loadingAnimSize;
extern s32 loadingAnimFrames;
extern s32 loadingAnimDest;

struct CardBackup {
    u8 unk_00[8];
    u8 busy;
    u8 isBusy();
};

// The wireless layer's class (src/network/wireless_layer.cpp): its vtable slot 17 is this object's function. A view with
// the one field it reads.
struct WirelessLayer {
    u8 unk_000[0xde8];
    u32 linkState;
    u32 getState();
};

// EVIDENCE: a time in fx32 seconds counted up or down by frames (advanceFrames); HudTimer's race time, SplashScreen's
//   shown time. Was Unk_020437a0.
struct Timer {
    fx32 seconds;  // EVIDENCE: fx32 seconds, moved by frames * frameTime (advanceFrames). Was unk_00.
    u8 countingDown;  // EVIDENCE: set: advanceFrames takes the time off (not below 0), else adds it. Was unk_04.
    void advanceFrames(u32 frames);
};

// The video player (src/graphics/video_player.h; its base VideoPlayerHolder keeps this pointing at the one object).
// REVISIT: owner picked, not shown: it lies after frameTime (this object's: the __sinit sets it) and before
// src/graphics/graphics_manager.cpp's .bss, so it is this object's or src/resources/name_tables.cpp's (whose .bss holds only template
// s_instance copies the link drops). Neither refers to it (NitroMain, src/graphics/video_player.cpp and SplashScreen do), and
// both link to the same bytes: only the original's source or map would decide. Picked as the one with globals of its
// own. Defined first so the size sort keeps all four of the file's words in the ROM's order.
struct VideoPlayerBase;
extern "C" {
VideoPlayerBase* videoPlayer;
}

extern s32 refreshRate;
// EVIDENCE: the frame time: 1 / refreshRate, set by the file's __sinit (0x020d37b0); the timers and the physics add
//   or take it (or a multiple) once a frame (timeLeft, delays, speed * frameTime). Was data_020f3638.
// REVISIT: defined before the two .data globals only because that keeps them in the ROM's order (the size sort:
// defined after them, refreshRate comes first).
fx32 frameTime = FX_Inv(refreshRate);
// EVIDENCE: 60; CarPhysics divides the wheels' inverse radii by it to turn the per-second roll into
//   frontWheelAngle/rearWheelAngle's per-frame step. Was data_020dd388.
s32 framesPerSecond = 0x3c;
// EVIDENCE: the display's refresh rate in fx32 (0x3bd38: 59.83 Hz, the DS's); frameTime is its inverse, and the
//   car's velocity is its position change times it. Was data_020dd38c.
s32 refreshRate = 0x3bd38;

// EVIDENCE: sets the source, destination and size of the loading animation's DMA that vblankHandler runs
//   (src/core/nitro_main.cpp); GraphicsManager::setLoadingSprites calls it with the loading sprites, (0, 0, 0) to stop.
//   Was func_0204383c.
void setLoadingAnimDma(s32 loadingAnimFrames_, s32 loadingAnimDest_, s32 loadingAnimSize_) {
    loadingAnimDest = loadingAnimDest_;
    loadingAnimSize = loadingAnimSize_;
    loadingAnimFrames = loadingAnimFrames_;
}

u32 WirelessLayer::getState() {
    return linkState;
}

u8 CardBackup::isBusy() {
    return busy;
}

#include <nitro/code32.h>

// EVIDENCE: adds (or, counting down, takes off, stopping at 0) frames * frameTime; HudTimer and SplashScreen call
//   it once a frame for their shown time. Was func_020437a0.
void Timer::advanceFrames(u32 frames) {
    fx32 step = FX_Mul((fx32)((double)(frames * FX32_ONE) + 0.5), frameTime);
    if (countingDown) {
        seconds -= step;
        if (seconds < 0) {
            seconds = 0;
        }
    } else {
        seconds += step;
    }
}

// No nitro/codereset.h: the file ends in ARM, as its __sinit (ARM) shows.
