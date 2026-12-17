// playerManager: the players (a vector of PlayerView, whose functions are in overlay 2). The class and its
// functions are src/unk_ov002_0211fa40.cpp's (EVIDENCE there).
#ifndef UNK_027E0BB4_H
#define UNK_027E0BB4_H

#include <nitro/types.h>

#include <vector>

// A view of overlay 2's PlayerCar (src/unk_ov002_0210bdfc.cpp), the player's car.
// EVIDENCE: a view of overlay 2's PlayerCar (wheelStep, braking, reversing). Was Unk_027e0bb4_4C.
struct PlayerCarBrakingView {
    u8 unk_000[0x28c];
    s32 wheelStep;  // See src/unk_ov002_0210bdfc.cpp. Was unk_28C.
    u8 unk_290[4];
    u8 braking;  // See src/unk_ov002_0210bdfc.cpp. Was unk_294.
    u8 reversing;  // See src/unk_ov002_0210bdfc.cpp. Was unk_295.
};

// A view of CarRecording (src/unk_0209f3d8.h), a ghost's recording.
// EVIDENCE: a view of CarRecording (atEnd, finishTime). Was Unk_027e0bb4_D4.
struct CarRecordingView {
    u8 unk_00[0x16];
    u8 atEnd;  // See src/unk_0209f3d8.h (CarRecording). Was unk_16.
    u8 unk_17[0xb0 - 0x17];
    s32 finishTime;  // See src/unk_0209f3d8.h (CarRecording); the race result screens (src/unk_020bdbf0.cpp) compare it. Was unk_B0.
};

// A player: a view of src/unk_ov002_02110e00.h's Player, with Player's slot names (load 2, unload 3, setActive 4, start 5, reset 8,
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
    u8 unk_04[4];
    s32 carModel;  // See src/unk_ov002_02110e00.h. Was unk_08.
    u8 unk_0C[0x40];
    PlayerCarBrakingView* car;  // See src/unk_ov002_02110e00.h. Was unk_4C.
    s32 index;  // See src/unk_ov002_02110e00.h. Was unk_50.
    u8 unk_54[4];
    u32 unk_58;  // NOTE: see src/unk_ov002_02110e00.h (Player::unk_58: always 0, sent as state bits 24..26)
    u8 unk_5C[0x44];
    s32 speed;  // fx32; src/unk_020b1454.cpp shows it times 3.6. See src/unk_ov002_02110e00.h. Was unk_A0.
    u8 unk_A4[4];
    s32 finishTime;  // See src/unk_ov002_02110e00.h. Was unk_A8.
    u8 active;  // See src/unk_ov002_02110e00.h. Was unk_AC.
    u8 done;  // See src/unk_ov002_02110e00.h. Was unk_AD.
    u8 unk_AE[6];
    void* physics;  // See src/unk_ov002_02111758.cpp (LocalPlayer::physics, a CarPhysics; src/unk_02091efc.cpp reads its gearbox). Was unk_B4.
    u8 unk_B8[0x1c];
    // See src/unk_ov002_02110e78.cpp (GhostPlayer::recording; read only through playerManagerGetGhost's players).
    //   Was unk_D4.
    CarRecordingView* recording;
    u8 unk_D8[0xe];
    u8 started;  // See src/unk_ov002_02111758.cpp (LocalPlayer::started); RecordingManager records only once it is set. Was unk_E6.
};

// 0x244 bytes; its constructor and destructor are overlay 2's (src/unk_02091efc.cpp creates it). Was Unk_027e0bb4.
struct PlayerManager {
    std::vector<PlayerView*> players;  // EVIDENCE: all players (src/unk_ov002_0211fa40.cpp). Was unk_00.
    u8 unk_0C[0x1c];
    // EVIDENCE: the ghosts vector's (src/unk_ov002_0211fa40.cpp, at 0x24) second word, compared as the count of
    //   ghosts playerManagerGetGhost can return. Was unk_28.
    u32 ghostCount;
    u8 unk_2C[8];
    s32 localPlayerIndex;  // EVIDENCE: the local player's index (src/unk_ov002_0211fa40.cpp). Was unk_34.
    u8 unk_38[0x23c - 0x38];
    s32 lastRecordingGhost;  // See src/unk_ov002_0211fa40.cpp. Was unk_23C.
    u8 unk_240[4];

    PlayerManager();
    ~PlayerManager();
};

extern "C" {
extern PlayerManager* playerManager;

PlayerView* playerManagerGetLocalPlayer(PlayerManager* self);
PlayerView* playerManagerGetGhost(PlayerManager* self, u32 ghostIndex);
}

#endif
