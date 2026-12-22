// CarRumble (carRumble, 0x48 bytes, made on first use): the car's Rumble Pak requests. src/core/car_rumble.cpp has its
// functions (carRumble*, C linkage) and says what it is.
#ifndef CAR_RUMBLE_H
#define CAR_RUMBLE_H

#include <nitro/types.h>

#include "rumble_pak.h"

// EVIDENCE: the car's rumbles: the car physics asks for one on the rumble surface (carRumbleOnRumbleStrip), when
//   braking (carRumbleOnBrake), when skidding fast (carRumbleOnSkid) and on hitting the bounds (carRumbleOnImpact);
//   off unless the profile's rumble option is set (carRumbleApplyOption, carRumbleDisable). Was Unk_020a79ac.
struct CarRumble {
    RumblePulses pulses;  // EVIDENCE: the pulses carRumbleShake sets and hands to startRumble. Was unk_04.
    // EVIDENCE: carRumbleShake starts a new rumble only while it is 0, then sets it by the kind (strip, brake, skid);
    //   carRumbleOnImpact sets 2; shake and stop count it down. Was unk_40.
    s32 holdFrames;
    u8 disabled;  // EVIDENCE: set by carRumbleDisable, cleared by carRumbleApplyOption when the profile has rumble on; every request is ignored while set. Was unk_44.
    u8 unk_45;  // NOTE: set by carRumbleShake when it starts a rumble, cleared by carRumbleStop; nothing reads it
    u8 unk_46;  // NOTE: set by carRumbleOnImpact, cleared by carRumbleShake; nothing reads it

    CarRumble();
    virtual ~CarRumble();
};

extern "C" {
extern CarRumble* carRumble;

void carRumbleApplyOption(CarRumble* self);
void carRumbleDisable(CarRumble* self);
void carRumbleOnImpact(CarRumble* self, s32 strength);
void carRumbleStop(CarRumble* self);
void carRumbleShake(CarRumble* self, s32 strength, u8 rumbleStrip, u8 braking, u8 skidding);
void carRumbleOnSkid(CarRumble* self, s32 strength);
void carRumbleOnBrake(CarRumble* self, s32 strength);
void carRumbleOnRumbleStrip(CarRumble* self, s32 strength);
}

#endif
