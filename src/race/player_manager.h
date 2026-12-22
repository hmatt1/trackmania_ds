// playerManager: the players (a vector of PlayerView, whose functions are in overlay 2). The class and its
// functions are src/overlay2/ov002_player_manager.cpp's (EVIDENCE there).
#ifndef UNK_027E0BB4_H
#define UNK_027E0BB4_H

#include <nitro/types.h>

#include <vector>
#include "car_recording.h"
#include "ui_ptr.h"

// A view of overlay 2's PlayerCar (src/overlay2/ov002_player_car.cpp), the player's car.
// EVIDENCE: a view of overlay 2's PlayerCar (wheelStep, braking, reversing). Was Unk_027e0bb4_4C.
struct PlayerCarBrakingView {
    u8 unk_000[0x28c];
    s32 wheelStep;  // See src/overlay2/ov002_player_car.cpp. Was unk_28C.
    u8 unk_290[4];
    u8 braking;  // See src/overlay2/ov002_player_car.cpp. Was unk_294.
    u8 reversing;  // See src/overlay2/ov002_player_car.cpp. Was unk_295.
};

// CarRecording (src/race/car_recording.h) in place of a view; CarRecording was Unk_027e0bb4_D4 (a view) here.

// A player: a view of src/overlay2/ov002_player.h's Player, with Player's slot names (load 2, unload 3, setActive 4, start 5, reset 8,
// update 9, setFinishTime 10; EVIDENCE there). Were vf2, vf3, vf4, vf5, vf8, vf9, vf10 here.
// EVIDENCE: playerManager's players (PlayerManager's vectors); the partial view of Player. Was Unk_027e0bb4_Elem.
struct PlayerView {
    virtual void vf0();
    virtual void vf1();
    virtual void load();
    virtual void unload();
    virtual void setActive(int active_);
    virtual void start();
    virtual void vf6();
    virtual void vf7();
    virtual void reset();
    virtual void update();
    virtual void setFinishTime(s32 finishTime_);
    virtual s32 isInAir();  // See src/overlay2/ov002_player.h (Player::isInAir, slot 11).
    u8 unk_04[4];
    s32 carModel;  // See src/overlay2/ov002_player.h. Was unk_08.
    u8 unk_0C[0x40];
    PlayerCarBrakingView* car;  // See src/overlay2/ov002_player.h. Was unk_4C.
    s32 index;  // See src/overlay2/ov002_player.h. Was unk_50.
    u8 unk_54[4];
    u32 unk_58;  // NOTE: see src/overlay2/ov002_player.h (Player::unk_58: always 0, sent as state bits 24..26)
    u8 unk_5C[0x94 - 0x5c];
    VecFx32 velocity;  // See src/overlay2/ov002_player.h (Player::velocity). Was unk_94.
    s32 speed;  // fx32; src/hud/speedometer.cpp shows it times 3.6. See src/overlay2/ov002_player.h. Was unk_A0.
    u8 unk_A4[4];
    s32 finishTime;  // See src/overlay2/ov002_player.h. Was unk_A8.
    u8 active;  // See src/overlay2/ov002_player.h. Was unk_AC.
    u8 done;  // See src/overlay2/ov002_player.h. Was unk_AD.
    u8 unk_AE[6];
    void* physics;  // See src/overlay2/ov002_local_player.cpp (LocalPlayer::physics, a CarPhysics; src/core/in_game_mode.cpp reads its gearbox). Was unk_B4.
    u8 unk_B8[0x1c];
    // See src/overlay2/ov002_ghost_player.cpp (GhostPlayer::recording; read only through playerManagerGetGhost's players).
    //   Was unk_D4. A counted pointer, as GhostPlayer's: HotSeatRace (src/race/hot_seat_race.cpp, was
    //   Unk_020b39f4_Player's view) stores a best ghost into it with the count changes of Ptr::operator=.
    Ptr<CarRecording> recording;
    u8 unk_D8[0xe];
    u8 started;  // See src/overlay2/ov002_local_player.cpp (LocalPlayer::started); RecordingManager records only once it is set. Was unk_E6.
};

// 0x244 bytes; its constructor and destructor are overlay 2's (src/core/in_game_mode.cpp creates it). Was Unk_027e0bb4.
//   Its partial views, replaced by it (V3): Was Unk_01fff43c_Players.
struct PlayerManager {
    std::vector<PlayerView*> players;  // EVIDENCE: all players (src/overlay2/ov002_player_manager.cpp). Was unk_00.
    u8 unk_0C[0x1c];
    // EVIDENCE: the ghosts vector's (src/overlay2/ov002_player_manager.cpp, at 0x24) second word, compared as the count of
    //   ghosts playerManagerGetGhost can return. Was unk_28.
    u32 ghostCount;
    u8 unk_2C[8];
    s32 localPlayerIndex;  // EVIDENCE: the local player's index (src/overlay2/ov002_player_manager.cpp). Was unk_34.
    u8 unk_38[0x23c - 0x38];
    s32 lastRecordingGhost;  // See src/overlay2/ov002_player_manager.cpp. Was unk_23C.
    u8 unk_240[4];

    PlayerManager();
    ~PlayerManager();
};

#include "ov002_player_manager_decls.h"

#endif
