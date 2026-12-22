// 0x020a0444..0x020a6050 (.text), 0x020e1e68..0x020e1f48 (.data: the wheels' turn cap and the string pool):
// CarPhysics (src/car/car_physics.h), the vehicle's physics, ARM. One translation unit: the string pool runs from the
// surfaces' names (no code loads them) to "desert", "rally" and "vector length error" without a gap, and 0x020a5ca4
// (operator*), which only the physics functions call, sits among the template copies at the end.
//
// The constructor clears the fields, reserves room for four hits in each of the 16 hit lists, sets isDesert or isRally
// when the id is "desert" or "rally", then calls init and seeds the generator with 0. reset resets
// most fields; update is the per-frame step, which calls the physics steps (updateSurface .. updateWheels).
// See docs/2026-12-09_object_020a0330_notes.md.
//
// Linked; every function matches from C.
#include <nitro.h>

// The object has no data of src/resources/name_table.h's add.
#define UNK_020069B8_NO_FUNC_02044DB4
#include "car_physics.h"
#include "input.h"
#include "car_params.h"

// The collision world's interface (src/collision/collision_world.h); only its slot 10 is called here.
struct CollisionWorldBase {
    virtual ~CollisionWorldBase();
    virtual void createSphere();
    virtual void createBox();
    virtual void createPlane();
    virtual void createTrimesh();
    virtual void createTrimeshWithGrid();
    virtual void collideShapes();
    virtual void castSegment();
    virtual void setQueryMasks(u32 mask, u32 exclude);
    virtual void queueSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits);
    virtual void castQueuedSegments();
};
template <class T>
struct CollisionWorldHolder {
    static T* s_instance;
};

#include <nitro/code32.h>

// A field triple (velocityX.., angularVelocityX..) as a vector.
#define V3(f) (*(FxVec3*)&(f))

// numer / denom, 0 when denom is 0 (both read before the test).
// Was func_020a0350_div: CarWheel::reset's division helper — numer/denom, returning 0 when denom is 0.
static inline fx32 reset_div(fx32 numer, fx32 denom) {
    return denom == 0 ? 0 : FX_Div(numer, denom);
}

extern "C" s32 framesPerSecond;

// .data 0x020e1e68 (0x333): the cap of the wheels' turn that 0x020a25a8 gives overlay 2's object.
// EVIDENCE: the same cap (+-0x333) on the turn CarPhysics gives playerCar->wheelStep (speed * 0x44 / the front wheel's
//   radius). The same 0x333 cap as maxWheelSpin (src/car/car_wheel.cpp, ITCM), which CarWheel::spin uses on the
//   wheels' own rotation. Was data_020e1e68.
fx32 maxWheelStep = 0x333;

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi); src/graphics/graphics_manager.cpp has the same helper.
// Was func_020a25a8_radToIdx: CarPhysics::updateWheels' angle-to-index helper — converts fx32 radians to an FX_SinIdx/FX_CosIdx index.
static inline int updateWheels_radToIdx(fx32 rad) {
    BOOL neg = rad < 0 ? TRUE : FALSE;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// The vehicles' settings (src/car/vehicle_config.cpp); only getCarParams is called here.
struct VehicleConfig {
    BOOL getSurfaceParams(int surface, SurfaceParams* out);
    const CarParams* getCarParams(const VehicleNameId& name);
};
extern VehicleConfig* vehicleConfig;

// The Rumble Pak's requests (src/core/car_rumble.cpp), made on first use.
struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};
// 0x68 bytes, made on first use (src/race/race_state.cpp has the same stand-in).
struct SoundEffectNames {
    u8 unk_00[0x50];
    u8 unk_50[0x68 - 0x50];
    SoundEffectNames();
};
struct CameraManager {
    u8 unk_00[0x2c];
    u8 fovKickRising;  // See src/overlay2/ov002_camera_manager.cpp (CameraManager). Was unk_2C.
};
extern "C" {
extern CarRumble* carRumble;
extern SoundEffectNames* soundEffectNames;
extern CameraManager* cameraManager;
void carRumbleOnImpact(CarRumble* self, s32 strength);
void carRumbleStop(CarRumble* self);
void carRumbleOnBrake(CarRumble* self, s32 strength);
void carRumbleOnRumbleStrip(CarRumble* self, s32 strength);
}
#include "audio_manager.h"

static inline CarRumble* getCarRumbleInstance() {
    if (carRumble == 0) {
        carRumble = new CarRumble();
    }
    return carRumble;
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// Called, not inlined, by applyDriveForce_project (0x020a5024, 0x020a17c0).
FxVec3 subVec(const FxVec3& a, const FxVec3& b);
FxVec3 scaleVec(const FxVec3& v, fx32 s);

// v without its part along n (n is a unit vector; v itself when n is zero).
// Inlined into its callers (0x020a5024, 0x020a17c0), the calls inside it are not: the copy constructor, dot,
// 0x020a21d0 and 0x020a2190 stay calls. The compiler does not inline a call inside a function it inlines, which is
// also why update calls normalize, cross and operator= (RowMtx43::fixRow).
// Was func_020a5024_project: CarPhysics::applyDriveForce's projection helper — v minus its part along n.
static inline FxVec3 applyDriveForce_project(const FxVec3& v, const FxVec3& n) {
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        return v;
    }
    return subVec(v, scaleVec(n, n.dot(v)));
}

// v scaled by k (0x020a49a0, and 0x020a17c0 for n * 15).
// Was func_020a49a0_scale: CarPhysics::applyFrictionAndGravity's scale helper — v * k.
static inline FxVec3 applyFrictionAndGravity_scale(const FxVec3& v, fx32 k) {
    return FxVec3(FX_Mul(v.x, k), FX_Mul(v.y, k), FX_Mul(v.z, k));
}

// The surfaces' names: the first strings of the pool, which no code loads (the link left the table out).
static const char* s_surfaceNames[] = {
    "SURFACE_Unknown", "SURFACE_Tarmac", "SURFACE_Grass", "SURFACE_Gravel", "SURFACE_Sand", "SURFACE_Rumble",
    "SURFACE_Dirt", "SURFACE_Wood", "SURFACE_SpeedBoost", "SURFACE_SpeedTrap", "SURFACE_LoopDeLoop", "SURFACE_Count",
};

// The order of the functions. The compiler defers each function to the end of the file and then writes them in the
// reverse of their order here, so the source has them highest address first; whether a call is inlined depends on it.
// The template copies those functions need come after the constructor, at the end of the object.

CarPhysics::CarPhysics(const VehicleNameId& id)
    : frontRadius(0), rearRadius(0), gravity(0), steerEffectSpeedFraction1(0), steerEffectSpeedFraction2(0),
      steerWhenFast(0), steerSpeedMultiplier(FX32_ONE), wheelSteerScale(0), suspensionForceLinearY(0),
      suspensionForceLinearXZ(0), suspensionFrictionLinear(0), suspensionForceRoll(0), suspensionForcePitch(0),
      angularFrictionYAir(0), angularFrictionYHandbrake(0), angularFrictionXZAir(0), angularFrictionXZGround(0),
      unk_084(0), collisionElasticity(0), selfRightingTorque(0), handbrakeFriction(0), brakeFriction(0),
      frontWheel(0, 0, 0), rearWheel(0, 0, 0), frontWheelPhysicsPos(0, 0, 0), rearWheelPhysicsPos(0, 0, 0), wheelTravelPhys(0),
      wheelTravelVisualMin(0), wheelTravelVisualMax(0), onGround(0), collisionPushX(0), collisionPushY(0), collisionPushZ(0), unk_118(0),
      timeSincePlaced(0), collisionImpulseX(0), collisionImpulseY(0), collisionImpulseZ(0), collisionSpinX(0), collisionSpinY(0), collisionSpinZ(0), collisionCount(0), collisionNormalX(0),
      collisionNormalY(1), collisionNormalZ(0), collisionPointX(0), collisionPointY(0), collisionPointZ(0), invFrontRadius(FX32_ONE), invRearRadius(FX32_ONE),
      forwardSpeed(0), sideSpeed(0), velocityX(0), velocityY(0), velocityZ(0), speedMagnitude(0), topSpeed(0),
      frontWheelAngle(0), rearWheelAngle(0), steering(0), useSpringSteering(0), steeringSpeed(0), steerSpring(0), steerFriction(0),
      angularVelocityX(0), angularVelocityY(0), angularVelocityZ(0), unk_270(0), time(0), unk_278(0), unk_27C(0),
      lastUprightTime(0), unk_284(0), settleTime(0), settleMoveX(0), settleMoveY(0), settleMoveZ(0), steerRate(0), random(0), fixRowIndex(0),
      powerSlide(0), throttle(0), brake(0), steerInput(0), unk_2F4(0), wheelSteerAngle(0), frameCount(0),
      speedFraction(0), playerCar(0), gearbox(0), collided(0), halfFirstGearSpeed(0), unk_314(1), active(1), vehicleName(id),
      drive(0), speedTrapDrive(0), unk_324(-0x1fff), torqueScale(FX32_ONE), collisionMagnitude(0), onSpeedBoost(0), onSpeedTrap(0),
      onLoopDeLoop(0), onHalfLoop(0), atBounds(0), bodyRoll(0), bodyRollMultiplier(0x10), bodyRollMax(0x5666),
      centreOfGravityInZ(0x3666), speedBoostTorque(0x3800), speedTrapTorque(0x800), steerBrakeFriction(0),
      steerBrakeFrictionLow(0), steerBrakeFrictionHigh(0), rampedSteering(0), upsideDown(0), upsideDownFloorY(0), loopRayQueued(0),
      restingUpsideDown(0), isDesert(0), isRally(0) {
    for (int i = 0; i < 8; i++) {
        wheelHits[i].reserve(4);
        bodyHits[i].reserve(4);
    }
    if (id == VehicleNameId("desert")) {
        isDesert = 1;
    } else if (id == VehicleNameId("rally")) {
        isRally = 1;
    }
    init(id);
    random.setSeed(0);
}

CarPhysics::~CarPhysics() {
    delete gearbox;
    gearbox = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        delete wheels[i];
    }
    wheels.clear();
}

// EVIDENCE: puts the car back at rest: matrix identity, every motion field and flag cleared, the wheels and the gearbox
//   reset, hit lists emptied (overlay 2's player calls it from its vf8). Was func_020a5528.
void CarPhysics::reset() {
    MTX_Identity43((MtxFx43*)&matrix);
    MI_CpuCopyFast(&matrix, &prevMatrix, sizeof(RowMtx43));
    lastUprightTime = 0;
    onGround = 0;
    allWheelsOnGround = 0;
    collisionPushX = 0;
    collisionPushY = 0;
    collisionPushZ = 0;
    unk_118 = 0;
    timeSincePlaced = 0;
    collisionImpulseX = 0;
    collisionImpulseY = 0;
    collisionImpulseZ = 0;
    collisionSpinX = 0;
    collisionSpinY = 0;
    collisionSpinZ = 0;
    collisionCount = 0;
    collisionNormalX = 0;
    collisionNormalY = 1;
    collisionNormalZ = 0;
    collisionPointX = 0;
    collisionPointY = 0;
    collisionPointZ = 0;
    for (int i = 0; i < 4; i++) {
        wheelOnGround[i] = 0;
    }
    forwardSpeed = 0;
    sideSpeed = 0;
    velocityX = 0;
    velocityY = 0;
    velocityZ = 0;
    angularVelocityX = 0;
    angularVelocityY = 0;
    angularVelocityZ = 0;
    unk_270 = 0;
    unk_278 = 0;
    unk_27C = 0;
    unk_284 = 0;
    settleTime = 0;
    settleMoveX = 0;
    settleMoveY = 0;
    settleMoveZ = 0;
    powerSlide = 0;
    onSpeedBoost = 0;
    onSpeedTrap = 0;
    onLoopDeLoop = 0;
    onHalfLoop = 0;
    atBounds = 0;
    restingUpsideDown = 0;
    driftEnergy = 0;
    groundNormalX = 0;
    groundNormalY = FX32_ONE;
    groundNormalZ = 0;
    upsideDown = 0;
    upsideDownFloorY = 0;
    loopRayQueued = 0;
    halfLoopFrames = 0;
    airControlStarted = 0;
    airTurnStep = 0;
    framesOnGround = 0;
    framesInAir = 0;
    speedMagnitude = 0;
    frontWheelAngle = 0;
    rearWheelAngle = 0;
    steering = 0;
    steeringSpeed = 0;
    time = 0;
    fixRowIndex = 0;
    wheelSteerAngle = 0;
    frameCount = 0;
    speedFraction = 0;
    collided = 0;
    unk_314 = 1;
    surfaceParams = carSurfaceParams;
    torqueScale = FX32_ONE;
    collisionMagnitude = 0;
    bodyRoll = 0;
    rampedSteering = 0;
    speedTrapDrive = 0;
    throttle = 0;
    brake = 0;
    steerInput = 0;
    unk_2F4 = 0;
    unk_324 = -0x1fff;
    for (u32 i = 0; i < wheels.size(); i++) {
        wheels[i]->reset();
    }
    gearbox->reset();
    for (u32 i = 0; i < 8; i++) {
        wheelHits[i].clear();
        bodyHits[i].clear();
    }
    random.setSeed(0);
}

// EVIDENCE: the per-frame step: VehicleConfig::updateCars calls it once a frame (overlay 2's player 30 / 16 times after
//   placing the car); it runs every physics step in turn and counts frameCount and time. Was func_020a5320.
void CarPhysics::update() {
    frameCount++;
    updateSurface();
    updateSteeringAndThrottle();
    applyDriveForce();
    applyFrictionAndGravity();
    steerAndMove();
    applyAirControl();
    updateContacts();
    for (int i = 0; i < 4; i++) {
        wheels[i]->clampCompression();
    }
    applySuspension();
    for (int i = 0; i < 4; i++) {
        wheels[i]->clampCompression();
    }
    matrix.fixRow(fixRowIndex);
    fixRowIndex = (fixRowIndex + 1) & 3;
    updateWheels();
    MI_CpuCopyFast(&matrix, &prevMatrix, sizeof(RowMtx43));
    time += 0x44;
}




// 0x020a5024, OK (step 3 of update): the wheels' contact normals averaged; row 2 projected on that plane pushes
// velocityX; then frontWheelAngle, rearWheelAngle, powerSlide and speedFraction.
// EVIDENCE: the gearbox's driveForce times torqueScale pushes velocity along the forward row projected on the ground
//   (wheels' contact normals); also the wheels' turn and powerSlide (powerSlideIncrement/Decrement). Was func_020a5024.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: called only by CarPhysics::update (3819 times); the
//   projection (VEC_Normalize, dot, subVec, scaleVec) ran on 3374 of them (the steps with a wheel touching).
void CarPhysics::applyDriveForce() {
    FxVec3 n(0, 0, 0);
    int count = 0;
    for (int i = 0; i < 4; i++) {
        CarWheel* w = wheels[i];
        if (w->touching) {
            const FxVec3& contactNormal = w->contactNormal;
            n.x += contactNormal.x;
            n.y += contactNormal.y;
            n.z += contactNormal.z;
            count++;
        }
    }
    n.normalize();
    if (count != 0) {
        FxVec3 t = applyDriveForce_project(matrix.row2, n);
        fx32 k = FX_Mul(FX_Mul(torqueScale, gearbox->driveForce), 0x44);
        FxVec3 f(FX_Mul(t.x, k), FX_Mul(t.y, k), FX_Mul(t.z, k));
        velocityX += f.x;
        velocityY += f.y;
        velocityZ += f.z;
    }
    frontWheelAngle += FX_Mul(forwardSpeed, invFrontRadius / framesPerSecond);
    rearWheelAngle += FX_Mul(forwardSpeed, invRearRadius / framesPerSecond);
    if (brake != 0 && gearbox->gear != -1 && MATH_ABS(steerInput) > 0x800) {
        powerSlide += powerSlideIncrement;
        if (powerSlide > 0xf9a) {
            powerSlide = 0xf9a;
        }
    } else if (powerSlide > 0) {
        powerSlide -= powerSlideDecrement;
        if (powerSlide < 0) {
            powerSlide = 0;
        }
    }
    speedFraction = reset_div(forwardSpeed, topSpeed);
}

// 0x020a4f4c, OK (called from 0x020a49a0): the forward friction's cap. range (the range of speedMagnitude) computed before
// the product is what puts |rampedSteering| in lr.
// EVIDENCE: the forward friction: brakeFriction times the gearbox's brake, its engineBrakeFriction, and
//   steerBrakeFriction ramped between steerBrakeFrictionLow and steerBrakeFrictionHigh (applyFrictionAndGravity caps
//   the forward speed's loss by it). Was func_020a4f4c.
fx32 CarPhysics::getForwardFriction() {
    Gearbox* gearbox_ = gearbox;
    fx32 friction = 0;
    if (gearbox_->brake > 0) {
        friction = FX_MulInline(gearbox_->brake, brakeFriction);
    }
    if (gearbox_->shiftDelay == 0 || throttle == 0) {
        friction += gearbox_->engineBrakeFriction;
    }
    s32 range = steerBrakeFrictionHigh - steerBrakeFrictionLow;
    fx32 steerBrake = FX_MulInline(MATH_ABS(rampedSteering), steerBrakeFriction);
    s32 n = speedMagnitude - steerBrakeFrictionLow;
    if (n < 0) {
        n = 0;
    }
    if (n > range) {
        n = range;
    }
    fx32 fraction = range == 0 ? 0 : FX_Div(n, range);
    return friction + FX_MulInline(steerBrake, fraction);
}

// 0x020a49a0, OK (step 4 of update): on the ground, side and forward friction (row 0 against sideSpeed, row 2 against
// forwardSpeed, each capped) and the driving friction slow velocityX; collisionPushX..collisionPushZ decay; the up vector groundNormalX
// follows the wheels' contact normals; gravity (gravity down) leans along it on surfaces 9 and 10 as speedMagnitude
// rises. The lean g is (gx, gy - grav, gz) scaled in place by r, with grav added back to y (a constructor from the
// scaled values gave the lean's x and y each other's registers).
// EVIDENCE: on the ground, the side speed is cancelled up to surfaceParams.sideFriction, the forward speed up to
//   getForwardFriction, and normalDrivingFriction slows velocity; then gravity is added (toward the track on loop
//   surfaces). Was func_020a49a0.
void CarPhysics::applyFrictionAndGravity() {
    if (onGround) {
        fx32 lim;
        if (speedMagnitude < 0x2000) {
            lim = 0x1f4000;
        } else {
            lim = FX_Mul(surfaceParams.sideFriction, FX32_ONE - powerSlide);
        }
        lim = FX_Mul(lim, 0x44);
        fx32 f;
        if (sideSpeed < -lim) {
        } else if (sideSpeed < lim) {
            lim = -sideSpeed;
        } else {
            lim = -lim;
        }
        f = lim;
        FxVec3 a(FX_Mul(matrix.row0.x, f), FX_Mul(matrix.row0.y, f), FX_Mul(matrix.row0.z, f));
        velocityX += a.x;
        velocityY += a.y;
        velocityZ += a.z;
        lim = FX_Mul(getForwardFriction(), 0x44);
        if (forwardSpeed < -lim) {
        } else if (forwardSpeed < lim) {
            lim = -forwardSpeed;
        } else {
            lim = -lim;
        }
        f = lim;
        FxVec3 b(FX_Mul(matrix.row2.x, f), FX_Mul(matrix.row2.y, f), FX_Mul(matrix.row2.z, f));
        velocityX += b.x;
        velocityY += b.y;
        velocityZ += b.z;
        fx32 k = FX_Mul(surfaceParams.normalDrivingFriction, 0x44);
        FxVec3 c = applyFrictionAndGravity_scale(*(const FxVec3*)&velocityX, k);
        velocityX -= c.x;
        velocityY -= c.y;
        velocityZ -= c.z;
    }
    collisionPushX = FX_Mul(collisionPushX, 0xf33);
    collisionPushY = FX_Mul(collisionPushY, 0xf33);
    collisionPushZ = FX_Mul(collisionPushZ, 0xf33);
    FxVec3 n(*(const FxVec3*)&groundNormalX);
    int count = 0;
    for (int i = 0; i < 4; i++) {
        CarWheel* w = wheels[i];
        if (w->touching) {
            if (count == 0) {
                n = w->contactNormal;
            } else {
                n += w->contactNormal;
            }
            count++;
        }
    }
    if (count == 0) {
        framesOnGround = 0;
        framesInAir++;
    } else {
        framesOnGround++;
        framesInAir = 0;
    }
    n.normalize();
    *(FxVec3*)&groundNormalX = n;
    fx32 grav = gravity;
    fx32 gx = FX_Mul(FX_Mul(n.x, grav), 0xc00);
    fx32 gy = FX_Mul(FX_Mul(n.y, grav), 0xc00);
    fx32 gz = FX_Mul(FX_Mul(n.z, grav), 0xc00);
    fx32 t = speedMagnitude - 0x2000;
    if (t > 0x14000) {
        t = 0x14000;
    }
    if (t < 0) {
        t = 0;
    }
    fx32 r = FX_Div(t, 0x14000);
    if (!onLoopDeLoop && !onHalfLoop) {
        r = 0;
    }
    FxVec3 g(gx, gy - grav, gz);
    g.x = (r * g.x) >> FX32_SHIFT;
    g.y = grav + ((r * g.y) >> FX32_SHIFT);
    g.z = (r * g.z) >> FX32_SHIFT;
    velocityX += FX_Mul(g.x, 0x44);
    velocityY += FX_Mul(g.y, 0x44);
    velocityZ += FX_Mul(g.z, 0x44);
}

extern "C" fx32 frameTime;  // the frame time

// 0x020a3fe4, OK (step 5 of update): steering and the move. On the ground, the steering spins the body about
// row 1 (by the speed forwardSpeed and a factor going from the slow to the fast steering of the surface numbers as the
// speed goes from steerEffectSpeedFraction1 to steerEffectSpeedFraction2); a drift (driftEnergy) builds while steering
// hard and pushes along row 2. The spin angularVelocityX turns the matrix and the speed plus the push collisionPushX moves it
// (unless both are small); upside down the car rests on the ground found under its roof (upsideDownFloorY, 0x020a17c0), and the position
// is kept inside the track's bounds (atBounds). What made it match: axis and rot declared first (the stack has them
// below the operator* result), the angle's magnitude in a local, and the absolute values as MATH_ABS each time (the ROM
// takes |steering| twice).
// EVIDENCE: steering spins the body about its up row (blended between steerWhenSlow and steerWhenFast by speedFraction
//   and steerEffectSpeedFraction1/2), the drift (driftEnergy, driftForwardMultiplier, driftEnergyDecay) pushes forward,
//   then the spin turns the matrix and the velocity moves it, kept inside the track's bounds. Was func_020a3fe4.
void CarPhysics::steerAndMove() {
    FxVec3 axis;
    MtxFx43 rot;
    if (onGround && topSpeed > 0) {
        fx32 k = FX32_ONE;
        if (topSpeed != 0) {
            fx32 speedFraction_ = speedFraction;
            if (throttle == 0) {
                speedFraction_ = FX_Mul(speedFraction_, steerSpeedMultiplier);
            }
            fx32 t = reset_div(speedFraction_ - steerEffectSpeedFraction1,
                                       steerEffectSpeedFraction2 - steerEffectSpeedFraction1);
            if (t < 0) {
                t = 0;
            } else if (t >= FX32_ONE) {
                t = FX32_ONE;
            }
            t = FX32_ONE - t;
            t = FX_Mul(t, t);
            k = surfaceParams.steerWhenSlow +
                FX_Mul(surfaceParams.steerWhenFast - surfaceParams.steerWhenSlow, FX32_ONE - t);
        }
        fx32 a = FX_Mul(FX_Mul(FX_Mul(steering, k), forwardSpeed), 0x44);
        FxVec3 w = applyFrictionAndGravity_scale(matrix.row1, a);
        angularVelocityX -= w.x;
        angularVelocityY -= w.y;
        angularVelocityZ -= w.z;
    }
    fx32 d = MATH_ABS(FX_Mul(sideSpeed, frameTime));
    fx32 h = FX32_ONE - MATH_ABS(steering);
    if (h < 0xe66) {
        driftEnergy += FX_Mul(d, MATH_ABS(steering));
    }
    if (throttle > 0x19a) {
        FxVec3 m = FX_Mul(FX_Mul(driftEnergy, driftForwardMultiplier), h) * matrix.row2;
        velocityX += m.x;
        velocityY += m.y;
        velocityZ += m.z;
    }
    driftEnergy = FX_Mul(driftEnergy, driftEnergyDecay);
    FxVec3 velocity(velocityX + collisionPushX, velocityY + collisionPushY, velocityZ + collisionPushZ);
    if (restingUpsideDown || (throttle == 0 && velocity.dot(velocity) < 0x19a)) {
        velocity.x = 0;
        velocity.y = 0;
        velocity.z = 0;
    } else {
        axis = V3(angularVelocityX);
        axis.normalize();
        fx32 mag = VEC_Mag(&V3(angularVelocityX));
        fx32 ang = FX_Mul(-mag, 0x44);
        MTX_RotAxis43(&rot, &axis, FX_SinIdx(updateWheels_radToIdx(ang)), FX_CosIdx(updateWheels_radToIdx(ang)));
        MTX_Concat33((const MtxFx33*)&matrix, (const MtxFx33*)&rot, (MtxFx33*)&matrix);
    }
    matrix.row3.x += FX_Mul(velocity.x, 0x44);
    matrix.row3.y += FX_Mul(velocity.y, 0x44);
    matrix.row3.z += FX_Mul(velocity.z, 0x44);
    restingUpsideDown = 0;
    if (matrix.row1.y < 0 && upsideDown) {
        if (matrix.row3.y < upsideDownFloorY) {
            matrix.row3.y = upsideDownFloorY;
            velocityY = 0;
            velocityX = FX_Mul(velocityX, 0x59a);
            velocityZ = FX_Mul(velocityZ, 0x59a);
            angularVelocityX = FX_Mul(angularVelocityX, 0x733);
            angularVelocityY = FX_Mul(angularVelocityY, 0x733);
            angularVelocityZ = FX_Mul(angularVelocityZ, 0x733);
            collisionPushX = FX_Mul(collisionPushX, 0x733);
            collisionPushY = FX_Mul(collisionPushY, 0x733);
            collisionPushZ = FX_Mul(collisionPushZ, 0x733);
            restingUpsideDown = 1;
        }
    } else if (matrix.row3.y < -0xccc) {
        velocityY = 0;
        matrix.row3.y = -0x7ff;
    }
    atBounds = 0;
    if (matrix.row3.x < -0x2ffff) {
        matrix.row3.x = -0x2ffff;
        velocityX = FX_Mul(velocityX, 0xf85);
        velocityY = FX_Mul(velocityY, 0xf85);
        velocityZ = FX_Mul(velocityZ, 0xf85);
        atBounds = 1;
    }
    if (matrix.row3.x > 0x290000) {
        matrix.row3.x = 0x290000;
        velocityX = FX_Mul(velocityX, 0xf85);
        velocityY = FX_Mul(velocityY, 0xf85);
        velocityZ = FX_Mul(velocityZ, 0xf85);
        atBounds = 1;
    }
    if (matrix.row3.z < -0x2ffff) {
        matrix.row3.z = -0x2ffff;
        velocityX = FX_Mul(velocityX, 0xf85);
        velocityY = FX_Mul(velocityY, 0xf85);
        velocityZ = FX_Mul(velocityZ, 0xf85);
        atBounds = 1;
    }
    if (matrix.row3.z > 0x290000) {
        matrix.row3.z = 0x290000;
        velocityX = FX_Mul(velocityX, 0xf85);
        velocityY = FX_Mul(velocityY, 0xf85);
        velocityZ = FX_Mul(velocityZ, 0xf85);
        atBounds = 1;
    }
    speedMagnitude = VEC_Mag(&V3(velocityX));
    rampedSteering += FX_Mul(steering - rampedSteering, steerBrakeRamp);
}

// 0x020a35c0 (step 8 of update, between the two 0x01fff404 loops): the wheels that touch push the body. Each one's
// force (its contact normal times its compression unk_28) adds to the force F (scaled by suspensionForceLinearXZ,
// suspensionForceLinearY, suspensionForceLinearXZ) and, at its point (scaled by suspensionForceRoll,
// suspensionForcePitch, turned by the matrix), to the torque T. The spin (angularVelocityX) is damped in the body's
// space (about y by the angular friction on the ground, angularFrictionYAir in the air; about x and z by
// angularFrictionXZGround), and its roll part tilts bodyRoll (desert), clamped to bodyRollMax and given to overlay 2's
// object. In the air, row 0 times centreOfGravityInZ rights the car. The speed along row 1 is damped by
// suspensionFrictionLinear per wheel; F and T over a frame (0x44) go into velocityX and angularVelocityX, both capped.
// lastUprightTime, unk_284, timeSincePlaced and the drift sum settleMoveX follow. OK. What made it match: f and r copied then scaled field
// by field, ang as an if, g declared before s (its stack slot comes first), s copied with the copy constructor, row 1
// bound to a reference after the second MTX_MultVec33, T += g before the dot, the drift as a Vec of the differences
// added field by field, and the torque added by applySuspension_addCross (T += f.cross(r) rotates fp, sl and r9; binding
// the cross to a const reference first leaves the last field's add scheduled late). d += a x b, field by field.
// Was func_020a35c0_addCross: CarPhysics::applySuspension's cross helper — d += a cross b (adds a torque).
static inline void applySuspension_addCross(FxVec3& d, const FxVec3& a, const FxVec3& b) {
    d.x += FX32_CAST(((s64)a.y * b.z - (s64)a.z * b.y + 0x800LL) >> FX32_SHIFT);
    d.y += FX32_CAST(((s64)a.z * b.x - (s64)a.x * b.z + 0x800LL) >> FX32_SHIFT);
    d.z += FX32_CAST(((s64)a.x * b.y - (s64)a.y * b.x + 0x800LL) >> FX32_SHIFT);
}
// EVIDENCE: each touching wheel's compression along its contact normal is a force (suspensionForceLinearY/XZ) and, at
//   the wheel's place (suspensionForceRoll/Pitch), a torque; the spin is damped by the angular frictions
//   (angularFrictionXZGround, angularFrictionYAir, surfaceParams.angularFrictionYGround) and the up speed by
//   suspensionFrictionLinear; bodyRoll follows. Was func_020a35c0.
void CarPhysics::applySuspension() {
    FxVec3 F(0, 0, 0);
    FxVec3 T(0, 0, 0);
    int count = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        CarWheel* w = wheels[i];
        if (w->touching && !restingUpsideDown) {
            FxVec3 force(w->contactNormal);
            force.x = FX_Mul(force.x, w->compression);
            force.y = FX_Mul(force.y, w->compression);
            force.z = FX_Mul(force.z, w->compression);
            count++;
            F.x += FX_Mul(force.x, suspensionForceLinearXZ);
            F.y += FX_Mul(force.y, suspensionForceLinearY);
            F.z += FX_Mul(force.z, suspensionForceLinearXZ);
            FxVec3 arm(w->physicsPos);
            arm.x = FX_Mul(arm.x, suspensionForceRoll);
            arm.z = FX_Mul(arm.z, suspensionForcePitch);
            MTX_MultVec33(&arm, (const MtxFx33*)&matrix, &arm);
            applySuspension_addCross(T, force, arm);
        }
    }
    fx32 ang = angularFrictionYAir;
    if (onGround) {
        ang = surfaceParams.angularFrictionYGround;
    }
    MtxFx43 m;
    MI_CpuCopyFast(&matrix, &m, sizeof(MtxFx43));
    m._30 = 0;
    m._31 = 0;
    m._32 = 0;
    MTX_Inverse43(&m, &m);
    FxVec3 g;
    FxVec3 s(V3(angularVelocityX));
    MTX_MultVec43(&s, &m, &s);
    g = FxVec3(0, 0, 0);
    g.y = -FX_Mul(s.y, ang);
    g.x = -FX_Mul(s.x, angularFrictionXZGround);
    g.z = -FX_Mul(s.z, angularFrictionXZGround);
    bodyRoll += FX_Mul(FX_Mul(speedMagnitude, bodyRollMultiplier), g.y) >> 7;
    if (matrix.row1.y < 0x9c3) {
        bodyRoll = FX_Mul(bodyRoll, 0xe66);
    }
    bodyRoll = FX_Mul(bodyRoll, 0xccd);
    if (bodyRoll > bodyRollMax) {
        bodyRoll = bodyRollMax;
    } else if (bodyRoll < -bodyRollMax) {
        bodyRoll = -bodyRollMax;
    }
    playerCar->bodyRoll = bodyRoll;
    if (!onGround && framesInAir > 4) {
        if (matrix.row1.y >= 0xf29) {
            T.x -= FX_Mul(matrix.row0.x, centreOfGravityInZ);
            T.y -= FX_Mul(matrix.row0.y, centreOfGravityInZ);
            T.z -= FX_Mul(matrix.row0.z, centreOfGravityInZ);
        } else if (matrix.row1.y > 0) {
            fx32 k = FX_Mul(centreOfGravityInZ, matrix.row1.y >> 2);
            T.x -= FX_Mul(matrix.row0.x, k);
            T.y -= FX_Mul(matrix.row0.y, k);
            T.z -= FX_Mul(matrix.row0.z, k);
        }
    }
    MTX_MultVec33(&g, (const MtxFx33*)&matrix, &g);
    T += g;
    const FxVec3& up = matrix.row1;
    fx32 v = V3(velocityX).dot(up);
    if (count > 0) {
        fx32 k = FX_Mul(v, suspensionFrictionLinear * count);
        F.x -= FX_Mul(up.x, k);
        F.y -= FX_Mul(up.y, k);
        F.z -= FX_Mul(up.z, k);
    }
    velocityX += FX_Mul(F.x, 0x44);
    velocityY += FX_Mul(F.y, 0x44);
    velocityZ += FX_Mul(F.z, 0x44);
    angularVelocityX += FX_Mul(T.x, 0x44);
    angularVelocityY += FX_Mul(T.y, 0x44);
    angularVelocityZ += FX_Mul(T.z, 0x44);
    fx32 cap = 0x40000;
    fx32 speed = VEC_Mag(&V3(velocityX));
    if (isDesert) {
        cap = 0x30000;
    }
    if ((onLoopDeLoop || onHalfLoop) && speed > cap) {
        V3(velocityX).normalize();
        velocityX = FX_Mul(velocityX, cap);
        velocityY = FX_Mul(velocityY, cap);
        velocityZ = FX_Mul(velocityZ, cap);
    }
    if (VEC_Mag(&V3(angularVelocityX)) > 0xf000) {
        V3(angularVelocityX).normalize();
        angularVelocityX = FX_Mul(angularVelocityX, 0xf000);
        angularVelocityY = FX_Mul(angularVelocityY, 0xf000);
        angularVelocityZ = FX_Mul(angularVelocityZ, 0xf000);
    }
    if (matrix.row1.y > 0) {
        lastUprightTime = time;
    }
    if (count != 2 && count != 1) {
        unk_284 = time;
    }
    if (unk_118) {
        timeSincePlaced = 0;
    } else {
        timeSincePlaced += 0x44;
    }
    if (timeSincePlaced < 0x19a && settleTime < 0x119a) {
        FxVec3 d(matrix.row3.x - prevMatrix.row3.x, matrix.row3.y - prevMatrix.row3.y,
                           matrix.row3.z - prevMatrix.row3.z);
        settleMoveX += d.x;
        settleMoveY += d.y;
        settleMoveZ += d.z;
        settleTime += 0x44;
    } else {
        settleMoveX = 0;
        settleMoveY = 0;
        settleMoveZ = 0;
        settleTime = 0;
    }
}

// 0x020a32a4, OK (step 2 of update): steering follows steerInput (at steerRate per second, or, while useSpringSteering
// is set, as a spring: steeringSpeed its speed, steerSpring and steerFriction stiffness and damping); forwardSpeed and
// sideSpeed the speed along rows 2 and 0; drive chosen from the flags and passed on to overlay 2's object; steering
// kept in -0xfff..0x1000.
// EVIDENCE: steering follows steerInput at steerRate or as a spring (useSpringSteering, steerSpring, steerFriction);
//   forwardSpeed and sideSpeed from velocity; throttle, brake and the surface flags give the drive passed to
//   Gearbox::update. Was func_020a32a4.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: called only by CarPhysics::update (3819 times, every
//   car step of the races), and calls Gearbox::update exactly once each time.
//   Speed trap path, workbench session 20261217-135014 (test car standing on a speed trap block, CarPhysics at
//   0x0223b168; speedTrapTorque read as 3481, the vehicle's "SpeedTrapTorque"): after CarPhysics::reset (f10977,
//   torqueScale 4096) its pc 0x020a34fc writes torqueScale 4096 -> 3481 -> 2958 -> 2514 -> ... -> 357 (x 3481/4096 a
//   step, f10977..10978); the drive stays the speedTrapDrive captured on the first touch (0, the car stood still).
//   In the full test run (no trap under the car) the plain throttle path writes drive 0/4096 (pc 0x020a348c/
//   0x020a3548, f11355..).
void CarPhysics::updateSteeringAndThrottle() {
    if (!useSpringSteering) {
        if (steerInput > steering) {
            steering += FX_Mul(steerRate, 0x44);
            if (steering > steerInput) {
                steering = steerInput;
            }
        } else if (steerInput < steering) {
            steering -= FX_Mul(steerRate, 0x44);
            if (steering < steerInput) {
                steering = steerInput;
            }
        }
    } else {
        steeringSpeed +=
            FX_Mul(FX_Mul(steerInput - steering, steerSpring) - FX_Mul(steeringSpeed, steerFriction), 0x44);
        steering += FX_Mul(steeringSpeed, 0x44);
    }
    forwardSpeed = matrix.row2.dot(*(FxVec3*)&velocityX);
    sideSpeed = matrix.row0.dot(*(FxVec3*)&velocityX);
    drive = 0;
    if (onSpeedBoost) {
        drive = FX32_ONE;
    } else if (onSpeedTrap) {
        if (forwardSpeed > 0x19a && brake > 0) {
            drive = -brake;
        } else {
            drive = speedTrapDrive;
        }
        torqueScale = FX_Mul(torqueScale, speedTrapTorque);
        if (torqueScale < 32) {
            torqueScale = 0;
        }
    } else if (throttle > 0 && brake > 0) {
        if (speedMagnitude < halfFirstGearSpeed) {
            drive = FX32_ONE;
        }
    } else if (throttle > 0) {
        drive = throttle;
    } else {
        drive = -brake;
    }
    gearbox->update(forwardSpeed, drive, FX_Mul(matrix.row1.y, FX32_ONE));
    steering = steering < -0xfff ? -0xfff : (steering >= FX32_ONE ? FX32_ONE : steering);
}

// Deletes what the pointers point to and empties the vector (inlined; its clear's temporary comes after the
// caller's own on the stack, so it was a function, not written out in place).
template <class T>
static inline void deleteAll(std::vector<T*>& v) {
    for (int i = 0; i < (int)v.size(); i++) {
        delete v[i];
    }
    v.clear();
}

// 0x020a2f1c, OK (the constructor's step, 0x020a2e18): the four wheels made again. frontWheel, rearWheel, frontWheelPhysicsPos and
// rearWheelPhysicsPos are vectors (two pairs of points: front and back?), the other side's the same with x negated.
// EVIDENCE: deletes the wheels and makes four CarWheel: frontWheel and its mirror with frontRadius, rearWheel and its
//   mirror with rearRadius, with wheelTravelPhys and wheelTravelVisualMin/Max. Was func_020a2f1c.
void CarPhysics::createWheels() {
    deleteAll(wheels);
    FxVec3 b0(frontWheelPhysicsPos);
    FxVec3 b1(rearWheelPhysicsPos);
    FxVec3 a0(frontWheel);
    FxVec3 a1(rearWheel);
    b0.x = -b0.x;
    b1.x = -b1.x;
    a0.x = -a0.x;
    a1.x = -a1.x;
    wheels.push_back(
        new CarWheel(frontWheel, frontWheelPhysicsPos, wheelTravelPhys, frontRadius, wheelTravelVisualMin, wheelTravelVisualMax));
    wheels.push_back(new CarWheel(a0, b0, wheelTravelPhys, frontRadius, wheelTravelVisualMin, wheelTravelVisualMax));
    wheels.push_back(
        new CarWheel(rearWheel, rearWheelPhysicsPos, wheelTravelPhys, rearRadius, wheelTravelVisualMin, wheelTravelVisualMax));
    wheels.push_back(new CarWheel(a1, b1, wheelTravelPhys, rearRadius, wheelTravelVisualMin, wheelTravelVisualMax));
}

// 0x020a2e48, OK (called from overlay 2): the matrix from matrix_, the motion fields cleared.
// EVIDENCE: sets matrix and prevMatrix from matrix_ and clears the motion (velocity, spin, impulses); overlay 2's player
//   calls it to place the car, with withWheels to update the wheels at once. Was func_020a2e48.
void CarPhysics::setMatrix(const MtxFx43* matrix_, BOOL withWheels) {
    MI_CpuCopyFast(matrix_, &matrix, sizeof(matrix));
    MI_CpuCopyFast(&matrix, &prevMatrix, sizeof(prevMatrix));
    lastUprightTime = 0;
    onGround = 1;
    collisionPushX = 0;
    collisionPushY = 0;
    collisionPushZ = 0;
    unk_118 = 0;
    timeSincePlaced = 0;
    collisionImpulseX = 0;
    collisionImpulseY = 0;
    collisionImpulseZ = 0;
    collisionSpinX = 0;
    collisionSpinY = 0;
    collisionSpinZ = 0;
    collisionCount = 0;
    forwardSpeed = 0;
    sideSpeed = 0;
    velocityX = 0;
    velocityY = 0;
    velocityZ = 0;
    angularVelocityX = 0;
    angularVelocityY = 0;
    angularVelocityZ = 0;
    unk_270 = 0;
    unk_278 = 0;
    unk_27C = 1;
    unk_284 = 0;
    settleTime = 0;
    settleMoveX = 0;
    settleMoveY = 0;
    settleMoveZ = 0;
    powerSlide = 0;
    restingUpsideDown = 0;
    if (withWheels) {
        updateWheels();
    }
}

// 0x020a2e18, OK: the constructor's last step.
// EVIDENCE: the constructor's last step: loadCarParams, createWheels, then invFrontRadius and invRearRadius.
//   Was init.
void CarPhysics::init(const VehicleNameId& id) {
    loadCarParams(id);
    createWheels();
    invFrontRadius = FX_Inv(frontRadius);
    invRearRadius = FX_Inv(rearRadius);
}

// 0x020a25a8, OK (step 9 of update, and 0x020a2e48): the wheels turned (by the speed; the rear ones by overlay 2's spin
// when it is faster) and their surface noted; then, with overlay 2's object (playerCar), each wheel's matrix: the body's
// rows, the wheel's place, its roll (unk_38), the front ones' steering (wheelSteerAngle), and in the desert the tilt
// (bodyRoll: one side's wheels raised along row 1 and the matrix turned about row 2). The spills' stack slots follow
// the order the variables are declared in: contact, the roll's cosine, -speed and spin (a temporary goes after them
// all, so the cosine and -speed are named locals to get their slots).
// EVIDENCE: each wheel turned by the speed (CarWheel::spin), its surface taken from its ray's first hit, and its matrix
//   (place, visual compression, roll, the front ones' steering wheelSteerAngle, the desert's bodyRoll tilt) given to
//   overlay 2's car model. Was func_020a25a8.
void CarPhysics::updateWheels() {
    wheelSteerAngle = 0;
    wheelSteerAngle = FX_Mul(steering, wheelSteerScale);
    MtxFx43 steer;
    fx32 steerAngle = wheelSteerAngle;
    MTX_RotY43(&steer, FX_SinIdx(updateWheels_radToIdx(steerAngle)), FX_CosIdx(updateWheels_radToIdx(steerAngle)));
    MtxFx43 tilt;
    if (isDesert) {
        fx32 bodyRoll_ = bodyRoll;
        const VecFx32* axis = &matrix.row2;
        MTX_RotAxis43(&tilt, axis, FX_SinIdx(updateWheels_radToIdx(bodyRoll_)), FX_CosIdx(updateWheels_radToIdx(bodyRoll_)));
    }
    u8 contact;
    fx32 cs;
    fx32 speed = forwardSpeed;
    fx32 nspeed = -speed;
    fx32 spin = gearbox->unk_3C;
    for (int i = 0; i < 4; i++) {
        std::vector<CollisionHit>& hits = wheelHits[i];
        if (i < 2) {
            wheels[i]->spin(speed);
        } else if ((spin < 0 ? -spin : spin) > (speed < 0 ? nspeed : speed)) {
            wheels[i]->spin(spin);
        } else {
            wheels[i]->spin(speed);
        }
        s32 surf = 0;
        if (hits.size() != 0) {
            surf = hits[0].surface;
        }
        wheels[i]->surface = surf;
        if (playerCar != 0 && unk_314) {
            FxVec3 visualPos = wheels[i]->getVisualPosition(matrix);
            contact = wheels[i]->touching;
            RowMtx43 hubMatrix;
            hubMatrix.row0 = matrix.row0;
            hubMatrix.row1 = matrix.row1;
            hubMatrix.row2 = matrix.row2;
            hubMatrix.row3 = visualPos;
            MtxFx43 roll;
            fx32 wheelAngle = wheels[i]->rotation;
            cs = FX_CosIdx(updateWheels_radToIdx(wheelAngle));
            MTX_RotX43(&roll, FX_SinIdx(updateWheels_radToIdx(wheelAngle)), cs);
            if (isDesert) {
                fx32 bodyRoll_ = bodyRoll;
                if (bodyRoll_ > 0 && (i == 0 || i == 2)) {
                    if (bodyRoll_ > 0x333) {
                        contact = 0;
                    }
                    fx32 k = FX_Mul(bodyRoll_, 0x1333);
                    FxVec3 up = matrix.row1;
                    FxVec3 lift(FX_Mul(up.x, k), FX_Mul(up.y, k), FX_Mul(up.z, k));
                    hubMatrix.row3 += lift;
                    MTX_Concat33((MtxFx33*)&hubMatrix, (MtxFx33*)&tilt, (MtxFx33*)&hubMatrix);
                } else if (bodyRoll_ < 0 && (i == 1 || i == 3)) {
                    if (bodyRoll_ < -0x333) {
                        contact = 0;
                    }
                    fx32 k = FX_Mul(-bodyRoll_, 0x1333);
                    FxVec3 up = matrix.row1;
                    FxVec3 lift(FX_Mul(up.x, k), FX_Mul(up.y, k), FX_Mul(up.z, k));
                    hubMatrix.row3 += lift;
                    MTX_Concat33((MtxFx33*)&hubMatrix, (MtxFx33*)&tilt, (MtxFx33*)&hubMatrix);
                }
            }
            if (i >= 2) {
                CarWheel*& wheel = wheels[i];
                s32 surface = hits.size() == 0 ? -1 : hits[0].surface;
                MtxFx43 w;
                MI_CpuCopyFast(&roll, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&hubMatrix, &w);
                playerCar->setWheel(i, &w, contact, surface, wheel->getVisualCompression());
            } else {
                CarWheel*& wheel = wheels[i];
                s32 surface = hits.size() == 0 ? -1 : hits[0].surface;
                MtxFx43 w;
                MtxFx43 rs;
                MI_CpuCopyFast(&roll, &rs, sizeof(MtxFx43));
                MTX_Concat43(&rs, &steer, &rs);
                MI_CpuCopyFast(&rs, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&hubMatrix, &w);
                playerCar->setWheel(i, &w, contact, surface, wheel->getVisualCompression());
            }
            if (i >= 2) {
                playerCar->setHubMatrix(i, (MtxFx43*)&hubMatrix);
            } else {
                MtxFx43 w;
                MI_CpuCopyFast(&steer, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&hubMatrix, &w);
                playerCar->setHubMatrix(i, &w);
            }
        }
    }
    if (playerCar == 0) {
        return;
    }
    fx32 turn = reset_div(FX_Mul(speed, 0x44), wheels[0]->radius);
    fx32 v;
    if (turn < -maxWheelStep) {
        v = -maxWheelStep;
    } else if (turn < maxWheelStep) {
        v = turn;
    } else {
        v = maxWheelStep;
    }
    playerCar->wheelStep = v;
    playerCar->steering = steering;
}

// 0x020a2238, OK (the constructor's step, 0x020a2e18): the vehicle's numbers (CarParams) copied in; overlay 2's
// object made or given them; the left corners (chassisLeftFront/Rear) are the right extents
// (chassisExtentRightFront/Rear) with x negated; no wheel position is mirrored here.
// EVIDENCE: reads VehicleConfig::getCarParams(id) and copies its fields into the object (each field's comment names its
//   key), makes or refills the Gearbox from it, and sets gravity by the vehicle. Was func_020a2238.
void CarPhysics::loadCarParams(const VehicleNameId& id) {
    if (isDesert) {
        gravity = -0x257ff;
    } else if (isRally) {
        gravity = -0x2cfff;
    } else {
        gravity = -0x29fff;
    }
    wheelTravelVisualMin = -0x199;
    wheelTravelVisualMax = 0x19a;
    wheelSteerScale = FX32_HALF;
    const CarParams* params = vehicleConfig->getCarParams(id);
    frontRadius = params->frontRadius;
    rearRadius = params->rearRadius;
    steerEffectSpeedFraction1 = params->steerEffectSpeedFraction1;
    steerEffectSpeedFraction2 = params->steerEffectSpeedFraction2;
    steerWhenFast = params->steerWhenFast;
    steerSpeedMultiplier = params->steerSpeedMultiplier;
    suspensionForceLinearY = params->suspensionForceLinearY;
    suspensionForceLinearXZ = params->suspensionForceLinearXZ;
    suspensionFrictionLinear = params->suspensionFrictionLinear;
    suspensionForceRoll = params->suspensionForceRoll;
    suspensionForcePitch = params->suspensionForcePitch;
    angularFrictionYAir = params->angularFrictionYAir;
    angularFrictionXZAir = params->angularFrictionXZAir;
    angularFrictionXZGround = params->angularFrictionXZGround;
    angularFrictionYHandbrake = params->angularFrictionYHandbrake;
    collisionElasticity = params->collisionElasticity;
    selfRightingTorque = params->selfRightingTorque;
    handbrakeFriction = params->handbrakeFriction;
    brakeFriction = params->brakeFriction;
    wheelTravelPhys = params->wheelTravelPhys;
    wheelTravelVisualMin = params->wheelTravelVisualMin;
    wheelTravelVisualMax = params->wheelTravelVisualMax;
    frontWheel = params->frontWheel;
    rearWheel = params->rearWheel;
    frontWheelPhysicsPos = frontWheel;
    rearWheelPhysicsPos = rearWheel;
    chassisRightFront = params->chassisExtentRightFront;
    chassisLeftFront = params->chassisExtentRightFront;
    chassisRightRear = params->chassisExtentRightRear;
    chassisLeftRear = params->chassisExtentRightRear;
    chassisLeftFront.x = -chassisLeftFront.x;
    chassisLeftRear.x = -chassisLeftRear.x;
    bodyRollMultiplier = params->bodyRollMultiplier;
    bodyRollMax = params->bodyRollMax;
    centreOfGravityInZ = params->centreOfGravityInZ;
    speedBoostTorque = params->speedBoostTorque;
    speedTrapTorque = params->speedTrapTorque;
    airTurnFactor = params->airTurnFactor;
    airTurnDecay = params->airTurnDecay;
    airBrakeFactor = params->airBrakeFactor;
    airDragFactor = params->airDragFactor;
    halfFirstGearSpeed = FX_Mul(params->gearSpeed[0], FX32_HALF);
    steerRate = params->steerRate;
    steerSpring = params->steerSpring;
    steerFriction = params->steerFriction;
    useSpringSteering = params->useSpringSteering;
    driftForwardMultiplier = params->driftForwardMultiplier;
    driftEnergyDecay = params->driftEnergyDecay;
    powerSlideIncrement = params->powerSlideIncrement;
    powerSlideDecrement = params->powerSlideDecrement;
    if (gearbox == 0) {
        gearbox = new Gearbox(params);
    } else {
        gearbox->setParams(params);
    }
    topSpeed = gearbox->getTopSpeed();
    steerBrakeFriction = params->steerBrakeFriction;
    steerBrakeFrictionLow = params->steerBrakeFrictionLow;
    steerBrakeFrictionHigh = params->steerBrakeFrictionHigh;
    steerBrakeRamp = params->steerBrakeRamp;
    carSurfaceParams.sideFriction = params->sideFriction;
    carSurfaceParams.steerWhenFast = params->steerWhenFast;
    carSurfaceParams.steerWhenSlow = params->steerWhenSlow;
    carSurfaceParams.angularFrictionYGround = params->angularFrictionYGround;
    carSurfaceParams.normalDrivingFriction = params->normalDrivingFriction;
    surfaceParams = carSurfaceParams;
}

// 0x020a21d0, OK (called from 0x020a17c0 and 0x020a5024): v scaled by s.
// EVIDENCE: (v.x * s, v.y * s, v.z * s) in fx32. Was func_020a21d0.
FxVec3 scaleVec(const FxVec3& v, fx32 s) {
    return FxVec3(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

// 0x020a2190, OK (called from 0x020a17c0 and 0x020a5024): a - b.
// EVIDENCE: the difference a - b. Was func_020a2190.
FxVec3 subVec(const FxVec3& a, const FxVec3& b) {
    return FxVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// 0x020a17c0 (step 7 of update): the wheels' rays and contacts. Each wheel's ray down (0x020a15f0) and the
// four chassis corners' segments down from the roof height (0x020a13e8) are cast; while upside down a ray along row 1
// (bodyHits[4]: the ground under the roof, upsideDownFloorY), on surfaces 9 and 10 one along -row 1 (bodyHits[5]: pulls velocityX
// toward the surface by the depth). The wheels are set from their rays (0x020a1550), each corner's contact pushes the
// body (0x020a0a74); the averaged contact normal takes its part out of velocityX, the impulses (collisionImpulseX, collisionSpinX) are
// added to velocityX and angularVelocityX over their count, and the speed is damped.
// Matching needed: vf9's second argument (the zero stays in r2 for it), the roof height in a local added before
// frontWheel.y, (int) on the loops' size(), the scaled vectors added field by field (V3(...) += takes the field's
// address), 0x020a49a0's scale helper for n * 15, the negated row 1 through a Vec temporary, and the depth's absolute
// value as a ?: in the call to operator*. The test of k is dead code the ROM keeps (k is never 0).
// EVIDENCE: casts every wheel's ray (castWheelRay) and the chassis corners' segments (castCornerSegment), sets the
//   wheels' contact (setWheelContact, onGround, allWheelsOnGround, landed), and applies the corners' collisions
//   (collideCorner): the impulses go into velocity and the spin. Was func_020a17c0.
void CarPhysics::updateContacts() {
    collisionSpinX = 0;
    collisionSpinY = 0;
    collisionSpinZ = 0;
    collisionImpulseX = 0;
    collisionImpulseY = 0;
    collisionImpulseZ = 0;
    collisionNormalX = 0;
    collisionNormalY = 0;
    collisionNormalZ = 0;
    collisionCount = 0;
    collisionPointX = 0;
    collisionPointY = 0;
    collisionPointZ = 0;
    CollisionWorldBase* world = CollisionWorldHolder<CollisionWorldBase>::s_instance;
    world->setQueryMasks(1, 0);
    u8 wasOnGround = onGround;
    unk_118 = 0;
    onGround = 0;
    landed = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        castWheelRay(wheels[i], &wheelHits[i]);
    }
    fx32 h = FX_Mul(FX_Mul(playerCar->modelSizeY, FX32_HALF), 0xae1);
    FxVec3 roofPoint(0, h + frontWheel.y, 0);
    FxVec3 leftFront(chassisLeftFront);
    FxVec3 rightFront(chassisRightFront);
    FxVec3 leftRear(chassisLeftRear);
    FxVec3 rightRear(chassisRightRear);
    castCornerSegment(0, roofPoint, leftFront);
    castCornerSegment(1, roofPoint, rightFront);
    castCornerSegment(2, roofPoint, leftRear);
    castCornerSegment(3, roofPoint, rightRear);
    if (matrix.row1.y >= 0) {
        upsideDown = 0;
    } else {
        upsideDown = 1;
        CollisionSegment seg;
        seg.start.x = matrix.row3.x;
        seg.start.y = matrix.row3.y;
        seg.start.z = matrix.row3.z;
        seg.dir.x = matrix.row1.x;
        seg.dir.y = matrix.row1.y;
        seg.dir.z = matrix.row1.z;
        seg.length = 0x2000;
        CollisionWorldHolder<CollisionWorldBase>::s_instance->queueSegment(&seg, &bodyHits[4]);
    }
    if (onLoopDeLoop || onHalfLoop) {
        loopRayQueued = 1;
        CollisionSegment seg;
        seg.start.x = matrix.row3.x;
        seg.start.y = matrix.row3.y;
        seg.start.z = matrix.row3.z;
        FxVec3 down(-matrix.row1.x, -matrix.row1.y, -matrix.row1.z);
        seg.dir.x = down.x;
        seg.dir.y = down.y;
        seg.dir.z = down.z;
        seg.length = FX32_ONE;
        CollisionWorldHolder<CollisionWorldBase>::s_instance->queueSegment(&seg, &bodyHits[5]);
    }
    world->castQueuedSegments();
    int touching = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        u8 contact = setWheelContact(wheels[i], wheelHits[i]);
        wheelOnGround[i] = contact;
        if (contact) {
            touching++;
        }
    }
    allWheelsOnGround = touching == 4;
    landed = !wasOnGround && onGround;
    collided = 0;
    collisionMagnitude = 0;
    collideCorner(0, leftFront);
    collideCorner(1, rightFront);
    collideCorner(2, leftRear);
    collideCorner(3, rightRear);
    if (upsideDown) {
        if (bodyHits[4].size() != 0) {
            upsideDownFloorY = bodyHits[4][0].point.y + FX32_ONE;
        } else {
            upsideDown = 0;
        }
        bodyHits[4].clear();
    }
    if (loopRayQueued) {
        if (bodyHits[5].size() != 0) {
            fx32 t = speedMagnitude - FX32_ONE;
            if (t > 0x5000) {
                t = 0x5000;
            }
            if (t < 0) {
                t = 0;
            }
            const CollisionHit& loopHit = bodyHits[5][0];
            t = FX_Mul(FX_Div(t, 0x5000), 0x2000);
            FxVec3 m = (loopHit.distance < 0 ? -loopHit.distance : loopHit.distance) * FxVec3(-loopHit.normal.x, -loopHit.normal.y, -loopHit.normal.z);
            FxVec3 a(FX_Mul(m.x, t), FX_Mul(m.y, t), FX_Mul(m.z, t));
            velocityX += a.x;
            velocityY += a.y;
            velocityZ += a.z;
        }
        loopRayQueued = 0;
        bodyHits[5].clear();
    }
    if (collisionCount <= 0) {
        return;
    }
    collisionNormalX /= collisionCount;
    collisionNormalY /= collisionCount;
    collisionNormalZ /= collisionCount;
    V3(velocityX) = applyDriveForce_project(V3(velocityX), V3(collisionNormalX));
    if (restingUpsideDown) {
        return;
    }
    fx32 inv = FX_Inv((fx32)(collisionCount * FX32_ONE + 0.5));
    FxVec3 a(FX_Mul(collisionImpulseX, inv), FX_Mul(collisionImpulseY, inv), FX_Mul(collisionImpulseZ, inv));
    velocityX += a.x;
    velocityY += a.y;
    velocityZ += a.z;
    inv = FX_Inv((fx32)(collisionCount * FX32_ONE + 0.5));
    FxVec3 b(FX_Mul(collisionSpinX, inv), FX_Mul(collisionSpinY, inv), FX_Mul(collisionSpinZ, inv));
    angularVelocityX += b.x;
    angularVelocityY += b.y;
    angularVelocityZ += b.z;
    FxVec3 n(V3(collisionImpulseX));
    n.normalize();
    if (isDesert && framesOnGround < 16 && n.y > 0xe3d && n.y < 0xfae) {
        FxVec3 c = applyFrictionAndGravity_scale(n, 0xf000);
        velocityX += c.x;
        velocityY += c.y;
        velocityZ += c.z;
    }
    fx32 k = n.y < isDesert ? 0xe66 : 0xf33;
    if (k != 0) {
        if (isDesert) {
            velocityX = FX_Mul(velocityX, 0xef6);
            velocityZ = FX_Mul(velocityZ, 0xef6);
        } else {
            velocityX = FX_Mul(velocityX, 0xef6);
            velocityY = FX_Mul(velocityY, 0xef6);
            velocityZ = FX_Mul(velocityZ, 0xef6);
        }
        speedTrapDrive -= 0x400;
        if (speedTrapDrive < 0) {
            speedTrapDrive = 0;
        }
    } else {
        velocityY = FX_Mul(velocityY, 0xacd);
    }
}

// 0x020a15f0, OK (called from 0x020a17c0): the ray down from wheel (along -row1), its hits into *hits. s is a copy of
// a with the fields added in place (a Vec made from the sums computes a and s field by field).
// EVIDENCE: the ray down (-row 1) from the wheel through the collision world (queueSegment) into hits. Was func_020a15f0.
void CarPhysics::castWheelRay(CarWheel* wheel, std::vector<CollisionHit>* hits) {
    FxVec3 physicsPosition = wheel->getPhysicsPosition(matrix);
    FxVec3 a(physicsPosition.x - FX_Mul(matrix.row1.x, wheel->radius), physicsPosition.y - FX_Mul(matrix.row1.y, wheel->radius),
                       physicsPosition.z - FX_Mul(matrix.row1.z, wheel->radius));
    FxVec3 s(a);
    s.x += FX_Mul(matrix.row1.x, 0x1800);
    s.y += FX_Mul(matrix.row1.y, 0x1800);
    s.z += FX_Mul(matrix.row1.z, 0x1800);
    if (s.y < 20) {
        s.y = 20;
    }
    CollisionSegment seg;
    seg.start.x = s.x;
    seg.start.y = s.y;
    seg.start.z = s.z;
    FxVec3 d(-matrix.row1.x, -matrix.row1.y, -matrix.row1.z);
    seg.dir.x = d.x;
    seg.dir.y = d.y;
    seg.dir.z = d.z;
    seg.length = 0x1800 + 0x1332;
    hits->clear();
    CollisionWorldHolder<CollisionWorldBase>::s_instance->queueSegment(&seg, hits);
}

// 0x020a1550, OK (called from 0x020a17c0): wheel from the first hit of a list (none: not touching).
// EVIDENCE: the wheel's touching, compression and contactNormal from its ray's first hit; sets onGround.
//   Was setWheelContact.
u8 CarPhysics::setWheelContact(CarWheel* wheel, const std::vector<CollisionHit>& hits) {
    if (hits.empty()) {
        wheel->touching = 0;
        wheel->compression = wheel->radius - 0x1332;
        return 0;
    }
    const CollisionHit& hit = hits[0];
    s32 depth = 0x1800 - hit.distance;
    wheel->compression = depth;
    wheel->rawCompression = depth;
    wheel->touching = depth > 0;
    wheel->contactNormal.x = hit.normal.x;
    wheel->contactNormal.y = hit.normal.y;
    wheel->contactNormal.z = hit.normal.z;
    wheel->clampCompression();
    if (wheel->touching) {
        onGround = 1;
    }
    return wheel->touching;
}

// 0x020a13e8, OK (called from 0x020a17c0): the segment from roofPoint to cornerPoint (both in the object's space, moved
// by the matrix), its hits into bodyHits[corner]. What matching needed: the copy c (a held in registers over the second
// call), the difference taken in place in c (z, y, x) before its fields are stored, len stored after FX_InvFx64c, fy and
// fz read first (the ROM loads y, z, x) and the unk_00 stores in y, x, z order.
// EVIDENCE: the segment from the roof point (updateContacts) down to a chassis corner (chassisLeftFront..
//   chassisRightRear): it starts at matrix * roofPoint, its direction is cornerPoint - roofPoint; through the collision
//   world into bodyHits[corner]. Was func_020a13e8.
void CarPhysics::castCornerSegment(int corner, const FxVec3& roofPoint, const FxVec3& cornerPoint) {
    if (onLoopDeLoop) {
        return;
    }
    if (halfLoopFrames > 6) {
        return;
    }
    CollisionSegment seg;
    fx32 fy = cornerPoint.y;
    fx32 fz = cornerPoint.z;
    FxVec3 a(cornerPoint.x, fy, fz);
    MTX_MultVec43(&a, (const MtxFx43*)&matrix, &a);
    FxVec3 c(a);
    FxVec3 b(roofPoint);
    MTX_MultVec43(&b, (const MtxFx43*)&matrix, &b);
    seg.start.y = b.y;
    seg.start.x = b.x;
    seg.start.z = b.z;
    c.z -= b.z;
    c.y -= b.y;
    c.x -= b.x;
    seg.dir.x = c.x;
    seg.dir.y = c.y;
    seg.dir.z = c.z;
    fx32 len = VEC_Mag((const VecFx32*)&seg.dir);
    fx64c inv = FX_InvFx64c(len);
    seg.length = len;
    seg.dir.x = FX_Mul32x64c(seg.dir.x, inv);
    seg.dir.y = FX_Mul32x64c(seg.dir.y, inv);
    seg.dir.z = FX_Mul32x64c(seg.dir.z, inv);
    CollisionWorldHolder<CollisionWorldBase>::s_instance->queueSegment(&seg, &bodyHits[corner]);
}

// Was func_020a0a74_mulo: CarPhysics::collideCorner's multiply-by-matrix helper — out = v * m.
static inline void collideCorner_mulo(FxVec3& out, const FxVec3& v, const RowMtx43& m) {
    FxVec3 t = v;
    MTX_MultVec43(&t, (const MtxFx43*)&m, &t);
    out = t;
}
// EVIDENCE: a vector of three s64 (the wide products of the physics sums). Was Unk_020a0a74_S64.
struct Vec64 {
    s64 x, y, z;
};

// 0x020a0a74 (called from 0x020a17c0 for each chassis corner): the corner's first hit in bodyHits[corner] pushes the body
// back. The corner's point cornerPos moved by this frame's and last frame's matrices gives its velocity; the impulse along
// the hit's normal (with the collision elasticity collisionElasticity, a mass of 10 and an inertia of 2) goes to
// collisionImpulseX and collisionMagnitude; after 8 frames in the air a spin (collisionSpinX); the normal less 3/4 of the lever arm, flattened and
// scaled by the depth, to collisionPushX; the hit's point and normal to collisionPointX and collisionNormalX; a rumble; the list is cleared.
// REVISIT: shapes only the registers and stack slots ask for (2026-12-16). d, n and the s64 copies of r are written
// through pointers to local structs (they become scalars in the optimizer's second pass, which gives the slots), with
// dead stores for the slot order. J's z and x factors are read into enum locals: a local of another type than the
// value is not forwarded into its one use, so n.z is loaded before y's product is numbered, and that number decides
// J's registers (docs/2026-11-30_mwcc_compiler_behaviour.md, "Reading the allocator's state"). The original source
// probably had another form with the same order.
// EVIDENCE: a chassis corner's hit (bodyHits[corner], cast by castCornerSegment from cornerPos) gives an impulse along the
//   hit's normal with restitution collisionElasticity, a push and a spin; called for the four corners, not the wheels.
//   Was func_020a0a74.
void CarPhysics::collideCorner(int corner, const FxVec3& cornerPos) {
    fx32 rx, ry, rz;
    if (onLoopDeLoop) {
        return;
    }
    if (halfLoopFrames > 6) {
        return;
    }
    if (bodyHits[corner].size() == 0) {
        return;
    }
    const CollisionHit& h = bodyHits[corner][0];
    FxVec3 a;
    collideCorner_mulo(a, cornerPos, matrix);
    FxVec3 b;
    collideCorner_mulo(b, cornerPos, prevMatrix);
    FxVec3 d;
    FxVec3* pd = &d;
    pd->x = a.x - b.x;
    pd->y = a.y - b.y;
    pd->z = a.z - b.z;
#define n (*(const FxVec3*)&h.normal)
    fx32 inv = FX_Inv(0x44);
    FxVec3 v(FX_Mul(pd->x, inv), FX_Mul(pd->y, inv), FX_Mul(pd->z, inv));
    rz = a.z - matrix.row3.z;
    ry = a.y - matrix.row3.y;
    rx = a.x - matrix.row3.x;
    Vec64 N;
    Vec64* pn = &N;
    pn->y = 0;
    pn->z = 0;
    pn->x = 0;
    pn->y = n.y;
    pn->x = n.x;
    pn->z = n.z;
    fx32 vn = v.dot(n);
    if (vn >= 0) {
        vn = 0;
    }
    Vec64 R;
    Vec64* pr = &R;
    pr->x = 0;
    pr->y = 0;
    pr->z = 0;
    pr->z = rz;
    pr->y = ry;
    pr->x = rx;
    FxVec3 c;
    c.x = (fx32)((R.y * N.z - R.z * N.y + 0x800) >> FX32_SHIFT);
    c.y = (fx32)((R.z * N.x - R.x * N.z + 0x800) >> FX32_SHIFT);
    c.z = (fx32)((R.x * N.y - R.y * N.x + 0x800) >> FX32_SHIFT);
    fx32 imp = FX_Mul(-(collisionElasticity + FX32_ONE), vn);
    fx32 cc = FX_Div(c.dot(c), 0x1ffe);
    fx32 im = FX_Inv(0xa000);
    fx32 j = reset_div(imp, im + cc);
    enum Factor { FACTOR_MAX = 0x7fffffff };
    Factor jz = (Factor)n.z;
    Factor jx = (Factor)n.x;
    s64 jy = n.y + FX32_ONE;
    FxVec3 J;
    J.x = (fx32)(((s64)(fx32)jx * j + 0x800) >> FX32_SHIFT);
    J.y = (fx32)((jy * j + 0x800) >> FX32_SHIFT);
    J.z = (fx32)(((s64)(fx32)jz * j + 0x800) >> FX32_SHIFT);
    J.y = FX_Mul(J.y, n.y);
    if (framesInAir > 8) {
        FxVec3 t = FxVec3(rx, ry, rz);
        t.normalize();
        t.y = -t.y;
        t.x = -t.x;
        t.z = -t.z;
        t.y = FX_Mul(t.y, 0x333);
        FxVec3 u = t.cross(n);
        fx32 k = (0x3000 - h.distance) / 2;
        if (k < 0) {
            k = 0;
        }
        k = FX_Mul(k, 0x3c000);
        u.x = FX_Mul(u.x, k);
        u.y = FX_Mul(u.y, k);
        u.z = FX_Mul(u.z, k);
        fx32 s = FX_Mul(n.y, 0x19a);
        if (s < 0) {
            s = -s;
        }
        u.x = FX_Mul(u.x, s);
        u.z = FX_Mul(u.z, s);
        if (!isRally) {
            u.y = -u.y;
        }
        collisionSpinX += u.x;
        collisionSpinY += u.y;
        collisionSpinZ += u.z;
        collisionMagnitude += VEC_Mag(&u);
    }
    fx32 f = FX_Div(FX32_ONE, 0xa000);
    FxVec3 g(FX_Mul(J.x, f), FX_Mul(J.y, f), FX_Mul(J.z, f));
    collisionImpulseX += g.x;
    collisionImpulseY += g.y;
    collisionImpulseZ += g.z;
    collisionPointX = h.point.x;
    collisionPointY = h.point.y;
    collisionPointZ = h.point.z;
    FxVec3 w(n);
    w.x -= (fx32)((R.x * 0xc00 + 0x800) >> FX32_SHIFT);
    w.y -= (fx32)((R.y * 0xc00 + 0x800) >> FX32_SHIFT);
    w.z -= (fx32)((R.z * 0xc00 + 0x800) >> FX32_SHIFT);
    w.normalize();
    w.y = 0;
    fx32 q = FX_Mul(h.distance, 0x4400);
    w.x = FX_Mul(w.x, q);
    w.y = FX_Mul(w.y, q);
    w.z = FX_Mul(w.z, q);
    collisionPushX += w.x;
    collisionPushY += w.y;
    collisionPushZ += w.z;
    collisionNormalX += n.x;
    collisionNormalY += n.y;
    collisionNormalZ += n.z;
    collisionCount++;
    carRumbleOnImpact(getCarRumbleInstance(), speedFraction);
    bodyHits[corner].clear();
    collided = 1;
    collisionMagnitude += VEC_Mag(&J);
}
#undef n

// 0x020a074c, OK (step 1 of update): the surface most wheels are on (wheels[i]->unk_44; -1 none) scales the vehicle's
// surface numbers (carSurfaceParams into surfaceParams); surfaces 4, 7, 8, 9 and 10 (HalfLoop) under any wheel set flags (rumble,
// onSpeedBoost, onSpeedTrap, onLoopDeLoop, onHalfLoop).
// EVIDENCE: the SurfaceType most wheels are on picks the surface's SurfaceParams (VehicleConfig::getSurfaceParams) that
//   scale carSurfaceParams into surfaceParams; Rumble, SpeedBoost, SpeedTrap and loop surfaces under any wheel set the
//   rumble and the flags. Was func_020a074c.
//   Workbench session 20261123-000950: the SURFACE_SPEED_BOOST branch ran 4 times (f4259..5229; its playSound is the
//   function's only AudioManager::playSound call); carRumbleOnBrake 23 times. The speed trap and loop flags leave no
//   call to see; clearSpeedTrap ran at both checkpoints (localPlayerPassCheckpoint, f5560, f5781).
//   Workbench session 20261217-135014 (editor, test car on a speed trap block, CarPhysics at 0x0223b168): at f10977
//   CarPhysics::reset clears onSpeedTrap (1 -> 0) and this sets it again (pc 0x020a09f8, wheels on 8); the speed trap
//   path of updateSteeringAndThrottle then scales torqueScale. Session 20261217-131449 (StadiumB3's loop): surface 9
//   from f12382, onLoopDeLoop read by LocalPlayer::update (loop camera on f12382, off f12671).
void CarPhysics::updateSurface() {
    s32 best = -1;
    u8 onRumble = 0;
    u8 onBoost = 0;
    u8 onTrap = 0;
    u8 onLoop = 0;
    u8 onHalfLoopWheel = 0;
    u32 bestCount = 0;
    for (s32 surfaceId = -1; surfaceId < 12; surfaceId++) {
        u32 count = 0;
        for (u32 i = 0; i < 4; i++) {
            s32 surface = wheels[i]->surface;
            if (surface == surfaceId) {
                count++;
            }
            if (surface == SURFACE_RUMBLE) {
                onRumble = 1;
            } else if (surface == SURFACE_SPEED_BOOST) {
                onBoost = 1;
            } else if (surface == SURFACE_SPEED_TRAP) {
                onTrap = 1;
            } else if (surface == SURFACE_LOOP_DE_LOOP) {
                onLoop = 1;
            } else if (surface == SURFACE_HALF_LOOP) {
                onHalfLoopWheel = 1;
            }
        }
        if (count > bestCount) {
            best = surfaceId;
            bestCount = count;
        }
    }
    CarRumble* rumble = getCarRumbleInstance();
    if (onRumble) {
        carRumbleOnRumbleStrip(rumble, forwardSpeed);
    } else if (gearbox->brake > 0) {
        carRumbleOnBrake(rumble, forwardSpeed);
    } else {
        carRumbleStop(rumble);
    }
    SurfaceParams surf;
    if (vehicleConfig->getSurfaceParams(best, &surf)) {
        surfaceParams.sideFriction = FX_Mul(carSurfaceParams.sideFriction, surf.sideFriction);
        surfaceParams.steerWhenFast = FX_Mul(carSurfaceParams.steerWhenFast, surf.steerWhenFast);
        surfaceParams.steerWhenSlow = FX_Mul(carSurfaceParams.steerWhenSlow, surf.steerWhenSlow);
        surfaceParams.angularFrictionYGround =
            FX_Mul(carSurfaceParams.angularFrictionYGround, surf.angularFrictionYGround);
        surfaceParams.normalDrivingFriction = surf.normalDrivingFriction;
    } else {
        surfaceParams = carSurfaceParams;
    }
    if (onBoost) {
        if (torqueScale != speedBoostTorque) {
            AudioManager* audio = audioManager;
            audio->playSound(soundEffectNamesGetInstance()->unk_50);
            cameraManager->fovKickRising = 1;
        }
        torqueScale = speedBoostTorque;
    }
    onSpeedBoost = onBoost;
    if (onTrap) {
        if (!onSpeedTrap) {
            speedTrapDrive = drive;
        }
        onSpeedTrap = 1;
    }
    if (onSpeedTrap && onBoost) {
        onSpeedTrap = 0;
    }
    onLoopDeLoop = onLoop;
    onHalfLoop = onHalfLoopWheel;
    if (onHalfLoop) {
        halfLoopFrames++;
    } else {
        halfLoopFrames = 0;
    }
    if (onSpeedBoost) {
        return;
    }
    if (!onSpeedTrap) {
        torqueScale = FX32_ONE;
    }
}

// 0x020a0444, OK (step 6 of update): the pad changes the motion while framesInAir > 8. Left and Right (0x20, 0x10) move
// angularVelocityY by a step that shrinks each frame (airTurnStep *= airTurnDecay), the first one held deciding the
// side; B or Down (2, 0x80) and, unless A (1) is held, each frame, take row 2 times airBrakeFactor / airDragFactor off
// velocityX while it still points the way it did at the start (airStartVelocity).
// EVIDENCE: after 8 frames in the air the pad's Left/Right spin the car (airTurnFactor, airTurnDecay), B/Down brake
//   (airBrakeFactor) and no A drags (airDragFactor). Was func_020a0444.
//   Workbench session 20261123-000950: called every car step (3695), it read the pad (PadTouchInput::isHeld, held
//   not pressed) on only 1410 calls, from f3614 on (only steps with framesInAir > 8 read it).
void CarPhysics::applyAirControl() {
    if (framesInAir > 8) {
        Input* pad = inputDevice;
        if (!airControlStarted) {
            airTurnStep = airTurnFactor;
            airTurnLeft = airTurnRight = 0;
            airStartVelocity.x = velocityX;
            airStartVelocity.y = velocityY;
            airStartVelocity.z = velocityZ;
            airStartForward = matrix.row2;
        }
        airControlStarted = 1;
        if (pad->isHeld(0x20)) {
            if (!airTurnRight) {
                airTurnLeft = 1;
            }
            if (airTurnLeft) {
                angularVelocityY -= airTurnStep;
                airTurnStep = FX_Mul(airTurnStep, airTurnDecay);
            }
        }
        if (pad->isHeld(0x10)) {
            if (!airTurnLeft) {
                airTurnRight = 1;
            }
            if (airTurnRight) {
                angularVelocityY += airTurnStep;
                airTurnStep = FX_Mul(airTurnStep, airTurnDecay);
            }
        }
        if (pad->isHeld(2) || pad->isHeld(0x80)) {
            FxVec3 t(FX_Mul(matrix.row2.x, airBrakeFactor), FX_Mul(matrix.row2.y, airBrakeFactor),
                               FX_Mul(matrix.row2.z, airBrakeFactor));
            FxVec3 v(velocityX - t.x, velocityY - t.y, velocityZ - t.z);
            if (v.dot(airStartVelocity) > 0) {
                velocityX = v.x;
                velocityY = v.y;
                velocityZ = v.z;
            }
        }
        if (!pad->isHeld(1)) {
            FxVec3 t(FX_Mul(matrix.row2.x, airDragFactor), FX_Mul(matrix.row2.y, airDragFactor),
                               FX_Mul(matrix.row2.z, airDragFactor));
            FxVec3 v(velocityX - t.x, velocityY - t.y, velocityZ - t.z);
            if (v.dot(airStartVelocity) > 0) {
                velocityX = v.x;
                velocityY = v.y;
                velocityZ = v.z;
            }
        }
    } else {
        airControlStarted = 0;
    }
}
