// Gearbox (src/overlay2/ov002_gearbox.cpp, overlay 2) and its gears: the gearbox main's car physics
// (src/car/car_physics.h, CarPhysics::gearbox) makes per car. Was a partial view in src/car/car_physics.h.
#ifndef OV002_GEARBOX_H
#define OV002_GEARBOX_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>
#include <vector>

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
    fx32 unk_3C;  // NOTE: CarPhysics::updateWheels turns the rear wheels by it when it is faster than the car.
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

    Gearbox(const struct CarParams* car);
    ~Gearbox();
    void setParams(const struct CarParams* car);
    s32 getTopSpeed();
    void update(fx32 speed_, fx32 drive, fx32 upY);
    void reset();
};

// Its C functions (src/overlay2/ov002_gearbox.cpp).
extern "C" {
void gearboxSetGears(Gearbox* self, const CarParams* car);
void gearboxSetGear(Gearbox* self, s32 gear);
fx32 gearboxGetTorque(Gearbox* self, fx32 rpm);
s32 gearboxGetBrake(Gearbox* self, s32 drive);
}

#endif
