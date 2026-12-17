// CarParams and SurfaceParams: one vehicle's and one surface's numbers from the script
// "config/vehicles" (src/unk_020a863c.cpp reads them; Unk_020a58ac::func_020a2238 and func_020a074c use them).
// Include after the file's own Unk_020738a0_Vec (the files that use it each have their own copy of that class).
#ifndef UNK_020FFCA8_CAR_H
#define UNK_020FFCA8_CAR_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

// One vehicle's numbers (0x14c bytes). Fields are named after the keys VehicleConfig::loadParams reads them from.
// EVIDENCE: one entry of the script's global table "carParams" ("config/vehicles", string at src/unk_020a863c.cpp's
//   loadParams). Was Unk_020ffca8_Car.
struct CarParams {
    fx32 frontRadius;
    fx32 rearRadius;
    fx32 sideFriction;
    fx32 steerEffectSpeedFraction1;
    fx32 steerEffectSpeedFraction2;
    fx32 steerWhenSlow;
    fx32 steerWhenFast;
    fx32 steerSpeedMultiplier;
    fx32 suspensionForceLinearY;
    fx32 suspensionForceLinearXZ;
    fx32 suspensionFrictionLinear;
    fx32 suspensionForceRoll;
    fx32 suspensionForcePitch;
    fx32 angularFrictionYAir;
    fx32 angularFrictionYGround;
    fx32 angularFrictionYHandbrake;
    fx32 angularFrictionXZAir;
    fx32 angularFrictionXZGround;
    fx32 collisionElasticity;
    fx32 selfRightingTorque;
    fx32 handbrakeFriction;
    fx32 brakeFriction;
    fx32 normalDrivingFriction;
    Unk_020738a0_Vec frontWheel;
    Unk_020738a0_Vec rearWheel;
    fx32 wheelTravelPhys;
    fx32 wheelTravelVisualMin;
    fx32 wheelTravelVisualMax;
    s32 unk_80;  // NOTE: no key is read into it; nothing in loadParams writes it.
    u8 useSpringSteering;
    fx32 steerRate;
    fx32 steerSpring;
    fx32 steerFriction;
    fx32 steerBrakeFriction;
    fx32 steerBrakeFrictionLow;
    fx32 steerBrakeFrictionHigh;
    fx32 steerBrakeRamp;
    fx32 torqueEngineBraking;
    fx32 rpmMin;
    fx32 rpmMax;
    fx32 rpmFullEngineBraking;
    fx32 rpmAutoUpshift;
    fx32 gearUpShiftDelay;
    fx32 fallingRpmFriction;
    s32 numGears;          // the "Gears" table's length - 1
    fx32 gearSpeed[6];     // "Gears"[1..]: [0] / 2.237 (miles an hour to metres a second?)
    fx32 gearTime[6];      // "Gears"[1..]: [1]
    fx32 reverseSpeed;     // "Gears"[0]
    fx32 reverseTime;
    fx32 slipstreamBoost;
    Unk_020738a0_Vec chassisExtentRightFront;
    Unk_020738a0_Vec chassisExtentRightRear;
    fx32 bodyRollMultiplier;
    fx32 bodyRollMax;
    fx32 centreOfGravityInZ;
    fx32 speedBoostTorque;
    fx32 speedTrapTorque;
    fx32 airBrakeFactor;
    fx32 airDragFactor;
    fx32 airTurnFactor;
    fx32 airTurnDecay;
    fx32 driftForwardMultiplier;
    fx32 driftEnergyDecay;
    fx32 powerSlideIncrement;
    fx32 powerSlideDecrement;
};

// One surface's numbers (24 bytes).
// EVIDENCE: one entry of the script's global table "surfaceParams" ("config/vehicles", keys Tarmac, Grass, ...).
//   Was Unk_020ffca8_Surface.
struct SurfaceParams {
    fx32 sideFriction;
    fx32 steerWhenFast;
    fx32 steerWhenSlow;
    fx32 angularFrictionYGround;
    fx32 normalDrivingFriction;
    u8 loaded;  // EVIDENCE: set to 1 once the script has the surface; getSurfaceParams returns it. Was unk_14.
    SurfaceParams() : sideFriction(0), steerWhenFast(0), steerWhenSlow(0), angularFrictionYGround(0),
                      normalDrivingFriction(0), loaded(0) {}
};

#endif
