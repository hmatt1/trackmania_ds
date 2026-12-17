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
void carRumbleOnImpact(CarRumble* self, s32 a);
void carRumbleStop(CarRumble* self);
void carRumbleShake(CarRumble* self, s32 a, u8 b, u8 c, u8 d);
void carRumbleOnSkid(CarRumble* self, s32 a);
void carRumbleOnBrake(CarRumble* self, s32 a);
void carRumbleOnRumbleStrip(CarRumble* self, s32 a);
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
void carRumbleOnRumbleStrip(CarRumble* self, s32 a) {
    carRumbleShake(self, a, 1, 0, 0);
}

// EVIDENCE: CarPhysics asks for it while the gearbox brakes. Was func_020a78cc.
void carRumbleOnBrake(CarRumble* self, s32 a) {
    carRumbleShake(self, a, 0, 1, 0);
}

// EVIDENCE: LocalPlayer's update asks for it while the car skids fast on the ground (src/unk_01fff43c.cpp). Was
//   func_020a78ac.
void carRumbleOnSkid(CarRumble* self, s32 a) {
    carRumbleShake(self, a, 0, 1, 1);
}

// EVIDENCE: the common rumble: a pulse set from the speed a and the kind (b strip, c brake, d skid) handed to the
//   Rumble Pak's startRumble. Was func_020a7704.
void carRumbleShake(CarRumble* self, s32 a, u8 b, u8 c, u8 d) {
    if (self->disabled != 0) {
        return;
    }
    if (!getRumblePak()->isInserted()) {
        return;
    }
    if (a < 0) {
        a = -a;
    }
    a -= 0x2000;
    if (a < 0) {
        a = 0;
    }
    if (a > 0x1ffff) {
        a = 0x1ffff;
    }
    if (a > 0 && self->holdFrames == 0) {
        // REVISIT: one variable for both shifts (a >> 13, then t >> 14) gives the ROM's registers; two locals do not.
        s32 n = a >> 13;
        s32 k = n + ((b != 0 || d != 0) ? 9 : 1);
        s32 t = 0x20000 - a;
        n = t >> 14;
        if (b == 0 && k > 4) {
            k = 4;
        }
        if (c != 0 && k > 3) {
            k = 3;
        }
        if (k > 15) {
            k = 15;
        }
        self->pulses.pulses[0].onTime = k * 100;
        self->pulses.pulses[1].onTime = b != 0 ? 1500 : (c != 0 ? 200 : 300);
        self->pulses.pulses[1].offTime = self->pulses.pulses[0].offTime = 1500;
        self->pulses.restTime = (b != 0 ? t >> 24 : t >> 16) + 50000;
        if (d != 0) {
            self->holdFrames = n + 4;
        } else if (b != 0) {
            self->holdFrames = n + 5;
        } else if (c != 0) {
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
void carRumbleOnImpact(CarRumble* self, s32 a) {
    if (self->disabled != 0) {
        return;
    }
    if (!getRumblePak()->isInserted()) {
        return;
    }
    if (a < 0) {
        a = -a;
    }
    if (a < 64) {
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
    SaveTables* t = saveTables;
    if (((ProfileView*)t->tables[t->profile * 3].table)->rumble != 0) {
        self->disabled = 0;
    }
}
