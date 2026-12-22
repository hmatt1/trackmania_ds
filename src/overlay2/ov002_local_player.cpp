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

// The sound effect names (src/sound/sound_effect_names.cpp), made on first use; only the size and unk_48 matter here.
struct SoundEffectNames {
    u8 unk_00[0x48];
    u8 unk_48[0x68 - 0x48];
    SoundEffectNames();
};

// The vehicles' settings (src/car/vehicle_config.cpp); createCar makes a car's physics.
struct VehicleConfig {
    CarPhysics* createCar(const VehicleNameId& id);
};

// The recordings (src/race/recording_manager.cpp); unk_10 is the one being written.
struct RecordingManager {
    u8 unk_00[0x10];
    Ptr<CarRecording> currentRecording;
    Ptr<CarRecording> lastRecording;
};

// RaceState (src/race/race_state.h) in place of a view; RaceState was Unk_ov002_0212e598_58 (a view) here.

// The race object raceTrack; only what this file reads.
struct RaceTrack {
    u8 unk_0000[0x58];
    RaceState* state;  // See src/overlay2/ov002_track_editor.cpp. Was unk_58.
    u8 unk_005C[0x24ac - 0x5c];
    s32 lapCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24AC.
};

// Overlay 2's object carAudio (0x318 bytes, made on first use).
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// The controls (padInput's controls, copied to the player's input).
// EVIDENCE: applyControls turns them into the CarControls setControls gives the car's physics: throttle and brake
//   0..255 (/ 255), steer -127..127 (/ 127), gear passed to gearboxSetGear when the gearbox is not automatic.
//   Was Unk_ov002_02111c84_Input.
struct PlayerInput {
    u8 throttle;  // EVIDENCE: / 255 into CarControls throttle. Was unk_00.
    u8 brake;     // EVIDENCE: / 255 into CarControls brake. Was unk_01.
    s8 steer;     // EVIDENCE: / 127 into CarControls steer. Was unk_02.
    s32 gear;     // EVIDENCE: gearboxSetGear's argument when the gearbox is manual. Was unk_04.
    u8 unk_08;  // NOTE: copied to CarControls unk_0C
};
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

// EVIDENCE: the player this console drives: the players manager's 0x0211feec news it and makes it the current
//   player (playerManager->localPlayerIndex, which updateRace, the camera and the recording follow); load makes its
//   CarPhysics (createCar), applyControls feeds it the pad's controls (padInput) every frame, and
//   localPlayerPassCheckpoint writes its checkpoint times into the recording being made. Was Unk_ov002_02111c84.
struct LocalPlayer : Player {
    CarPhysics* physics;  // EVIDENCE: load: vehicleConfig->createCar(vehicleName); stepped by update. Was unk_B4.
    s32 unk_B8;
    s32 controlsFrozen;  // Was unk_BC. 0: the controls are read from padInput
    PlayerInput input;  // EVIDENCE: copied from padInput->controls by applyControls. Was unk_C0.
    // EVIDENCE: update (ITCM, src/car/local_player_update.cpp) sets it to 0x800 when it plays a bounds-hit or collision sound,
    //   plays none while it is > 0, and counts it down by frameTime. Was unk_CC.
    s32 collisionSoundDelay;
    s32 lastVf14RaceTime;  // Was unk_D0. raceHud->raceTime at the last vf14.
    s32 minVf14Interval;  // Was unk_D4. the shortest time between two vf14s.
    s32 maxSpeed;  // EVIDENCE: update keeps the highest speed (Player::speed) in it. Was unk_D8.
    s32 unk_DC;
    s32 unk_E0;
    u8 unk_E4;
    // EVIDENCE: set by placeAtStart, cleared by reset and at the start of every update (ITCM): the car was put at the start since the last update; nothing reads it. Workbench sessions 20261217-141502 f12697 (respawn), -143328: placeAtStart 1, then update 0 on the next frame. Was unk_E5.
    u8 justPlaced;
    u8 started;  // EVIDENCE: start sets it (when active); applyControls cuts throttle and brake until it is set. Was unk_E6.
    SmallRandom random;  // EVIDENCE: a random number generator (SmallRandom::setSeed, func_0205d338, seeds it with the player's index). Was unk_E8.
    // EVIDENCE: set while update has the loop camera (camera 3) on for CarPhysics::onLoopDeLoop; placeAtStart and
    //   update switch back to savedCameraKind and clear it. Was unk_EC.
    //   Session 20261217-131449 (StadiumB3's loop, LocalPlayer at 0x0222bc38): 0 -> 1 at f12382 (car on surface 9),
    //   1 -> 0 at f12671, when update switches camera switching back on and fades to savedCameraKind.
    u8 loopCamera;
    // EVIDENCE: 0x333 after the loop; update switches back when it runs out. Was unk_F0. Session 20261217-131449:
    //   0x333 at f12382, counted down by the frame time (0x44) from f12659 (off the loop) to below 0 at f12671.
    s32 loopCameraTime;
    // EVIDENCE: cameraManagerGetMainKind before the loop camera; switched back to after it. Was unk_F4. Session
    //   20261217-131449: 1 (the close chase camera) at f12382; the camera faded to 3 and back to 1 at f12671.
    s32 savedCameraKind;

    LocalPlayer(s32 index_);
    virtual ~LocalPlayer();
    virtual void load();
    virtual void unload();
    virtual void setActive(u8 active_);
    virtual void start();
    virtual void reset();
    virtual void update(int frames);  // ITCM code (0x01fff43c)
    virtual void setFinishTime(u32 finishTime_);
    virtual s32 isInAir();
    virtual void placeAtStart();
    virtual void vf13();
    virtual void vf14();

    void applyControls();
};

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
    snd->playSound(soundEffectNamesGetInstance()->unk_48);
    if (recordingManager->currentRecording.ptr) {
        RaceTrack* race = raceTrack;
        recordingManager->currentRecording.ptr->setCheckpointTime(checkpointNumber, race->lapCount - race->state->lapsLeft,
                                                 raceHud->raceTime);
    }
}

