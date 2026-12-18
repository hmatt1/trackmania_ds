// Overlay 2, 0x021125a8..0x021134b8 (.text), 0x0212d3f0..0x0212d420 (.data), 0x0212e594..0x0212e598 (.bss):
// one translation unit, all ARM code.
//
// Gearbox (0x78 bytes), the gearbox the main module's car physics (src/unk_020a58ac.cpp) makes per car from
// its "config/vehicles" numbers (src/unk_020ffca8_car.h): the gears (a std::vector of GearboxGear, from
// "Gears"[1..]) and the reverse gear, the engine's rpm and torque, and the automatic shifting.
// Names are placeholders except where the code shows what a thing is.
//
// REVISIT: the class is defined here in full; src/unk_020a58ac.h has a partial view of it (the fields main uses), with
// the same name. Once the header gets the full layout this file should include it.
#include <nitro.h>
#include <string>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// FxVec3 (src/unk_020567e0.h).
#include "unk_020567e0.h"
#include "unk_020567e0_impl.h"

#include "unk_020ffca8_car.h"

extern "C" {
extern fx32 frameTime;  // the frame time
}

// ---- the unit ----

// One gear (16 bytes).
// EVIDENCE: gearboxSetGears makes one per entry of CarParams' "Gears" table (gearSpeed, gearTime) and one for the
//   reverse gear (reverseSpeed, reverseTime). Was Unk_020a58ac_308_Gear.
struct GearboxGear {
    fx32 ratio;         // EVIDENCE: gearSpeed / (the shift rpm >> 10); speed / ratio is the rpm (update). Was unk_00.
    fx32 torque;        // EVIDENCE: the torque gearboxGetTorque gives between startRpm and rpmAutoUpshift. Was unk_04.
    fx32 startRpm;      // EVIDENCE: the previous gear's top speed in this one; the torque ramps up below it.
                        //   Was unk_08.
    fx32 downshiftRpm;  // EVIDENCE: startRpm - 500; update shifts down below it. Was unk_0C.

    GearboxGear() : ratio(0), torque(0), startRpm(0), downshiftRpm(0) {}
};

// EVIDENCE: the car's engine and gears: made by CarPhysics::loadCarParams from the vehicle's CarParams (rpm, engine
//   braking, "Gears" keys), it turns the drive and the speed into the rpm, the gear (automatic shifting) and the
//   force that pushes the car (driveForce, CarPhysics::applyDriveForce). Was Unk_020a58ac_308.
struct Gearbox {
    fx32 torqueEngineBraking;   // EVIDENCE: CarParams::torqueEngineBraking (constructor, setParams). Was unk_00.
    fx32 rpmMin;                // EVIDENCE: CarParams::rpmMin; the rpm never goes below it (update). Was unk_04.
    fx32 rpmMax;                // EVIDENCE: CarParams::rpmMax. Was unk_08.
    fx32 rpmFullEngineBraking;  // EVIDENCE: CarParams::rpmFullEngineBraking. Was unk_0C.
    u8 automatic;  // EVIDENCE: set: update shifts by itself (else overlay 2's player calls gearboxSetGear). Was unk_10.
    fx32 rpmAutoUpshift;  // EVIDENCE: CarParams::rpmAutoUpshift; update shifts up above it. Was unk_14.
    std::vector<GearboxGear> gears;  // EVIDENCE: the forward gears ("Gears"[1..], gearboxSetGears). Was unk_18.
    GearboxGear reverseGear;         // EVIDENCE: the reverse gear ("Gears"[0], gearboxSetGears). Was unk_24.
    s32 gear;  // EVIDENCE: the gear: -1 reverse, 0 neutral, 1.. forward (gearboxSetGear clamps it so). Was unk_34.
    fx32 speed;  // EVIDENCE: update's first argument, CarPhysics::forwardSpeed. Was unk_38.
    fx32 unk_3C;
    fx32 driveForce;  // EVIDENCE: the torque at this rpm times the throttle over the ratio (update). Was unk_40.
    fx32 rpm;         // EVIDENCE: speed / the gear's ratio, at least rpmMin (update). Was unk_44.
    fx32 throttle;    // EVIDENCE: the drive's positive part for this gear's direction (update). Was unk_48.
    fx32 brake;       // EVIDENCE: gearboxGetBrake; CarPhysics::getForwardFriction scales brakeFriction by it.
                      //   Was unk_4C.
    s32 reverseHoldTime;  // EVIDENCE: time braking while slow; past 205 update switches reverse/first. Was unk_50.
    s32 shiftDelay;  // EVIDENCE: gearUpShiftDelay after an upshift; the throttle is 0 while it runs. Was unk_54.
    fx32 rearRadius;  // EVIDENCE: CarParams::rearRadius (constructor, setParams). Was unk_58.
    s32 unk_5C;
    std::string unk_60;
    fx32 engineBrakeFriction;  // EVIDENCE: fallingRpmFriction while there is no throttle in gear (update); added to the
                               //   car's forward friction (getForwardFriction). Was unk_6C.
    fx32 fallingRpmFriction;   // EVIDENCE: CarParams::fallingRpmFriction. Was unk_70.
    fx32 gearUpShiftDelay;     // EVIDENCE: CarParams::gearUpShiftDelay. Was unk_74.

    Gearbox(const CarParams* car);
    ~Gearbox();
    void setParams(const CarParams* car);
    s32 getTopSpeed();
    void update(fx32 speed_, fx32 drive, fx32 upY);
    void reset();
};

extern "C" {
// NOTE: .bss, never set in the decompiled code; Gearbox::update counts unk_5C down by frameTime only while it is set.
u8 data_ov002_0212e594;

s32 gearboxGetBrake(Gearbox* self, s32 drive);
fx32 gearboxGetTorque(Gearbox* self, fx32 rpm);
void gearboxSetGear(Gearbox* self, s32 gear);
void gearboxSetGears(Gearbox* self, const CarParams* car);
}

static inline fx32 Unk_020a58ac_308_div(fx32 numer, fx32 denom) {
    if (denom == 0) {
        return 0;
    }
    return FX_Div(numer, denom);
}

Gearbox::Gearbox(const CarParams* car)
    : torqueEngineBraking(car->torqueEngineBraking), rpmMin(car->rpmMin), rpmMax(car->rpmMax),
      rpmFullEngineBraking(car->rpmFullEngineBraking), automatic(1), rpmAutoUpshift(car->rpmAutoUpshift), gear(1),
      speed(0), unk_3C(0), driveForce(0), rpm(0), throttle(0), brake(0), reverseHoldTime(0), shiftDelay(0),
      rearRadius(car->rearRadius), unk_5C(0), engineBrakeFriction(0), fallingRpmFriction(car->fallingRpmFriction),
      gearUpShiftDelay(car->gearUpShiftDelay) {
    setParams(car);
}

Gearbox::~Gearbox() {}

// EVIDENCE: copies the CarParams numbers in again and rebuilds the gears; CarPhysics::loadCarParams calls it when the
//   gearbox exists already. Was func_02112eac.
void Gearbox::setParams(const CarParams* car) {
    torqueEngineBraking = car->torqueEngineBraking;
    rpmMin = car->rpmMin;
    rpmMax = car->rpmMax;
    rpmFullEngineBraking = car->rpmFullEngineBraking;
    rpmAutoUpshift = car->rpmAutoUpshift;
    rearRadius = car->rearRadius;
    fallingRpmFriction = car->fallingRpmFriction;
    gearUpShiftDelay = car->gearUpShiftDelay;
    gearboxSetGears(this, car);
}

static inline void Unk_020a58ac_308_setGear(GearboxGear* gear, int gearIndex, fx32 speed, fx32 time, fx32 prev,
                                            fx32 rpm) {
    gear->ratio = Unk_020a58ac_308_div(speed, rpm >> 10);
    gear->startRpm = 0;
    if (prev > 0) {
        gear->startRpm = Unk_020a58ac_308_div(prev, gear->ratio) << 10;
    }
    fx32 rpmFraction = Unk_020a58ac_308_div(rpm - gear->startRpm, rpm);
    gear->torque = FX_Mul(speed, gear->ratio);
    gear->torque = FX_Mul(gear->torque, rpmFraction);
    gear->torque = Unk_020a58ac_308_div(gear->torque, time);
    if (gearIndex > 0) {
        gear->downshiftRpm = gear->startRpm - FX32_CONST(500);
    }
}

// EVIDENCE: fills gears from CarParams' numGears, gearSpeed and gearTime and reverseGear from reverseSpeed and
//   reverseTime. Was func_ov002_02112b40.
void gearboxSetGears(Gearbox* self, const CarParams* car) {
    self->gears.resize(car->numGears);
    fx32 prev = 0;
    int i;
    for (i = 0; i < car->numGears - 1; i++) {
        Unk_020a58ac_308_setGear(&self->gears[i], i, car->gearSpeed[i], car->gearTime[i], prev, self->rpmAutoUpshift);
        prev = car->gearSpeed[i];
    }
    i = car->numGears - 1;
    Unk_020a58ac_308_setGear(&self->gears[i], i, car->gearSpeed[i], car->gearTime[i], prev, self->rpmMax);
    Unk_020a58ac_308_setGear(&self->reverseGear, 0, car->reverseSpeed, car->reverseTime, 0, self->rpmMax);
}

// EVIDENCE: back to first gear with speed, rpm, throttle, brake and the timers cleared; CarPhysics::reset calls it.
//   Was func_02112b08.
void Gearbox::reset() {
    gear = 1;
    speed = 0;
    unk_3C = 0;
    driveForce = 0;
    rpm = 0;
    throttle = 0;
    brake = 0;
    reverseHoldTime = 0;
    shiftDelay = 0;
    unk_5C = 0;
    engineBrakeFriction = 0;
}

// EVIDENCE: once a frame from CarPhysics::updateSteeringAndThrottle with the forward speed, the drive and the up row's
//   y: sets throttle and brake, switches between reverse and first when braking slowly, computes rpm and driveForce
//   from the gear, and shifts up above rpmAutoUpshift and down below the gear's downshiftRpm. Was func_021127e0.
void Gearbox::update(fx32 speed_, fx32 drive, fx32 upY) {
    speed = speed_;
    fx32 throttle_;
    if (automatic) {
        if (drive >= 0 && gear > 0) {
            throttle_ = drive;
        } else if (drive <= 0 && gear < 0) {
            throttle_ = -drive;
        } else {
            throttle_ = 0;
        }
    } else {
        throttle_ = drive < 0 ? 0 : drive;
    }
    throttle = throttle_;
    if (shiftDelay > 0) {
        throttle = 0;
        shiftDelay -= frameTime;
        if (shiftDelay < 0) {
            shiftDelay = 0;
        }
    }
    brake = gearboxGetBrake(this, drive);
    s32 prevGear = gear;
    if (automatic) {
        if (upY < 0) {
            upY = -upY;
        }
        fx32 lim = FX_Mul(FX32_ONE - upY, FX32_CONST(10)) + 205;
        fx32 sp = speed;
        if (sp < 0) {
            sp = -sp;
        }
        if (sp < lim && brake > 0) {
            reverseHoldTime += frameTime;
            if (reverseHoldTime > 205) {
                if (prevGear == -1) {
                    gearboxSetGear(this, 1);
                } else {
                    gearboxSetGear(this, -1);
                }
                reverseHoldTime = 0;
            }
        }
    }
    s32 cur = gear;
    fx32 ratio = 0;
    if (cur != 0) {
        if (cur > 0) {
            ratio = gears[cur - 1].ratio;
        } else if (cur == -1) {
            ratio = reverseGear.ratio;
        }
        rpm = Unk_020a58ac_308_div(speed_, ratio) << 10;
        if (rpm < rpmMin) {
            rpm = rpmMin;
        }
        fx32 thr = throttle;
        fx32 tq = gearboxGetTorque(this, rpm);
        if (tq < 0) {
            thr = FX32_ONE;
        } else if (thr < 0) {
            thr = 0;
        }
        driveForce = FX_Mul(tq, thr);
        driveForce = Unk_020a58ac_308_div(driveForce, ratio);
    } else {
        driveForce = 0;
    }
    engineBrakeFriction = 0;
    if (throttle == 0 && ratio != 0) {
        engineBrakeFriction = fallingRpmFriction;
    }
    if (automatic && gear > 0) {
        if (rpm > rpmAutoUpshift && gear < (s32)gears.size()) {
            gear++;
            shiftDelay = gearUpShiftDelay;
        } else if (rpm < gears[gear - 1].downshiftRpm && gear > 1) {
            gear--;
        }
    }
    if (data_ov002_0212e594 && unk_5C != 0) {
        unk_5C -= frameTime;
        if (unk_5C < 0) {
            unk_5C = 0;
        }
    }
}

// EVIDENCE: sets gear, clamped to -1..the number of gears; overlay 2's player calls it with the controls' gear when not
//   automatic. Was func_ov002_021127c0.
void gearboxSetGear(Gearbox* self, s32 gear) {
    s32 n = self->gears.size();
    if (gear > n) {
        gear = n;
    }
    if (gear < -1) {
        gear = -1;
    }
    self->gear = gear;
}

// EVIDENCE: the engine's torque at rpm in this gear: rising to the gear's torque up to startRpm, flat to
//   rpmAutoUpshift, falling to 0 at rpmMax, then torqueEngineBraking by rpmFullEngineBraking. Was func_ov002_02112690.
fx32 gearboxGetTorque(Gearbox* self, fx32 rpm) {
    if (self->gear == 0) {
        return 0;
    }
    GearboxGear* gear = self->gear >= 0 ? &self->gears[self->gear - 1] : &self->reverseGear;
    fx32 start = gear->startRpm;
    fx32 torque = gear->torque;
    if (rpm < start) {
        return FX_Mul(torque, Unk_020a58ac_308_div(rpm, start));
    }
    if (rpm < self->rpmAutoUpshift) {
        return torque;
    }
    if (rpm < self->rpmMax) {
        return torque + FX_Mul(-torque, Unk_020a58ac_308_div(rpm - self->rpmAutoUpshift, self->rpmMax - self->rpmAutoUpshift));
    }
    if (rpm < self->rpmFullEngineBraking) {
        return FX_Mul(self->torqueEngineBraking,
                      Unk_020a58ac_308_div(rpm - self->rpmMax, self->rpmFullEngineBraking - self->rpmMax));
    }
    return self->torqueEngineBraking;
}

// EVIDENCE: rpmMax times the top gear's ratio, the speed at the top of the last gear; CarPhysics::topSpeed.
//   Was func_0211265c.
s32 Gearbox::getTopSpeed() {
    return FX_Mul(rpmMax >> 10, gears[gears.size() - 1].ratio);
}

// EVIDENCE: the part of the drive that opposes the motion (or the gear's direction): the brake that
//   CarPhysics::getForwardFriction scales brakeFriction by. Was func_ov002_021125a8.
s32 gearboxGetBrake(Gearbox* self, s32 drive) {
    if (self->automatic) {
        if (self->gear > 0) {
            if (self->speed >= 0 && drive < 0) {
                return -drive;
            }
            if (self->speed <= 0 && drive > 0) {
                return drive;
            }
            if (self->speed <= 0 && drive < 0) {
                return -drive;
            }
        } else {
            if (self->speed >= 0 && drive > 0) {
                return drive;
            }
            if (self->speed >= 0 && drive < 0) {
                return -drive;
            }
            if (self->speed <= 0 && drive > 0) {
                return drive;
            }
        }
        return 0;
    }
    return drive > 0 ? 0 : -drive;
}
