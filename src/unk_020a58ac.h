// CarPhysics (0x3fc bytes): the object the vehicle settings make per vehicle (src/unk_020a863c.cpp,
// VehicleConfig::createCar, from an id). Its functions are src/unk_020a58ac.cpp (0x020a0444..0x020a6050) and four
// small ones in src/unk_020a0350.cpp; update calls the physics steps in turn once a frame.
//
// What the code shows: matrix is the body's matrix (four rows; update makes one of the first three rows again from
// the other two, a different one each frame, and copies the matrix to prevMatrix); wheelHits and bodyHits are two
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
// track). 10 (onSurface10) behaves like 9 but has no name in the table (it is where "SURFACE_Count" falls).
#ifndef UNK_020A58AC_H
#define UNK_020A58AC_H

#include <nitro.h>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0205d1ac.h"
#include "unk_0205d438.h"

// normalize, cross and operator= are called, not inlined, in update: the compiler does not inline a call made
// inside a function it inlines (RowMtx43::fixRow there; docs/2026-12-09_object_020a0330_notes.md).

// The game's vector (src/unk_020567e0.cpp has the same class; its normalize is the copy the link keeps).
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    FxVec3(const FxVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    FxVec3& operator+=(const FxVec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    fx32 dot(const FxVec3& other) const {
        return FX32_CAST(((s64)x * other.x + (s64)y * other.y + (s64)z * other.z + 0x800LL) >> FX32_SHIFT);
    }
    FxVec3& operator=(const FxVec3& o);
    FxVec3& normalize();
    FxVec3 cross(const FxVec3& b) const;
};

// ARM code in the ROM (copies after update; the normalize the link keeps is src/unk_020567e0.cpp's, Thumb).
#include <nitro/code32.h>
inline FxVec3& FxVec3::operator=(const FxVec3& o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
}

inline FxVec3& FxVec3::normalize() {
    if (x == 0 && y == 0 && z == 0) {
        x = 0;
        y = 0;
        z = FX32_ONE;
    } else {
        VEC_Normalize(this, this);
    }
    return *this;
}

inline FxVec3 FxVec3::cross(const FxVec3& b) const {
    FxVec3 d;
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
FxVec3 operator*(T s, const FxVec3& v) {
    return FxVec3(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

// A matrix as four rows.
// EVIDENCE: a MtxFx43 seen as four FxVec3 rows, as src/unk_020567e0.cpp's RowMtx43 (the same name: each unit has
//   its own copy of the declaration); CarPhysics::matrix and the wheels' positions. Was Unk_020a58ac_Mtx.
struct RowMtx43 {
    FxVec3 row0;
    FxVec3 row1;
    FxVec3 row2;
    FxVec3 row3;

    // One of the first three rows made again from the other two (update, a different one each frame).
    void fixRow(s32 step) {
        switch (step) {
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

// CarPhysics' carSurfaceParams / surfaceParams are SurfaceParams (src/unk_020ffca8_car.h, included here after this
// header's FxVec3, as that header asks); CarPhysics::reset copies carSurfaceParams to surfaceParams.
// EVIDENCE: the same layout (five fx32 and the byte `loaded`) and the same five numbers: loadCarParams copies
//   CarParams' sideFriction, steerWhenFast, steerWhenSlow, angularFrictionYGround, normalDrivingFriction into them
//   in that order; updateSurface scales each by the SurfaceParams field of the same name; the byte is only cleared
//   by the constructor. They were the separate type CarSurfaceParams (Unk_020a58ac_00, now merged; the old names are
//   on SurfaceParams); the ROM is the same with one type.
#include "unk_020ffca8_car.h"

// One of the car's four wheels (0x48 bytes; constructor 0x020a037c, reset 0x020a0350, the destructor 0x020a0378 is
// empty; its per-frame methods are ITCM code, src/unk_020a0350.cpp).
// EVIDENCE: CarPhysics::createWheels makes four, from the front wheel (frontWheel, frontRadius) twice and the rear
//   wheel (rearWheel, rearRadius) twice, the second of each pair with x negated; each casts the ray down
//   (castWheelRay), its compression pushes the body (applySuspension), and updateWheels turns it by the car's speed
//   over its radius and gives overlay 2's car model its matrix. Was Unk_020a58ac_244.
struct CarWheel {
    u8 touching;  // EVIDENCE: setWheelContact sets it when the ray's hit is closer than the rest length. Was unk_00.
    FxVec3 contactNormal;  // EVIDENCE: setWheelContact copies the hit's normal. Was unk_04.
    // EVIDENCE: the wheel's place for the model: frontWheel/rearWheel (createWheels); getVisualPosition starts from
    //   it. Was unk_10.
    FxVec3 visualPos;
    // EVIDENCE: the wheel's place for the ray and the force: frontWheelPhysicsPos/rearWheelPhysicsPos
    //   (createWheels); getPhysicsPosition starts from it (castWheelRay, applySuspension). Was unk_1C.
    FxVec3 physicsPos;
    s32 compression;  // EVIDENCE: 0x1800 less the hit's distance (setWheelContact); applySuspension pushes by it.
                      //   Was unk_28.
    // EVIDENCE: the same depth before clampCompression (setWheelContact stores it to both, then clamps compression).
    //   Was unk_2C.
    s32 rawCompression;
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

    CarWheel(const FxVec3& visualPos_, const FxVec3& physicsPos_, s32 travel_, s32 radius_, s32 visualTravelMin_, s32 visualTravelMax_);
    ~CarWheel();
    void reset();
    void spin(fx32 speed);
    // EVIDENCE: physicsPos (the wheel's place for the ray and the force) through the car's matrix m: castWheelRay's start
    //   point; the counterpart of getVisualPosition. (applySuspension reads physicsPos itself, not through this.)
    //   Was func_01fff308.
    //   Workbench sessions 20261123-000950, 20261210-141258/141300: its only caller is castWheelRay, 4 calls per car
    //   step (15276 = 4 x 3819 CarPhysics::update).
    FxVec3 getPhysicsPosition(const RowMtx43& carMatrix);
    s32 getVisualCompression();  // compression kept between visualTravelMin and visualTravelMax
    FxVec3 getVisualPosition(const RowMtx43& carMatrix);
    void clampCompression();
};

// EVIDENCE: main's view of overlay 2's PlayerCar (src/unk_ov002_0210bdfc.cpp; CarPhysics::playerCar is the
//   player's car, cast); its two methods are PlayerCar's, defined in overlay 2 under this class's name. Was
//   Unk_020a58ac_304.
struct PlayerCarView {
    u8 unk_00[0x27c];
    // EVIDENCE: the body model's height (see src/unk_ov002_0210bdfc.cpp); updateContacts raises the corners'
    //   segments by half of it. Was unk_27C.
    fx32 modelSizeY;
    u8 unk_280[0x28c - 0x280];
    fx32 wheelStep;  // EVIDENCE: see src/unk_ov002_0210bdfc.cpp; updateWheels: the wheels' turn this frame. Was unk_28C.
    fx32 steering;  // EVIDENCE: see src/unk_ov002_0210bdfc.cpp; updateWheels: CarPhysics::steering. Was unk_290.
    u8 unk_294[0x2b8 - 0x294];
    fx32 bodyRoll;  // EVIDENCE: see src/unk_ov002_0210bdfc.cpp; applySuspension: CarPhysics::bodyRoll. Was unk_2B8.

    // EVIDENCE: wheel i's matrix (with its roll), whether it touches, its surface and visual compression, kept
    //   by PlayerCar for wheels[i] (CarPhysics::updateWheels). Was func_0210bfb8.
    void setWheel(int wheelIndex, const MtxFx43* wheelMatrix, u8 contact, s32 surface, s32 compression);
    // EVIDENCE: wheel hubMatrixIndex's matrix without the roll, which PlayerCar copies to hubs[hubMatrixIndex]. Was func_0210c00c.
    void setHubMatrix(int wheelIndex, const MtxFx43* hubMatrix);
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
    void update(fx32 speed_, fx32 drive, fx32 upY);
    void reset();
};

// EVIDENCE: one car's physics. VehicleConfig::createCar makes one per vehicle name (overlay 2's driving player keeps
//   it as "the car's physics"); loadCarParams copies the vehicle's CarParams ("config/vehicles": radii, suspension,
//   friction, steering, drift numbers) into it, and update, which VehicleConfig::updateCars calls once a frame,
//   turns them into the body's matrix, velocity and spin (wheel rays, suspension, friction, steering, collisions).
//   Was Unk_020a58ac.
struct CarPhysics {
    // EVIDENCE: the car's own SurfaceParams-keyed numbers (loadCarParams copies CarParams'). Was unk_000.
    SurfaceParams carSurfaceParams;
    // EVIDENCE: carSurfaceParams scaled by the SurfaceParams under most wheels (updateSurface). Was unk_018.
    SurfaceParams surfaceParams;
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
    FxVec3 frontWheel;
    FxVec3 rearWheel;  // EVIDENCE: loadCarParams copies CarParams::rearWheel. Was unk_0A4.
    // EVIDENCE: loadCarParams copies frontWheel; createWheels gives it to the front wheels as their physicsPos (the
    //   ray's and the force's place; frontWheel is their visualPos). Was unk_0B0.
    FxVec3 frontWheelPhysicsPos;
    // EVIDENCE: the same for the rear wheels (rearWheel). Was unk_0BC.
    FxVec3 rearWheelPhysicsPos;
    s32 wheelTravelPhys;  // EVIDENCE: loadCarParams copies CarParams::wheelTravelPhys. Was unk_0C8.
    s32 wheelTravelVisualMin;  // EVIDENCE: loadCarParams copies CarParams::wheelTravelVisualMin. Was unk_0CC.
    s32 wheelTravelVisualMax;  // EVIDENCE: loadCarParams copies CarParams::wheelTravelVisualMax. Was unk_0D0.
    // EVIDENCE: the body's matrix: rows 0..2 side, up, forward, row 3 the position, moved by steerAndMove.
    //   Was unk_0D4.
    RowMtx43 matrix;
    // EVIDENCE: set when any wheel touches (setWheelContact); friction and steering only then. Was unk_104.
    u8 onGround;
    u8 allWheelsOnGround;  // EVIDENCE: all four wheels touch (updateContacts). Was unk_105.
    u8 wheelOnGround[4];  // EVIDENCE: each wheel's setWheelContact result (updateContacts). Was unk_106.
    // EVIDENCE: collisionPushX..Z: collideCorner adds the hit's normal (flattened, times its depth); steerAndMove moves
    //   the car by velocity plus it; it decays (applyFrictionAndGravity). Was unk_10C.
    s32 collisionPushX;
    s32 collisionPushY;  // EVIDENCE: see collisionPushX. Was unk_110.
    s32 collisionPushZ;  // EVIDENCE: see collisionPushX. Was unk_114.
    u8 unk_118;  // NOTE: cleared by updateContacts, never set here; while set applySuspension keeps timeSincePlaced at 0
    // EVIDENCE: the time since the car was placed: setMatrix and reset clear it, applySuspension adds 0x44 (1/60 s) a
    //   call (unless unk_118); the settleMove sum runs while it is < 0x19a. Workbench session 20261217-141502 (the car at
    //   0x0222f0d0, this field 0x0222f1ec): 0x1fad0 before the respawn, reset's 0 at f12696 (also at f12895 and f12896), then
    //   applySuspension's steps: 0x44..0x154 within f12696, ..0x484 at the end of f12697 (several physics steps a frame
    //   while the car is placed), then +0x44 a frame (0x4c8 f12698, 0x6a4 f12705; 0xd04 is f12729's). Was unk_11C.
    s32 timeSincePlaced;
    // EVIDENCE: collisionImpulseX..Z: collideCorner adds each corner's impulse along the hit's normal (over the mass);
    //   updateContacts adds their average to velocity. Was unk_120.
    s32 collisionImpulseX;
    s32 collisionImpulseY;  // EVIDENCE: see collisionImpulseX. Was unk_124.
    s32 collisionImpulseZ;  // EVIDENCE: see collisionImpulseX. Was unk_128.
    // EVIDENCE: collisionSpinX..Z: collideCorner adds a spin after 8 frames in the air; updateContacts adds the average
    //   to angularVelocity. Was unk_12C.
    s32 collisionSpinX;
    s32 collisionSpinY;  // EVIDENCE: see collisionSpinX. Was unk_130.
    s32 collisionSpinZ;  // EVIDENCE: see collisionSpinX. Was unk_134.
    // EVIDENCE: the corners that hit this frame (collideCorner counts them; updateContacts divides by it).
    //   Was unk_138.
    s32 collisionCount;
    // EVIDENCE: collisionNormalX..Z: the sum of the hits' normals (collideCorner), averaged by updateContacts, which
    //   takes velocity's part along it out; LocalPlayer::update's collision sound uses it. Was unk_13C.
    s32 collisionNormalX;
    s32 collisionNormalY;  // EVIDENCE: see collisionNormalX. Was unk_140.
    s32 collisionNormalZ;  // EVIDENCE: see collisionNormalX. Was unk_144.
    // EVIDENCE: collisionPointX..Z: the last corner hit's point (collideCorner); LocalPlayer::update places the
    //   collision sound by it. Was unk_148.
    s32 collisionPointX;
    s32 collisionPointY;  // EVIDENCE: see collisionPointX. Was unk_14C.
    s32 collisionPointZ;  // EVIDENCE: see collisionPointX. Was unk_150.
    std::vector<CollisionHit> wheelHits[8];  // EVIDENCE: each wheel's ray hits (castWheelRay). Was unk_154.
    // EVIDENCE: the body's (not the wheels') segment hits: [0..3] the chassis corners' segments (castCornerSegment,
    //   collideCorner), [4] the ray up while upside down, [5] the ray down on loop surfaces (updateContacts); 6 and 7
    //   unused here. Was unk_1B4.
    std::vector<CollisionHit> bodyHits[8];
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
    // EVIDENCE: grows by forwardSpeed * invFrontRadius / 60 (applyDriveForce): the distance over the radius, the
    //   front wheels' turn (not wrapped; nothing here reads it). Was unk_23C.
    s32 frontWheelAngle;
    s32 rearWheelAngle;  // EVIDENCE: the same with invRearRadius. Was unk_240.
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
    // NOTE: unk_270, unk_278, unk_27C: only written (constructor and reset clear them; setMatrix clears unk_270/unk_278
    //   and sets unk_27C); nothing reads them, and session 20261217-125958 shows no other writer. Sessions
    //   20261217-141502..-143328: at every respawn/restart reset writes unk_27C 0 and setMatrix 1 (16 times), nothing else.
    u8 unk_270;
    s32 time;  // EVIDENCE: += 0x44 (1/60 s) per update. Was unk_274.
    s32 unk_278;
    u8 unk_27C;
    s32 lastUprightTime;  // EVIDENCE: the last time matrix row 1 pointed up (applySuspension stores time while it does). Was unk_280.
    // NOTE: the last time (time) when not exactly 1 or 2 wheels touched (applySuspension); nothing here reads it.
    //   Sessions 20261217-141502..-143328: follows time nearly every frame; reset clears it.
    s32 unk_284;
    // EVIDENCE: settleTime, settleMoveX..Z: applySuspension sums the position's change (matrix row 3 - prevMatrix's)
    //   into settleMoveX..Z, settleTime counting the time, while timeSincePlaced < 0x19a (the first 6 applySuspension
    //   steps after setMatrix/reset), else clears them; nothing here reads them. Workbench session 20261217-141502
    //   (respawn X): settleTime 0x44..0x154 within f12696, 0x198 then 0 in f12697, the same steps that take
    //   timeSincePlaced from 0 to 0x1dc; settleMoveY small negatives (the drop onto the track).
    //   Was unk_288 (unk_28C, unk_290, unk_294).
    s32 settleTime;
    s32 settleMoveX;  // EVIDENCE: see settleTime. Was unk_28C.
    s32 settleMoveY;  // EVIDENCE: see settleTime. Was unk_290.
    s32 settleMoveZ;  // EVIDENCE: see settleTime. Was unk_294.
    // EVIDENCE: matrix copied at the end of update (last frame's, collideCorner's velocity). Was unk_298.
    RowMtx43 prevMatrix;
    s32 steerRate;  // EVIDENCE: loadCarParams copies CarParams::steerRate. Was unk_2C8.
    MersenneTwister random;  // EVIDENCE: a random number generator (src/unk_0205d1ac.h), seeded with 0. Was unk_2CC.
    s32 fixRowIndex;  // EVIDENCE: update passes it to matrix.fixRow, then steps it 0..3. Was unk_2E0.
    // EVIDENCE: rises by powerSlideIncrement while braking and steering, falls by powerSlideDecrement; lowers the side
    //   friction. Was unk_2E4.
    s32 powerSlide;
    // EVIDENCE: the controls' first value, 0..1 (setControls; overlay 2's player: byte / 255). Was unk_2E8.
    s32 throttle;
    s32 brake;  // EVIDENCE: the controls' second value, 0..1 (setControls); passed to the gearbox negated. Was unk_2EC.
    // EVIDENCE: the controls' third value, -1..1 (setControls: s8 / 127); steering follows it. Was unk_2F0.
    s32 steerInput;
    u8 unk_2F4;  // NOTE: the controls' byte (CarControls unk_0C, setControls); only cleared here
    s32 wheelSteerAngle;  // EVIDENCE: steering * wheelSteerScale, the front wheels' angle (updateWheels). Was unk_2F8.
    s32 frameCount;  // EVIDENCE: update counts it up. Was unk_2FC.
    // EVIDENCE: forwardSpeed / topSpeed (applyDriveForce); steerAndMove blends steering by it. Was unk_300.
    s32 speedFraction;
    // EVIDENCE: the player's PlayerCar (LocalPlayer::load sets it, src/unk_ov002_02111758.cpp); updateWheels gives it the
    //   wheels' matrices. Was unk_304.
    PlayerCarView* playerCar;
    Gearbox* gearbox;  // EVIDENCE: the Gearbox made from the same CarParams (loadCarParams). Was unk_308.
    // EVIDENCE: set when a chassis corner hit something this frame (collideCorner; updateContacts clears it);
    //   LocalPlayer::update then plays a collision sound. Was unk_30C.
    u8 collided;
    // EVIDENCE: CarParams::gearSpeed[0] / 2 (loadCarParams); below it, throttle and brake together give full drive
    //   (updateSteeringAndThrottle). Was unk_310.
    s32 halfFirstGearSpeed;
    u8 unk_314;  // NOTE: updateWheels hands playerCar the wheels only while set; reset sets it, nothing clears it (session 20261217-143328: the constructor's 1 only)
    // EVIDENCE: VehicleConfig::updateCars calls update only while it is set; LocalPlayer::setActive passes its flag
    //   through setCarActive. Was unk_315.
    u8 active;
    // EVIDENCE: the vehicle's name the constructor gets ("desert", "rally", ...; getCarParams). Was unk_318.
    Unk_020069b8 vehicleName;
    // EVIDENCE: the drive passed to Gearbox::update (throttle, -brake, 1 on a boost or a standing start;
    //   updateSteeringAndThrottle). Was unk_31C.
    s32 drive;
    // EVIDENCE: drive when a wheel first touched SURFACE_SpeedTrap (updateSurface); the drive on the trap unless
    //   braking; corner hits lower it. Was unk_320. Session 20261217-135014: 0 for the test car dropped standing on a
    //   trap (f10817), and the drive stayed 0 on it (updateSteeringAndThrottle).
    s32 speedTrapDrive;
    s32 unk_324;  // NOTE: -0x1fff from the constructor and reset; nothing reads or otherwise writes it (also in sessions 20261217-125958, -143328)
    // EVIDENCE: 1, speedBoostTorque on SURFACE_SpeedBoost, decays by speedTrapTorque on SURFACE_SpeedTrap.
    //   Was unk_328. Session 20261217-135014: on a trap 4096 -> 3481 -> 2958 -> ... (x 3481/4096 a step, f10977..10978).
    fx32 torqueScale;
    // EVIDENCE: the sizes of this frame's corner impulses and spins added up (collideCorner; updateContacts clears
    //   it). Was unk_32C.
    s32 collisionMagnitude;
    s32 framesOnGround;  // EVIDENCE: frames with a wheel touching (applyFrictionAndGravity). Was unk_330.
    s32 framesInAir;  // EVIDENCE: frames with no wheel touching (applyFrictionAndGravity). Was unk_334.
    // EVIDENCE: set once applyAirControl starts (it then takes airTurnStep, airStartVelocity, airStartForward),
    //   cleared on the ground. Was unk_338.
    u8 airControlStarted;
    // EVIDENCE: Left (0x20) was held first in the air: Left turns the car (applyAirControl). Was unk_339.
    u8 airTurnLeft;
    // EVIDENCE: Right (0x10) was held first in the air: Right turns the car (applyAirControl). Was unk_33A.
    u8 airTurnRight;
    // EVIDENCE: loadCarParams copies CarParams::airTurnDecay; airTurnStep *= it (applyAirControl). Was unk_33C.
    fx32 airTurnDecay;
    // EVIDENCE: starts at airTurnFactor in the air; Left/Right add it to the spin (applyAirControl). Was unk_340.
    fx32 airTurnStep;
    fx32 airTurnFactor;  // EVIDENCE: loadCarParams copies CarParams::airTurnFactor. Was unk_344.
    // EVIDENCE: loadCarParams copies CarParams::airBrakeFactor; B/Down in the air (applyAirControl). Was unk_348.
    fx32 airBrakeFactor;
    // EVIDENCE: loadCarParams copies CarParams::airDragFactor; in the air without A (applyAirControl). Was unk_34C.
    fx32 airDragFactor;
    // EVIDENCE: the velocity when applyAirControl started; air braking and drag stop before reversing it. Was unk_350.
    FxVec3 airStartVelocity;
    FxVec3 airStartForward;  // EVIDENCE: matrix row 2 when applyAirControl started. Was unk_35C.
    // EVIDENCE: a wheel on surface 7, SURFACE_SpeedBoost (updateSurface; torqueScale = speedBoostTorque). Was unk_368.
    u8 onSpeedBoost;
    // EVIDENCE: a wheel on surface 8, SURFACE_SpeedTrap (updateSurface; speedTrapTorque decays torqueScale).
    //   Was unk_369. Session 20261217-135014: set with all wheels on 8 (f10817; again f10977 after reset).
    u8 onSpeedTrap;
    // EVIDENCE: a wheel on surface 9, SURFACE_LoopDeLoop (updateSurface; gravity leans to the track). Was unk_36A.
    //   Session 20261217-131449 (StadiumB3's loop): LocalPlayer::update turns the loop camera on by it at f12382.
    u8 onLoopDeLoop;
    // EVIDENCE: a wheel on surface 10 (updateSurface; loop-like: gravity toward the track, the speed cap and the loop ray as onLoopDeLoop, but not the loop camera; no
    //   name in the SURFACE_ table; surface10Frames counts its frames). No session reached it. Was unk_36B.
    u8 onSurface10;
    u8 atBounds;  // EVIDENCE: set when steerAndMove clamps the position to the track's bounds. Was unk_36C.
    u8 unk_36D[0x370 - 0x36d];
    // EVIDENCE: loadCarParams copies CarParams::chassisExtentRightFront. Was unk_370.
    FxVec3 chassisRightFront;
    // EVIDENCE: CarParams::chassisExtentRightFront with x negated (loadCarParams). Was unk_37C.
    FxVec3 chassisLeftFront;
    // EVIDENCE: loadCarParams copies CarParams::chassisExtentRightRear. Was unk_388.
    FxVec3 chassisRightRear;
    // EVIDENCE: CarParams::chassisExtentRightRear with x negated (loadCarParams). Was unk_394.
    FxVec3 chassisLeftRear;
    // EVIDENCE: groundNormalX..Z: the touching wheels' contact normals averaged, kept while none touches; (0, 1, 0)
    //   after reset; gravity leans along it on loops (applyFrictionAndGravity). Was unk_3A0.
    s32 groundNormalX;
    fx32 groundNormalY;  // EVIDENCE: see groundNormalX. Was unk_3A4.
    s32 groundNormalZ;  // EVIDENCE: see groundNormalX. Was unk_3A8.
    // EVIDENCE: grows with speedMagnitude * bodyRollMultiplier * the yaw damping, clamped to bodyRollMax; tilts the
    //   model (applySuspension). Was unk_3AC.
    s32 bodyRoll;
    s32 bodyRollMultiplier;  // EVIDENCE: loadCarParams copies CarParams::bodyRollMultiplier. Was unk_3B0.
    s32 bodyRollMax;  // EVIDENCE: loadCarParams copies CarParams::bodyRollMax. Was unk_3B4.
    // EVIDENCE: loadCarParams copies CarParams::centreOfGravityInZ; in the air applySuspension turns the body about
    //   row 0 by it. Was unk_3B8.
    s32 centreOfGravityInZ;
    s32 speedBoostTorque;  // EVIDENCE: loadCarParams copies CarParams::speedBoostTorque. Was unk_3BC.
    s32 speedTrapTorque;  // EVIDENCE: loadCarParams copies CarParams::speedTrapTorque. Was unk_3C0. 3481 in session 20261217-135014.
    s32 steerBrakeFriction;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeFriction. Was unk_3C4.
    s32 steerBrakeFrictionLow;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeFrictionLow. Was unk_3C8.
    s32 steerBrakeFrictionHigh;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeFrictionHigh. Was unk_3CC.
    s32 steerBrakeRamp;  // EVIDENCE: loadCarParams copies CarParams::steerBrakeRamp. Was unk_3D0.
    // EVIDENCE: follows steering at steerBrakeRamp (steerAndMove); getForwardFriction scales steerBrakeFriction by
    //   its size. Was unk_3D4.
    s32 rampedSteering;
    // EVIDENCE: builds while steering hard, decays by driftEnergyDecay, pushes along row 2 (steerAndMove).
    //   Was unk_3D8.
    s32 driftEnergy;
    s32 driftForwardMultiplier;  // EVIDENCE: loadCarParams copies CarParams::driftForwardMultiplier. Was unk_3DC.
    s32 driftEnergyDecay;  // EVIDENCE: loadCarParams copies CarParams::driftEnergyDecay. Was unk_3E0.
    s32 powerSlideIncrement;  // EVIDENCE: loadCarParams copies CarParams::powerSlideIncrement. Was unk_3E4.
    s32 powerSlideDecrement;  // EVIDENCE: loadCarParams copies CarParams::powerSlideDecrement. Was unk_3E8.
    u8 upsideDown;  // EVIDENCE: matrix row 1 points down (updateContacts). Was unk_3EC.
    // EVIDENCE: upside down, the height of the ground above (bodyHits[4]'s first hit + 1, updateContacts); steerAndMove
    //   keeps the car from sinking below it. Was unk_3F0.
    s32 upsideDownFloorY;
    // EVIDENCE: frames with onSurface10 set (updateSurface counts, else 0); past 6 the corners are not cast nor
    //   collided. Was unk_3F4.
    s32 surface10Frames;
    // EVIDENCE: set while the loop ray (bodyHits[5]) is queued (updateContacts), cleared once its hit is used.
    //   Was unk_3F8.
    u8 loopRayQueued;
    // EVIDENCE: set when steerAndMove stops the upside-down car on upsideDownFloorY; then it does not move or turn
    //   and the wheels and corner hits do not push it (steerAndMove, applySuspension, updateContacts). Was unk_3F9.
    u8 restingUpsideDown;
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
    void castCornerSegment(int corner, const FxVec3& roofPoint, const FxVec3& cornerPoint);
    u8 setWheelContact(CarWheel* wheel, const std::vector<CollisionHit>& hits);
    void castWheelRay(CarWheel* wheel, std::vector<CollisionHit>* hits);
    void updateContacts();
    void collideCorner(int corner, const FxVec3& cornerPos);
    void updateWheels();
    void loadCarParams(const Unk_020069b8& id);
    void init(const Unk_020069b8& id);
    void setMatrix(const MtxFx43* matrix_, BOOL withWheels);
    void createWheels();
    void updateSteeringAndThrottle();
    void applySuspension();
    void steerAndMove();
    void applyFrictionAndGravity();
    fx32 getForwardFriction();
    void applyDriveForce();
};

#endif
