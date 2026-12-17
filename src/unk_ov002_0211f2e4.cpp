// Overlay 2, 0x0211f2e4..0x0211fa40 (.text), 0x0212da6c..0x0212db20 (.data: the vtable, the string pool): one
// translation unit, all ARM code.
//
// CarMountedCamera, the camera of kind 3 (src/unk_02097eb0.h; overlay 2's CameraManager makes one of each kind, this
// one with the constructor's switch over kinds 0..10): a camera fixed to the car, at camPos looking at camTarget in
// the car's frame. Kind 3 reads its place from the script "config/cameras", as src/unk_020abbc8.cpp does: the table
// in "cameras" whose key is the name raceSetupGetEnvironmentShortName(raceSetup) gives holds "BumperCamPos", "BumperCamTarget",
// "BumperCamFOV" and "BumperCamUpDamp" ("BonnetCam..." for the other branch, which kind 3 never takes); the fields are
// named after their keys. update raises the up row by upDamp and, with loopMode set, moves the camera 0.15 along it.
// The functions come in the reverse of their order here, after the copies of the class's inline functions. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02097eb0.h"
#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
extern "C" void mtxBasisFromDirection(MtxFx43* dst, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);

// The game's vector, as src/unk_02098040.cpp has it (here built from a VecFx32).
// REVISIT: operator- and operator* are guessed, as there: built by the constructor, they give update's code.
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    FxVec3(const VecFx32& other) {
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
    FxVec3 operator*(fx32 s) const {
        return FxVec3(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

inline FxVec3 operator-(const VecFx32& a, const VecFx32& b) {
    return FxVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// ---- the unit ----

// EVIDENCE: a camera fixed to the car: update puts camPos and camTarget through the car's matrix and looks from one at
//   the other; kind 3 reads "BumperCamPos", "BumperCamTarget", "BumperCamFOV", "BumperCamUpDamp" from
//   "config/cameras" (the dead other branch "BonnetCamPos"/"BonnetCamTarget"/"BonnetCamFOV"), and the constructor
//   has fixed places for kinds 6..10 (above, beside, ahead of the car). Second in the camera button's cycle. Was
//   Unk_ov002_0211f8b4.
//   Workbench session 20261217-122327: SELECT at f7426 and f7495 switched to kind 3; the view is from the car's
//   front with the car itself not shown (shot sel1).
struct CarMountedCamera : CameraController {
    VecFx32 camPos;  // EVIDENCE: "BumperCamPos"
    VecFx32 camTarget;  // EVIDENCE: "BumperCamTarget"
    fx32 upDamp;  // EVIDENCE: "BumperCamUpDamp"
    // EVIDENCE: LocalPlayer's update (src/unk_01fff43c.cpp) sets it when its car gets on a loop-de-loop (CarPhysics::onLoopDeLoop)
    //   and starts the loop camera (fade to kind 3, camera switching off), and clears it when fading back; with it
    //   set update skips upDamp and lifts the camera 0.15 along the car's up row. Was unk_84.
    //   Session 20261217-131449 (StadiumB3's loop): LocalPlayer::update writes it 0 -> 1 at f12382 (0x0222625c) and
    //   1 -> 0 at f12671, with the fade to kind 3 and back.
    u8 loopMode;

    CarMountedCamera(s32 kind_);
    virtual ~CarMountedCamera() {}
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
    // EVIDENCE: kind 3 only: reads the "BumperCam..." keys of "config/cameras" (table "cameras", the car's name's
    //   entry). Was func_ov002_0211f334.
    void loadConfig();
};

CarMountedCamera::CarMountedCamera(s32 kind_) : CameraController(kind_) {
    camPos.x = 0;
    camPos.y = 0;
    camPos.z = -0xefff;
    camTarget.x = 0;
    camTarget.y = 0;
    camTarget.z = 0;
    upDamp = 0;
    loopMode = 0;
    switch (kind_) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
        break;
    case 6:
        camPos.x = 0;
        camPos.y = FX32_CONST(5);
        camPos.z = -0x1fff;
        break;
    case 7:
        camPos.x = -0x4fff;
        camPos.y = FX32_CONST(2);
        camPos.z = 0;
        break;
    case 8:
        camPos.x = FX32_CONST(5);
        camPos.y = FX32_CONST(2);
        camPos.z = 0;
        break;
    case 9:
        camPos.x = 0;
        camPos.y = FX32_CONST(2);
        camPos.z = FX32_CONST(5);
        break;
    case 10:
        camPos.x = 0;
        camPos.y = FX32_CONST(2.25);
        camPos.z = -0x4fff;
        break;
    case 3:
        camPos.x = 0;
        camPos.y = 0;
        camPos.z = FX32_CONST(2.35);
        camTarget.x = 0;
        camTarget.y = 0;
        camTarget.z = FX32_CONST(2.5);
        break;
    }
    loadConfig();
}

// REVISIT: the locals are declared at the top in this order for their stack slots (up lowest, eye highest), and the
// copy to position goes through the vector's constructor (all three fields loaded, then stored); what the original
// wrote is not known.
void CarMountedCamera::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    FxVec3 up;
    FxVec3 pos;
    FxVec3 up2;
    VecFx32 lookAt;
    VecFx32 eye;
    CameraController::update(target, vel, flag);
    eye.x = camPos.x;
    eye.y = camPos.y;
    eye.z = camPos.z;
    MTX_MultVec43(&eye, (const MtxFx43*)target, &eye);
    position = FxVec3(eye);
    lookAt.x = camTarget.x;
    lookAt.y = camTarget.y;
    lookAt.z = camTarget.z;
    MTX_MultVec43(&lookAt, (const MtxFx43*)target, &lookAt);
    // unk_20..unk_28 (the base's) hold the direction to the target.
    *(VecFx32*)&unk_20 = lookAt - position;
    if (kind == 3) {
        up.x = target->up.x;
        up.y = target->up.y;
        up.z = target->up.z;
        pos.x = position.x;
        pos.y = position.y;
        pos.z = position.z;
        if (upDamp != 0 && !loopMode) {
            up.y += upDamp;
            if (up.x == 0 && up.y == 0 && up.z == 0) {
                up.x = 0;
                up.y = 0;
                up.z = FX32_ONE;
            } else {
                VEC_Normalize(&up, &up);
            }
        }
        if (loopMode) {
            pos += up * FX32_CONST(0.15);
        }
        if (up.y < 0 && pos.y < FX32_ONE) {
            pos.y = FX32_ONE;
        }
        mtxBasisFromDirection(&matrix, &pos, (const VecFx32*)&unk_20, &up);
    } else {
        up2 = FxVec3(0, FX32_ONE, 0);
        mtxBasisFromDirection(&matrix, &position, (const VecFx32*)&unk_20, &up2);
    }
}

void CarMountedCamera::loadConfig() {
    if (kind != 3) {
        return;
    }
    LuaScriptPtr script = ScriptLoader::getInstance()->load(ScriptName("config/cameras"));
    RaceSetup* list = raceSetup;
    LuaRef cameras = script->getGlobal("cameras");
    if (cameras.type == 4) {
        for (LuaRef key = cameras.first(); key.type != 0; key = cameras.next(key)) {
            LuaRef camera = cameras.get(key);
            BOOL found = Unk_020069b8(key.toString()) == Unk_020069b8(raceSetupGetEnvironmentShortName(list));
            if (found) {
                if (kind == 3) {
                    *(LuaVec3*)&camPos = camera.get("BumperCamPos").getVec3();
                    *(LuaVec3*)&camTarget = camera.get("BumperCamTarget").getVec3();
                    fov = camera.getNumber("BumperCamFOV");
                    upDamp = camera.getNumber("BumperCamUpDamp");
                } else {
                    *(LuaVec3*)&camPos = camera.get("BonnetCamPos").getVec3();
                    *(LuaVec3*)&camTarget = camera.get("BonnetCamTarget").getVec3();
                    fov = camera.getNumber("BonnetCamFOV");
                    upDamp = 0;
                }
            }
        }
    }
}

int CarMountedCamera::vf11() {
    return 1;
}

#include <nitro/codereset.h>
