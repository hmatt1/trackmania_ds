// 0x020a0350..0x020a0444: CarWheel (the wheels, src/unk_020a58ac.h) and four small functions on
// CarPhysics that overlay 2 and the ITCM code call. No .data.
// 0x01fff258..0x01fff43c (.itcm): a word (0x333) and the wheels' five per-frame methods, at the end.
// See docs/2026-12-09_object_020a0330_notes.md.
//
// Why a file of its own: 0x020a2f1c (the physics file after it) calls the constructor 0x020a037c and the empty
// destructor 0x020a0378, which the compiler inlines when they are in the same file (tested); with them elsewhere
// 0x020a2f1c matches.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"

#include <nitro/code32.h>

// Three words and a byte (0x020a0420 copies one to throttle..unk_2F4).
// EVIDENCE: the car's controls: overlay 2's driving player fills one from the pad state each frame (two bytes / 255,
//   a signed byte / 127) and gives it to setControls. Was Unk_020a58ac_2E8.
struct CarControls {
    s32 throttle;  // EVIDENCE: 0..1; CarPhysics drives forward by it (updateSteeringAndThrottle). Was unk_00.
    s32 brake;     // EVIDENCE: 0..1; the drive's negative side, and powerSlide while steering. Was unk_04.
    s32 steer;     // EVIDENCE: -1..1 (s8 / 127); CarPhysics::steering follows it. Was unk_08.
    u8 unk_0C;
};

// 0x020a0420 (called from overlay 2).
// EVIDENCE: copies the controls into the car (throttle, brake, steerInput); overlay 2's driving player calls it each
//   frame. Was func_020a0420.
void setControls(CarPhysics* self, const CarControls* controls) {
    self->throttle = controls->throttle;
    self->brake = controls->brake;
    self->steerInput = controls->steer;
    self->unk_2F4 = controls->unk_0C;
}

// 0x020a0410 (called from the ITCM code 0x01fff580).
// EVIDENCE: returns wheel wheelIndex's surface (the SurfaceType under it). Was func_020a0410.
s32 getWheelSurface(CarPhysics* self, int wheelIndex) {
    return self->wheels[wheelIndex]->surface;
}

// 0x020a0408 (called from overlay 2).
// EVIDENCE: sets CarPhysics::active (VehicleConfig::updateCars steps the car only while it is set);
//   LocalPlayer::setActive passes its flag on to it. Was func_020a0408.
//   Workbench session 20261123-000950: called only by LocalPlayer::setActive (GhostSelectScreen::enter f2719,
//   RaceResultScreen::startReplay f6128); at f6128 its write turned CarPhysics::active 1 -> 0, and the 67 later
//   updateCars calls (f6131..6197, the replay) did not step the car (3444 updateCars, 3377 CarPhysics::update).
void setCarActive(CarPhysics* self, u8 active) {
    self->active = active;
}

// 0x020a03fc (called from overlay 2).
// EVIDENCE: clears onSpeedTrap (surface 8, SURFACE_SpeedTrap). Was func_020a03fc.
//   Workbench session 20261123-000950: called only by localPlayerPassCheckpoint, at each checkpoint passed (f5560,
//   f5781).
//   R2's sessions: called only by localPlayerPassCheckpoint, 18 times, once per checkpoint passed (20261217-133725
//   14 times f11346..14727, 20261217-132307, the editor test runs 20261217-135014/-135433).
void clearSpeedTrap(CarPhysics* self) {
    self->onSpeedTrap = 0;
}

// 0x020a037c: CarWheel's constructor (0x020a2f1c makes the four with new).
CarWheel::CarWheel(const FxVec3& visualPos_, const FxVec3& physicsPos_, s32 travel_, s32 radius_, s32 visualTravelMin_, s32 visualTravelMax_)
    : touching(0), contactNormal(0, 0, 0), visualPos(visualPos_), physicsPos(physicsPos_), compression(0), rawCompression(0), travel(travel_),
      radius(radius_), rotation(0), visualTravelMin(visualTravelMin_), visualTravelMax(visualTravelMax_), surface(0) {}

// 0x020a0378 (empty, kept out of line).
CarWheel::~CarWheel() {}

// 0x020a0350.
// EVIDENCE: clears the wheel's contact, compression and rotation; CarPhysics::reset calls it for each.
//   Was func_020a0350.
void CarWheel::reset() {
    compression = 0;
    rawCompression = 0;
    touching = 0;
    contactNormal.x = 0;
    contactNormal.y = 0;
    contactNormal.z = 0;
    rotation = 0;
    surface = 0;
}

// ======== ITCM (0x01fff258 .. 0x01fff43c) ========
// A word of data, then five functions; they come in the reverse of their order here.
#include <nitro/itcm_begin.h>

// 0x01fff258: the cap of the turn spin adds to rotation (src/unk_020a58ac.cpp has its own 0x333 for the same
// cap, maxWheelStep).
// EVIDENCE: CarWheel::spin caps the wheel's turn per frame (speed * 0x44 / radius) to +-this before adding it to
//   rotation. Was data_01fff258.
static fx32 maxWheelSpin = 0x333;

// v kept between lo and hi.
// REVISIT: the three copies (lo first) only give the ROM's loads and registers; getVisualPosition has the same code
// inline, which is why this is a helper and not a call to getVisualCompression (that is defined after it). What the
// original wrote is not known.
static inline s32 Unk_020a58ac_244_clamp(s32 v_, s32 lo_, s32 hi_) {
    s32 lo = lo_;
    s32 v = v_;
    s32 hi = hi_;
    s32 result;
    if (v < lo) {
        result = lo;
    } else if (v < hi) {
        result = v;
    } else {
        result = hi;
    }
    return result;
}

// 0x01fff404 (called twice a frame for each wheel by update, and by setWheelContact): compression kept within
// +-travel / 2.
// EVIDENCE: keeps compression within half the wheel's travel (CarParams::wheelTravelPhys). Was func_01fff404.
void CarWheel::clampCompression() {
    if (compression > travel / 2) {
        compression = travel / 2;
    }
    if (compression < -travel / 2) {
        compression = -travel / 2;
    }
}

// 0x01fff384: visualPos raised by getVisualCompression's value, through carMatrix.
// EVIDENCE: the wheel model's place: updateWheels hands overlay 2's car model a matrix at this point.
//   Was func_01fff384.
FxVec3 CarWheel::getVisualPosition(const RowMtx43& carMatrix) {
    FxVec3 pos(visualPos);
    pos.y += Unk_020a58ac_244_clamp(compression, visualTravelMin, visualTravelMax);
    MTX_MultVec43(&pos, (const MtxFx43*)&carMatrix, &pos);
    FxVec3 r(pos);
    return r;
}

// 0x01fff35c: compression kept between visualTravelMin and visualTravelMax.
// EVIDENCE: compression clamped to CarParams::wheelTravelVisualMin/Max; updateWheels gives it to the car model.
//   Was func_01fff35c.
s32 CarWheel::getVisualCompression() {
    return Unk_020a58ac_244_clamp(compression, visualTravelMin, visualTravelMax);
}

// 0x01fff308: physicsPos through carMatrix.
// EVIDENCE: see src/unk_020a58ac.h. Was func_01fff308.
// REVISIT: the copy into r is only for the ROM's code (the product made in a local and copied out; returning v
// itself writes the result in place).
FxVec3 CarWheel::getPhysicsPosition(const RowMtx43& carMatrix) {
    FxVec3 v(physicsPos);
    MTX_MultVec43(&v, (const MtxFx43*)&carMatrix, &v);
    FxVec3 r(v);
    return r;
}

// 0x01fff25c: the wheel's turn this frame (speed * 0x44 / radius, capped) added to rotation, kept within 0..2 pi
// (0x6488).
// EVIDENCE: turns the wheel by the distance moved over its radius; updateWheels calls it with the car's speed (the
//   rear wheels with the gearbox's spin when that is faster). Was func_01fff25c.
void CarWheel::spin(fx32 speed) {
    fx32 distance = FX_Mul(speed, 0x44);
    fx32 radius_ = radius;
    fx32 turn = radius_ == 0 ? 0 : FX_Div(distance, radius_);
    fx32 step;
    if (turn < -maxWheelSpin) {
        step = -maxWheelSpin;
    } else if (turn < maxWheelSpin) {
        step = turn;
    } else {
        step = maxWheelSpin;
    }
    fx32 angle = rotation + step;
    BOOL neg = angle < 0 ? TRUE : FALSE;
    if (neg) {
        angle = -angle;
    }
    angle = FX_ModS32(angle, 0x6488);
    if (neg) {
        angle = 0x6488 - angle;
    }
    rotation = angle;
}

#include <nitro/itcm_end.h>
