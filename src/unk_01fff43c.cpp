// 0x01fff43c..0x01fffa74 (ITCM): one function, func_01fff43c, the only part of its translation unit in the arm9
// binary. All ARM code.
//
// It is slot 9 of overlay 2's vtable at 0x0212d370 (a player of playerManager, src/unk_027e0bb4.h: the vehicle at
// unk_B4, the player's index at unk_50) and ends with the call to the base class's slot 9 (0x02110954). The rest of
// the class's code is overlay 2's (0x021118xx, not delinked), so this file has only the ITCM part.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"
#include "unk_0205d1ac.h"

#include <nitro/code32.h>

// The players (src/unk_027e0bb4.h); only unk_34 is read here.
// REVISIT: a view of PlayerManager (its header is not included: its PlayerView has no room for the fields
// this function uses).
struct Unk_01fff43c_Players {
    u8 unk_00[0x34];
    s32 localPlayerIndex;  // See src/unk_027e0bb4.h. Was unk_34.
};

// Overlay 2's PlayerCar at the player's car (src/unk_ov002_0210bdfc.cpp; src/unk_027e0bb4.h's Unk_027e0bb4_4C).
struct Unk_01fff43c_4C {
    u8 unk_000[0x26c];
    s32 forwardSpeed;  // EVIDENCE: CarPhysics::forwardSpeed, copied here every frame. Was unk_26C.
    s32 sideSpeed;  // EVIDENCE: CarPhysics::sideSpeed, copied here every frame. Was unk_270.
    u8 unk_274[0x284 - 0x274];
    fx32 rpm;  // EVIDENCE: eased toward the Gearbox's rpm every frame. Was unk_284.
    s32 gear;  // EVIDENCE: the Gearbox's gear, copied here every frame. Was unk_288.
};

// What overlay 2's getPlayerCarMatrix returns (the car's MtxFx43); only its translation row is read.
struct Unk_01fff43c_Target {
    u8 unk_00[0x24];
    FxVec3 position;  // EVIDENCE: the matrix's row 3 (offset 0x24 of a MtxFx43). Was unk_24.
};

// The player, overlay 2's class with the vtable 0x0212d370 (derived from PlayerView).
// REVISIT: only the fields this function uses; 0x00 is the vtable. Fields named as LocalPlayer's
// (src/unk_ov002_02111758.cpp) and Player's (src/unk_ov002_02110e00.h).
struct Unk_ov002_0212d370 {
    u8 unk_00[0x4c];
    Unk_01fff43c_4C* car;  // See src/unk_ov002_02110e00.h. Was unk_4C.
    s32 index;  // See src/unk_ov002_02110e00.h. Was unk_50.
    u8 unk_54[0x88 - 0x54];
    FxVec3 position;  // EVIDENCE: Player::matrix (0x64)'s translation row. Was unk_88.
    u8 unk_94[0xa0 - 0x94];
    fx32 speed;  // See src/unk_ov002_02110e00.h. Was unk_A0.
    u8 unk_A4[0xb4 - 0xa4];
    CarPhysics* physics;  // See src/unk_ov002_02111758.cpp. Was unk_B4.
    u8 unk_B8[0xc0 - 0xb8];
    // EVIDENCE: LocalPlayer::input.throttle (src/unk_ov002_02111758.cpp's PlayerInput at 0xc0). Was unk_C0.
    u8 inputThrottle;
    u8 inputBrake;  // EVIDENCE: LocalPlayer::input.brake. Was unk_C1.
    u8 unk_C2[0xcc - 0xc2];
    fx32 collisionSoundDelay;  // See src/unk_ov002_02111758.cpp. Was unk_CC.
    u8 unk_D0[0xd8 - 0xd0];
    fx32 maxSpeed;  // See src/unk_ov002_02111758.cpp. Was unk_D8.
    u8 unk_DC[0xe5 - 0xdc];
    u8 unk_E5;  // NOTE: cleared here every frame; LocalPlayer::placeAtStart sets it
    u8 unk_E6[0xec - 0xe6];
    u8 loopCamera;  // See src/unk_ov002_02111758.cpp. Was unk_EC.
    fx32 loopCameraTime;  // See src/unk_ov002_02111758.cpp. Was unk_F0.
    s32 savedCameraKind;  // See src/unk_ov002_02111758.cpp. Was unk_F4.
};

// Overlay 2's object carAudio (0x318 bytes, made on first use).
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// The Rumble Pak's requests (src/unk_020a759c.cpp), made on first use.
struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};

// One of cameraManager's items (overlay 2's 0x0211dc34 gives them); only unk_84 is written here.
struct Unk_01fff43c_Item {
    u8 unk_00[0x84];
    u8 unk_84;
};
struct CameraManager;

// A view of Application (src/unk_0203df5c.h). Was Unk_020f35e0_View.
struct ApplicationView {
    u8 unk_00[0x20];
    SmallRandom random;  // EVIDENCE: see src/unk_0203df5c.h. Was unk_20.
};

extern "C" {
extern CarAudio* carAudio;
extern Unk_01fff43c_Players* playerManager;
extern CarRumble* carRumble;
extern ApplicationView* application;
extern fx32 frameTime;  // the frame time
extern CameraManager* cameraManager;

s32 _Z15getWheelSurfaceP10CarPhysicsi(CarPhysics* p, int i);
void carRumbleOnImpact(CarRumble* p, s32 a);
void carRumbleOnSkid(CarRumble* p, s32 a);
void _ZN11LocalPlayer13applyControlsEv(Unk_ov002_0212d370* p);
void _ZN6Player8placeCarEPK7MtxFx43(Unk_ov002_0212d370* p, RowMtx43* m);
void _ZN6Player6updateEi(Unk_ov002_0212d370* p, s32 a);
Unk_01fff43c_Target* getPlayerCarMatrix(Unk_ov002_0212d370* p);
void playerCarSetBrakeLights(Unk_01fff43c_4C* p, BOOL b);
void playerCarSetReverseLights(Unk_01fff43c_4C* p, BOOL b);
void carAudioUpdateSkids(CarAudio* p, BOOL a, BOOL b, BOOL c);
void carAudioPlayBoundsHit(CarAudio* p);
void carAudioPlayCollision(CarAudio* p, s32 r, VecFx32* v, fx32 a, fx32 dot);
Unk_01fff43c_Item* cameraManagerGetCamera(CameraManager* p, int i);
s32 cameraManagerGetMainKind(CameraManager* p);
void cameraManagerSetSwitchEnabled(CameraManager* p, int a);
void cameraManagerFadeTo(CameraManager* p, s32 a, s32 b);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

static inline CarRumble* Unk_020a79ac_getInstance() {
    if (carRumble == 0) {
        carRumble = new CarRumble();
    }
    return carRumble;
}

struct Unk_01fff43c_Vec : FxVec3 {
    Unk_01fff43c_Vec() {}
    Unk_01fff43c_Vec(fx32 x_, fx32 y_, fx32 z_) : FxVec3(x_, y_, z_) {}
    Unk_01fff43c_Vec operator-(const VecFx32& o) const {
        return Unk_01fff43c_Vec(x - o.x, y - o.y, z - o.z);
    }
    Unk_01fff43c_Vec operator*(fx32 s) const {
        return Unk_01fff43c_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

#define V3(f) (*(FxVec3*)&(f))

static inline fx32 Unk_01fff43c_distance(const FxVec3& a, const FxVec3& b) {
    FxVec3 d(a.x - b.x, a.y - b.y, a.z - b.z);
    return VEC_Mag(&d);
}

static inline const FxVec3& Unk_01fff43c_pos(const Unk_ov002_0212d370* p) {
    return p->position;
}

#include <nitro/itcm_begin.h>

// 0x01fff43c: vtable slot 9 of the player class (LocalPlayer, vtable 0x0212d370).
// REVISIT: a virtual member function; written as extern "C" with its mangled name because only the fields used are known.
extern "C" void _ZN11LocalPlayer6updateEi(Unk_ov002_0212d370* p, s32 a) {
    p->unk_E5 = 0;
    Unk_01fff43c_4C* m = p->car;
    CarAudio* o = carAudioGetInstance();
    Unk_01fff43c_Players* players = playerManager;
    _ZN11LocalPlayer13applyControlsEv(p);
    _ZN6Player8placeCarEPK7MtxFx43(p, &p->physics->matrix);
    Gearbox* s = p->physics->gearbox;
    m->gear = s->gear;
    fx32 cur = m->rpm;
    fx32 tgt = s->rpm;
    fx32 k = cur > tgt ? 0x4cd : 0x19a;
    m->rpm = cur + FX_Mul(tgt - cur, k);
    playerCarSetBrakeLights(m, (p->inputBrake && s->gear >= 0) || (p->inputThrottle && s->gear < 0));
    playerCarSetReverseLights(m, s->gear < 0);
    m->forwardSpeed = p->physics->forwardSpeed;
    m->sideSpeed = p->physics->sideSpeed;
    if (players->localPlayerIndex == p->index) {
        s32 w2 = _Z15getWheelSurfaceP10CarPhysicsi(p->physics, 2);
        s32 w3 = _Z15getWheelSurfaceP10CarPhysicsi(p->physics, 3);
        BOOL b = w2 == 0 || w3 == 0;
        BOOL c = w2 != 0 || w3 != 0;
        s32 v = p->physics->sideSpeed;
        BOOL fast = v > 0x1666 || v < -0x1665;
        carAudioUpdateSkids(o, fast && p->physics->onGround, b, c);
        if (fast && p->physics->onGround) {
            carRumbleOnSkid(Unk_020a79ac_getInstance(), v);
        }
        if (p->speed > p->maxSpeed) {
            p->maxSpeed = p->speed;
        }
        if (p->physics->atBounds && p->physics->speedMagnitude > 0x2000 && p->collisionSoundDelay <= 0) {
            if (Unk_01fff43c_distance(Unk_01fff43c_pos(p), getPlayerCarMatrix(p)->position) > 50) {
                carRumbleOnImpact(Unk_020a79ac_getInstance(), 0x14000);
                carAudioPlayBoundsHit(o);
                p->collisionSoundDelay = 0x800;
            }
        } else if (p->physics->collided && p->collisionSoundDelay <= 0) {
            FxVec3 u(V3(p->physics->collisionNormalX));
            u.normalize();
            FxVec3 n(V3(p->physics->velocityX));
            n.normalize();
            Unk_01fff43c_Vec dv = (*(Unk_01fff43c_Vec*)&p->physics->collisionPointX - p->physics->matrix.row3) * 0x5000;
            s32 r = application->random.next() & 3;
            carAudioPlayCollision(o, r, &dv, p->speed, u.dot(n));
            p->collisionSoundDelay = 0x800;
        }
    }
    if (p->collisionSoundDelay > 0) {
        p->collisionSoundDelay -= frameTime;
    }
    CameraManager* items = cameraManager;
    if (p->physics != 0 && p->physics->onLoopDeLoop && !p->loopCamera) {
        cameraManagerGetCamera(items, 3)->unk_84 = 1;
        p->savedCameraKind = cameraManagerGetMainKind(items);
        cameraManagerSetSwitchEnabled(items, 0);
        cameraManagerFadeTo(items, 3, 0x1800);
        p->loopCamera = 1;
        p->loopCameraTime = 0x333;
    } else if (p->loopCamera && !p->physics->onLoopDeLoop) {
        p->loopCameraTime -= frameTime;
        if (p->loopCameraTime < 0) {
            p->loopCamera = 0;
            cameraManagerSetSwitchEnabled(items, 1);
            cameraManagerFadeTo(items, p->savedCameraKind, 0x20cd);
            cameraManagerGetCamera(items, 3)->unk_84 = 0;
        }
    }
    _ZN6Player6updateEi(p, a);
}

#include <nitro/itcm_end.h>
