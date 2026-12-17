// 0x020abbc8..0x020ac838 (.text, ARM), 0x020e2aac..0x020e2b7c (.data): Chase2Camera, the camera of kind 2 (Chase2).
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

// EVIDENCE: the camera of kind 2, which reads the "Chase2..." keys (Chase2Height, Chase2Distance, Chase2FOV, ...)
//   of the car's entry in "config/cameras"; it follows the car from behind like Chase1Camera but keeps the world's
//   up (0, 1, 0) and has no up or roll damp; third in the camera button's cycle (cameraSwitchCycle {1, 3, 2}).
//   Was Unk_020ac75c.
//   Workbench session 20261217-122327: SELECT at f7449 switched to kind 2, the car seen from farther back and higher
//   than kind 1 (shot sel2).
struct Chase2Camera : CameraController {
    u8 initialized;  // EVIDENCE: set once forwardDir has been taken from the car; reset clears it. Was unk_68.
    fx32 height;  // EVIDENCE: "Chase2Height"
    fx32 distance;  // EVIDENCE: "Chase2Distance"
    V forwardDir;  // EVIDENCE: the forward row, following the car's (damped by directionDamp). Was unk_74.
    fx32 currentDistance;  // EVIDENCE: the distance used, eased toward distance plus speed (capped). Was unk_80.
    fx32 reverseSwing;  // EVIDENCE: the swing round the up axis (0..pi), grows after 60 frames reversing. Was unk_84.
    s32 unk_88;
    s32 unk_8C;
    fx32 directionDamp;  // EVIDENCE: "Chase2DirectionDamp"
    fx32 directionDampInAir;  // EVIDENCE: "Chase2DirectionDampInAir"
    fx32 distanceMultiplier;  // EVIDENCE: "Chase2DistanceMultiplier"
    fx32 lookAtOffset;  // EVIDENCE: "Chase2LookAtOffset"
    fx32 liftHeight;  // EVIDENCE: how far the camera is raised when in the air below it (0..2.25). Was unk_A0.
    s32 airFrames;  // EVIDENCE: frames in the air (0..200; counts down on the ground). Was unk_A4.
    s32 reverseFrames;  // EVIDENCE: frames driving backward. Was unk_A8.
    u8 reversing;  // EVIDENCE: set while driving backward (speed along forward below -2.55). Was unk_AC.

    Chase2Camera();
    virtual int vf11() { return 1; }
    virtual int alwaysUpdates() { return 1; }
    virtual ~Chase2Camera();
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    // EVIDENCE: reads the "Chase2..." keys of "config/cameras" (table "cameras", the car's name's entry). Was func_020abbd8.
    void loadConfig();
};

Chase2Camera::Chase2Camera() : CameraController(2) {
    initialized = 0;
    height = 0x2a00;
    distance = 0x6333;
    directionDamp = 0xa000;
    directionDampInAir = 0x9b000;
    distanceMultiplier = 0x1266;
    lookAtOffset = 0x4800;
    liftHeight = 0;
    reverseFrames = 0;
    fov = 0x32000;
    loadConfig();
    reset();
}

Chase2Camera::~Chase2Camera() {}

void Chase2Camera::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    CameraController::update(target, vel, flag);
    if (!initialized) {
        forwardDir = ROW(target->forward);
        initialized = 1;
    }
    V step = (ROW(target->forward) - forwardDir) / (flag ? directionDampInAir : directionDamp);
    forwardDir = forwardDir + step;
    forwardDir.normalize();
    if (forwardDir.dot(ROW(target->forward)) < 0) {
        forwardDir = ROW(target->unk_00).dot(forwardDir) < 0 ? -ROW(target->unk_00) : ROW(target->unk_00);
    }
    fx32 mag = VEC_Mag(vel);
    fx32 wantedDistance = distance + FX_MUL(mag, 0x19au);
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
        MTX_RotAxis43(&rot, &V(0, FX32_ONE, 0), FX_SinIdx(Unk_radToIdx(ang)), FX_CosIdx(Unk_radToIdx(ang)));
        V behind = forwardDir * -currentDistance;
        MTX_MultVec33(&behind, (MtxFx33*)&rot, &behind);
        fx32 ay = behind.y;
        ay += height;
        V pos = ROW(target->position) + V(behind.x, ay, behind.z);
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
        if (flag == 1 && airFrames > 45 && pos.y - height / 2 < target->position.y) {
            liftHeight += 0x150;
        } else {
            liftHeight -= 0x10a;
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
        }
        mtxLookAt(&matrix, &pos, &look, &V(0, FX32_ONE, 0));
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

void Chase2Camera::reset() {
    CameraController::reset();
    initialized = 0;
    reverseSwing = 0;
    reversing = 0;
    currentDistance = distance;
    liftHeight = 0;
    unk_8C = 0;
    unk_88 = 0;
    airFrames = 0;
    reverseFrames = 0;
    forwardDir.x = 0;
    forwardDir.y = 0;
    forwardDir.z = FX32_ONE;
}

void Chase2Camera::loadConfig() {
    RaceSetup* list = raceSetup;
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName("config/cameras"));
    LuaRef cameras = script->getGlobal("cameras");
    if (cameras.type == 4) {
        for (LuaRef key = cameras.first(); key.type != 0; key = cameras.next(key)) {
            LuaRef camera = cameras.get(key);
            BOOL found = Unk_020069b8(key.toString()) == Unk_020069b8(raceSetupGetEnvironmentShortName(list));
            if (found) {
                height = camera.getNumber("Chase2Height");
                distance = camera.getNumber("Chase2Distance");
                fov = camera.getNumber("Chase2FOV");
                directionDamp = camera.getNumber("Chase2DirectionDamp");
                directionDampInAir = camera.getNumber("Chase2DirectionDampInAir");
                distanceMultiplier = camera.getNumber("Chase2DistanceMultiplier");
                lookAtOffset = camera.getNumber("Chase2LookAtOffset");
            }
        }
    }
}

#include <nitro/codereset.h>
