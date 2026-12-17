// 0x020aacb0..0x020abbc8 (.text, ARM), 0x020e29c0..0x020e2aac (.data): Chase1Camera, the camera of kind 1 (Chase1).
#include <nitro.h>

#include "unk_02097eb0.h"
#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);
}

// ---- the unit ----

// The game's vector (src/unk_020a58ac.h and src/unk_02098040.cpp have the same class).
// REVISIT: the operators are guessed (as in src/unk_02098040.cpp): built by the constructor, whose arguments are
// evaluated z, y, x.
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
    FxVec3& operator=(const FxVec3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    FxVec3& operator+=(const FxVec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    FxVec3& operator*=(fx32 s) {
        x = FX_MulInline(x, s);
        y = FX_MulInline(y, s);
        z = FX_MulInline(z, s);
        return *this;
    }
    FxVec3 operator*(fx32 s) const {
        return FxVec3(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
    FxVec3 operator/(fx32 d) const {
        return *this * FX_Inv(d);
    }
    FxVec3 operator-() const {
        return FxVec3(-x, -y, -z);
    }
    fx32 dot(const FxVec3& other) const {
        return FX32_CAST(((s64)x * other.x + (s64)y * other.y + (s64)z * other.z + 0x800LL) >> FX32_SHIFT);
    }
    FxVec3& normalize() {
        if (x == 0 && y == 0 && z == 0) {
            x = 0;
            y = 0;
            z = FX32_ONE;
        } else {
            VEC_Normalize(this, this);
        }
        return *this;
    }
};

typedef FxVec3 V;

static inline V operator-(const VecFx32& a, const VecFx32& b) {
    return V(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline V operator+(const VecFx32& a, const VecFx32& b) {
    return V(a.x + b.x, a.y + b.y, a.z + b.z);
}

// A row of the target matrix as the game's vector.
#define ROW(v) (*(const V*)&(v))

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_0205383c.cpp.
static inline int Unk_radToIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// EVIDENCE: the camera of kind 1, which reads the "Chase1..." keys (Chase1Height, Chase1Distance, Chase1FOV, ...)
//   of the car's entry in "config/cameras"; it follows the car from behind (distance back along its forward row,
//   height up its up row, damped); first in the camera button's cycle (cameraSwitchCycle {1, 3, 2}). Was Unk_020abae4.
//   Workbench session 20261217-122327: SELECT at f7472 switched to kind 1, the car seen close behind (shot sel3).
struct Chase1Camera : CameraController {
    u8 initialized;  // EVIDENCE: set once forwardDir and upDir have been taken from the car; reset clears it. Was unk_68.
    fx32 height;  // EVIDENCE: "Chase1Height"
    fx32 distance;  // EVIDENCE: "Chase1Distance"
    V forwardDir;  // EVIDENCE: the forward row, following the car's (damped by directionDamp). Was unk_74.
    V upDir;  // EVIDENCE: the up row, following the car's (damped by upDamp, rollDamp). Was unk_80.
    fx32 currentDistance;  // EVIDENCE: the distance used, eased toward distance plus speed (capped). Was unk_8C.
    fx32 reverseSwing;  // EVIDENCE: the swing round the up axis (0..pi), grows after 60 frames reversing. Was unk_90.
    s32 unk_94;
    s32 unk_98;
    fx32 directionDamp;  // EVIDENCE: "Chase1DirectionDamp"
    fx32 directionDampInAir;  // EVIDENCE: "Chase1DirectionDampInAir"
    fx32 upDamp;  // EVIDENCE: "Chase1UpDamp"
    fx32 distanceMultiplier;  // EVIDENCE: "Chase1DistanceMultiplier"
    fx32 lookAtOffset;  // EVIDENCE: "Chase1LookAtOffset"
    fx32 rollDamp;  // EVIDENCE: "Chase1RollDamp"
    fx32 upsideDownDistance;  // EVIDENCE: extra distance while upside down in the air (0..3.0). Was unk_B4.
    fx32 liftHeight;  // EVIDENCE: how far the camera is raised when in the air below it (0..2.25). Was unk_B8.
    s32 airFrames;  // EVIDENCE: frames in the air (0..200; counts down on the ground). Was unk_BC.
    s32 reverseFrames;  // EVIDENCE: frames driving backward. Was unk_C0.
    u8 reversing;  // EVIDENCE: set while driving backward (speed along forward below -2.55). Was unk_C4.

    Chase1Camera();
    virtual int vf11() { return 1; }
    virtual int alwaysUpdates() { return 1; }
    virtual ~Chase1Camera();
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    // EVIDENCE: reads the "Chase1..." keys of "config/cameras" (table "cameras", the car's name's entry). Was func_020aacc0.
    void loadConfig();
};

Chase1Camera::Chase1Camera() : CameraController(1) {
    initialized = 0;
    height = 0x2a00;
    distance = 0x6333;
    directionDamp = 0xa000;
    directionDampInAir = 0x9b000;
    upDamp = 0x2000;
    distanceMultiplier = 0x1266;
    lookAtOffset = 0x4800;
    rollDamp = 0;
    liftHeight = 0;
    reverseFrames = 0;
    fov = 0x32000;
    loadConfig();
    reset();
}

Chase1Camera::~Chase1Camera() {}

void Chase1Camera::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    CameraController::update(target, vel, flag);
    if (!initialized) {
        forwardDir = ROW(target->forward);
        upDir = ROW(target->up);
        initialized = 1;
    }
    V step = (ROW(target->forward) - forwardDir) / (flag ? directionDampInAir : directionDamp);
    forwardDir = forwardDir + step;
    forwardDir.normalize();
    if (forwardDir.dot(ROW(target->forward)) < 0) {
        forwardDir = ROW(target->unk_00).dot(forwardDir) < 0 ? -ROW(target->unk_00) : ROW(target->unk_00);
    }
    V up = ROW(target->up);
    if (up.y < -0x132 && flag) {
        up = V(0, FX32_ONE, 0);
        upsideDownDistance += 0xa4;
    } else {
        up.x /= 2;
        up.z /= 2;
        up.normalize();
        upsideDownDistance -= 0xf6;
    }
    if (upsideDownDistance < 0) {
        upsideDownDistance = 0;
    }
    if (upsideDownDistance > 0x3000) {
        upsideDownDistance = 0x3000;
    }
    V upStep = (up - upDir) / upDamp;
    upDir = upDir + upStep;
    upDir.normalize();
    if (rollDamp) {
        fx32 y = upDir.y;
        fx32 z = upDir.z;
        fx32 x = upDir.x;
        fx32 dx = rollDamp * -x;
        fx32 dy = rollDamp * (FX32_ONE - y);
        fx32 dz = rollDamp * -z;
        upDir.x = x + (dx >> FX32_SHIFT);
        upDir.y = y + (dy >> FX32_SHIFT);
        upDir.z = z + (dz >> FX32_SHIFT);
    }
    fx32 mag = VEC_Mag(vel);
    fx32 wantedDistance = distance + FX_MUL(mag, 0xcdu);
    fx32 max = FX_MulInline(distance, distanceMultiplier);
    if (wantedDistance > max) {
        wantedDistance = max;
    }
    currentDistance += FX_MulInline(wantedDistance - currentDistance, 0x100);
    fx32 fwd = ((const V*)vel)->dot(ROW(target->forward));
    if (reversing && fwd > 0x266) {
        reversing = 0;
    } else if (!reversing && fwd < -0x28cc) {
        reversing = 1;
    }
    if (reversing) {
        reverseFrames++;
    } else {
        reverseFrames = 0;
    }
    if (reverseFrames > 60) {
        reverseSwing += 0x98;
    } else {
        reverseSwing -= 0x98;
    }
    if (reverseSwing < 0) {
        reverseSwing = 0;
    }
    if (reverseSwing > 0x3244) {
        reverseSwing = 0x3244;
    }
    if (isActive()) {
        MtxFx43 rot;
        fx32 ang = reverseSwing;
        const VecFx32* axis = &upDir;
        MTX_RotAxis43(&rot, axis, FX_SinIdx(Unk_radToIdx(ang)), FX_CosIdx(Unk_radToIdx(ang)));
        V behind = forwardDir * -(currentDistance + upsideDownDistance);
        MTX_MultVec33(&behind, (MtxFx33*)&rot, &behind);
        V off = behind;
        off += upDir * height;
        V pos = ROW(target->position) + off;
        V ahead = forwardDir * lookAtOffset;
        MTX_MultVec33(&ahead, (MtxFx33*)&rot, &ahead);
        V look = pos + ahead;
        if (look.y < 0x59a) {
            look.y = 0x59a;
        }
        if (pos.y < 0xd9a) {
            V d1 = look - pos;
            fx32 len = VEC_Mag(&d1);
            V n1(look.x - pos.x, look.y - 0xd9a, look.z - pos.z);
            n1.normalize();
            n1 *= len;
            pos = look - n1;
        }
        if (flag == 1 && airFrames > 15 && pos.y - height / 2 < target->position.y) {
            liftHeight += 0x15c;
        } else {
            liftHeight -= 0x11f;
        }
        if (liftHeight < 0) {
            liftHeight = 0;
        }
        if (liftHeight > 0x2400) {
            liftHeight = 0x2400;
        }
        if (liftHeight != 0) {
            V d2 = look - pos;
            fx32 len = VEC_Mag(&d2);
            fx32 py = pos.y;
            py += liftHeight;
            V n2(look.x - pos.x, look.y - py, look.z - pos.z);
            n2.normalize();
            n2 *= len;
            pos = look - n2;
        }
        mtxLookAt(&matrix, &pos, &look, &upDir);
    }
    if (flag) {
        airFrames++;
    } else {
        airFrames--;
    }
    if (airFrames < 0) {
        airFrames = 0;
    }
    if (airFrames > 200) {
        airFrames = 200;
    }
}

void Chase1Camera::reset() {
    CameraController::reset();
    initialized = 0;
    reverseSwing = 0;
    reversing = 0;
    currentDistance = distance;
    liftHeight = 0;
    unk_98 = 0;
    unk_94 = 0;
    upsideDownDistance = 0;
    airFrames = 0;
    reverseFrames = 0;
    upDir.x = 0;
    upDir.y = FX32_ONE;
    upDir.z = 0;
    forwardDir.x = 0;
    forwardDir.y = 0;
    forwardDir.z = FX32_ONE;
}

void Chase1Camera::loadConfig() {
    RaceSetup* list = raceSetup;
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName("config/cameras"));
    LuaRef cameras = script->getGlobal("cameras");
    if (cameras.type == 4) {
        for (LuaRef key = cameras.first(); key.type != 0; key = cameras.next(key)) {
            LuaRef camera = cameras.get(key);
            BOOL found = Unk_020069b8(key.toString()) == Unk_020069b8(raceSetupGetEnvironmentShortName(list));
            if (found) {
                height = camera.getNumber("Chase1Height");
                distance = camera.getNumber("Chase1Distance");
                fov = camera.getNumber("Chase1FOV");
                directionDamp = camera.getNumber("Chase1DirectionDamp");
                directionDampInAir = camera.getNumber("Chase1DirectionDampInAir");
                upDamp = camera.getNumber("Chase1UpDamp");
                rollDamp = camera.getNumber("Chase1RollDamp");
                distanceMultiplier = camera.getNumber("Chase1DistanceMultiplier");
                lookAtOffset = camera.getNumber("Chase1LookAtOffset");
            }
        }
    }
}

#include <nitro/codereset.h>
