// 0x020a759c..0x020a7a0c (.text), 0x020e2074..0x020e2084 (.data), 0x020ffca4 (.bss): one translation unit, ARM.
//
// CarRumble (carRumble): the rumbles the game asks of the Rumble Pak (src/unk_02091cd0.h). It keeps one
// pulse set, which it fills and hands to the Rumble Pak's startRumble. The functions come in the reverse of their order
// here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042600.h"
#include "unk_02091cd0.h"

// The save tables' record of the current profile (SaveTables::tables[profile * 3]); only what this file reads.
// EVIDENCE: a partial view of Profile (src/unk_02042600.h), the current profile's record. Was Unk_020a759c_Rec.
struct ProfileView {
    u8 unk_00[0xf];
    u8 rumble;  // See src/unk_02042600.h (Profile). Was unk_0F.
};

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

// Made on first use by unk_020052cc.cpp and unk_01fff43c.cpp.
extern "C" {
// EVIDENCE: the one CarRumble. Was data_020ffca4.
CarRumble* carRumble;
}

extern "C" {
void carRumbleApplyOption(CarRumble* self);
void carRumbleDisable(CarRumble* self);
void carRumbleOnImpact(CarRumble* self, s32 strength);
void carRumbleStop(CarRumble* self);
void carRumbleShake(CarRumble* self, s32 strength, u8 rumbleStrip, u8 braking, u8 skidding);
void carRumbleOnSkid(CarRumble* self, s32 strength);
void carRumbleOnBrake(CarRumble* self, s32 strength);
void carRumbleOnRumbleStrip(CarRumble* self, s32 strength);
}

#include <nitro/code32.h>

CarRumble::CarRumble() {
    holdFrames = 0;
    disabled = 0;
    unk_45 = 0;
    pulses.pulseNum = 2;
    pulses.restTime = 50000;
    pulses.repeatNum = 1;
    for (u32 i = 0; i < 6; i++) {
        pulses.pulses[i].onTime = pulses.pulses[i].offTime = 1500;
    }
}

CarRumble::~CarRumble() {
    carRumbleStop(this);
}

// EVIDENCE: CarPhysics asks for it while a wheel is on SURFACE_RUMBLE (src/unk_020a58ac.cpp). Was func_020a78ec.
void carRumbleOnRumbleStrip(CarRumble* self, s32 strength) {
    carRumbleShake(self, strength, 1, 0, 0);
}

// EVIDENCE: CarPhysics asks for it while the gearbox brakes. Was func_020a78cc.
void carRumbleOnBrake(CarRumble* self, s32 strength) {
    carRumbleShake(self, strength, 0, 1, 0);
}

// EVIDENCE: LocalPlayer's update asks for it while the car skids fast on the ground (src/unk_01fff43c.cpp). Was
//   func_020a78ac.
void carRumbleOnSkid(CarRumble* self, s32 strength) {
    carRumbleShake(self, strength, 0, 1, 1);
}

// EVIDENCE: the common rumble: a pulse set from the speed strength and the kind (rumbleStrip, braking, skidding) handed to the
//   Rumble Pak's startRumble. Was func_020a7704.
void carRumbleShake(CarRumble* self, s32 strength, u8 rumbleStrip, u8 braking, u8 skidding) {
    if (self->disabled != 0) {
        return;
    }
    if (!getRumblePak()->isInserted()) {
        return;
    }
    if (strength < 0) {
        strength = -strength;
    }
    strength -= 0x2000;
    if (strength < 0) {
        strength = 0;
    }
    if (strength > 0x1ffff) {
        strength = 0x1ffff;
    }
    if (strength > 0 && self->holdFrames == 0) {
        // REVISIT: one variable for both shifts (strength >> 13, then t >> 14) gives the ROM's registers; two locals do not.
        s32 n = strength >> 13;
        s32 k = n + ((rumbleStrip != 0 || skidding != 0) ? 9 : 1);
        s32 t = 0x20000 - strength;
        n = t >> 14;
        if (rumbleStrip == 0 && k > 4) {
            k = 4;
        }
        if (braking != 0 && k > 3) {
            k = 3;
        }
        if (k > 15) {
            k = 15;
        }
        self->pulses.pulses[0].onTime = k * 100;
        self->pulses.pulses[1].onTime = rumbleStrip != 0 ? 1500 : (braking != 0 ? 200 : 300);
        self->pulses.pulses[1].offTime = self->pulses.pulses[0].offTime = 1500;
        self->pulses.restTime = (rumbleStrip != 0 ? t >> 24 : t >> 16) + 50000;
        if (skidding != 0) {
            self->holdFrames = n + 4;
        } else if (rumbleStrip != 0) {
            self->holdFrames = n + 5;
        } else if (braking != 0) {
            self->holdFrames = 1;
        } else {
            self->holdFrames = 2;
        }
        getRumblePak()->startRumble(&self->pulses);
        self->unk_45 = 1;
        self->unk_46 = 0;
    }
    if (self->holdFrames != 0) {
        self->holdFrames--;
    }
}

// EVIDENCE: the Rumble Pak's stopRumble; CarPhysics calls it when no rumble is asked for, the pause and test drive
//   screens on leaving. Was func_020a76c8.
void carRumbleStop(CarRumble* self) {
    getRumblePak()->stopRumble();
    self->unk_45 = 0;
    if (self->holdFrames != 0) {
        self->holdFrames--;
    }
}

// EVIDENCE: a full pulse; LocalPlayer's update asks for it when the car hits the bounds fast. Was func_020a7614.
void carRumbleOnImpact(CarRumble* self, s32 strength) {
    if (self->disabled != 0) {
        return;
    }
    if (!getRumblePak()->isInserted()) {
        return;
    }
    if (strength < 0) {
        strength = -strength;
    }
    if (strength < 64) {
        return;
    }
    self->pulses.pulses[0].onTime = self->pulses.pulses[0].offTime = 1500;
    self->pulses.pulses[1].onTime = self->pulses.pulses[0].offTime = 1500;
    self->pulses.restTime = 50000;
    getRumblePak()->startRumble(&self->pulses);
    self->unk_46 = 1;
    self->holdFrames = 2;
}

// EVIDENCE: stops and sets disabled; InGameMode::enter calls it when the profile's rumble option is off. Was
//   func_020a75d0.
void carRumbleDisable(CarRumble* self) {
    carRumbleStop(self);
    self->disabled = 1;
}

// EVIDENCE: clears disabled when the profile's rumble option is on; RaceState calls it at the start. Was
//   func_020a759c.
void carRumbleApplyOption(CarRumble* self) {
    SaveTables* saveTables_ = saveTables;
    if (((ProfileView*)saveTables_->tables[saveTables_->profile * 3].table)->rumble != 0) {
        self->disabled = 0;
    }
}
