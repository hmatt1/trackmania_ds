// PlayerCarList (playerCarList, made and deleted by src/core/in_game_mode.cpp): the race's PlayerCars.
// src/car/player_car_list.cpp has its functions and says what it is.
#ifndef PLAYER_CAR_LIST_H
#define PLAYER_CAR_LIST_H

#include <nitro/types.h>

#include <vector>

struct PlayerCar;  // overlay 2's class (src/overlay2/ov002_player_car.cpp)

// EVIDENCE: one entry of PlayerCarList: the car createCar made and a word (-0xfff). Was Unk_027e0ba8_Elem.
struct PlayerCarListEntry {
    PlayerCar* car;  // EVIDENCE: createCar's new PlayerCar; the destructor deletes it. Was unk_00.
    s32 unk_04;

    // REVISIT: a declared (empty) constructor makes the vector's copies move the pair field by field, as the ROM's do.
    PlayerCarListEntry() {}
};

// EVIDENCE: the list of the PlayerCars: createCar makes one per player (Player::load), update sets their LODs
//   (playerCarSetLod) and updates each (playerCarUpdate), the destructor deletes them. InGameMode makes and deletes
//   it. Was Unk_027e0ba8.
struct PlayerCarList {
    std::vector<PlayerCarListEntry> cars;  // EVIDENCE: see createCar. Was unk_00.
    u32 unk_0C;

    PlayerCarList();
    ~PlayerCarList();
    // EVIDENCE: new PlayerCar(player, name, variant) pushed with -0xfff; returns it (Player::load keeps it as car). Was func_020aa4fc.
    PlayerCar* createCar(int player, int name, int variant);
    // EVIDENCE: updateLods' work, then playerCarUpdate on every car. Was func_020aa418.
    void update();
    // EVIDENCE: playerCarSetLod on every car (the local player's and playerManager->lastRecordingGhost's 0, or 4 with camera kind 3; the others 2). Was func_020aa35c.
    void updateLods();
};

extern "C" {
extern PlayerCarList* playerCarList;
}

#endif
