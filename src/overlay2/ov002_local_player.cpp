// Overlay 2, 0x02111758..0x02111d04 (.text), 0x0212d368..0x0212d3ac (.data): one translation unit, all ARM code.
//
// LocalPlayer, the player that drives a car (playerManager's players, src/race/player_manager.h), derived from the
// players' base class (src/overlay2/ov002_player.h). Its car's physics (CarPhysics, src/car/car_physics.h) is physics.
// Its update is ITCM code (0x01fff43c, src/car/local_player_update.cpp), which calls applyControls here.
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02111758_notes.md. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "overlay2/ov002_player.h"
#include "car_physics.h"
#include "random_generators.h"
#include "menus/ui_nodes.h"
#include "car_recording.h"
#include "audio_manager.h"
#include "overlay2/ov002_race_hud.h"
#include "race_state.h"
#include "ov002_race_track.h"
#include "recording_manager.h"
#include "sound_effect_names.h"
#include "vehicle_config.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Three words and a byte (src/car/car_wheel.cpp, where the names' evidence is; setControls copies one to the car's
// throttle..unk_2F4).
struct CarControls {
    fx32 throttle;
    fx32 brake;
    fx32 steer;
    u8 unk_0C;
};

void clearSpeedTrap(CarPhysics* self);
void setCarActive(CarPhysics* self, u8 active);
void setControls(CarPhysics* self, const CarControls* controls);

// RaceState (src/race/race_state.h) in place of a view; RaceState was Unk_ov002_0212e598_58 (a view) here.

// Overlay 2's object carAudio (0x318 bytes, made on first use).
#include "ov002_car_audio.h"

// PlayerInput and LocalPlayer: src/overlay2/ov002_local_player.h.
#include "ov002_local_player.h"

struct PadInput {
    u8 unk_00[4];
    PlayerInput controls;  // See src/core/pad_input.cpp (PadInput's throttle, brake, steer, gear, unk_0C). Was unk_04.
};

extern "C" {
extern SoundEffectNames* soundEffectNames;
extern VehicleConfig* vehicleConfig;
extern RecordingManager* recordingManager;
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern PadInput* padInput;
extern void* cameraManager;

MtxFx43* getPlayerCarMatrix(Player* self);
void func_ov002_0210c26c(PlayerCar* car, int unused);
void playerCarResetParticles(PlayerCar* car);
void carAudioSetRpmFromSpeed(CarAudio* self, int rpmFromSpeed);
void gearboxSetGear(Gearbox* self, s32 gear);
void cameraManagerSetSwitchEnabled(void* self, int allow);
void cameraManagerSwitchTo(void* self, s32 kind, BOOL reset);
}

static inline SoundEffectNames* soundEffectNamesGetInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// ---- the unit ----

// REVISIT: a member function (main calls it by this name, src/race/race_state.cpp, with its view of the player).
// EVIDENCE: RaceState::onCheckpoint (a checkpoint was passed, overlay 2's 0x02115b54) calls it on the current player
//   with the checkpoint's number (v): it clears the speed trap, plays a sound and stores the race clock
//   (raceHud->raceTime) as the time of checkpoint v in the lap being driven (laps - laps left) in the
//   recording being made (CarRecording::setCheckpointTime). Was func_ov002_02111758.
extern "C" void localPlayerPassCheckpoint(LocalPlayer* self, int pieceIndex, u32 checkpointNumber);

LocalPlayer::LocalPlayer(s32 index_) : Player(index_) {
    physics = 0;
    unk_B8 = 0;
    controlsFrozen = 0;
    input.throttle = 0;
    input.brake = 0;
    input.steer = 0;
    input.gear = 0;
    input.unk_08 = 0;
    collisionSoundDelay = 0;
    lastVf14RaceTime = 0;
    minVf14Interval = 0;
    maxSpeed = 0;
    unk_DC = 0;
    unk_E0 = 0;
    unk_E4 = 0;
    justPlaced = 0;
    started = 0;
    loopCamera = 0;
    loopCameraTime = 0;
    savedCameraKind = 0;
    random.setSeed(index);
}

LocalPlayer::~LocalPlayer() {}

void LocalPlayer::load() {
    Player::load();
    PlayerCar* car_ = this->car;
    physics = vehicleConfig->createCar(vehicleName);
    // REVISIT: the car (car, at 0x4C) is the physics' PlayerCarView (two views of one class).
    physics->playerCar = (PlayerCarView*)car_;
    physics->setMatrix(getPlayerCarMatrix(this), TRUE);
    func_ov002_0210c26c(car_, 12);
    for (s32 i = 0; i < 30; i++) {
        physics->update();
    }
}

void LocalPlayer::unload() {
    physics = 0;
    Player::unload();
}

void LocalPlayer::start() {
    if (active) {
        started = 1;
    }
}

void LocalPlayer::placeAtStart() {
    Player::placeAtStart();
    if (physics) {
        physics->setMatrix(getPlayerCarMatrix(this), TRUE);
        for (s32 i = 0; i < 16; i++) {
            physics->update();
        }
    }
    if (loopCamera) {
        void* cameraManager_ = cameraManager;
        cameraManagerSetSwitchEnabled(cameraManager_, 1);
        cameraManagerSwitchTo(cameraManager_, savedCameraKind, 0);
        loopCamera = 0;
    }
    if (car) {
        playerCarResetParticles(car);
    }
    justPlaced = 1;
}

void LocalPlayer::reset() {
    collisionSoundDelay = 0;
    lastVf14RaceTime = 0;
    minVf14Interval = 0;
    loopCamera = 0;
    loopCameraTime = 0;
    savedCameraKind = 0;
    input.throttle = 0;
    input.brake = 0;
    input.steer = 0;
    input.gear = 0;
    input.unk_08 = 0;
    Player::reset();
    physics->reset();
    carAudioSetRpmFromSpeed(carAudioGetInstance(), 0);
    unk_B8 = 0;
    unk_E4 = 0;
    justPlaced = 0;
    started = 0;
    random.setSeed(index);
    placeAtStart();
}

void LocalPlayer::setFinishTime(u32 finishTime_) {
    finishTime = finishTime_ & ~0x1f;
    if (recordingManager->currentRecording.ptr) {
        recordingManager->currentRecording.ptr->finishTime = finishTime_;
    }
}

// Gives the car the controls (ITCM's update calls it).
// EVIDENCE: copies the pad's controls (padInput) to input and passes them to setControls (CarControls) and
//   gearboxSetGear. Was func_ov002_021118b4.
void LocalPlayer::applyControls() {
    CarControls in;
    in.throttle = 0;
    in.brake = 0;
    in.steer = 0;
    in.unk_0C = 0;
    PadInput* src = padInput;
    if (controlsFrozen == 0) {
        const PlayerInput& controls = src->controls;
        input.throttle = controls.throttle;
        input.brake = controls.brake;
        input.steer = controls.steer;
        input.gear = controls.gear;
        input.unk_08 = controls.unk_08;
    }
    in.throttle = FX_Div((fx32)(0.5 + (input.throttle << FX32_SHIFT)), 0xff000);
    in.brake = FX_Div((fx32)(0.5 + (input.brake << FX32_SHIFT)), 0xff000);
    in.steer = FX_Div((fx32)(0.5 + (input.steer << FX32_SHIFT)), 0x7f000);
    in.unk_0C = input.unk_08;
    if (!started || finishTime) {
        in.throttle = 0;
        in.brake = 0;
    }
    if (physics) {
        setControls(physics, &in);
        Gearbox* gearbox = physics->gearbox;
        if (!gearbox->automatic) {
            gearboxSetGear(gearbox, input.gear);
        }
    }
}

void LocalPlayer::vf14() {
    s32 now = raceHud->raceTime;
    s32 last = lastVf14RaceTime;
    lastVf14RaceTime = now;
    s32 interval = now - last;
    if (interval < minVf14Interval || minVf14Interval == 0) {
        minVf14Interval = interval;
    }
}

void LocalPlayer::vf13() {
    Player::vf13();
}

void LocalPlayer::setActive(u8 active_) {
    Player::setActive(active_);
    setCarActive(physics, active_);
}

s32 LocalPlayer::isInAir() {
    if (physics) {
        return physics->framesInAir != 0;
    }
    return 0;
}

void localPlayerPassCheckpoint(LocalPlayer* self, int pieceIndex, u32 checkpointNumber) {
    if (self->physics) {
        clearSpeedTrap(self->physics);
    }
    AudioManager* snd = audioManager;
    snd->playSound(&soundEffectNamesGetInstance()->checkpoint);
    if (recordingManager->currentRecording.ptr) {
        RaceTrack* race = raceTrack;
        recordingManager->currentRecording.ptr->setCheckpointTime(checkpointNumber, race->lapCount - race->state->lapsLeft,
                                                 raceHud->raceTime);
    }
}

