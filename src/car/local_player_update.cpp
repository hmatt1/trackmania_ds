// 0x01fff43c..0x01fffa74 (ITCM): one function, func_01fff43c, the only part of its translation unit in the arm9
// binary. All ARM code.
//
// It is slot 9 of overlay 2's vtable at 0x0212d370 (a player of playerManager, src/race/player_manager.h: the vehicle at
// 0xb4 (physics), the player's index at 0x50 (index)) and ends with the call to the base class's slot 9 (0x02110954). The rest of
// the class's code is overlay 2's (0x021118xx, not delinked), so this file has only the ITCM part.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "car_physics.h"
#include "random_generators.h"
// PlayerManager (src/race/player_manager.h) in place of a view; PlayerManager was Unk_01fff43c_Players (a view) here. Only
// its localPlayerIndex (0x34) is read. The player itself stays LocalPlayerView below: the header's PlayerView has no
// room for the fields this function uses.
#include "player_manager.h"
#include "camera_controller.h"
#include "application.h"

#include <nitro/code32.h>

// Overlay 2's PlayerCar at the player's car (src/overlay2/ov002_player_car.cpp; src/race/player_manager.h's PlayerCarBrakingView).
// EVIDENCE: a view of overlay 2's PlayerCar (Player::car; forwardSpeed, rpm, gear as PlayerCar's). Was Unk_01fff43c_4C.
struct PlayerCarSpeedView {
    u8 unk_000[0x26c];
    s32 forwardSpeed;  // EVIDENCE: CarPhysics::forwardSpeed, copied here every frame. Was unk_26C.
    s32 sideSpeed;  // EVIDENCE: CarPhysics::sideSpeed, copied here every frame. Was unk_270.
    u8 unk_274[0x284 - 0x274];
    fx32 rpm;  // EVIDENCE: eased toward the Gearbox's rpm every frame. Was unk_284.
    s32 gear;  // EVIDENCE: the Gearbox's gear, copied here every frame. Was unk_288.
};

// CameraTarget (src/race/camera_controller.h) in place of a view; CameraTarget was Unk_01fff43c_Target (a view) here.

// The player, overlay 2's class with the vtable 0x0212d370 (derived from PlayerView): LocalPlayer (EVIDENCE below).
// NOTE: only the fields this function uses; 0x00 is the vtable. Fields named as LocalPlayer's
// (src/overlay2/ov002_local_player.cpp) and Player's (src/overlay2/ov002_player.h).
// REVISIT: a view, as LocalPlayer is defined in src/overlay2/ov002_local_player.cpp and has no header.
// EVIDENCE: a view of LocalPlayer: 0x0212d370 is _ZTV11LocalPlayer (0x0212d368) + 8, and this function is its update. Was Unk_ov002_0212d370.
struct LocalPlayerView {
    u8 unk_00[0x4c];
    PlayerCarSpeedView* car;  // See src/overlay2/ov002_player.h. Was unk_4C.
    s32 index;  // See src/overlay2/ov002_player.h. Was unk_50.
    u8 unk_54[0x88 - 0x54];
    FxVec3 position;  // EVIDENCE: Player::matrix (0x64)'s translation row. Was unk_88.
    u8 unk_94[0xa0 - 0x94];
    fx32 speed;  // See src/overlay2/ov002_player.h. Was unk_A0.
    u8 unk_A4[0xb4 - 0xa4];
    CarPhysics* physics;  // See src/overlay2/ov002_local_player.cpp. Was unk_B4.
    u8 unk_B8[0xc0 - 0xb8];
    // EVIDENCE: LocalPlayer::input.throttle (src/overlay2/ov002_local_player.cpp's PlayerInput at 0xc0). Was unk_C0.
    u8 inputThrottle;
    u8 inputBrake;  // EVIDENCE: LocalPlayer::input.brake. Was unk_C1.
    u8 unk_C2[0xcc - 0xc2];
    fx32 collisionSoundDelay;  // See src/overlay2/ov002_local_player.cpp. Was unk_CC.
    u8 unk_D0[0xd8 - 0xd0];
    fx32 maxSpeed;  // See src/overlay2/ov002_local_player.cpp. Was unk_D8.
    u8 unk_DC[0xe5 - 0xdc];
    u8 justPlaced;  // See src/overlay2/ov002_local_player.cpp (LocalPlayer). Was unk_E5.
    u8 unk_E6[0xec - 0xe6];
    u8 loopCamera;  // See src/overlay2/ov002_local_player.cpp. Was unk_EC.
    fx32 loopCameraTime;  // See src/overlay2/ov002_local_player.cpp. Was unk_F0.
    s32 savedCameraKind;  // See src/overlay2/ov002_local_player.cpp. Was unk_F4.
};

// Overlay 2's object carAudio (0x318 bytes, made on first use).
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// The Rumble Pak's requests (src/core/car_rumble.cpp), made on first use.
struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};

// One of cameraManager's items (overlay 2's 0x0211dc34 gives them); only loopMode is written here.
// EVIDENCE: a view of CarMountedCamera: cameraManagerGetCamera(.., 3) gives kind 3 (src/race/camera_controller.h), its loopMode in CarMountedCamera's own fields (0x68..0x88). Was Unk_01fff43c_Item.
struct CarMountedCameraView {
    u8 unk_00[0x84];
    u8 loopMode;  // See src/overlay2/ov002_sound_source_handler.cpp. Was unk_84.
};
struct CameraManager;

// Application (src/core/application.h) in place of a view; Application was Unk_020f35e0_View (a view) here.

extern "C" {
extern CarAudio* carAudio;
extern CarRumble* carRumble;
extern Application* application;
extern fx32 frameTime;  // the frame time
extern CameraManager* cameraManager;

s32 _Z15getWheelSurfaceP10CarPhysicsi(CarPhysics* p, int i);
void carRumbleOnImpact(CarRumble* self, s32 strength);
void carRumbleOnSkid(CarRumble* self, s32 strength);
void _ZN11LocalPlayer13applyControlsEv(LocalPlayerView* p);
void _ZN6Player8placeCarEPK7MtxFx43(LocalPlayerView* p, RowMtx43* m);
void _ZN6Player6updateEi(LocalPlayerView* p, s32 frames);
CameraTarget* getPlayerCarMatrix(LocalPlayerView* self);
void playerCarSetBrakeLights(PlayerCarSpeedView* car, BOOL on);
void playerCarSetReverseLights(PlayerCarSpeedView* car, BOOL on);
void carAudioUpdateSkids(CarAudio* self, BOOL sliding, BOOL onTarmac, BOOL offTarmac);
void carAudioPlayBoundsHit(CarAudio* self);
void carAudioPlayCollision(CarAudio* self, s32 collisionVoiceIndex, VecFx32* offset, fx32 speed, fx32 dot);
CarMountedCameraView* cameraManagerGetCamera(CameraManager* self, int kind);
s32 cameraManagerGetMainKind(CameraManager* self);
void cameraManagerSetSwitchEnabled(CameraManager* self, int allow);
void cameraManagerFadeTo(CameraManager* self, s32 kind, fx32 speed);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

static inline CarRumble* getCarRumbleInstance() {
    if (carRumble == 0) {
        carRumble = new CarRumble();
    }
    return carRumble;
}

#define V3(f) (*(FxVec3*)&(f))

static inline fx32 distanceBetween(const FxVec3& a, const FxVec3& b) {
    FxVec3 d = a - b;
    return VEC_Mag(&d);
}

static inline const FxVec3& getLocalPlayerPosition(const LocalPlayerView* self) {
    return self->position;
}

#include <nitro/itcm_begin.h>

// 0x01fff43c: vtable slot 9 of the player class (LocalPlayer, vtable 0x0212d370).
// REVISIT: a virtual member function; written as extern "C" with its mangled name because only the fields used are known.
// Loop camera, workbench session 20261217-131449 (StadiumB3's loop): at f12382 (car on surface 9) it writes loopMode 1,
// savedCameraKind 1, loopCamera 1, loopCameraTime 0x333 and calls cameraManagerSetSwitchEnabled(0) and
// cameraManagerFadeTo(3); off the loop loopCameraTime counts down (f12659..12671), then switching is enabled again, the
// camera fades back to kind 1 and loopMode is cleared (f12671).
extern "C" void _ZN11LocalPlayer6updateEi(LocalPlayerView* self, s32 frames) {
    self->justPlaced = 0;
    PlayerCarSpeedView* car = self->car;
    CarAudio* audio = carAudioGetInstance();
    PlayerManager* players = playerManager;
    _ZN11LocalPlayer13applyControlsEv(self);
    _ZN6Player8placeCarEPK7MtxFx43(self, &self->physics->matrix);
    Gearbox* gearbox = self->physics->gearbox;
    car->gear = gearbox->gear;
    fx32 cur = car->rpm;
    fx32 tgt = gearbox->rpm;
    fx32 k = cur > tgt ? 0x4cd : 0x19a;
    car->rpm = cur + FX_Mul(tgt - cur, k);
    playerCarSetBrakeLights(car, (self->inputBrake && gearbox->gear >= 0) || (self->inputThrottle && gearbox->gear < 0));
    playerCarSetReverseLights(car, gearbox->gear < 0);
    car->forwardSpeed = self->physics->forwardSpeed;
    car->sideSpeed = self->physics->sideSpeed;
    if (players->localPlayerIndex == self->index) {
        s32 surface2 = _Z15getWheelSurfaceP10CarPhysicsi(self->physics, 2);
        s32 surface3 = _Z15getWheelSurfaceP10CarPhysicsi(self->physics, 3);
        BOOL onTarmac = surface2 == 0 || surface3 == 0;
        BOOL offTarmac = surface2 != 0 || surface3 != 0;
        s32 sideSpeed = self->physics->sideSpeed;
        BOOL fast = sideSpeed > 0x1666 || sideSpeed < -0x1665;
        carAudioUpdateSkids(audio, fast && self->physics->onGround, onTarmac, offTarmac);
        if (fast && self->physics->onGround) {
            carRumbleOnSkid(getCarRumbleInstance(), sideSpeed);
        }
        if (self->speed > self->maxSpeed) {
            self->maxSpeed = self->speed;
        }
        if (self->physics->atBounds && self->physics->speedMagnitude > 0x2000 && self->collisionSoundDelay <= 0) {
            if (distanceBetween(getLocalPlayerPosition(self), V3(getPlayerCarMatrix(self)->position)) > 50) {
                carRumbleOnImpact(getCarRumbleInstance(), 0x14000);
                carAudioPlayBoundsHit(audio);
                self->collisionSoundDelay = 0x800;
            }
        } else if (self->physics->collided && self->collisionSoundDelay <= 0) {
            FxVec3 normal(V3(self->physics->collisionNormalX));
            normal.normalize();
            FxVec3 n(V3(self->physics->velocityX));
            n.normalize();
            FxVec3 dv = (V3(self->physics->collisionPointX) - self->physics->matrix.row3) * 0x5000;
            s32 collisionVoiceIndex = application->random.next() & 3;
            carAudioPlayCollision(audio, collisionVoiceIndex, &dv, self->speed, normal.dot(n));
            self->collisionSoundDelay = 0x800;
        }
    }
    if (self->collisionSoundDelay > 0) {
        self->collisionSoundDelay -= frameTime;
    }
    CameraManager* items = cameraManager;
    if (self->physics != 0 && self->physics->onLoopDeLoop && !self->loopCamera) {
        cameraManagerGetCamera(items, 3)->loopMode = 1;
        self->savedCameraKind = cameraManagerGetMainKind(items);
        cameraManagerSetSwitchEnabled(items, 0);
        cameraManagerFadeTo(items, 3, 0x1800);
        self->loopCamera = 1;
        self->loopCameraTime = 0x333;
    } else if (self->loopCamera && !self->physics->onLoopDeLoop) {
        self->loopCameraTime -= frameTime;
        if (self->loopCameraTime < 0) {
            self->loopCamera = 0;
            cameraManagerSetSwitchEnabled(items, 1);
            cameraManagerFadeTo(items, self->savedCameraKind, 0x20cd);
            cameraManagerGetCamera(items, 3)->loopMode = 0;
        }
    }
    _ZN6Player6updateEi(self, frames);
}

#include <nitro/itcm_end.h>
