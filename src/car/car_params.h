// CarParams and SurfaceParams: one vehicle's and one surface's numbers from the script
// "config/vehicles" (src/car/vehicle_config.cpp reads them; CarPhysics::loadCarParams and updateSurface use them).
// Its FxVec3 is src/collision/fx_vec3.h's; the files that include this read that header first, where their code's mode
// wants FxVec3's copies.
#ifndef UNK_020FFCA8_CAR_H
#define UNK_020FFCA8_CAR_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "fx_vec3.h"

// The surface under a wheel (CarWheel::surface, -1 for none) and the index of VehicleConfig::surfaceParams.
// An enum: the ROM's copies of std::map<std::string, ...>'s templates in src/car/vehicle_config.cpp are that file's own
// (with an int they would be std::map<std::string, unsigned long>'s, which src/race/track_object_handlers.cpp also has, and the
// link would keep one copy).
// EVIDENCE: VehicleConfig::loadParams maps the "surfaceParams" keys "Tarmac".."Wood" to 0..6. 7..9: the unused names
//   table in src/car/car_physics.cpp ("SURFACE_Unknown", "SURFACE_Tarmac", .., "SURFACE_Wood", "SURFACE_SpeedBoost",
//   "SURFACE_SpeedTrap", "SURFACE_LoopDeLoop", "SURFACE_Count") is the same list from -1, and CarPhysics::updateSurface
//   does on 7, 8 and 9 what those names say (torqueScale = speedBoostTorque, speedTrapTorque, gravity toward the
//   track; naming batch 4, docs/2026-12-09_object_020a0330_notes.md). Was Unk_020ffca8_SurfaceType (moved here from
//   src/car/vehicle_config.cpp).
//   Workbench sessions (R2): 20261217-135014: the editor's test car dropped on a speed trap block has all four
//   wheels on 8 (f10817, the driver's wheel read) and CarPhysics::onSpeedTrap set; its torqueScale then shrinks by
//   speedTrapTorque each step (f10977..10978). 20261217-131449 (StadiumB3's loop): wheels on 9 from f12382, when
//   LocalPlayer::update turns the loop camera on (onLoopDeLoop), off again after the loop (f12659..12671).
enum SurfaceType {
    SURFACE_TARMAC,
    SURFACE_GRASS,
    SURFACE_GRAVEL,
    SURFACE_SAND,
    SURFACE_RUMBLE,
    SURFACE_DIRT,
    SURFACE_WOOD,
    SURFACE_SPEED_BOOST,
    SURFACE_SPEED_TRAP,
    SURFACE_LOOP_DE_LOOP,
    // EVIDENCE: overlay 2's unused names table (src/overlay2/ov002_track_scene_manager_data.cpp, s_surfaceNames: "Tarmac"
    //   .. "LoopDeLoop" as 0..9 above, then "HalfLoop", "Stone"); CarPhysics::updateSurface treats 10 as a loop
    //   (onHalfLoop); VehicleConfig has 12 surfaceParams. No code tests 11.
    SURFACE_HALF_LOOP,
    SURFACE_STONE
};

// One vehicle's numbers (0x14c bytes). Fields are named after the keys VehicleConfig::loadParams reads them from.
// EVIDENCE: one entry of the script's global table "carParams" ("config/vehicles", string at src/car/vehicle_config.cpp's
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
    FxVec3 frontWheel;
    FxVec3 rearWheel;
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
    FxVec3 chassisExtentRightFront;
    FxVec3 chassisExtentRightRear;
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
//   CarPhysics' carSurfaceParams used the separate type CarSurfaceParams (Unk_020a58ac_00), merged into this one
//   (src/car/car_physics.h says why). Was Unk_020ffca8_Surface, Unk_020a58ac_00, CarSurfaceParams.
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
