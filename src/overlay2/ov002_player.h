// Player: overlay 2's base class of the players (src/race/player_manager.h's PlayerView is a view of it),
// 0xb4 bytes, functions in src/overlay2/ov002_player.cpp except vf6, which is the main module's (an empty function at
// 0x020a7b40, src/network/network_race.cpp). Its derived classes are overlay 2's (GhostPlayer at 0x02110e78, LocalPlayer at
// 0x02111758, NetworkPlayer at 0x02111d04); they call the constructor 0x02110e00 and the destructor's D2 copy 0x02110d68.
#ifndef UNK_OV002_02110E00_H
#define UNK_OV002_02110E00_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "name_table.h"

// The player's car (overlay 2's PlayerCar, src/overlay2/ov002_player_car.cpp, 0x2e4 bytes, src/car/player_car_list.cpp makes it);
// only what the players'
// base class uses.
// EVIDENCE: Player::car, what PlayerCarList::createCar (func_020aa4fc) returns for the player in load. Was
//   Unk_ov002_02110e00_Car, Unk_01fff43c_4C (src/car/local_player_update.cpp's view).
// REVISIT: a view; the class has a vtable and many more members.
struct PlayerCar {
    u8 unk_000[0x84];
    // EVIDENCE: PlayerCar::shownLod (src/overlay2/ov002_player_car.cpp: the lod playerCarSetLod showed, 0x84 there too);
    //   the network player and the ghost turn the wheels only at lod 0. Was unk_084 (its comment "set: the network
    //   player does not turn its wheels" described that test).
    s32 shownLod;
    MtxFx43 matrix;  // EVIDENCE: PlayerCar::matrix, the car's transform (placeCar writes it). Was unk_088.
    u8 unk_0B8[0x26c - 0xb8];
    s32 forwardSpeed;  // EVIDENCE: PlayerCar::forwardSpeed: LocalPlayer::update copies CarPhysics::forwardSpeed here. Was unk_26C.
    s32 sideSpeed;  // EVIDENCE: PlayerCar::sideSpeed: as forwardSpeed, CarPhysics::sideSpeed. Was unk_270.
    u8 unk_274[0x284 - 0x274];
    fx32 rpm;  // EVIDENCE: PlayerCar::rpm: LocalPlayer::update eases it toward the Gearbox's rpm. Was unk_284.
    s32 gear;  // EVIDENCE: PlayerCar::gear: LocalPlayer::update copies the Gearbox's gear. Was unk_288.
    u8 unk_28C[0x2b4 - 0x28c];
    s32 wheelAngle;  // EVIDENCE: PlayerCar::wheelAngle, the wheels' roll; the network player sets it. Was unk_2B4.
    u8 unk_2B8[0x2d0 - 0x2b8];
    // EVIDENCE: PlayerCar::lastMoveX..Z: how far the last transform moved it (placeCar, load, reset). Was unk_2D0.
    VecFx32 lastMove;
};

// EVIDENCE: the base of the race's players: the players manager playerManager (src/overlay2/ov002_player_manager.cpp) news
//   its three derived classes (0x0211feec the local player, 0x0211fd7c the network player, 0x0211fb90 the ghosts),
//   keeps them in its vectors and calls load (slot 2) on all of them, reset (slot 8) and update (slot 9) on all of
//   them every frame; src/core/in_game_mode.cpp gives each one a vehicle (setVehicle) before the race. Was
//   Unk_ov002_02110e00.
// NOTE: slots 6, 7, 13 and 14 are kept as vfN: vf13 copies the race clock to finishTime once lapsCompleted equals the race's
//   lap count (raceTrack->lapCount), LocalPlayer's vf14 keeps the shortest time between two of its calls (minVf14Interval),
//   GhostPlayer's vf14 calls setActive(0); no caller of vf13/vf14 in src/, and the workbench's 10 recorded sessions
//   never read slots 13/14 of the three vtables (build/vtables.json).
struct Player {
    VehicleNameId vehicleName;  // EVIDENCE: getCarParams/getWheels/createCar are passed it; setVehicle sets it. Was unk_04.
    // EVIDENCE: setVehicle's second argument, the race entry's carModel (src/core/in_game_mode.cpp); load passes it to
    //   playerCarList->createCar, PlayerCar's skin variant ("Cars/<name>/<variant>/lod<n>"). Was unk_08.
    s32 carModel;
    char unk_0C[0x40];  // NOTE: a text; func_ov002_02110d34 copies one in (src/core/in_game_mode.cpp passes "")
    PlayerCar* car;  // EVIDENCE: load makes it with PlayerCarList::createCar (func_020aa4fc) and puts it at the start. Was unk_4C.
    s32 index;  // EVIDENCE: the constructor's argument, the players vector's size when it is added; the manager sorts by it. Was unk_50.
    s32 lapsCompleted;  // Was unk_54. laps completed by this player; compared with raceTrack->lapCount by vf13
    // NOTE: only ever 0 (constructor, reset; session 20261217-143328 f15680: the constructor's 0 for all four players);
    //   NetworkGame::storePlayerState sends its low 3 bits as state flags bits 24..26, which no receiver reads. The
    //   network sessions add nothing: no change to it while the NetworkPlayer of session 20261217-180351 lived
    //   (f29005..34223).
    s32 unk_58;
    s64 distance;  // EVIDENCE: update adds speed * the frame time (frameTime) every frame. Was unk_5C.
    MtxFx43 matrix;  // EVIDENCE: the car's matrix at the last update (the start matrix after load/reset). Was unk_64.
    VecFx32 velocity;  // EVIDENCE: update: (car position - last position) * the refresh rate refreshRate. Was unk_94.
    fx32 speed;  // EVIDENCE: VEC_Mag(velocity); src/hud/speedometer.cpp shows it times 3.6 (km/h). Was unk_A0.
    s32 unk_A4;
    u32 finishTime;  // EVIDENCE: setFinishTime stores it; the network race sets it from the race clock at the finish and compares it with the HUD's best times. Was unk_A8.
    // EVIDENCE: setActive stores it; update only follows the car while it is set; LocalPlayer::start needs it.
    //   Was unk_AC.
    u8 active;
    // EVIDENCE: set when the network race ends for the player (NetworkRace finished / retire, src/network/network_race.cpp);
    //   sent in the state (bit 16), NetworkGame::checkPlayersDone sets allDone when every player has it. Was unk_AD.
    u8 done;
    fx32 topGearSpeed;  // EVIDENCE: load: CarParams gearSpeed[numGears - 1]. Was unk_B0.

    Player(s32 index_);
    virtual ~Player();
    // EVIDENCE (slots): load (2): makes the car, the ghost loads its recording, the local player its CarPhysics; the
    //   manager's 0x02120258 calls it on every player. unload (3): drops the car; the destructor and the manager's
    //   destructor call it. start (5): the manager's 0x021201e0 calls it on every player when the start countdown
    //   (RaceState::updateCountdown) reaches 0; the local player's controls stay cut until it, the ghost does not move
    //   until it. reset (8): the manager's 0x021200f8 (race restart) calls it on every player; it clears the state and
    //   puts the car at the start. update (9): the manager's 0x02120084 calls it on every player every frame
    //   (updateRace). setFinishTime (10): stores finishTime (& ~0x1f). isInAir (11): the local player returns
    //   CarPhysics framesInAir != 0; the camera (cameraManagerUpdate) is passed it. placeAtStart (12): copies the start
    //   matrix (trackScene->startMatrix) to the car. Were vf2, vf3, vf5, vf8, vf9, vf10, vf11, vf12.
    virtual void load();
    virtual void unload();
    // EVIDENCE: stores active (update follows the car only while set; the local player's start needs it) and shows
    //   or hides the car (playerCarSetVisible); GhostSelectScreen activates the local player and the chosen ghosts,
    //   RaceResultScreen's replays the replayed ghost and not the local player. Was vf4.
    //   Workbench session 20261123-000950: reached through LocalPlayer::setActive (GhostSelectScreen::enter f2719,
    //   RaceResultScreen::startReplay f6128, where its write turned the local player's active 1 -> 0) and
    //   GhostPlayer::setActive (9 calls, f2719..6128); sessions 20261210-141258/141300: TrackEditor::enter (f5135).
    // a byte: the overlay passes it on without masking it
    virtual void setActive(u8 active_);
    virtual void start();
    virtual void vf6();
    virtual void vf7();
    virtual void reset();
    virtual void update(int frames);  // a: passed on by the ghosts' update, not used here
    virtual void setFinishTime(u32 finishTime_);
    virtual s32 isInAir();
    virtual void placeAtStart();
    virtual void vf13();
    virtual void vf14();

    // EVIDENCE: puts the car at m (copies m into the car's matrix, keeping how far it moved). Was func_ov002_02110bd8.
    void placeCar(const MtxFx43* matrix_);
    void func_ov002_02110d34(const char* name);
    // EVIDENCE: sets vehicleName and carModel; src/core/in_game_mode.cpp passes the race entry's vehicle name
    //   (raceSetupGetEnvironmentName). Was func_ov002_02110d44.
    void setVehicle(const VehicleNameId& name, s32 carModel_);
};

#endif
