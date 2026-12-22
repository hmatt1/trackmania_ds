// Overlay 2, 0x0211fa40..0x02120bf4 (.text, ARM), 0x0212db20..0x0212db24 (.data: std::sort constant -4), DTCM .bss
// 0x027e0bb4 (playerManager).
//
// PlayerManager (playerManager, 0x244 bytes): the players manager. Holds four player pointer vectors (all players,
// two auxiliary/sorted lists, ghosts), the local player's index (localPlayerIndex), a ghost's index (lastRecordingGhost), and an
// 8x8 symmetric fx64 squared-distance table between players (distancesSq).
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <algorithm>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A player (src/overlay2/ov002_player.h's Player); only what this file uses, with Player's slot names.
// (PlayerView, as src/race/player_manager.h; was Unk_027e0bb4_Elem.)
struct PlayerView {
    virtual ~PlayerView();
    virtual void load();
    virtual void unload();
    virtual void setActive(u8 active_);
    virtual void start();
    virtual void vf6();
    virtual void vf7();
    virtual void reset();
    virtual void update(int frames);
    u8 unk_04[0x4c];
    u32 index;  // Player::index; see src/overlay2/ov002_player.h. Was unk_50.
};

struct GhostPlayer : PlayerView {
    u8 unk_54[0xdc - 0x54];
    GhostPlayer(s32 index_);
};

struct LocalPlayer : PlayerView {
    u8 unk_54[0xf8 - 0x54];
    LocalPlayer(s32 index_);
};

struct NetworkPlayer : PlayerView {
    u8 unk_54[0x3b4 - 0x54];
    NetworkPlayer(s32 index_);
};

// EVIDENCE: a view of RaceState (slot 12 onStart). Was Unk_ov002_0212e598_58.
// NOTE: kept as a view: with RaceState itself the call to its inline onStart puts a copy of it
//   (_ZN9RaceState7onStartEv) in this object; the link drops it (ROM the same), but the object differs (V3).
struct RaceStateView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void onStart();
};

// The race track (src/overlay2/ov002_track_editor.cpp); only its race state.
struct RaceTrack {
    u8 unk_00[0x58];
    RaceStateView* state;  // See src/overlay2/ov002_track_editor.cpp. Was unk_58.
};

// EVIDENCE: makes the race's players (playerManagerAddLocalPlayer news a LocalPlayer, AddNetworkPlayer a
//   NetworkPlayer, AddGhost a GhostPlayer), keeps them, and loads, starts, resets and updates all of them
//   (Player::load/start/reset/update); src/core/in_game_mode.cpp makes it and adds the race's entries. Was Unk_027e0bb4.
struct PlayerManager {
    std::vector<PlayerView*> players;  // EVIDENCE: every player the Add functions make; the *All functions go through it. Was unk_00.
    std::vector<PlayerView*> unk_0C;
    std::vector<PlayerView*> unk_18;
    std::vector<PlayerView*> ghosts;  // EVIDENCE: the GhostPlayers playerManagerAddGhost makes (playerManagerGetGhost). Was unk_24.
    u32 unk_30;
    s32 localPlayerIndex;  // EVIDENCE: playerManagerAddLocalPlayer sets it to the LocalPlayer's index; playerManagerGetLocalPlayer returns players[it]. Was unk_34.
    u32 unk_38;
    fx64 distancesSq[8][8];  // EVIDENCE: playerManagerUpdateDistances: the squared distances between players i and j's cars. Was unk_3C, then distances.
    // EVIDENCE: the players index of the ghost added with flag set, -1 for none: InGameMode sets flag for a race entry with ghostIndex -1, the ghost that replays the last race's recording (recordingManager->lastRecording, src/overlay2/ov002_ghost_player.cpp); main's car list (src/car/player_car_list.cpp) gives its car lod 0 as the local player's. Workbench session 20261217-143328 f15672: the constructor's -1 (hot seat: no such ghost). Was unk_23C.
    s32 lastRecordingGhost;
    u32 unk_240;

    PlayerManager();
    ~PlayerManager();
};

extern "C" {
extern PlayerManager* playerManager;
extern RaceTrack* raceTrack;

MtxFx43* getPlayerCarMatrix(PlayerView* self);

void playerManagerUpdateDistances(PlayerManager* self, PlayerView* player);
PlayerView* playerManagerAddGhost(PlayerManager* self, BOOL flag);
PlayerView* playerManagerAddNetworkPlayer(PlayerManager* self);
PlayerView* playerManagerAddLocalPlayer(PlayerManager* self);
PlayerView* playerManagerGetGhost(PlayerManager* self, u32 ghostIndex);
PlayerView* playerManagerGetLocalPlayer(PlayerManager* self);
void playerManagerUpdateAll(PlayerManager* self, int frames);
void playerManagerResetAll(PlayerManager* self);
void playerManagerStartAll(PlayerManager* self);
void playerManagerLoadAll(PlayerManager* self);
bool playerIndexLess(PlayerView* a, PlayerView* b);
}

// ---- the unit ----

// The one PlayerManager (src/core/in_game_mode.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown: each pointer of 0x027e0ba4..0x027e0c04 standing with its class's file gives
// their order; one object holding several of 0x027e0ba4..0x027e0bb8 (their creator src/core/in_game_mode.cpp, or overlay
// 2's RaceTrack object, linked after unk_020a0350.o by its ITCM part src/race/update_race.cpp, which uses all of them
// but 0bb0) would give it only by the size sort's chance order. Each choice links to the same bytes; only the
// original's source or map would decide.
#include <nitro/dtcm_begin.h>
// EVIDENCE: the one PlayerManager. Was data_027e0bb4.
PlayerManager* playerManager;
#include <nitro/dtcm_end.h>

// EVIDENCE: std::sort's comparison in playerManagerResetAll: by Player::index. Was func_ov002_021204c8.
bool playerIndexLess(PlayerView* a, PlayerView* b) {
    return a->index < b->index;
}

PlayerManager::PlayerManager()
    : unk_30(0), localPlayerIndex(0), unk_38(0), lastRecordingGhost(-1), unk_240(0) {
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 8; j++) {
            distancesSq[i][j] = 0;
        }
    }
    ghosts.reserve(8);
    players.reserve(8);
    unk_0C.reserve(8);
    unk_18.reserve(8);
}

PlayerManager::~PlayerManager() {
    for (std::vector<PlayerView*>::iterator it = players.begin(); it != players.end(); ++it) {
        (*it)->unload();
    }
    for (int i = 0; i < players.size(); i++) {
        delete players[i];
    }
    players.clear();
    unk_0C.clear();
    unk_18.clear();
    ghosts.clear();
    playerManager = 0;
}

// EVIDENCE: calls load on every player; src/core/in_game_mode.cpp calls it after adding them. Was func_ov002_02120258.
void playerManagerLoadAll(PlayerManager* self) {
    for (std::vector<PlayerView*>::iterator it = self->players.begin(); it != self->players.end(); ++it) {
        (*it)->load();
    }
}

// EVIDENCE: calls start on every player and the race state's onStart; the start countdown
//   (RaceState::updateCountdown) calls it at 0. Was func_ov002_021201e0.
void playerManagerStartAll(PlayerManager* self) {
    for (std::vector<PlayerView*>::iterator it = self->players.begin(); it != self->players.end(); ++it) {
        (*it)->start();
    }
    if (raceTrack->state != 0) {
        raceTrack->state->onStart();
    }
}

// EVIDENCE: clears distancesSq, sorts the players by index and calls reset on every player; the race's restart
//   and raceTrackResetToStart call it. Was func_ov002_021200f8.
void playerManagerResetAll(PlayerManager* self) {
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 8; j++) {
            self->distancesSq[i][j] = 0;
        }
    }
    std::sort(self->players.begin(), self->players.end(), playerIndexLess);
    std::sort(self->unk_0C.begin(), self->unk_0C.end(), playerIndexLess);
    for (std::vector<PlayerView*>::iterator it = self->players.begin(); it != self->players.end(); ++it) {
        (*it)->reset();
    }
}

// EVIDENCE: calls update on every player and playerManagerUpdateDistances; updateRace calls it every frame. Was
//   func_ov002_02120084.
void playerManagerUpdateAll(PlayerManager* self, int frames) {
    getPlayerCarMatrix(self->players[self->localPlayerIndex]);
    for (int i = 0; i < self->players.size(); i++) {
        PlayerView* player = self->players[i];
        player->update(frames);
        playerManagerUpdateDistances(self, player);
    }
}

// EVIDENCE: players[localPlayerIndex], the player playerManagerAddLocalPlayer added (the car audio, the camera and the
//   HUD follow it). Was func_ov002_02120074.
PlayerView* playerManagerGetLocalPlayer(PlayerManager* self) {
    return self->players[self->localPlayerIndex];
}

// EVIDENCE: ghosts[ghostIndex]; the result screens read ghosts 0..2's recordings as the bronze, silver and gold times (RaceResultScreen::getRaceMedal, getGhostFinishTimes). Was
//   func_ov002_02120068.
PlayerView* playerManagerGetGhost(PlayerManager* self, u32 ghostIndex) {
    return self->ghosts[ghostIndex];
}

// EVIDENCE: news a LocalPlayer with the next index, adds it and makes it the local one (localPlayerIndex). Was
//   func_ov002_0211feec.
PlayerView* playerManagerAddLocalPlayer(PlayerManager* self) {
    PlayerView* player = new LocalPlayer(self->players.size());
    self->players.push_back(player);
    self->unk_0C.push_back(player);
    self->unk_18.push_back(player);
    self->localPlayerIndex = self->players.size() - 1;
    return player;
}

// EVIDENCE: news a NetworkPlayer with the next index and adds it. Was func_ov002_0211fd7c.
PlayerView* playerManagerAddNetworkPlayer(PlayerManager* self) {
    PlayerView* player = new NetworkPlayer(self->players.size());
    self->players.push_back(player);
    self->unk_0C.push_back(player);
    self->unk_18.push_back(player);
    return player;
}

// EVIDENCE: news a GhostPlayer with the next index and adds it to the players and ghosts; flag makes it lastRecordingGhost.
//   Was func_ov002_0211fb90.
PlayerView* playerManagerAddGhost(PlayerManager* self, BOOL flag) {
    PlayerView* player = new GhostPlayer(self->players.size());
    self->ghosts.push_back(player);
    self->players.push_back(player);
    self->unk_0C.push_back(player);
    self->unk_18.push_back(player);
    if (flag) {
        self->lastRecordingGhost = self->players.size() - 1;
    }
    return player;
}

// FxVec3 (src/collision/fx_vec3.h).
#include "fx_vec3.h"
#include "fx_vec3_impl.h"


// EVIDENCE: fills player's row and column of distancesSq with the squared distances between the players' cars. Was
//   func_ov002_0211fa40.
void playerManagerUpdateDistances(PlayerManager* self, PlayerView* player) {
    const VecFx32& pos = *(const VecFx32*)getPlayerCarMatrix(player)->m[3];
    fx32 ax = pos.x;
    fx32 ay = pos.y;
    fx32 az = pos.z;
    u32 idx = player->index;
    for (int i = 0; i < self->players.size(); i++) {
        PlayerView* other = self->players[i];
        if ((u32)i > idx) {
            const VecFx32& otherPos = *(const VecFx32*)getPlayerCarMatrix(other)->m[3];
            FxVec3 diff = FxVec3(ax, ay, az) - otherPos;
            fx64 sum = 0;
            sum += ((fx64)diff.x * diff.x + 0x800LL) >> FX32_SHIFT;
            sum += ((fx64)diff.y * diff.y + 0x800LL) >> FX32_SHIFT;
            sum += ((fx64)diff.z * diff.z + 0x800LL) >> FX32_SHIFT;
            self->distancesSq[idx][i] = sum;
        } else if ((u32)i == player->index) {
            self->distancesSq[idx][i] = 0;
        } else {
            self->distancesSq[idx][i] = self->distancesSq[i][idx];
        }
    }
}
