// 0x020a0444..0x020a6050 (.text), 0x020e1e68..0x020e1f48 (.data: the wheels' turn cap and the string pool):
// CarPhysics (src/unk_020a58ac.h), the vehicle's physics, ARM. One translation unit: the string pool runs from the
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

// The object has no data of src/unk_020069b8.h's add.
#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"
#include "unk_020e54c0.h"
#include "unk_020ffca8_car.h"

// The collision world's interface (src/unk_0205e334.h); only its slot 10 is called here.
struct Unk_020debe8 {
    virtual ~Unk_020debe8();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(u32 mask, u32 exclude);
    virtual void vf10(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits);
    virtual void vf11();
};
template <class T>
struct Unk_020dec44_T {
    static T* s_instance;
};

#include <nitro/code32.h>

// A field triple (velocityX.., angularVelocityX..) as a vector.
#define V3(f) (*(Unk_020738a0_Vec*)&(f))

// a / b, 0 when b is 0 (both read before the test).
static inline fx32 func_020a0350_div(fx32 a, fx32 b) {
    return b == 0 ? 0 : FX_Div(a, b);
}

extern "C" s32 data_020dd388;

// .data 0x020e1e68 (0x333): the cap of the wheels' turn that 0x020a25a8 gives overlay 2's object.
fx32 data_020e1e68 = 0x333;

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi); src/unk_02046e5c.cpp has the same helper.
static inline int func_020a25a8_radToIdx(fx32 rad) {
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

// The vehicles' settings (src/unk_020a863c.cpp); only getCarParams is called here.
struct VehicleConfig {
    BOOL getSurfaceParams(int i, SurfaceParams* out);
    const CarParams* getCarParams(const Unk_020069b8& name);
};
extern VehicleConfig* vehicleConfig;

// The Rumble Pak's requests (src/unk_020a759c.cpp), made on first use.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};
// 0x68 bytes, made on first use (src/unk_020052cc.cpp has the same stand-in).
struct SoundEffectNames {
    u8 unk_00[0x50];
    u8 unk_50[0x68 - 0x50];
    SoundEffectNames();
};
struct CameraManager {
    u8 unk_00[0x2c];
    u8 unk_2C;
};
extern "C" {
extern Unk_020a79ac* data_020ffca4;
extern SoundEffectNames* soundEffectNames;
extern CameraManager* cameraManager;
void func_020a7614(Unk_020a79ac* p, s32 a);
void func_020a76c8(Unk_020a79ac* p);
void func_020a78cc(Unk_020a79ac* p, s32 a);
void func_020a78ec(Unk_020a79ac* p, s32 a);
}
#include "unk_020f35d0.h"

static inline Unk_020a79ac* Unk_020a79ac_getInstance() {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    return data_020ffca4;
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// Called, not inlined, by func_020a5024_project (0x020a5024, 0x020a17c0).
Unk_020738a0_Vec func_020a2190(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b);
Unk_020738a0_Vec func_020a21d0(const Unk_020738a0_Vec& v, fx32 s);

// v without its part along n (n is a unit vector; v itself when n is zero).
// Inlined into its callers (0x020a5024, 0x020a17c0), the calls inside it are not: the copy constructor, dot,
// 0x020a21d0 and 0x020a2190 stay calls. The compiler does not inline a call inside a function it inlines, which is
// also why update calls normalize, cross and operator= (Unk_020a58ac_Mtx::fixRow).
static inline Unk_020738a0_Vec func_020a5024_project(const Unk_020738a0_Vec& v, const Unk_020738a0_Vec& n) {
    if (n.x == 0 && n.y == 0 && n.z == 0) {
        return v;
    }
    return func_020a2190(v, func_020a21d0(n, n.dot(v)));
}

// v scaled by k (0x020a49a0, and 0x020a17c0 for n * 15).
static inline Unk_020738a0_Vec func_020a49a0_scale(const Unk_020738a0_Vec& v, fx32 k) {
    return Unk_020738a0_Vec(FX_Mul(v.x, k), FX_Mul(v.y, k), FX_Mul(v.z, k));
}

// The surfaces' names: the first strings of the pool, which no code loads (the link left the table out).
static const char* s_surfaceNames[] = {
    "SURFACE_Unknown", "SURFACE_Tarmac", "SURFACE_Grass", "SURFACE_Gravel", "SURFACE_Sand", "SURFACE_Rumble",
    "SURFACE_Dirt", "SURFACE_Wood", "SURFACE_SpeedBoost", "SURFACE_SpeedTrap", "SURFACE_LoopDeLoop", "SURFACE_Count",
};

// The order of the functions. The compiler defers each function to the end of the file and then writes them in the
// reverse of their order here, so the source has them highest address first; whether a call is inlined depends on it.
// The template copies those functions need come after the constructor, at the end of the object.

CarPhysics::CarPhysics(const Unk_020069b8& id)
    : frontRadius(0), rearRadius(0), gravity(0), steerEffectSpeedFraction1(0), steerEffectSpeedFraction2(0),
      steerWhenFast(0), steerSpeedMultiplier(FX32_ONE), wheelSteerScale(0), suspensionForceLinearY(0),
      suspensionForceLinearXZ(0), suspensionFrictionLinear(0), suspensionForceRoll(0), suspensionForcePitch(0),
      angularFrictionYAir(0), angularFrictionYHandbrake(0), angularFrictionXZAir(0), angularFrictionXZGround(0),
      unk_084(0), collisionElasticity(0), selfRightingTorque(0), handbrakeFriction(0), brakeFriction(0),
      frontWheel(0, 0, 0), rearWheel(0, 0, 0), unk_0B0(0, 0, 0), unk_0BC(0, 0, 0), wheelTravelPhys(0),
      wheelTravelVisualMin(0), wheelTravelVisualMax(0), onGround(0), unk_10C(0), unk_110(0), unk_114(0), unk_118(0),
      unk_11C(0), unk_120(0), unk_124(0), unk_128(0), unk_12C(0), unk_130(0), unk_134(0), unk_138(0), unk_13C(0),
      unk_140(1), unk_144(0), unk_148(0), unk_14C(0), unk_150(0), invFrontRadius(FX32_ONE), invRearRadius(FX32_ONE),
      forwardSpeed(0), sideSpeed(0), velocityX(0), velocityY(0), velocityZ(0), speedMagnitude(0), topSpeed(0),
      unk_23C(0), unk_240(0), steering(0), useSpringSteering(0), steeringSpeed(0), steerSpring(0), steerFriction(0),
      angularVelocityX(0), angularVelocityY(0), angularVelocityZ(0), unk_270(0), time(0), unk_278(0), unk_27C(0),
      unk_280(0), unk_284(0), unk_288(0), unk_28C(0), unk_290(0), unk_294(0), steerRate(0), random(0), unk_2E0(0),
      powerSlide(0), throttle(0), brake(0), steerInput(0), unk_2F4(0), wheelSteerAngle(0), frameCount(0),
      speedFraction(0), playerCar(0), gearbox(0), unk_30C(0), unk_310(0), unk_314(1), unk_315(1), vehicleName(id),
      unk_31C(0), unk_320(0), unk_324(-0x1fff), torqueScale(FX32_ONE), unk_32C(0), onSpeedBoost(0), onSpeedTrap(0),
      onLoopDeLoop(0), unk_36B(0), atBounds(0), bodyRoll(0), bodyRollMultiplier(0x10), bodyRollMax(0x5666),
      centreOfGravityInZ(0x3666), speedBoostTorque(0x3800), speedTrapTorque(0x800), steerBrakeFriction(0),
      steerBrakeFrictionLow(0), steerBrakeFrictionHigh(0), unk_3D4(0), upsideDown(0), unk_3F0(0), unk_3F8(0),
      unk_3F9(0), isDesert(0), isRally(0) {
    for (int i = 0; i < 8; i++) {
        wheelHits[i].reserve(4);
        unk_1B4[i].reserve(4);
    }
    if (id == Unk_020069b8("desert")) {
        isDesert = 1;
    } else if (id == Unk_020069b8("rally")) {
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
    MI_CpuCopyFast(&matrix, &prevMatrix, sizeof(Unk_020a58ac_Mtx));
    unk_280 = 0;
    onGround = 0;
    allWheelsOnGround = 0;
    unk_10C = 0;
    unk_110 = 0;
    unk_114 = 0;
    unk_118 = 0;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_138 = 0;
    unk_13C = 0;
    unk_140 = 1;
    unk_144 = 0;
    unk_148 = 0;
    unk_14C = 0;
    unk_150 = 0;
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
    unk_288 = 0;
    unk_28C = 0;
    unk_290 = 0;
    unk_294 = 0;
    powerSlide = 0;
    onSpeedBoost = 0;
    onSpeedTrap = 0;
    onLoopDeLoop = 0;
    unk_36B = 0;
    atBounds = 0;
    unk_3F9 = 0;
    driftEnergy = 0;
    unk_3A0 = 0;
    unk_3A4 = FX32_ONE;
    unk_3A8 = 0;
    upsideDown = 0;
    unk_3F0 = 0;
    unk_3F8 = 0;
    unk_3F4 = 0;
    unk_338 = 0;
    airTurnStep = 0;
    framesOnGround = 0;
    framesInAir = 0;
    speedMagnitude = 0;
    unk_23C = 0;
    unk_240 = 0;
    steering = 0;
    steeringSpeed = 0;
    time = 0;
    unk_2E0 = 0;
    wheelSteerAngle = 0;
    frameCount = 0;
    speedFraction = 0;
    unk_30C = 0;
    unk_314 = 1;
    surfaceParams = carSurfaceParams;
    torqueScale = FX32_ONE;
    unk_32C = 0;
    bodyRoll = 0;
    unk_3D4 = 0;
    unk_320 = 0;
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
        unk_1B4[i].clear();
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
    matrix.fixRow(unk_2E0);
    unk_2E0 = (unk_2E0 + 1) & 3;
    updateWheels();
    MI_CpuCopyFast(&matrix, &prevMatrix, sizeof(Unk_020a58ac_Mtx));
    time += 0x44;
}




// 0x020a5024, OK (step 3 of update): the wheels' contact normals averaged; row 2 projected on that plane pushes
// velocityX; then unk_23C, unk_240, powerSlide and speedFraction.
// EVIDENCE: the gearbox's driveForce times torqueScale pushes velocity along the forward row projected on the ground
//   (wheels' contact normals); also the wheels' turn and powerSlide (powerSlideIncrement/Decrement). Was func_020a5024.
void CarPhysics::applyDriveForce() {
    Unk_020738a0_Vec n(0, 0, 0);
    int count = 0;
    for (int i = 0; i < 4; i++) {
        CarWheel* w = wheels[i];
        if (w->touching) {
            const Unk_020738a0_Vec& c = w->contactNormal;
            n.x += c.x;
            n.y += c.y;
            n.z += c.z;
            count++;
        }
    }
    n.normalize();
    if (count != 0) {
        Unk_020738a0_Vec t = func_020a5024_project(matrix.row2, n);
        fx32 k = FX_Mul(FX_Mul(torqueScale, gearbox->driveForce), 0x44);
        Unk_020738a0_Vec f(FX_Mul(t.x, k), FX_Mul(t.y, k), FX_Mul(t.z, k));
        velocityX += f.x;
        velocityY += f.y;
        velocityZ += f.z;
    }
    unk_23C += FX_Mul(forwardSpeed, invFrontRadius / data_020dd388);
    unk_240 += FX_Mul(forwardSpeed, invRearRadius / data_020dd388);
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
    speedFraction = func_020a0350_div(forwardSpeed, topSpeed);
}

// 0x020a4f4c, OK (called from 0x020a49a0): the forward friction's cap. d (the range of speedMagnitude) computed before
// the product is what puts |unk_3D4| in lr.
// EVIDENCE: the forward friction: brakeFriction times the gearbox's brake, its engineBrakeFriction, and
//   steerBrakeFriction ramped between steerBrakeFrictionLow and steerBrakeFrictionHigh (applyFrictionAndGravity caps
//   the forward speed's loss by it). Was func_020a4f4c.
fx32 CarPhysics::getForwardFriction() {
    Gearbox* o = gearbox;
    fx32 r = 0;
    if (o->brake > 0) {
        r = FX_MulInline(o->brake, brakeFriction);
    }
    if (o->shiftDelay == 0 || throttle == 0) {
        r += o->engineBrakeFriction;
    }
    s32 d = steerBrakeFrictionHigh - steerBrakeFrictionLow;
    fx32 a = FX_MulInline(MATH_ABS(unk_3D4), steerBrakeFriction);
    s32 n = speedMagnitude - steerBrakeFrictionLow;
    if (n < 0) {
        n = 0;
    }
    if (n > d) {
        n = d;
    }
    fx32 t = d == 0 ? 0 : FX_Div(n, d);
    return r + FX_MulInline(a, t);
}

// 0x020a49a0, OK (step 4 of update): on the ground, side and forward friction (row 0 against sideSpeed, row 2 against
// forwardSpeed, each capped) and the driving friction slow velocityX; unk_10C..unk_114 decay; the up vector unk_3A0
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
        Unk_020738a0_Vec a(FX_Mul(matrix.row0.x, f), FX_Mul(matrix.row0.y, f), FX_Mul(matrix.row0.z, f));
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
        Unk_020738a0_Vec b(FX_Mul(matrix.row2.x, f), FX_Mul(matrix.row2.y, f), FX_Mul(matrix.row2.z, f));
        velocityX += b.x;
        velocityY += b.y;
        velocityZ += b.z;
        fx32 k = FX_Mul(surfaceParams.normalDrivingFriction, 0x44);
        Unk_020738a0_Vec c = func_020a49a0_scale(*(const Unk_020738a0_Vec*)&velocityX, k);
        velocityX -= c.x;
        velocityY -= c.y;
        velocityZ -= c.z;
    }
    unk_10C = FX_Mul(unk_10C, 0xf33);
    unk_110 = FX_Mul(unk_110, 0xf33);
    unk_114 = FX_Mul(unk_114, 0xf33);
    Unk_020738a0_Vec n(*(const Unk_020738a0_Vec*)&unk_3A0);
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
    *(Unk_020738a0_Vec*)&unk_3A0 = n;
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
    if (!onLoopDeLoop && !unk_36B) {
        r = 0;
    }
    Unk_020738a0_Vec g(gx, gy - grav, gz);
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
// hard and pushes along row 2. The spin angularVelocityX turns the matrix and the speed plus the push unk_10C moves it
// (unless both are small); upside down the car rests on the ground found above (unk_3F0, 0x020a17c0), and the position
// is kept inside the track's bounds (atBounds). What made it match: axis and rot declared first (the stack has them
// below the operator* result), the angle's magnitude in a local, and the absolute values as MATH_ABS each time (the ROM
// takes |steering| twice).
// EVIDENCE: steering spins the body about its up row (blended between steerWhenSlow and steerWhenFast by speedFraction
//   and steerEffectSpeedFraction1/2), the drift (driftEnergy, driftForwardMultiplier, driftEnergyDecay) pushes forward,
//   then the spin turns the matrix and the velocity moves it, kept inside the track's bounds. Was func_020a3fe4.
void CarPhysics::steerAndMove() {
    Unk_020738a0_Vec axis;
    MtxFx43 rot;
    if (onGround && topSpeed > 0) {
        fx32 k = FX32_ONE;
        if (topSpeed != 0) {
            fx32 s = speedFraction;
            if (throttle == 0) {
                s = FX_Mul(s, steerSpeedMultiplier);
            }
            fx32 t = func_020a0350_div(s - steerEffectSpeedFraction1,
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
        Unk_020738a0_Vec w = func_020a49a0_scale(matrix.row1, a);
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
        Unk_020738a0_Vec m = FX_Mul(FX_Mul(driftEnergy, driftForwardMultiplier), h) * matrix.row2;
        velocityX += m.x;
        velocityY += m.y;
        velocityZ += m.z;
    }
    driftEnergy = FX_Mul(driftEnergy, driftEnergyDecay);
    Unk_020738a0_Vec v(velocityX + unk_10C, velocityY + unk_110, velocityZ + unk_114);
    if (unk_3F9 || (throttle == 0 && v.dot(v) < 0x19a)) {
        v.x = 0;
        v.y = 0;
        v.z = 0;
    } else {
        axis = V3(angularVelocityX);
        axis.normalize();
        fx32 mag = VEC_Mag(&V3(angularVelocityX));
        fx32 ang = FX_Mul(-mag, 0x44);
        MTX_RotAxis43(&rot, &axis, FX_SinIdx(func_020a25a8_radToIdx(ang)), FX_CosIdx(func_020a25a8_radToIdx(ang)));
        MTX_Concat33((const MtxFx33*)&matrix, (const MtxFx33*)&rot, (MtxFx33*)&matrix);
    }
    matrix.row3.x += FX_Mul(v.x, 0x44);
    matrix.row3.y += FX_Mul(v.y, 0x44);
    matrix.row3.z += FX_Mul(v.z, 0x44);
    unk_3F9 = 0;
    if (matrix.row1.y < 0 && upsideDown) {
        if (matrix.row3.y < unk_3F0) {
            matrix.row3.y = unk_3F0;
            velocityY = 0;
            velocityX = FX_Mul(velocityX, 0x59a);
            velocityZ = FX_Mul(velocityZ, 0x59a);
            angularVelocityX = FX_Mul(angularVelocityX, 0x733);
            angularVelocityY = FX_Mul(angularVelocityY, 0x733);
            angularVelocityZ = FX_Mul(angularVelocityZ, 0x733);
            unk_10C = FX_Mul(unk_10C, 0x733);
            unk_110 = FX_Mul(unk_110, 0x733);
            unk_114 = FX_Mul(unk_114, 0x733);
            unk_3F9 = 1;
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
    unk_3D4 += FX_Mul(steering - unk_3D4, steerBrakeRamp);
}

// 0x020a35c0 (step 8 of update, between the two 0x01fff404 loops): the wheels that touch push the body. Each one's
// force (its contact normal times its compression unk_28) adds to the force F (scaled by suspensionForceLinearXZ,
// suspensionForceLinearY, suspensionForceLinearXZ) and, at its point (scaled by suspensionForceRoll,
// suspensionForcePitch, turned by the matrix), to the torque T. The spin (angularVelocityX) is damped in the body's
// space (about y by the angular friction on the ground, angularFrictionYAir in the air; about x and z by
// angularFrictionXZGround), and its roll part tilts bodyRoll (desert), clamped to bodyRollMax and given to overlay 2's
// object. In the air, row 0 times centreOfGravityInZ rights the car. The speed along row 1 is damped by
// suspensionFrictionLinear per wheel; F and T over a frame (0x44) go into velocityX and angularVelocityX, both capped.
// unk_280, unk_284, unk_11C and the drift sum unk_28C follow. OK. What made it match: f and r copied then scaled field
// by field, ang as an if, g declared before s (its stack slot comes first), s copied with the copy constructor, row 1
// bound to a reference after the second MTX_MultVec33, T += g before the dot, the drift as a Vec of the differences
// added field by field, and the torque added by func_020a35c0_addCross (T += f.cross(r) rotates fp, sl and r9; binding
// the cross to a const reference first leaves the last field's add scheduled late). d += a x b, field by field.
static inline void func_020a35c0_addCross(Unk_020738a0_Vec& d, const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b) {
    d.x += FX32_CAST(((s64)a.y * b.z - (s64)a.z * b.y + 0x800LL) >> FX32_SHIFT);
    d.y += FX32_CAST(((s64)a.z * b.x - (s64)a.x * b.z + 0x800LL) >> FX32_SHIFT);
    d.z += FX32_CAST(((s64)a.x * b.y - (s64)a.y * b.x + 0x800LL) >> FX32_SHIFT);
}
// EVIDENCE: each touching wheel's compression along its contact normal is a force (suspensionForceLinearY/XZ) and, at
//   the wheel's place (suspensionForceRoll/Pitch), a torque; the spin is damped by the angular frictions
//   (angularFrictionXZGround, angularFrictionYAir, surfaceParams.angularFrictionYGround) and the up speed by
//   suspensionFrictionLinear; bodyRoll follows. Was func_020a35c0.
void CarPhysics::applySuspension() {
    Unk_020738a0_Vec F(0, 0, 0);
    Unk_020738a0_Vec T(0, 0, 0);
    int count = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        CarWheel* w = wheels[i];
        if (w->touching && !unk_3F9) {
            Unk_020738a0_Vec f(w->contactNormal);
            f.x = FX_Mul(f.x, w->compression);
            f.y = FX_Mul(f.y, w->compression);
            f.z = FX_Mul(f.z, w->compression);
            count++;
            F.x += FX_Mul(f.x, suspensionForceLinearXZ);
            F.y += FX_Mul(f.y, suspensionForceLinearY);
            F.z += FX_Mul(f.z, suspensionForceLinearXZ);
            Unk_020738a0_Vec r(w->unk_1C);
            r.x = FX_Mul(r.x, suspensionForceRoll);
            r.z = FX_Mul(r.z, suspensionForcePitch);
            MTX_MultVec33(&r, (const MtxFx33*)&matrix, &r);
            func_020a35c0_addCross(T, f, r);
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
    Unk_020738a0_Vec g;
    Unk_020738a0_Vec s(V3(angularVelocityX));
    MTX_MultVec43(&s, &m, &s);
    g = Unk_020738a0_Vec(0, 0, 0);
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
    playerCar->unk_2B8 = bodyRoll;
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
    const Unk_020738a0_Vec& up = matrix.row1;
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
    if ((onLoopDeLoop || unk_36B) && speed > cap) {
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
        unk_280 = time;
    }
    if (count != 2 && count != 1) {
        unk_284 = time;
    }
    if (unk_118) {
        unk_11C = 0;
    } else {
        unk_11C += 0x44;
    }
    if (unk_11C < 0x19a && unk_288 < 0x119a) {
        Unk_020738a0_Vec d(matrix.row3.x - prevMatrix.row3.x, matrix.row3.y - prevMatrix.row3.y,
                           matrix.row3.z - prevMatrix.row3.z);
        unk_28C += d.x;
        unk_290 += d.y;
        unk_294 += d.z;
        unk_288 += 0x44;
    } else {
        unk_28C = 0;
        unk_290 = 0;
        unk_294 = 0;
        unk_288 = 0;
    }
}

// 0x020a32a4, OK (step 2 of update): steering follows steerInput (at steerRate per second, or, while useSpringSteering
// is set, as a spring: steeringSpeed its speed, steerSpring and steerFriction stiffness and damping); forwardSpeed and
// sideSpeed the speed along rows 2 and 0; unk_31C chosen from the flags and passed on to overlay 2's object; steering
// kept in -0xfff..0x1000.
// EVIDENCE: steering follows steerInput at steerRate or as a spring (useSpringSteering, steerSpring, steerFriction);
//   forwardSpeed and sideSpeed from velocity; throttle, brake and the surface flags give the drive passed to
//   Gearbox::update. Was func_020a32a4.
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
    forwardSpeed = matrix.row2.dot(*(Unk_020738a0_Vec*)&velocityX);
    sideSpeed = matrix.row0.dot(*(Unk_020738a0_Vec*)&velocityX);
    unk_31C = 0;
    if (onSpeedBoost) {
        unk_31C = FX32_ONE;
    } else if (onSpeedTrap) {
        if (forwardSpeed > 0x19a && brake > 0) {
            unk_31C = -brake;
        } else {
            unk_31C = unk_320;
        }
        torqueScale = FX_Mul(torqueScale, speedTrapTorque);
        if (torqueScale < 32) {
            torqueScale = 0;
        }
    } else if (throttle > 0 && brake > 0) {
        if (speedMagnitude < unk_310) {
            unk_31C = FX32_ONE;
        }
    } else if (throttle > 0) {
        unk_31C = throttle;
    } else {
        unk_31C = -brake;
    }
    gearbox->update(forwardSpeed, unk_31C, FX_Mul(matrix.row1.y, FX32_ONE));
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

// 0x020a2f1c, OK (the constructor's step, 0x020a2e18): the four wheels made again. frontWheel, rearWheel, unk_0B0 and
// unk_0BC are vectors (two pairs of points: front and back?), the other side's the same with x negated.
// EVIDENCE: deletes the wheels and makes four CarWheel: frontWheel and its mirror with frontRadius, rearWheel and its
//   mirror with rearRadius, with wheelTravelPhys and wheelTravelVisualMin/Max. Was func_020a2f1c.
void CarPhysics::createWheels() {
    deleteAll(wheels);
    Unk_020738a0_Vec b0(unk_0B0);
    Unk_020738a0_Vec b1(unk_0BC);
    Unk_020738a0_Vec a0(frontWheel);
    Unk_020738a0_Vec a1(rearWheel);
    b0.x = -b0.x;
    b1.x = -b1.x;
    a0.x = -a0.x;
    a1.x = -a1.x;
    wheels.push_back(
        new CarWheel(frontWheel, unk_0B0, wheelTravelPhys, frontRadius, wheelTravelVisualMin, wheelTravelVisualMax));
    wheels.push_back(new CarWheel(a0, b0, wheelTravelPhys, frontRadius, wheelTravelVisualMin, wheelTravelVisualMax));
    wheels.push_back(
        new CarWheel(rearWheel, unk_0BC, wheelTravelPhys, rearRadius, wheelTravelVisualMin, wheelTravelVisualMax));
    wheels.push_back(new CarWheel(a1, b1, wheelTravelPhys, rearRadius, wheelTravelVisualMin, wheelTravelVisualMax));
}

// 0x020a2e48, OK (called from overlay 2): the matrix from m, the motion fields cleared.
// EVIDENCE: sets matrix and prevMatrix from m and clears the motion (velocity, spin, impulses); overlay 2's player
//   calls it to place the car, with withWheels to update the wheels at once. Was func_020a2e48.
void CarPhysics::setMatrix(const MtxFx43* m, BOOL withWheels) {
    MI_CpuCopyFast(m, &matrix, sizeof(matrix));
    MI_CpuCopyFast(&matrix, &prevMatrix, sizeof(prevMatrix));
    unk_280 = 0;
    onGround = 1;
    unk_10C = 0;
    unk_110 = 0;
    unk_114 = 0;
    unk_118 = 0;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_138 = 0;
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
    unk_288 = 0;
    unk_28C = 0;
    unk_290 = 0;
    unk_294 = 0;
    powerSlide = 0;
    unk_3F9 = 0;
    if (withWheels) {
        updateWheels();
    }
}

// 0x020a2e18, OK: the constructor's last step.
// EVIDENCE: the constructor's last step: loadCarParams, createWheels, then invFrontRadius and invRearRadius.
//   Was init.
void CarPhysics::init(const Unk_020069b8& id) {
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
    fx32 a = wheelSteerAngle;
    MTX_RotY43(&steer, FX_SinIdx(func_020a25a8_radToIdx(a)), FX_CosIdx(func_020a25a8_radToIdx(a)));
    MtxFx43 tilt;
    if (isDesert) {
        fx32 b = bodyRoll;
        const VecFx32* axis = &matrix.row2;
        MTX_RotAxis43(&tilt, axis, FX_SinIdx(func_020a25a8_radToIdx(b)), FX_CosIdx(func_020a25a8_radToIdx(b)));
    }
    u8 contact;
    fx32 cs;
    fx32 speed = forwardSpeed;
    fx32 nspeed = -speed;
    fx32 spin = gearbox->unk_3C;
    for (int i = 0; i < 4; i++) {
        std::vector<Unk_0205d438_Hit>& hits = wheelHits[i];
        if (i < 2) {
            wheels[i]->spin(speed);
        } else if ((spin < 0 ? -spin : spin) > (speed < 0 ? nspeed : speed)) {
            wheels[i]->spin(spin);
        } else {
            wheels[i]->spin(speed);
        }
        s32 surf = 0;
        if (hits.size() != 0) {
            surf = hits[0].unk_20;
        }
        wheels[i]->surface = surf;
        if (playerCar != 0 && unk_314) {
            Unk_020738a0_Vec p = wheels[i]->getVisualPosition(matrix);
            contact = wheels[i]->touching;
            Unk_020a58ac_Mtx m;
            m.row0 = matrix.row0;
            m.row1 = matrix.row1;
            m.row2 = matrix.row2;
            m.row3 = p;
            MtxFx43 roll;
            fx32 c = wheels[i]->rotation;
            cs = FX_CosIdx(func_020a25a8_radToIdx(c));
            MTX_RotX43(&roll, FX_SinIdx(func_020a25a8_radToIdx(c)), cs);
            if (isDesert) {
                fx32 t = bodyRoll;
                if (t > 0 && (i == 0 || i == 2)) {
                    if (t > 0x333) {
                        contact = 0;
                    }
                    fx32 k = FX_Mul(t, 0x1333);
                    Unk_020738a0_Vec r = matrix.row1;
                    Unk_020738a0_Vec d(FX_Mul(r.x, k), FX_Mul(r.y, k), FX_Mul(r.z, k));
                    m.row3 += d;
                    MTX_Concat33((MtxFx33*)&m, (MtxFx33*)&tilt, (MtxFx33*)&m);
                } else if (t < 0 && (i == 1 || i == 3)) {
                    if (t < -0x333) {
                        contact = 0;
                    }
                    fx32 k = FX_Mul(-t, 0x1333);
                    Unk_020738a0_Vec r = matrix.row1;
                    Unk_020738a0_Vec d(FX_Mul(r.x, k), FX_Mul(r.y, k), FX_Mul(r.z, k));
                    m.row3 += d;
                    MTX_Concat33((MtxFx33*)&m, (MtxFx33*)&tilt, (MtxFx33*)&m);
                }
            }
            if (i >= 2) {
                CarWheel*& wheel = wheels[i];
                s32 surface = hits.size() == 0 ? -1 : hits[0].unk_20;
                MtxFx43 w;
                MI_CpuCopyFast(&roll, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&m, &w);
                playerCar->setWheel(i, &w, contact, surface, wheel->getVisualCompression());
            } else {
                CarWheel*& wheel = wheels[i];
                s32 surface = hits.size() == 0 ? -1 : hits[0].unk_20;
                MtxFx43 w;
                MtxFx43 rs;
                MI_CpuCopyFast(&roll, &rs, sizeof(MtxFx43));
                MTX_Concat43(&rs, &steer, &rs);
                MI_CpuCopyFast(&rs, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&m, &w);
                playerCar->setWheel(i, &w, contact, surface, wheel->getVisualCompression());
            }
            if (i >= 2) {
                playerCar->setHubMatrix(i, (MtxFx43*)&m);
            } else {
                MtxFx43 w;
                MI_CpuCopyFast(&steer, &w, sizeof(MtxFx43));
                MTX_Concat43(&w, (MtxFx43*)&m, &w);
                playerCar->setHubMatrix(i, &w);
            }
        }
    }
    if (playerCar == 0) {
        return;
    }
    fx32 turn = func_020a0350_div(FX_Mul(speed, 0x44), wheels[0]->radius);
    fx32 v;
    if (turn < -data_020e1e68) {
        v = -data_020e1e68;
    } else if (turn < data_020e1e68) {
        v = turn;
    } else {
        v = data_020e1e68;
    }
    playerCar->unk_28C = v;
    playerCar->unk_290 = steering;
}

// 0x020a2238, OK (the constructor's step, 0x020a2e18): the vehicle's numbers (CarParams) copied in; overlay 2's
// object made or given them; the left wheels' and corners' x negated for the right side.
// EVIDENCE: reads VehicleConfig::getCarParams(id) and copies its fields into the object (each field's comment names its
//   key), makes or refills the Gearbox from it, and sets gravity by the vehicle. Was func_020a2238.
void CarPhysics::loadCarParams(const Unk_020069b8& id) {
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
    const CarParams* c = vehicleConfig->getCarParams(id);
    frontRadius = c->frontRadius;
    rearRadius = c->rearRadius;
    steerEffectSpeedFraction1 = c->steerEffectSpeedFraction1;
    steerEffectSpeedFraction2 = c->steerEffectSpeedFraction2;
    steerWhenFast = c->steerWhenFast;
    steerSpeedMultiplier = c->steerSpeedMultiplier;
    suspensionForceLinearY = c->suspensionForceLinearY;
    suspensionForceLinearXZ = c->suspensionForceLinearXZ;
    suspensionFrictionLinear = c->suspensionFrictionLinear;
    suspensionForceRoll = c->suspensionForceRoll;
    suspensionForcePitch = c->suspensionForcePitch;
    angularFrictionYAir = c->angularFrictionYAir;
    angularFrictionXZAir = c->angularFrictionXZAir;
    angularFrictionXZGround = c->angularFrictionXZGround;
    angularFrictionYHandbrake = c->angularFrictionYHandbrake;
    collisionElasticity = c->collisionElasticity;
    selfRightingTorque = c->selfRightingTorque;
    handbrakeFriction = c->handbrakeFriction;
    brakeFriction = c->brakeFriction;
    wheelTravelPhys = c->wheelTravelPhys;
    wheelTravelVisualMin = c->wheelTravelVisualMin;
    wheelTravelVisualMax = c->wheelTravelVisualMax;
    frontWheel = c->frontWheel;
    rearWheel = c->rearWheel;
    unk_0B0 = frontWheel;
    unk_0BC = rearWheel;
    chassisRightFront = c->chassisExtentRightFront;
    chassisLeftFront = c->chassisExtentRightFront;
    chassisRightRear = c->chassisExtentRightRear;
    chassisLeftRear = c->chassisExtentRightRear;
    chassisLeftFront.x = -chassisLeftFront.x;
    chassisLeftRear.x = -chassisLeftRear.x;
    bodyRollMultiplier = c->bodyRollMultiplier;
    bodyRollMax = c->bodyRollMax;
    centreOfGravityInZ = c->centreOfGravityInZ;
    speedBoostTorque = c->speedBoostTorque;
    speedTrapTorque = c->speedTrapTorque;
    airTurnFactor = c->airTurnFactor;
    airTurnDecay = c->airTurnDecay;
    airBrakeFactor = c->airBrakeFactor;
    airDragFactor = c->airDragFactor;
    unk_310 = FX_Mul(c->gearSpeed[0], FX32_HALF);
    steerRate = c->steerRate;
    steerSpring = c->steerSpring;
    steerFriction = c->steerFriction;
    useSpringSteering = c->useSpringSteering;
    driftForwardMultiplier = c->driftForwardMultiplier;
    driftEnergyDecay = c->driftEnergyDecay;
    powerSlideIncrement = c->powerSlideIncrement;
    powerSlideDecrement = c->powerSlideDecrement;
    if (gearbox == 0) {
        gearbox = new Gearbox(c);
    } else {
        gearbox->setParams(c);
    }
    topSpeed = gearbox->getTopSpeed();
    steerBrakeFriction = c->steerBrakeFriction;
    steerBrakeFrictionLow = c->steerBrakeFrictionLow;
    steerBrakeFrictionHigh = c->steerBrakeFrictionHigh;
    steerBrakeRamp = c->steerBrakeRamp;
    carSurfaceParams.sideFriction = c->sideFriction;
    carSurfaceParams.steerWhenFast = c->steerWhenFast;
    carSurfaceParams.steerWhenSlow = c->steerWhenSlow;
    carSurfaceParams.angularFrictionYGround = c->angularFrictionYGround;
    carSurfaceParams.normalDrivingFriction = c->normalDrivingFriction;
    surfaceParams = carSurfaceParams;
}

// 0x020a21d0, OK (called from 0x020a17c0 and 0x020a5024): v scaled by s.
Unk_020738a0_Vec func_020a21d0(const Unk_020738a0_Vec& v, fx32 s) {
    return Unk_020738a0_Vec(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

// 0x020a2190, OK (called from 0x020a17c0 and 0x020a5024): a - b.
Unk_020738a0_Vec func_020a2190(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b) {
    return Unk_020738a0_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// 0x020a17c0 (step 7 of update): the wheels' rays and contacts. Each wheel's ray down (0x020a15f0) and the
// four chassis corners' segments up to the roof height (0x020a13e8) are cast; while upside down a ray along row 1
// (unk_1B4[4]: the ground under the roof, unk_3F0), on surfaces 9 and 10 one along -row 1 (unk_1B4[5]: pulls velocityX
// toward the surface by the depth). The wheels are set from their rays (0x020a1550), each corner's contact pushes the
// body (0x020a0a74); the averaged contact normal takes its part out of velocityX, the impulses (unk_120, unk_12C) are
// added to velocityX and angularVelocityX over their count, and the speed is damped.
// Matching needed: vf9's second argument (the zero stays in r2 for it), the roof height in a local added before
// frontWheel.y, (int) on the loops' size(), the scaled vectors added field by field (V3(...) += takes the field's
// address), 0x020a49a0's scale helper for n * 15, the negated row 1 through a Vec temporary, and the depth's absolute
// value as a ?: in the call to operator*. The test of k is dead code the ROM keeps (k is never 0).
// EVIDENCE: casts every wheel's ray (castWheelRay) and the chassis corners' segments (castCornerSegment), sets the
//   wheels' contact (setWheelContact, onGround, allWheelsOnGround, landed), and applies the corners' collisions
//   (collideCorner): the impulses go into velocity and the spin. Was func_020a17c0.
void CarPhysics::updateContacts() {
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0;
    unk_13C = 0;
    unk_140 = 0;
    unk_144 = 0;
    unk_138 = 0;
    unk_148 = 0;
    unk_14C = 0;
    unk_150 = 0;
    Unk_020debe8* world = Unk_020dec44_T<Unk_020debe8>::s_instance;
    world->vf9(1, 0);
    u8 wasOnGround = onGround;
    unk_118 = 0;
    onGround = 0;
    landed = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        castWheelRay(wheels[i], &wheelHits[i]);
    }
    fx32 h = FX_Mul(FX_Mul(playerCar->unk_27C, FX32_HALF), 0xae1);
    Unk_020738a0_Vec up(0, h + frontWheel.y, 0);
    Unk_020738a0_Vec c0(chassisLeftFront);
    Unk_020738a0_Vec c1(chassisRightFront);
    Unk_020738a0_Vec c2(chassisLeftRear);
    Unk_020738a0_Vec c3(chassisRightRear);
    castCornerSegment(0, up, c0);
    castCornerSegment(1, up, c1);
    castCornerSegment(2, up, c2);
    castCornerSegment(3, up, c3);
    if (matrix.row1.y >= 0) {
        upsideDown = 0;
    } else {
        upsideDown = 1;
        Unk_0205d438_Seg seg;
        seg.unk_00.x = matrix.row3.x;
        seg.unk_00.y = matrix.row3.y;
        seg.unk_00.z = matrix.row3.z;
        seg.unk_0C.x = matrix.row1.x;
        seg.unk_0C.y = matrix.row1.y;
        seg.unk_0C.z = matrix.row1.z;
        seg.unk_18 = 0x2000;
        Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, &unk_1B4[4]);
    }
    if (onLoopDeLoop || unk_36B) {
        unk_3F8 = 1;
        Unk_0205d438_Seg seg;
        seg.unk_00.x = matrix.row3.x;
        seg.unk_00.y = matrix.row3.y;
        seg.unk_00.z = matrix.row3.z;
        Unk_020738a0_Vec d(-matrix.row1.x, -matrix.row1.y, -matrix.row1.z);
        seg.unk_0C.x = d.x;
        seg.unk_0C.y = d.y;
        seg.unk_0C.z = d.z;
        seg.unk_18 = FX32_ONE;
        Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, &unk_1B4[5]);
    }
    world->vf11();
    int touching = 0;
    for (int i = 0; i < (int)wheels.size(); i++) {
        u8 c = setWheelContact(wheels[i], wheelHits[i]);
        wheelOnGround[i] = c;
        if (c) {
            touching++;
        }
    }
    allWheelsOnGround = touching == 4;
    landed = !wasOnGround && onGround;
    unk_30C = 0;
    unk_32C = 0;
    collideCorner(0, c0);
    collideCorner(1, c1);
    collideCorner(2, c2);
    collideCorner(3, c3);
    if (upsideDown) {
        if (unk_1B4[4].size() != 0) {
            unk_3F0 = unk_1B4[4][0].unk_08.y + FX32_ONE;
        } else {
            upsideDown = 0;
        }
        unk_1B4[4].clear();
    }
    if (unk_3F8) {
        if (unk_1B4[5].size() != 0) {
            fx32 t = speedMagnitude - FX32_ONE;
            if (t > 0x5000) {
                t = 0x5000;
            }
            if (t < 0) {
                t = 0;
            }
            const Unk_0205d438_Hit& h = unk_1B4[5][0];
            t = FX_Mul(FX_Div(t, 0x5000), 0x2000);
            Unk_020738a0_Vec m = (h.unk_00 < 0 ? -h.unk_00 : h.unk_00) * Unk_020738a0_Vec(-h.unk_14.x, -h.unk_14.y, -h.unk_14.z);
            Unk_020738a0_Vec a(FX_Mul(m.x, t), FX_Mul(m.y, t), FX_Mul(m.z, t));
            velocityX += a.x;
            velocityY += a.y;
            velocityZ += a.z;
        }
        unk_3F8 = 0;
        unk_1B4[5].clear();
    }
    if (unk_138 <= 0) {
        return;
    }
    unk_13C /= unk_138;
    unk_140 /= unk_138;
    unk_144 /= unk_138;
    V3(velocityX) = func_020a5024_project(V3(velocityX), V3(unk_13C));
    if (unk_3F9) {
        return;
    }
    fx32 inv = FX_Inv((fx32)(unk_138 * FX32_ONE + 0.5));
    Unk_020738a0_Vec a(FX_Mul(unk_120, inv), FX_Mul(unk_124, inv), FX_Mul(unk_128, inv));
    velocityX += a.x;
    velocityY += a.y;
    velocityZ += a.z;
    inv = FX_Inv((fx32)(unk_138 * FX32_ONE + 0.5));
    Unk_020738a0_Vec b(FX_Mul(unk_12C, inv), FX_Mul(unk_130, inv), FX_Mul(unk_134, inv));
    angularVelocityX += b.x;
    angularVelocityY += b.y;
    angularVelocityZ += b.z;
    Unk_020738a0_Vec n(V3(unk_120));
    n.normalize();
    if (isDesert && framesOnGround < 16 && n.y > 0xe3d && n.y < 0xfae) {
        Unk_020738a0_Vec c = func_020a49a0_scale(n, 0xf000);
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
        unk_320 -= 0x400;
        if (unk_320 < 0) {
            unk_320 = 0;
        }
    } else {
        velocityY = FX_Mul(velocityY, 0xacd);
    }
}

// 0x020a15f0, OK (called from 0x020a17c0): the ray down from w (along -row1), its hits into *hits. s is a copy of
// a with the fields added in place (a Vec made from the sums computes a and s field by field).
// EVIDENCE: the ray down (-row 1) from the wheel through the collision world (vf10) into hits. Was func_020a15f0.
void CarPhysics::castWheelRay(CarWheel* w, std::vector<Unk_0205d438_Hit>* hits) {
    Unk_020738a0_Vec p = w->func_01fff308(matrix);
    Unk_020738a0_Vec a(p.x - FX_Mul(matrix.row1.x, w->radius), p.y - FX_Mul(matrix.row1.y, w->radius),
                       p.z - FX_Mul(matrix.row1.z, w->radius));
    Unk_020738a0_Vec s(a);
    s.x += FX_Mul(matrix.row1.x, 0x1800);
    s.y += FX_Mul(matrix.row1.y, 0x1800);
    s.z += FX_Mul(matrix.row1.z, 0x1800);
    if (s.y < 20) {
        s.y = 20;
    }
    Unk_0205d438_Seg seg;
    seg.unk_00.x = s.x;
    seg.unk_00.y = s.y;
    seg.unk_00.z = s.z;
    Unk_020738a0_Vec d(-matrix.row1.x, -matrix.row1.y, -matrix.row1.z);
    seg.unk_0C.x = d.x;
    seg.unk_0C.y = d.y;
    seg.unk_0C.z = d.z;
    seg.unk_18 = 0x1800 + 0x1332;
    hits->clear();
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, hits);
}

// 0x020a1550, OK (called from 0x020a17c0): w from the first hit of a list (none: not touching).
// EVIDENCE: the wheel's touching, compression and contactNormal from its ray's first hit; sets onGround.
//   Was setWheelContact.
u8 CarPhysics::setWheelContact(CarWheel* w, const std::vector<Unk_0205d438_Hit>& hits) {
    if (hits.empty()) {
        w->touching = 0;
        w->compression = w->radius - 0x1332;
        return 0;
    }
    const Unk_0205d438_Hit& h = hits[0];
    s32 depth = 0x1800 - h.unk_00;
    w->compression = depth;
    w->unk_2C = depth;
    w->touching = depth > 0;
    w->contactNormal.x = h.unk_14.x;
    w->contactNormal.y = h.unk_14.y;
    w->contactNormal.z = h.unk_14.z;
    w->clampCompression();
    if (w->touching) {
        onGround = 1;
    }
    return w->touching;
}

// 0x020a13e8, OK (called from 0x020a17c0): the segment from..to (both in the object's space, moved by the matrix), its
// hits into unk_1B4[i]. What matching needed: the copy c (a held in registers over the second call), the difference
// taken in place in c (z, y, x) before its fields are stored, len stored after FX_InvFx64c, fy and fz read first (the
// ROM loads y, z, x) and the unk_00 stores in y, x, z order.
// EVIDENCE: the segment from a chassis corner (chassisLeftFront..chassisRightRear, updateContacts) to the roof point,
//   through the collision world into unk_1B4[i]. Was func_020a13e8.
void CarPhysics::castCornerSegment(int i, const Unk_020738a0_Vec& to, const Unk_020738a0_Vec& from) {
    if (onLoopDeLoop) {
        return;
    }
    if (unk_3F4 > 6) {
        return;
    }
    Unk_0205d438_Seg seg;
    fx32 fy = from.y;
    fx32 fz = from.z;
    Unk_020738a0_Vec a(from.x, fy, fz);
    MTX_MultVec43(&a, (const MtxFx43*)&matrix, &a);
    Unk_020738a0_Vec c(a);
    Unk_020738a0_Vec b(to);
    MTX_MultVec43(&b, (const MtxFx43*)&matrix, &b);
    seg.unk_00.y = b.y;
    seg.unk_00.x = b.x;
    seg.unk_00.z = b.z;
    c.z -= b.z;
    c.y -= b.y;
    c.x -= b.x;
    seg.unk_0C.x = c.x;
    seg.unk_0C.y = c.y;
    seg.unk_0C.z = c.z;
    fx32 len = VEC_Mag((const VecFx32*)&seg.unk_0C);
    fx64c inv = FX_InvFx64c(len);
    seg.unk_18 = len;
    seg.unk_0C.x = FX_Mul32x64c(seg.unk_0C.x, inv);
    seg.unk_0C.y = FX_Mul32x64c(seg.unk_0C.y, inv);
    seg.unk_0C.z = FX_Mul32x64c(seg.unk_0C.z, inv);
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf10(&seg, &unk_1B4[i]);
}

static inline void func_020a0a74_mulo(Unk_020738a0_Vec& out, const Unk_020738a0_Vec& v, const Unk_020a58ac_Mtx& m) {
    Unk_020738a0_Vec t = v;
    MTX_MultVec43(&t, (const MtxFx43*)&m, &t);
    out = t;
}
struct Unk_020a0a74_S64 {
    s64 x, y, z;
};

// 0x020a0a74 (called from 0x020a17c0 for each chassis corner): the corner's first hit in unk_1B4[i] pushes the body
// back. The corner's point p moved by this frame's and last frame's matrices gives its velocity; the impulse along
// the hit's normal (with the collision elasticity collisionElasticity, a mass of 10 and an inertia of 2) goes to
// unk_120 and unk_32C; after 8 frames in the air a spin (unk_12C); the normal less 3/4 of the lever arm, flattened and
// scaled by the depth, to unk_10C; the hit's point and normal to unk_148 and unk_13C; a rumble; the list is cleared.
// REVISIT: shapes only the registers and stack slots ask for (2026-12-16). d, n and the s64 copies of r are written
// through pointers to local structs (they become scalars in the optimizer's second pass, which gives the slots), with
// dead stores for the slot order. J's z and x factors are read into enum locals: a local of another type than the
// value is not forwarded into its one use, so n.z is loaded before y's product is numbered, and that number decides
// J's registers (docs/2026-11-30_mwcc_compiler_behaviour.md, "Reading the allocator's state"). The original source
// probably had another form with the same order.
// EVIDENCE: a chassis corner's hit (unk_1B4[i], cast by castCornerSegment from corner p) gives an impulse along the
//   hit's normal with restitution collisionElasticity, a push and a spin; called for the four corners, not the wheels.
//   Was func_020a0a74.
void CarPhysics::collideCorner(int i, const Unk_020738a0_Vec& p) {
    fx32 rx, ry, rz;
    if (onLoopDeLoop) {
        return;
    }
    if (unk_3F4 > 6) {
        return;
    }
    if (unk_1B4[i].size() == 0) {
        return;
    }
    const Unk_0205d438_Hit& h = unk_1B4[i][0];
    Unk_020738a0_Vec a;
    func_020a0a74_mulo(a, p, matrix);
    Unk_020738a0_Vec b;
    func_020a0a74_mulo(b, p, prevMatrix);
    Unk_020738a0_Vec d;
    Unk_020738a0_Vec* pd = &d;
    pd->x = a.x - b.x;
    pd->y = a.y - b.y;
    pd->z = a.z - b.z;
#define n (*(const Unk_020738a0_Vec*)&h.unk_14)
    fx32 inv = FX_Inv(0x44);
    Unk_020738a0_Vec v(FX_Mul(pd->x, inv), FX_Mul(pd->y, inv), FX_Mul(pd->z, inv));
    rz = a.z - matrix.row3.z;
    ry = a.y - matrix.row3.y;
    rx = a.x - matrix.row3.x;
    Unk_020a0a74_S64 N;
    Unk_020a0a74_S64* pn = &N;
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
    Unk_020a0a74_S64 R;
    Unk_020a0a74_S64* pr = &R;
    pr->x = 0;
    pr->y = 0;
    pr->z = 0;
    pr->z = rz;
    pr->y = ry;
    pr->x = rx;
    Unk_020738a0_Vec c;
    c.x = (fx32)((R.y * N.z - R.z * N.y + 0x800) >> FX32_SHIFT);
    c.y = (fx32)((R.z * N.x - R.x * N.z + 0x800) >> FX32_SHIFT);
    c.z = (fx32)((R.x * N.y - R.y * N.x + 0x800) >> FX32_SHIFT);
    fx32 imp = FX_Mul(-(collisionElasticity + FX32_ONE), vn);
    fx32 cc = FX_Div(c.dot(c), 0x1ffe);
    fx32 im = FX_Inv(0xa000);
    fx32 j = func_020a0350_div(imp, im + cc);
    enum Factor { FACTOR_MAX = 0x7fffffff };
    Factor jz = (Factor)n.z;
    Factor jx = (Factor)n.x;
    s64 jy = n.y + FX32_ONE;
    Unk_020738a0_Vec J;
    J.x = (fx32)(((s64)(fx32)jx * j + 0x800) >> FX32_SHIFT);
    J.y = (fx32)((jy * j + 0x800) >> FX32_SHIFT);
    J.z = (fx32)(((s64)(fx32)jz * j + 0x800) >> FX32_SHIFT);
    J.y = FX_Mul(J.y, n.y);
    if (framesInAir > 8) {
        Unk_020738a0_Vec t = Unk_020738a0_Vec(rx, ry, rz);
        t.normalize();
        t.y = -t.y;
        t.x = -t.x;
        t.z = -t.z;
        t.y = FX_Mul(t.y, 0x333);
        Unk_020738a0_Vec u = t.cross(n);
        fx32 k = (0x3000 - h.unk_00) / 2;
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
        unk_12C += u.x;
        unk_130 += u.y;
        unk_134 += u.z;
        unk_32C += VEC_Mag(&u);
    }
    fx32 f = FX_Div(FX32_ONE, 0xa000);
    Unk_020738a0_Vec g(FX_Mul(J.x, f), FX_Mul(J.y, f), FX_Mul(J.z, f));
    unk_120 += g.x;
    unk_124 += g.y;
    unk_128 += g.z;
    unk_148 = h.unk_08.x;
    unk_14C = h.unk_08.y;
    unk_150 = h.unk_08.z;
    Unk_020738a0_Vec w(n);
    w.x -= (fx32)((R.x * 0xc00 + 0x800) >> FX32_SHIFT);
    w.y -= (fx32)((R.y * 0xc00 + 0x800) >> FX32_SHIFT);
    w.z -= (fx32)((R.z * 0xc00 + 0x800) >> FX32_SHIFT);
    w.normalize();
    w.y = 0;
    fx32 q = FX_Mul(h.unk_00, 0x4400);
    w.x = FX_Mul(w.x, q);
    w.y = FX_Mul(w.y, q);
    w.z = FX_Mul(w.z, q);
    unk_10C += w.x;
    unk_110 += w.y;
    unk_114 += w.z;
    unk_13C += n.x;
    unk_140 += n.y;
    unk_144 += n.z;
    unk_138++;
    func_020a7614(Unk_020a79ac_getInstance(), speedFraction);
    unk_1B4[i].clear();
    unk_30C = 1;
    unk_32C += VEC_Mag(&J);
}
#undef n

// 0x020a074c, OK (step 1 of update): the surface most wheels are on (wheels[i]->unk_44; -1 none) scales the vehicle's
// surface numbers (carSurfaceParams into surfaceParams); surfaces 4, 7, 8, 9 and 10 under any wheel set flags (rumble,
// onSpeedBoost, onSpeedTrap, onLoopDeLoop, unk_36B).
// EVIDENCE: the SurfaceType most wheels are on picks the surface's SurfaceParams (VehicleConfig::getSurfaceParams) that
//   scale carSurfaceParams into surfaceParams; Rumble, SpeedBoost, SpeedTrap and loop surfaces under any wheel set the
//   rumble and the flags. Was func_020a074c.
void CarPhysics::updateSurface() {
    s32 best = -1;
    u8 f4 = 0;
    u8 f7 = 0;
    u8 f8 = 0;
    u8 f9 = 0;
    u8 f10 = 0;
    u32 bestCount = 0;
    for (s32 t = -1; t < 12; t++) {
        u32 count = 0;
        for (u32 i = 0; i < 4; i++) {
            s32 s = wheels[i]->surface;
            if (s == t) {
                count++;
            }
            if (s == SURFACE_RUMBLE) {
                f4 = 1;
            } else if (s == SURFACE_SPEED_BOOST) {
                f7 = 1;
            } else if (s == SURFACE_SPEED_TRAP) {
                f8 = 1;
            } else if (s == SURFACE_LOOP_DE_LOOP) {
                f9 = 1;
            } else if (s == 10) {
                f10 = 1;
            }
        }
        if (count > bestCount) {
            best = t;
            bestCount = count;
        }
    }
    Unk_020a79ac* r = Unk_020a79ac_getInstance();
    if (f4) {
        func_020a78ec(r, forwardSpeed);
    } else if (gearbox->brake > 0) {
        func_020a78cc(r, forwardSpeed);
    } else {
        func_020a76c8(r);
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
    if (f7) {
        if (torqueScale != speedBoostTorque) {
            AudioManager* o = audioManager;
            o->playSound(soundEffectNamesGetInstance()->unk_50);
            cameraManager->unk_2C = 1;
        }
        torqueScale = speedBoostTorque;
    }
    onSpeedBoost = f7;
    if (f8) {
        if (!onSpeedTrap) {
            unk_320 = unk_31C;
        }
        onSpeedTrap = 1;
    }
    if (onSpeedTrap && f7) {
        onSpeedTrap = 0;
    }
    onLoopDeLoop = f9;
    unk_36B = f10;
    if (unk_36B) {
        unk_3F4++;
    } else {
        unk_3F4 = 0;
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
// velocityX while it still points the way it did at the start (unk_350).
// EVIDENCE: after 8 frames in the air the pad's Left/Right spin the car (airTurnFactor, airTurnDecay), B/Down brake
//   (airBrakeFactor) and no A drags (airDragFactor). Was func_020a0444.
void CarPhysics::applyAirControl() {
    if (framesInAir > 8) {
        Input* pad = inputDevice;
        if (!unk_338) {
            airTurnStep = airTurnFactor;
            unk_339 = unk_33A = 0;
            unk_350.x = velocityX;
            unk_350.y = velocityY;
            unk_350.z = velocityZ;
            unk_35C = matrix.row2;
        }
        unk_338 = 1;
        if (pad->isHeld(0x20)) {
            if (!unk_33A) {
                unk_339 = 1;
            }
            if (unk_339) {
                angularVelocityY -= airTurnStep;
                airTurnStep = FX_Mul(airTurnStep, airTurnDecay);
            }
        }
        if (pad->isHeld(0x10)) {
            if (!unk_339) {
                unk_33A = 1;
            }
            if (unk_33A) {
                angularVelocityY += airTurnStep;
                airTurnStep = FX_Mul(airTurnStep, airTurnDecay);
            }
        }
        if (pad->isHeld(2) || pad->isHeld(0x80)) {
            Unk_020738a0_Vec t(FX_Mul(matrix.row2.x, airBrakeFactor), FX_Mul(matrix.row2.y, airBrakeFactor),
                               FX_Mul(matrix.row2.z, airBrakeFactor));
            Unk_020738a0_Vec v(velocityX - t.x, velocityY - t.y, velocityZ - t.z);
            if (v.dot(unk_350) > 0) {
                velocityX = v.x;
                velocityY = v.y;
                velocityZ = v.z;
            }
        }
        if (!pad->isHeld(1)) {
            Unk_020738a0_Vec t(FX_Mul(matrix.row2.x, airDragFactor), FX_Mul(matrix.row2.y, airDragFactor),
                               FX_Mul(matrix.row2.z, airDragFactor));
            Unk_020738a0_Vec v(velocityX - t.x, velocityY - t.y, velocityZ - t.z);
            if (v.dot(unk_350) > 0) {
                velocityX = v.x;
                velocityY = v.y;
                velocityZ = v.z;
            }
        }
    } else {
        unk_338 = 0;
    }
}
