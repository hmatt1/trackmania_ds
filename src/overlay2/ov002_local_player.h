// LocalPlayer (src/overlay2/ov002_local_player.cpp, overlay 2; its update is main's ITCM code,
// src/car/local_player_update.cpp) and the controls it reads (PlayerInput).
#ifndef OV002_LOCAL_PLAYER_H
#define OV002_LOCAL_PLAYER_H

#include "overlay2/ov002_player.h"
#include "random_generators.h"

struct CarPhysics;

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
// EVIDENCE: the player this console drives: the players manager's 0x0211feec news it and makes it the current
//   player (playerManager->localPlayerIndex, which updateRace, the camera and the recording follow); load makes its
//   CarPhysics (createCar), applyControls feeds it the pad's controls (padInput) every frame, and
//   localPlayerPassCheckpoint writes its checkpoint times into the recording being made. Was Unk_ov002_02111c84.
//   (In src/car/local_player_update.cpp's view LocalPlayer was Unk_ov002_0212d370.)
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

#endif
