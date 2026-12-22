// 0x020aa35c..0x020aac48 (.text), 0x020e2990..0x020e29c0 (.data): one translation unit, ARM.
//
// PlayerCarList (playerCarList, created and deleted by src/core/in_game_mode.cpp): a std::vector of pairs, each an object
// of overlay 2's class PlayerCar (0x2e4 bytes, made with new by PlayerCarList::createCar) and a word. The constructor
// reserves room for 8. PlayerCarList::updateLods and PlayerCarList::update call 0x0210c2f4 on the entries whose index is
// playerManager's localPlayerIndex or lastRecordingGhost; PlayerCarList::update then calls 0x0210c45c on every entry. The functions come in the
// reverse of their order here, then the copies of std::vector's templates and the unit's string pool ("Memory
// allocation failure", "vector length error"). Names are placeholders except where the code shows what a thing is.
// DTCM .bss 0x027e0ba8: playerCarList itself (2026-12-10, docs/2026-12-10_dtcm_notes.md).
#include <nitro/types.h>

#include <vector>

#include "player_manager.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Overlay 2's class (constructor 0x0210d6a4, Thumb); only what this file uses.
struct PlayerCar {
    PlayerCar(int a, int b, int c);
    virtual ~PlayerCar();
    u8 unk_04[0x2e4 - 4];
};

extern "C" {
extern void* cameraManager;

s32 cameraManagerGetMainKind(void* self);
void playerCarSetLod(PlayerCar* car, int lod, int force);
void playerCarUpdate(PlayerCar* car);
}

// ---- the unit ----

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

// EVIDENCE: the one PlayerCarList. Was data_027e0ba8.
// The one PlayerCarList (src/core/in_game_mode.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order, not shown: each singleton pointer of
// 0x027e0ba4..0x027e0c04 standing where its class's file stands in the link gives their order (by the
// constructors' modules and addresses); one object holding several of 0x027e0ba4..0x027e0bb8 (their creator
// src/core/in_game_mode.cpp, or overlay 2's RaceTrack object, linked after unk_020a0350.o by its ITCM part
// src/race/update_race.cpp, which uses all of them but 0bb0) would give it only by the size sort's chance order of
// equal-sized items. Each choice links to the same bytes; only the original's source or map would decide
// (docs/2026-12-10_dtcm_notes.md).
#include <nitro/dtcm_begin.h>
PlayerCarList* playerCarList;
#include <nitro/dtcm_end.h>

PlayerCarList::PlayerCarList() : unk_0C(0) {
    cars.reserve(8);
}

PlayerCarList::~PlayerCarList() {
    for (std::vector<PlayerCarListEntry>::iterator it = cars.begin(); it != cars.end(); ++it) {
        delete it->car;
        it->car = 0;
    }
    cars.clear();
}

PlayerCar* PlayerCarList::createCar(int player, int name, int variant) {
    PlayerCar* car = new PlayerCar(player, name, variant);
    PlayerCarListEntry entry;
    entry.car = car;
    entry.unk_04 = -0xfff;
    cars.push_back(entry);
    return cars.back().car;
}

void PlayerCarList::update() {
    void* cameras;
    PlayerManager* players;
    BOOL carMounted;
    u32 localIndex;
    u32 ghostIndex;
    u32 n;
    u32 i;
    int z0;
    int z1;
    int z2;
    u32 n2;
    u32 j;
    cameras = cameraManager;
    players = playerManager;
    carMounted = cameraManagerGetMainKind(cameras) == 3;
    n = cars.size();
    localIndex = players->localPlayerIndex;
    ghostIndex = players->lastRecordingGhost;
    z0 = 0;
    z1 = 0;
    z2 = 0;
    for (i = 0; i < n; i++) {
        if (i == localIndex || i == ghostIndex) {
            playerCarSetLod(cars[i].car, carMounted ? 4 : z0, z1);
        } else {
            playerCarSetLod(cars[i].car, 2, z2);
        }
    }
    n2 = cars.size();
    for (j = 0; j < n2; j++) {
        playerCarUpdate(cars[j].car);
    }
}

void PlayerCarList::updateLods() {
    void* cameras;
    PlayerManager* players;
    BOOL carMounted;
    u32 localIndex;
    u32 ghostIndex;
    u32 n;
    u32 i;
    int z0;
    int z1;
    int z2;
    cameras = cameraManager;
    players = playerManager;
    carMounted = cameraManagerGetMainKind(cameras) == 3;
    n = cars.size();
    localIndex = players->localPlayerIndex;
    ghostIndex = players->lastRecordingGhost;
    z0 = 0;
    z1 = 0;
    z2 = 0;
    for (i = 0; i < n; i++) {
        if (i == localIndex || i == ghostIndex) {
            playerCarSetLod(cars[i].car, carMounted ? 4 : z0, z1);
        } else {
            playerCarSetLod(cars[i].car, 2, z2);
        }
    }
}
