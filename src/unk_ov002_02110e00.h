// Player: overlay 2's base class of the players (src/unk_027e0bb4.h's Unk_027e0bb4_Elem is a view of it),
// 0xb4 bytes, functions in src/unk_ov002_021108dc.cpp except vf6, which is the main module's (an empty function at
// 0x020a7b40, src/unk_020a7a0c.cpp). Its derived classes are overlay 2's (GhostPlayer at 0x02110e78, LocalPlayer at
// 0x02111758, NetworkPlayer at 0x02111d04); they call the constructor 0x02110e00 and the destructor's D2 copy 0x02110d68.
#ifndef UNK_OV002_02110E00_H
#define UNK_OV002_02110E00_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020069b8.h"

// The player's car (overlay 2's PlayerCar, src/unk_ov002_0210bdfc.cpp, 0x2e4 bytes, src/unk_020aa35c.cpp makes it);
// only what the players'
// base class uses.
// EVIDENCE: Player::car, what data_027e0ba8->func_020aa4fc (the cars) returns for the player in load. Was
//   Unk_ov002_02110e00_Car.
// REVISIT: a view; the class has a vtable and many more members.
struct PlayerCar {
    u8 unk_000[0x84];
    s32 unk_084;      // set: the network player does not turn its wheels (src/unk_ov002_02111d04.cpp)
    MtxFx43 unk_088;  // its transform
    u8 unk_0B8[0x2b4 - 0xb8];
    s32 unk_2B4;  // the wheels' angle, set by the network player
    u8 unk_2B8[0x2d0 - 0x2b8];
    VecFx32 unk_2D0;  // how far the last transform moved it
};

// EVIDENCE: the base of the race's players: the players manager playerManager (src/unk_ov002_0211fa40.cpp) news
//   its three derived classes (0x0211feec the local player, 0x0211fd7c the network player, 0x0211fb90 the ghosts),
//   keeps them in its vectors and calls load (slot 2) on all of them, reset (slot 8) and update (slot 9) on all of
//   them every frame; src/unk_02091efc.cpp gives each one a vehicle (setVehicle) before the race. Was
//   Unk_ov002_02110e00.
// NOTE: slots 4, 6, 7, 13 and 14 are kept as vfN: vf4 stores unk_AC (which gates update's movement and the local
//   player's start) and passes it to the car's 0x0210c270; vf13 copies the race clock to finishTime once unk_54
//   equals the race's lap count (raceTrack->lapCount); no caller of vf13/vf14 in src/ yet.
struct Player {
    Unk_020069b8 vehicleName;  // EVIDENCE: getCarParams/getWheels/createCar are passed it; setVehicle sets it. Was unk_04.
    s32 unk_08;  // NOTE: src/unk_02091efc.cpp sets it from the race entry's unk_08 (a name/colour index, passed to the car)
    char unk_0C[0x40];  // NOTE: a text; func_ov002_02110d34 copies one in (src/unk_02091efc.cpp passes "")
    PlayerCar* car;  // EVIDENCE: load makes it with data_027e0ba8->func_020aa4fc (the cars) and puts it at the start. Was unk_4C.
    s32 index;  // EVIDENCE: the constructor's argument, the players vector's size when it is added; the manager sorts by it. Was unk_50.
    s32 unk_54;  // NOTE: compared with the race's lap count (raceTrack->lapCount) by vf13
    s32 unk_58;
    s64 distance;  // EVIDENCE: update adds speed * the frame time (data_020f3638) every frame. Was unk_5C.
    MtxFx43 matrix;  // EVIDENCE: the car's matrix at the last update (the start matrix after load/reset). Was unk_64.
    VecFx32 velocity;  // EVIDENCE: update: (car position - last position) * the refresh rate data_020dd38c. Was unk_94.
    fx32 speed;  // EVIDENCE: VEC_Mag(velocity); src/unk_020b1454.cpp shows it times 3.6 (km/h). Was unk_A0.
    s32 unk_A4;
    u32 finishTime;  // EVIDENCE: setFinishTime stores it; the network race sets it from the race clock at the finish and compares it with the HUD's best times. Was unk_A8.
    u8 unk_AC;  // NOTE: set by vf4; update only follows the car while it is set
    u8 unk_AD;
    fx32 topGearSpeed;  // EVIDENCE: load: CarParams gearSpeed[numGears - 1]. Was unk_B0.

    Player(s32 a);
    virtual ~Player();
    // EVIDENCE (slots): load (2): makes the car, the ghost loads its recording, the local player its CarPhysics; the
    //   manager's 0x02120258 calls it on every player. unload (3): drops the car; the destructor and the manager's
    //   destructor call it. start (5): the manager's 0x021201e0 calls it on every player when the start countdown
    //   (RaceState::updateCountdown) reaches 0; the local player's controls stay cut until it, the ghost does not move
    //   until it. reset (8): the manager's 0x021200f8 (race restart) calls it on every player; it clears the state and
    //   puts the car at the start. update (9): the manager's 0x02120084 calls it on every player every frame
    //   (updateRace). setFinishTime (10): stores finishTime (& ~0x1f). isInAir (11): the local player returns
    //   CarPhysics framesInAir != 0; the camera (cameraManagerUpdate) is passed it. placeAtStart (12): copies the start
    //   matrix (trackScene->unk_C4) to the car. Were vf2, vf3, vf5, vf8, vf9, vf10, vf11, vf12.
    virtual void load();
    virtual void unload();
    virtual void vf4(u8 a);  // a byte: the overlay passes it on without masking it
    virtual void start();
    virtual void vf6();
    virtual void vf7();
    virtual void reset();
    virtual void update(int a);  // a: passed on by the ghosts' update, not used here
    virtual void setFinishTime(u32 a);
    virtual s32 isInAir();
    virtual void placeAtStart();
    virtual void vf13();
    virtual void vf14();

    // EVIDENCE: puts the car at m (copies m into the car's matrix, keeping how far it moved). Was func_ov002_02110bd8.
    void placeCar(const MtxFx43* m);
    void func_ov002_02110d34(const char* name);
    // EVIDENCE: sets vehicleName and unk_08; src/unk_02091efc.cpp passes the race entry's vehicle name
    //   (raceSetupGetEnvironmentName). Was func_ov002_02110d44.
    void setVehicle(const Unk_020069b8& name, s32 b);
};

#endif
