// Overlay 2, 0x02111758..0x02111d04 (.text), 0x0212d368..0x0212d3ac (.data): one translation unit, all ARM code.
//
// LocalPlayer, the player that drives a car (data_027e0bb4's players, src/unk_027e0bb4.h), derived from the
// players' base class (src/unk_ov002_02110e00.h). Its car's physics (CarPhysics, src/unk_020a58ac.h) is physics.
// Its update is ITCM code (0x01fff43c, src/unk_01fff43c.cpp), which calls applyControls here.
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02111758_notes.md. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_020a58ac.h"
#include "unk_0205d1ac.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020f35d0.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Three words and a byte (src/unk_020a0350.cpp, where the names' evidence is; setControls copies one to the car's
// throttle..unk_2F4).
struct CarControls {
    fx32 throttle;
    fx32 brake;
    fx32 steer;
    u8 unk_0C;
};

void clearSpeedTrap(CarPhysics* p);
void func_020a0408(CarPhysics* p, u8 v);
void setControls(CarPhysics* p, const CarControls* s);

// The sound effect names (src/unk_0203ddb0.cpp), made on first use; only the size and unk_48 matter here.
struct Unk_0203ddb0 {
    u8 unk_00[0x48];
    u8 unk_48[0x68 - 0x48];
    Unk_0203ddb0();
};

// The vehicles' settings (src/unk_020a863c.cpp); createCar makes a car's physics.
struct VehicleConfig {
    CarPhysics* createCar(const Unk_020069b8& id);
};

// The recordings (src/unk_0209d598.cpp); unk_10 is the one being written.
struct RecordingManager {
    u8 unk_00[0x10];
    Unk_Ptr<CarRecording> unk_10;
    Unk_Ptr<CarRecording> unk_14;
};

// The race object data_ov002_0212e598; only what this file reads.
struct Unk_ov002_0212e598_58 {
    u8 unk_00[0x1c];
    s32 unk_1C;
};
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x58];
    Unk_ov002_0212e598_58* unk_58;
    u8 unk_005C[0x24ac - 0x5c];
    s32 unk_24AC;
};

// Overlay 2's object data_ov002_0212e5bc (0x318 bytes, made on first use).
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// The controls (data_027e0ba4's unk_04, copied to the player's input).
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
struct Unk_027e0ba4 {
    u8 unk_00[4];
    PlayerInput unk_04;
};

extern "C" {
extern Unk_0203ddb0* data_020f35dc;
extern VehicleConfig* vehicleConfig;
extern RecordingManager* recordingManager;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_027e0ba4* data_027e0ba4;
extern void* cameraManager;

MtxFx43* getPlayerCarMatrix(Player* p);
void func_ov002_0210c26c(PlayerCar* car, int a);
void func_ov002_0210c288(PlayerCar* car);
void func_ov002_02118020(Unk_ov002_02119484* p, int a);
void gearboxSetGear(Gearbox* p, s32 a);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, s32 a, int b);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// ---- the unit ----

// EVIDENCE: the player this console drives: the players manager's 0x0211feec news it and makes it the current
//   player (data_027e0bb4->unk_34, which updateRace, the camera and the recording follow); load makes its
//   CarPhysics (createCar), applyControls feeds it the pad's controls (data_027e0ba4) every frame, and
//   localPlayerPassCheckpoint writes its checkpoint times into the recording being made. Was Unk_ov002_02111c84.
struct LocalPlayer : Player {
    CarPhysics* physics;  // EVIDENCE: load: vehicleConfig->createCar(vehicleName); stepped by update. Was unk_B4.
    s32 unk_B8;
    s32 unk_BC;  // 0: the controls are read from data_027e0ba4
    PlayerInput input;  // EVIDENCE: copied from data_027e0ba4->unk_04 by applyControls. Was unk_C0.
    s32 unk_CC;
    s32 unk_D0;  // data_ov002_0212e5c0->unk_150 at the last vf14
    s32 unk_D4;  // the shortest time between two vf14s
    s32 unk_D8;
    s32 unk_DC;
    s32 unk_E0;
    u8 unk_E4;
    u8 unk_E5;
    u8 started;  // EVIDENCE: start sets it (when unk_AC); applyControls cuts throttle and brake until it is set. Was unk_E6.
    Unk_0205d338 random;  // EVIDENCE: a random number generator (func_0205d338 seeds it with the player's index). Was unk_E8.
    u8 unk_EC;
    s32 unk_F0;
    s32 unk_F4;

    LocalPlayer(s32 a);
    virtual ~LocalPlayer();
    virtual void load();
    virtual void unload();
    virtual void vf4(u8 a);
    virtual void start();
    virtual void reset();
    virtual void update(int a);  // ITCM code (0x01fff43c)
    virtual void setFinishTime(u32 a);
    virtual s32 isInAir();
    virtual void placeAtStart();
    virtual void vf13();
    virtual void vf14();

    void applyControls();
};

// REVISIT: a member function (main calls it by this name, src/unk_020052cc.cpp, with its view of the player).
// EVIDENCE: RaceState::onCheckpoint (a checkpoint was passed, overlay 2's 0x02115b54) calls it on the current player
//   with the checkpoint's number (v): it clears the speed trap, plays a sound and stores the race clock
//   (data_ov002_0212e5c0->unk_150) as the time of checkpoint v in the lap being driven (laps - laps left) in the
//   recording being made (CarRecording::setCheckpointTime). Was func_ov002_02111758.
extern "C" void localPlayerPassCheckpoint(LocalPlayer* p, int idx, u32 v);

LocalPlayer::LocalPlayer(s32 a) : Player(a) {
    physics = 0;
    unk_B8 = 0;
    unk_BC = 0;
    input.throttle = 0;
    input.brake = 0;
    input.steer = 0;
    input.gear = 0;
    input.unk_08 = 0;
    unk_CC = 0;
    unk_D0 = 0;
    unk_D4 = 0;
    unk_D8 = 0;
    unk_DC = 0;
    unk_E0 = 0;
    unk_E4 = 0;
    unk_E5 = 0;
    started = 0;
    unk_EC = 0;
    unk_F0 = 0;
    unk_F4 = 0;
    random.func_0205d338(index);
}

LocalPlayer::~LocalPlayer() {}

void LocalPlayer::load() {
    Player::load();
    PlayerCar* car = this->car;
    physics = vehicleConfig->createCar(vehicleName);
    // REVISIT: the car at unk_4C is the physics' Unk_020a58ac_304 (two views of one class).
    physics->unk_304 = (Unk_020a58ac_304*)car;
    physics->setMatrix(getPlayerCarMatrix(this), TRUE);
    func_ov002_0210c26c(car, 12);
    for (s32 i = 0; i < 30; i++) {
        physics->update();
    }
}

void LocalPlayer::unload() {
    physics = 0;
    Player::unload();
}

void LocalPlayer::start() {
    if (unk_AC) {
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
    if (unk_EC) {
        void* p = cameraManager;
        cameraManagerSetSwitchEnabled(p, 1);
        cameraManagerSwitchTo(p, unk_F4, 0);
        unk_EC = 0;
    }
    if (car) {
        func_ov002_0210c288(car);
    }
    unk_E5 = 1;
}

void LocalPlayer::reset() {
    unk_CC = 0;
    unk_D0 = 0;
    unk_D4 = 0;
    unk_EC = 0;
    unk_F0 = 0;
    unk_F4 = 0;
    input.throttle = 0;
    input.brake = 0;
    input.steer = 0;
    input.gear = 0;
    input.unk_08 = 0;
    Player::reset();
    physics->reset();
    func_ov002_02118020(Unk_ov002_02119484_getInstance(), 0);
    unk_B8 = 0;
    unk_E4 = 0;
    unk_E5 = 0;
    started = 0;
    random.func_0205d338(index);
    placeAtStart();
}

void LocalPlayer::setFinishTime(u32 a) {
    finishTime = a & ~0x1f;
    if (recordingManager->unk_10.ptr) {
        recordingManager->unk_10.ptr->finishTime = a;
    }
}

// Gives the car the controls (ITCM's update calls it).
// EVIDENCE: copies the pad's controls (data_027e0ba4) to input and passes them to setControls (CarControls) and
//   gearboxSetGear. Was func_ov002_021118b4.
void LocalPlayer::applyControls() {
    CarControls in;
    in.throttle = 0;
    in.brake = 0;
    in.steer = 0;
    in.unk_0C = 0;
    Unk_027e0ba4* src = data_027e0ba4;
    if (unk_BC == 0) {
        const PlayerInput& s = src->unk_04;
        input.throttle = s.throttle;
        input.brake = s.brake;
        input.steer = s.steer;
        input.gear = s.gear;
        input.unk_08 = s.unk_08;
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
        Gearbox* s = physics->gearbox;
        if (!s->automatic) {
            gearboxSetGear(s, input.gear);
        }
    }
}

void LocalPlayer::vf14() {
    s32 now = data_ov002_0212e5c0->unk_150;
    s32 last = unk_D0;
    unk_D0 = now;
    s32 d = now - last;
    if (d < unk_D4 || unk_D4 == 0) {
        unk_D4 = d;
    }
}

void LocalPlayer::vf13() {
    Player::vf13();
}

void LocalPlayer::vf4(u8 a) {
    Player::vf4(a);
    func_020a0408(physics, a);
}

s32 LocalPlayer::isInAir() {
    if (physics) {
        return physics->framesInAir != 0;
    }
    return 0;
}

void localPlayerPassCheckpoint(LocalPlayer* p, int idx, u32 v) {
    if (p->physics) {
        clearSpeedTrap(p->physics);
    }
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_48);
    if (recordingManager->unk_10.ptr) {
        Unk_ov002_0212e598* race = data_ov002_0212e598;
        recordingManager->unk_10.ptr->setCheckpointTime(v, race->unk_24AC - race->unk_58->unk_1C,
                                                 data_ov002_0212e5c0->unk_150);
    }
}
