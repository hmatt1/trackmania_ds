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
// its localPlayerIndex (0x34) is read.
#include "player_manager.h"
#include "camera_controller.h"
#include "application.h"
#include "car_rumble.h"

#include <nitro/code32.h>

// CameraTarget (src/race/camera_controller.h) in place of a view; CameraTarget was Unk_01fff43c_Target (a view) here.

// The player: LocalPlayer (src/overlay2/ov002_local_player.h; this file had a view of it: 0x0212d370 is
// _ZTV11LocalPlayer + 8, and this function is its update). Its car is Player::car, whose forwardSpeed, sideSpeed,
// rpm and gear are in src/overlay2/ov002_player.h (this file had a view of the car for them too).
#include "ov002_local_player.h"

// Overlay 2's object carAudio (0x318 bytes, made on first use).
#include "ov002_car_audio.h"

// One of cameraManager's items (overlay 2's 0x0211dc34 gives them); only loopMode is written here.
// EVIDENCE: a view of CarMountedCamera: cameraManagerGetCamera(.., 3) gives kind 3 (src/race/camera_controller.h), its loopMode in CarMountedCamera's own fields (0x68..0x88). Was Unk_01fff43c_Item.
struct CarMountedCameraView {
    u8 unk_00[0x84];
    u8 loopMode;  // See src/overlay2/ov002_car_mounted_camera.cpp. Was unk_84.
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
CameraTarget* getPlayerCarMatrix(Player* self);
void playerCarSetBrakeLights(PlayerCar* car, BOOL on);
void playerCarSetReverseLights(PlayerCar* car, BOOL on);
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

// EVIDENCE: Player::matrix's translation row (0x88; the view's position).
static inline const FxVec3& getLocalPlayerPosition(const LocalPlayer* self) {
    return *(const FxVec3*)self->matrix.m[3];
}

#include <nitro/itcm_begin.h>

// 0x01fff43c: vtable slot 9 of the player class (LocalPlayer, vtable 0x0212d370).
// Loop camera, workbench session 20261217-131449 (StadiumB3's loop): at f12382 (car on surface 9) it writes loopMode 1,
// savedCameraKind 1, loopCamera 1, loopCameraTime 0x333 and calls cameraManagerSetSwitchEnabled(0) and
// cameraManagerFadeTo(3); off the loop loopCameraTime counts down (f12659..12671), then switching is enabled again, the
// camera fades back to kind 1 and loopMode is cleared (f12671).
void LocalPlayer::update(int frames) {
    justPlaced = 0;
    PlayerCar* car_ = car;
    CarAudio* audio = carAudioGetInstance();
    PlayerManager* players = playerManager;
    applyControls();
    placeCar((const MtxFx43*)&physics->matrix);
    Gearbox* gearbox = physics->gearbox;
    car_->gear = gearbox->gear;
    fx32 cur = car_->rpm;
    fx32 tgt = gearbox->rpm;
    fx32 k = cur > tgt ? 0x4cd : 0x19a;
    car_->rpm = cur + FX_Mul(tgt - cur, k);
    playerCarSetBrakeLights(car_, (input.brake && gearbox->gear >= 0) || (input.throttle && gearbox->gear < 0));
    playerCarSetReverseLights(car_, gearbox->gear < 0);
    car_->forwardSpeed = physics->forwardSpeed;
    car_->sideSpeed = physics->sideSpeed;
    if (players->localPlayerIndex == index) {
        s32 surface2 = _Z15getWheelSurfaceP10CarPhysicsi(physics, 2);
        s32 surface3 = _Z15getWheelSurfaceP10CarPhysicsi(physics, 3);
        BOOL onTarmac = surface2 == 0 || surface3 == 0;
        BOOL offTarmac = surface2 != 0 || surface3 != 0;
        s32 sideSpeed = physics->sideSpeed;
        BOOL fast = sideSpeed > 0x1666 || sideSpeed < -0x1665;
        carAudioUpdateSkids(audio, fast && physics->onGround, onTarmac, offTarmac);
        if (fast && physics->onGround) {
            carRumbleOnSkid(getCarRumbleInstance(), sideSpeed);
        }
        if (speed > maxSpeed) {
            maxSpeed = speed;
        }
        if (physics->atBounds && physics->speedMagnitude > 0x2000 && collisionSoundDelay <= 0) {
            if (distanceBetween(getLocalPlayerPosition(this), V3(getPlayerCarMatrix(this)->position)) > 50) {
                carRumbleOnImpact(getCarRumbleInstance(), 0x14000);
                carAudioPlayBoundsHit(audio);
                collisionSoundDelay = 0x800;
            }
        } else if (physics->collided && collisionSoundDelay <= 0) {
            FxVec3 normal(V3(physics->collisionNormalX));
            normal.normalize();
            FxVec3 n(V3(physics->velocityX));
            n.normalize();
            FxVec3 dv = (V3(physics->collisionPointX) - physics->matrix.row3) * 0x5000;
            s32 collisionVoiceIndex = application->random.next() & 3;
            carAudioPlayCollision(audio, collisionVoiceIndex, &dv, speed, normal.dot(n));
            collisionSoundDelay = 0x800;
        }
    }
    if (collisionSoundDelay > 0) {
        collisionSoundDelay -= frameTime;
    }
    CameraManager* items = cameraManager;
    if (physics != 0 && physics->onLoopDeLoop && !loopCamera) {
        cameraManagerGetCamera(items, 3)->loopMode = 1;
        savedCameraKind = cameraManagerGetMainKind(items);
        cameraManagerSetSwitchEnabled(items, 0);
        cameraManagerFadeTo(items, 3, 0x1800);
        loopCamera = 1;
        loopCameraTime = 0x333;
    } else if (loopCamera && !physics->onLoopDeLoop) {
        loopCameraTime -= frameTime;
        if (loopCameraTime < 0) {
            loopCamera = 0;
            cameraManagerSetSwitchEnabled(items, 1);
            cameraManagerFadeTo(items, savedCameraKind, 0x20cd);
            cameraManagerGetCamera(items, 3)->loopMode = 0;
        }
    }
    Player::update(frames);
}

#include <nitro/itcm_end.h>
