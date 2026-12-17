// CarPhysics (0x3fc bytes): the object the vehicle settings make per vehicle (src/unk_020a863c.cpp,
// VehicleConfig::createCar, from an id). Its functions are src/unk_020a58ac.cpp (0x020a0444..0x020a6050) and four
// small ones in src/unk_020a0350.cpp; update calls the physics steps in turn once a frame.
//
// What the code shows: matrix is the body's matrix (four rows; update makes one of the first three rows again from
// the other two, a different one each frame, and copies the matrix to prevMatrix); wheelHits and unk_1B4 are two
// arrays of eight lists of src/unk_0205d438.h's hits; wheels holds four CarWheel (update calls each one's
// clampCompression twice); random is a random number generator (src/unk_0205d1ac.h); vehicleName the id it was made
// with, isDesert set when that id is "desert", isRally when it is "rally".
// Field types come from the constructor's and reset's stores (word, byte); the gaps are fields neither sets.
// Names are placeholders except where the code shows what a thing is.
//
// Surface types: CarWheel::surface is the SurfaceType of the ground under the wheel (src/unk_020ffca8_car.h: 0 Tarmac ..
// 6 Wood, the "surfaceParams" keys), -1 for none. The unused names table in src/unk_020a58ac.cpp ("SURFACE_Unknown",
// "SURFACE_Tarmac", .., "SURFACE_Wood", "SURFACE_SpeedBoost", "SURFACE_SpeedTrap", "SURFACE_LoopDeLoop",
// "SURFACE_Count") is the same list from -1: what updateSurface does on 4, 7, 8 and 9 matches Rumble (the Rumble
// Pak), SpeedBoost (torqueScale = speedBoostTorque), SpeedTrap (speedTrapTorque) and LoopDeLoop (gravity toward the
// track). 10 (unk_36B) behaves like 9 but has no name in the table (it is where "SURFACE_Count" falls).
#ifndef UNK_020A58AC_H
#define UNK_020A58AC_H

#include <nitro.h>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0205d1ac.h"
#include "unk_0205d438.h"

// normalize, cross and operator= are called, not inlined, in update: the compiler does not inline a call made
// inside a function it inlines (Unk_020a58ac_Mtx::fixRow there; docs/2026-12-09_object_020a0330_notes.md).

// The game's vector (src/unk_020567e0.cpp has the same class; its normalize is the copy the link keeps).
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Unk_020738a0_Vec& operator+=(const Unk_020738a0_Vec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    fx32 dot(const Unk_020738a0_Vec& o) const {
        return FX32_CAST(((s64)x * o.x + (s64)y * o.y + (s64)z * o.z + 0x800LL) >> FX32_SHIFT);
    }
    Unk_020738a0_Vec& operator=(const Unk_020738a0_Vec& o);
    Unk_020738a0_Vec& normalize();
    Unk_020738a0_Vec cross(const Unk_020738a0_Vec& b) const;
};

// ARM code in the ROM (copies after update; the normalize the link keeps is src/unk_020567e0.cpp's, Thumb).
#include <nitro/code32.h>
inline Unk_020738a0_Vec& Unk_020738a0_Vec::operator=(const Unk_020738a0_Vec& o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
}

inline Unk_020738a0_Vec& Unk_020738a0_Vec::normalize() {
    if (x == 0 && y == 0 && z == 0) {
        x = 0;
        y = 0;
        z = FX32_ONE;
    } else {
        VEC_Normalize(this, this);
    }
    return *this;
}

inline Unk_020738a0_Vec Unk_020738a0_Vec::cross(const Unk_020738a0_Vec& b) const {
    Unk_020738a0_Vec d;
    d.x = FX32_CAST(((s64)y * b.z - (s64)z * b.y + 0x800LL) >> FX32_SHIFT);
    d.y = FX32_CAST(((s64)z * b.x - (s64)x * b.z + 0x800LL) >> FX32_SHIFT);
    d.z = FX32_CAST(((s64)x * b.y - (s64)y * b.x + 0x800LL) >> FX32_SHIFT);
    return d;
}
#include <nitro/codereset.h>

// A vector scaled (0x020a5ca4, which 0x020a0350..0x020a5320 call).
// REVISIT: a function template (not declared inline: the callers keep the call) because its copy is the first of the
// late template copies, before std::vector's; what it really was is not known.
template <class T>
Unk_020738a0_Vec operator*(T s, const Unk_020738a0_Vec& v) {
    return Unk_020738a0_Vec(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

// A matrix as four rows.
struct Unk_020a58ac_Mtx {
    Unk_020738a0_Vec row0;
    Unk_020738a0_Vec row1;
    Unk_020738a0_Vec row2;
    Unk_020738a0_Vec row3;

    // One of the first three rows made again from the other two (update, a different one each frame).
    void fixRow(s32 i) {
        switch (i) {
        case 0:
            row2.normalize();
            break;
        case 1:
            row0 = row1.cross(row2);
            break;
        case 2:
            row0.normalize();
            break;
        case 3:
            row1 = row2.cross(row0);
            break;
        }
    }
};

// Five words and a byte; CarPhysics::reset copies carSurfaceParams to surfaceParams.
// NOTE: the same layout as SurfaceParams (src/unk_020ffca8_car.h: five fx32 and the byte `loaded`), and the fields
//   hold the same five numbers (CarPhysics::loadCarParams, updateSurface); probably that type. Fields named after
//   SurfaceParams' (EVIDENCE: loadCarParams copies CarParams' sideFriction, steerWhenFast, steerWhenSlow,
//   angularFrictionYGround, normalDrivingFriction into them in that order; updateSurface scales each by the
//   SurfaceParams field of the same name. Were unk_00, unk_04, unk_08, unk_0C, unk_10).
struct Unk_020a58ac_00 {
    s32 sideFriction;
    s32 steerWhenFast;
    s32 steerWhenSlow;
    s32 angularFrictionYGround;
    s32 normalDrivingFriction;
    u8 unk_14;
    Unk_020a58ac_00()
        : sideFriction(0), steerWhenFast(0), steerWhenSlow(0), angularFrictionYGround(0), normalDrivingFriction(0),
          unk_14(0) {}
};

// One of the car's four wheels (0x48 bytes; constructor 0x020a037c, reset 0x020a0350, the destructor 0x020a0378 is
// empty; its per-frame methods are ITCM code, src/unk_020a0350.cpp).
// EVIDENCE: CarPhysics::createWheels makes four, from the front wheel (frontWheel, frontRadius) twice and the rear
//   wheel (rearWheel, rearRadius) twice, the second of each pair with x negated; each casts the ray down
//   (castWheelRay), its compression pushes the body (applySuspension), and updateWheels turns it by the car's speed
//   over its radius and gives overlay 2's car model its matrix. Was Unk_020a58ac_244.
struct CarWheel {
    u8 touching;  // EVIDENCE: setWheelContact sets it when the ray's hit is closer than the rest length. Was unk_00.
    Unk_020738a0_Vec contactNormal;  // EVIDENCE: setWheelContact copies the hit's normal. Was unk_04.
    Unk_020738a0_Vec unk_10;  // the wheel's place for the model (frontWheel/rearWheel; getVisualPosition)
    Unk_020738a0_Vec unk_1C;  // the wheel's place for the ray and the force (castWheelRay, applySuspension)
    s32 compression;  // EVIDENCE: 0x1800 less the hit's distance (setWheelContact); applySuspension pushes by it.
                      //   Was unk_28.
    s32 unk_2C;
    s32 travel;  // EVIDENCE: CarParams::wheelTravelPhys; clampCompression keeps compression within +-travel / 2.
                 //   Was unk_30.
    s32 radius;  // EVIDENCE: CarParams::frontRadius / rearRadius (createWheels); spin divides the move by it.
                 //   Was unk_34.
    s32 rotation;  // EVIDENCE: spin adds the turn, kept in 0..2 pi; updateWheels rolls the model about x by it.
                   //   Was unk_38.
    s32 visualTravelMin;  // EVIDENCE: CarParams::wheelTravelVisualMin (createWheels). Was unk_3C.
    s32 visualTravelMax;  // EVIDENCE: CarParams::wheelTravelVisualMax (createWheels). Was unk_40.
    s32 surface;  // EVIDENCE: the SurfaceType of the ray's first hit (updateWheels); updateSurface counts them.
                  //   Was unk_44.

    CarWheel(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b, s32 v30, s32 v34, s32 v3C, s32 v40);
    ~CarWheel();
    void reset();
    void spin(fx32 speed);
    // NOTE: unk_1C moved by m (castWheelRay's start point, applySuspension's lever arm).
    Unk_020738a0_Vec func_01fff308(const Unk_020a58ac_Mtx& m);
    s32 getVisualCompression();  // compression kept between visualTravelMin and visualTravelMax
    Unk_020738a0_Vec getVisualPosition(const Unk_020a58ac_Mtx& m);
    void clampCompression();
};

// EVIDENCE: main's view of overlay 2's PlayerCar (src/unk_ov002_0210bdfc.cpp; CarPhysics::playerCar is the
//   player's car, cast); its two methods are PlayerCar's, defined in overlay 2 under this class's name. Was
//   Unk_020a58ac_304.
struct PlayerCarView {
    u8 unk_00[0x27c];
    fx32 unk_27C;  // 0x020a17c0 raises the corners' segments by half of it
    u8 unk_280[0x28c - 0x280];
    fx32 unk_28C;
    fx32 unk_290;
    u8 unk_294[0x2b8 - 0x294];
    fx32 unk_2B8;  // 0x020a35c0 gives it the tilt bodyRoll

    // EVIDENCE: wheel i's matrix (with its roll), whether it touches, its surface and visual compression, kept
    //   by PlayerCar for wheels[i] (CarPhysics::updateWheels). Was func_0210bfb8.
    void setWheel(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v);
    // EVIDENCE: wheel i's matrix without the roll, which PlayerCar copies to hubs[i]. Was func_0210c00c.
    void setHubMatrix(int i, const MtxFx43* m);
};

// Overlay 2's object at gearbox (its destructor 0x02112ef8): the fields main uses. The class and the evidence for
// its names are in src/unk_ov002_021125a8.cpp. Was Unk_020a58ac_308.
struct Gearbox {
    u8 unk_00[0x10];
    u8 automatic;  // set: overlay 2's player does not call gearboxSetGear
    u8 unk_11[0x34 - 0x11];
    s32 gear;
    u8 unk_38[0x3c - 0x38];
    fx32 unk_3C;  // the rear wheels' spin (updateWheels turns them by it when it is faster than the car)
    fx32 driveForce;
    s32 rpm;
    u8 unk_48[0x4c - 0x48];
    fx32 brake;
    s32 reverseHoldTime;
    s32 shiftDelay;
    u8 unk_58[0x6c - 0x58];
    fx32 engineBrakeFriction;
    u8 unk_70[0x78 - 0x70];

    Gearbox(const struct CarParams* car);
    ~Gearbox();
    void setParams(const struct CarParams* car);
    s32 getTopSpeed();
    void update(fx32 a, fx32 b, fx32 c);
    void reset();
};

// EVIDENCE: one car's physics. VehicleConfig::createCar makes one per vehicle name (overlay 2's driving player keeps
//   it as "the car's physics"); loadCarParams copies the vehicle's CarParams ("config/vehicles": radii, suspension,
//   friction, steering, drift numbers) into it, and update, which VehicleConfig::updateCars calls once a frame,
//   turns them into the body's matrix, velocity and spin (wheel rays, suspension, friction, steering, collisions).
//   Was Unk_020a58ac.
struct CarPhysics {
    // EVIDENCE: the car's own SurfaceParams-keyed numbers (loadCarParams copies CarParams'). Was unk_000.
    Unk_020a58ac_00 carSurfaceParams;
    // EVIDENCE: carSurfaceParams scaled by the SurfaceParams under most wheels (updateSurface). Was unk_018.
    Unk_020a58ac_00 surfaceParams;
    fx32 frontRadius;  // EVIDENCE: loadCarParams copies CarParams::frontRadius. Was unk_030.
    fx32 rearRadius;  // EVIDENCE: loadCarParams copies CarParams::rearRadius. Was unk_034.
    // EVIDENCE: -0x29fff (-0x257ff desert, -0x2cfff rally), added to velocityY (applyFrictionAndGravity). Was unk_038.
    s32 gravity;
    s32 unk_03C;
    s32 steerEffectSpeedFraction1;  // EVIDENCE: loadCarParams copies CarParams::steerEffectSpeedFraction1. Was unk_040.
    s32 steerEffectSpeedFraction2;  // EVIDENCE: loadCarParams copies CarParams::steerEffectSpeedFraction2. Was unk_044.
    s32 unk_048;
    s32 unk_04C;
    s32 steerWhenFast;  // EVIDENCE: loadCarParams copies CarParams::steerWhenFast. Was unk_050.
    fx32 steerSpeedMultiplier;  // EVIDENCE: loadCarParams copies CarParams::steerSpeedMultiplier. Was unk_054.
    s32 wheelSteerScale;  // EVIDENCE: 0.5; steering times it is the front wheels' angle (updateWheels). Was unk_058.
    s32 suspensionForceLinearY;  // EVIDENCE: loadCarParams copies CarParams::suspensionForceLinearY. Was unk_05C.
    s32 suspensionForceLinearXZ;  // EVIDENCE: loadCarParams copies CarParams::suspensionForceLinearXZ. Was unk_060.
    s32 suspensionFrictionLinear;  // EVIDENCE: loadCarParams copies CarParams::suspensionFrictionLinear. Was unk_064.
    s32 suspensionForceRoll;  // EVIDENCE: loadCarParams copies CarParams::suspensionForceRoll. Was unk_068.
    s32 suspensionForcePitch;  // EVIDENCE: loadCarParams copies CarParams::suspensionForcePitch. Was unk_06C.
    s32 angularFrictionYAir;  // EVIDENCE: loadCarParams copies CarParams::angularFrictionYAir. Was unk_070.
    s32 angularFrictionYHandbrake;  // EVIDENCE: loadCarParams copies CarParams::angularFrictionYHandbrake. Was unk_074.
    s32 unk_078;
    s32 angularFrictionXZAir;  // EVIDENCE: loadCarParams copies CarParams::angularFrictionXZAir. Was unk_07C.
    s32 angularFrictionXZGround;  // EVIDENCE: loadCarParams copies CarParams::angularFrictionXZGround. Was unk_080.
    s32 unk_084;
    // EVIDENCE: loadCarParams copies CarParams::collisionElasticity; collideCorner's restitution. Was unk_088.
    s32 collisionElasticity;
    s32 selfRightingTorque;  // EVIDENCE: loadCarParams copies CarParams::selfRightingTorque. Was unk_08C.
    s32 handbrakeFriction;  // EVIDENCE: loadCarParams copies CarParams::handbrakeFriction. Was unk_090.
    // EVIDENCE: loadCarParams copies CarParams::brakeFriction; getForwardFriction scales it by the brake. Was unk_094.
    s32 brakeFriction;
    // EVIDENCE: loadCarParams copies CarParams::frontWheel (left side; the right one is x negated). Was unk_098.
    Unk_020738a0_Vec frontWheel;
    Unk_020738a0_Vec rearWheel;  // EVIDENCE: loadCarParams copies CarParams::rearWheel. Was unk_0A4.
    Unk_020738a0_Vec unk_0B0;
    Unk_020738a0_Vec unk_0BC;
    s32 wheelTravelPhys;  // EVIDENCE: loadCarParams copies CarParams::wheelTravelPhys. Was unk_0C8.
    s32 wheelTravelVisualMin;  // EVIDENCE: loadCarParams copies CarParams::wheelTravelVisualMin. Was unk_0CC.
    s32 wheelTravelVisualMax;  // EVIDENCE: loadCarParams copies CarParams::wheelTravelVisualMax. Was unk_0D0.
    // EVIDENCE: the body's matrix: rows 0..2 side, up, forward, row 3 the position, moved by steerAndMove.
    //   Was unk_0D4.
    Unk_020a58ac_Mtx matrix;
    // EVIDENCE: set when any wheel touches (setWheelContact); friction and steering only then. Was unk_104.
    u8 onGround;
    u8 allWheelsOnGround;  // EVIDENCE: all four wheels touch (updateContacts). Was unk_105.
    u8 wheelOnGround[4];  // EVIDENCE: each wheel's setWheelContact result (updateContacts). Was unk_106.
    s32 unk_10C;
    s32 unk_110;
    s32 unk_114;
    u8 unk_118;
    s32 unk_11C;
    s32 unk_120;
    s32 unk_124;
    s32 unk_128;
    s32 unk_12C;
    s32 unk_130;
    s32 unk_134;
    s32 unk_138;
    s32 unk_13C;
    s32 unk_140;
    s32 unk_144;
    s32 unk_148;
    s32 unk_14C;
    s32 unk_150;
    std::vector<Unk_0205d438_Hit> wheelHits[8];  // EVIDENCE: each wheel's ray hits (castWheelRay). Was unk_154.
    // NOTE: hit lists: [0..3] the chassis corners' segments (castCornerSegment, collideCorner), [4] the ray up while
    //   upside down, [5] the ray down on loop surfaces (updateContacts); 6 and 7 unused here.
    std::vector<Unk_0205d438_Hit> unk_1B4[8];
    u8 landed;  // EVIDENCE: onGround now and not last frame (updateContacts). Was unk_214.
    fx32 invFrontRadius;  // EVIDENCE: 1 / frontRadius (init). Was unk_218.
    fx32 invRearRadius;  // EVIDENCE: 1 / rearRadius (init). Was unk_21C.
    s32 forwardSpeed;  // EVIDENCE: velocity . matrix row 2 (updateSteeringAndThrottle). Was unk_220.
    s32 sideSpeed;  // EVIDENCE: velocity . matrix row 0 (updateSteeringAndThrottle). Was unk_224.
    // EVIDENCE: velocityX..Z: the move per second; steerAndMove adds it times 1/60 s to the position. Was unk_228.
    s32 velocityX;
    s32 velocityY;  // EVIDENCE: see velocityX. Was unk_22C.
    s32 velocityZ;  // EVIDENCE: see velocityX. Was unk_230.
    s32 speedMagnitude;  // EVIDENCE: |velocity| (steerAndMove). Was unk_234.
    s32 topSpeed;  // EVIDENCE: Gearbox::getTopSpeed (rpmMax times the top gear's ratio). Was unk_238.
    s32 unk_23C;  // NOTE: grows by forwardSpeed * invFrontRadius / 60 (applyDriveForce): the front wheels' turn?
    s32 unk_240;  // NOTE: the same with invRearRadius
    std::vector<CarWheel*> wheels;  // EVIDENCE: the four CarWheel (createWheels). Was unk_244.
    // EVIDENCE: follows steerInput at steerRate, or as a spring (steerSpring, steerFriction); -1..1. Was unk_250.
    s32 steering;
    // EVIDENCE: loadCarParams copies CarParams::useSpringSteering; picks the spring in updateSteeringAndThrottle.
    //   Was unk_254.
    u8 useSpringSteering;
    s32 steeringSpeed;  // EVIDENCE: the spring's speed (updateSteeringAndThrottle). Was unk_258.
    s32 steerSpring;  // EVIDENCE: loadCarParams copies CarParams::steerSpring. Was unk_25C.
    s32 steerFriction;  // EVIDENCE: loadCarParams copies CarParams::steerFriction. Was unk_260.
    // EVIDENCE: angularVelocityX..Z: the spin; steerAndMove turns the matrix about it. Was unk_264.
    s32 angularVelocityX;
    s32 angularVelocityY;  // EVIDENCE: see angularVelocityX. Was unk_268.
    s32 angularVelocityZ;  // EVIDENCE: see angularVelocityX. Was unk_26C.
    u8 unk_270;
    s32 time;  // EVIDENCE: += 0x44 (1/60 s) per update. Was unk_274.
    s32 unk_278;
    u8 unk_27C;
    s32 unk_280;
    s32 unk_284;
    s32 unk_288;
    s32 unk_28C;
    s32 unk_290;
    s32 unk_294;
    // EVIDENCE: matrix copied at the end of update (last frame's, collideCorner's velocity). Was unk_298.
    Unk_020a58ac_Mtx prevMatrix;
    s32 steerRate;  // EVIDENCE: loadCarParams copies CarParams::steerRate. Was unk_2C8.
    MersenneTwister random;  // EVIDENCE: a random number generator (src/unk_0205d1ac.h), seeded with 0. Was unk_2CC.
    s32 unk_2E0;  // which row update makes again (0..3)
    // EVIDENCE: rises by powerSlideIncrement while braking and steering, falls by powerSlideDecrement; lowers the side
    //   friction. Was unk_2E4.
    s32 powerSlide;
    // EVIDENCE: the controls' first value, 0..1 (setControls; overlay 2's player: byte / 255). Was unk_2E8.
    s32 throttle;
    s32 brake;  // EVIDENCE: the controls' second value, 0..1 (setControls); passed to the gearbox negated. Was unk_2EC.
    // EVIDENCE: the controls' third value, -1..1 (setControls: s8 / 127); steering follows it. Was unk_2F0.
    s32 steerInput;
    u8 unk_2F4;
    s32 wheelSteerAngle;  // EVIDENCE: steering * wheelSteerScale, the front wheels' angle (updateWheels). Was unk_2F8.
    s32 frameCount;  // EVIDENCE: update counts it up. Was unk_2FC.
    // EVIDENCE: forwardSpeed / topSpeed (applyDriveForce); steerAndMove blends steering by it. Was unk_300.
    s32 speedFraction;
    // EVIDENCE: the player's PlayerCar (LocalPlayer::load sets it, src/unk_ov002_02111758.cpp); updateWheels gives it the
    //   wheels' matrices. Was unk_304.
    PlayerCarView* playerCar;
    Gearbox* gearbox;  // EVIDENCE: the Gearbox made from the same CarParams (loadCarParams). Was unk_308.
    u8 unk_30C;
    s32 unk_310;  // NOTE: CarParams::gearSpeed[0] / 2; below it, throttle and brake together give full drive
    u8 unk_314;
    u8 unk_315;  // VehicleConfig::updateCars calls update while it is set (overlay 2 sets it: func_020a0408)
    // EVIDENCE: the vehicle's name the constructor gets ("desert", "rally", ...; getCarParams). Was unk_318.
    Unk_020069b8 vehicleName;
    s32 unk_31C;  // NOTE: the drive passed to the gearbox (throttle, -brake, 1 on a boost; updateSteeringAndThrottle)
    s32 unk_320;
    s32 unk_324;
    // EVIDENCE: 1, speedBoostTorque on SURFACE_SpeedBoost, decays by speedTrapTorque on SURFACE_SpeedTrap.
    //   Was unk_328.
    fx32 torqueScale;
    s32 unk_32C;
    s32 framesOnGround;  // EVIDENCE: frames with a wheel touching (applyFrictionAndGravity). Was unk_330.
    s32 framesInAir;  // EVIDENCE: frames with no wheel touching (applyFrictionAndGravity). Was unk_334.
    u8 unk_338;
    u8 unk_339;
    u8 unk_33A;
    // EVIDENCE: loadCarParams copies CarParams::airTurnDecay; airTurnStep *= it (applyAirControl). Was unk_33C.
    fx32 airTurnDecay;
    // EVIDENCE: starts at airTurnFactor in the air; Left/Right add it to the spin (applyAirControl). Was unk_340.
    fx32 airTurnStep;
    fx32 airTurnFactor;  // EVIDENCE: loadCarParams copies CarParams::airTurnFactor. Was unk_344.
    // EVIDENCE: loadCarParams copies CarParams::airBrakeFactor; B/Down in the air (applyAirControl). Was unk_348.
    fx32 airBrakeFactor;
    // EVIDENCE: loadCarParams copies CarParams::airDragFactor; in the air without A (applyAirControl). Was unk_34C.
    fx32 airDragFactor;
    Unk_020738a0_Vec unk_350;  // the velocity when applyAirControl started
    Unk_020738a0_Vec unk_35C;  // row 2 then
    // EVIDENCE: a wheel on surface 7, SURFACE_SpeedBoost (updateSurface; torqueScale = speedBoostTorque). Was unk_368.
    u8 onSpeedBoost;
    // EVIDENCE: a wheel on surface 8, SURFACE_SpeedTrap (updateSurface; speedTrapTorque decays torqueScale).
    //   Was unk_369.
    u8 onSpeedTrap;
    // EVIDENCE: a wheel on surface 9, SURFACE_LoopDeLoop (updateSurface; gravity leans to the track). Was unk_36A.
    u8 onLoopDeLoop;
    u8 unk_36B;  // NOTE: a wheel on surface 10 (loop-like, no name in the SURFACE_ table; unk_3F4 counts its frames)
    u8 atBounds;  // EVIDENCE: set when steerAndMove clamps the position to the track's bounds. Was unk_36C.
    u8 unk_36D[0x370 - 0x36d];
    // EVIDENCE: loadCarParams copies CarParams::chassisExtentRightFront. Was unk_370.
    Unk_020738a0_Vec chassisRightFront;
    // EVIDENCE: CarParams::chassisExtentRightFront with x negated (loadCarParams). Was unk_37C.
    Unk_020738a0_Vec chassisLeftFront;
    // EVIDENCE: loadCarParams copies CarParams::chassisExtentRightRear. Was unk_388.
    Unk_020738a0_Vec chassisRightRear;
    // EVIDENCE: CarParams::chassisExtentRightRear with x negated (loadCarParams). Was unk_394.
    Unk_020738a0_Vec chassisLeftRear;
    s32 unk_3A0;
    fx32 unk_3A4;
    s32 unk_3A8;
    // EVIDENCE: grows with speedMagnitude * bodyRollMultiplier * the yaw damping, clamped to bodyRollMax; tilts the
    //   model (applySuspension). Was unk_3AC.
    s32 bodyRoll;
    s32 bodyRollMultiplier;  // EVIDENCE: loadCarParams copies CarParams::bodyRollMultiplier. Was unk_3B0.
    s32 bodyRollMax;  // EVIDENCE: loadCarParams copies CarParams::bodyRollMax. Was unk_3B4.
    // EVIDENCE: loadCarParams copies CarParams::centreOfGravityInZ; in the air applySuspension turns the body about
    //   row 0 by it. Was unk_3B8.
    s32 centreOfGravityInZ;
    s32 speedBoostTorque;  // EVIDENCE: loadCarParams copies CarParams::speedBoostTorque. Was unk_3BC.
    s32 speedTrapTorque;  // EVIDENCE: loadCarParams copies CarParams::speedTrapTorque. Was unk_3C0.
    s32 steerBrakeFriction;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeFriction. Was unk_3C4.
    s32 steerBrakeFrictionLow;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeFrictionLow. Was unk_3C8.
    s32 steerBrakeFrictionHigh;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeFrictionHigh. Was unk_3CC.
    s32 steerBrakeRamp;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeRamp. Was unk_3D0.
    s32 unk_3D4;
    // EVIDENCE: builds while steering hard, decays by driftEnergyDecay, pushes along row 2 (steerAndMove).
    //   Was unk_3D8.
    s32 driftEnergy;
    s32 driftForwardMultiplier;  // EVIDENCE: loadCarParams copies CarParams::driftForwardMultiplier. Was unk_3DC.
    s32 driftEnergyDecay;  // EVIDENCE: loadCarParams copies CarParams::driftEnergyDecay. Was unk_3E0.
    s32 powerSlideIncrement;  // EVIDENCE: loadCarParams copies CarParams::powerSlideIncrement. Was unk_3E4.
    s32 powerSlideDecrement;  // EVIDENCE: loadCarParams copies CarParams::powerSlideDecrement. Was unk_3E8.
    u8 upsideDown;  // EVIDENCE: matrix row 1 points down (updateContacts). Was unk_3EC.
    s32 unk_3F0;
    s32 unk_3F4;
    u8 unk_3F8;
    u8 unk_3F9;
    u8 isDesert;  // EVIDENCE: the name is "desert" (constructor). Was unk_3FA.
    u8 isRally;  // EVIDENCE: the name is "rally" (constructor). Was unk_3FB.

    CarPhysics(const Unk_020069b8& id);
    ~CarPhysics();
    void update();
    void reset();

    // The physics steps (0x020a0444..0x020a5320), in the order update calls them: updateSurface,
    // updateSteeringAndThrottle, applyDriveForce, applyFrictionAndGravity, steerAndMove, applyAirControl,
    // updateContacts, applySuspension, updateWheels.
    void updateSurface();
    void applyAirControl();
    void castCornerSegment(int i, const Unk_020738a0_Vec& to, const Unk_020738a0_Vec& from);
    u8 setWheelContact(CarWheel* w, const std::vector<Unk_0205d438_Hit>& hits);
    void castWheelRay(CarWheel* w, std::vector<Unk_0205d438_Hit>* hits);
    void updateContacts();
    void collideCorner(int i, const Unk_020738a0_Vec& p);
    void updateWheels();
    void loadCarParams(const Unk_020069b8& id);
    void init(const Unk_020069b8& id);
    void setMatrix(const MtxFx43* m, BOOL withWheels);
    void createWheels();
    void updateSteeringAndThrottle();
    void applySuspension();
    void steerAndMove();
    void applyFrictionAndGravity();
    fx32 getForwardFriction();
    void applyDriveForce();
};

#endif
