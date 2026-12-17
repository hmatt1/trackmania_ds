// Overlay 2, 0x0211fa40..0x02120bf4 (.text, ARM), 0x0212db20..0x0212db24 (.data: std::sort constant -4), DTCM .bss
// 0x027e0bb4 (playerManager).
//
// PlayerManager (playerManager, 0x244 bytes): the players manager. Holds four player pointer vectors (all players,
// two auxiliary/sorted lists, ghosts), the local player's index (localPlayerIndex), a ghost's index (unk_23C), and an
// 8x8 symmetric fx64 squared-distance table between players (distances).
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <algorithm>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A player (src/unk_ov002_02110e00.h's Player); only what this file uses, with Player's slot names.
struct Unk_027e0bb4_Elem {
    virtual ~Unk_027e0bb4_Elem();
    virtual void load();
    virtual void unload();
    virtual void vf4(u8 a);
    virtual void start();
    virtual void vf6();
    virtual void vf7();
    virtual void reset();
    virtual void update(int a);
    u8 unk_04[0x4c];
    u32 index;  // Player::index; see src/unk_ov002_02110e00.h. Was unk_50.
};

struct GhostPlayer : Unk_027e0bb4_Elem {
    u8 unk_54[0xdc - 0x54];
    GhostPlayer(s32 a);
};

struct LocalPlayer : Unk_027e0bb4_Elem {
    u8 unk_54[0xf8 - 0x54];
    LocalPlayer(s32 a);
};

struct NetworkPlayer : Unk_027e0bb4_Elem {
    u8 unk_54[0x3b4 - 0x54];
    NetworkPlayer(s32 a);
};

struct Unk_ov002_0212e598_58 {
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

// The race track (src/unk_ov002_021134b8.cpp); only its race state.
struct RaceTrack {
    u8 unk_00[0x58];
    Unk_ov002_0212e598_58* state;  // See src/unk_ov002_021134b8.cpp. Was unk_58.
};

// EVIDENCE: makes the race's players (playerManagerAddLocalPlayer news a LocalPlayer, AddNetworkPlayer a
//   NetworkPlayer, AddGhost a GhostPlayer), keeps them, and loads, starts, resets and updates all of them
//   (Player::load/start/reset/update); src/unk_02091efc.cpp makes it and adds the race's entries. Was Unk_027e0bb4.
struct PlayerManager {
    std::vector<Unk_027e0bb4_Elem*> players;  // EVIDENCE: every player the Add functions make; the *All functions go through it. Was unk_00.
    std::vector<Unk_027e0bb4_Elem*> unk_0C;
    std::vector<Unk_027e0bb4_Elem*> unk_18;
    std::vector<Unk_027e0bb4_Elem*> ghosts;  // EVIDENCE: the GhostPlayers playerManagerAddGhost makes (playerManagerGetGhost). Was unk_24.
    u32 unk_30;
    s32 localPlayerIndex;  // EVIDENCE: playerManagerAddLocalPlayer sets it to the LocalPlayer's index; playerManagerGetLocalPlayer returns players[it]. Was unk_34.
    u32 unk_38;
    fx64 distances[8][8];  // EVIDENCE: playerManagerUpdateDistances: the squared distances between players i and j's cars. Was unk_3C.
    s32 unk_23C;  // NOTE: -1, or the index of the ghost added with flag set (src/unk_02091efc.cpp: entry unk_0C == -1); main's car list (src/unk_020aa35c.cpp) passes its car to 0x0210c2f4 as it does the local player's
    u32 unk_240;

    PlayerManager();
    ~PlayerManager();
};

extern "C" {
extern PlayerManager* playerManager;
extern RaceTrack* raceTrack;

MtxFx43* getPlayerCarMatrix(Unk_027e0bb4_Elem* p);

void playerManagerUpdateDistances(PlayerManager* self, Unk_027e0bb4_Elem* p);
Unk_027e0bb4_Elem* playerManagerAddGhost(PlayerManager* self, BOOL flag);
Unk_027e0bb4_Elem* playerManagerAddNetworkPlayer(PlayerManager* self);
Unk_027e0bb4_Elem* playerManagerAddLocalPlayer(PlayerManager* self);
Unk_027e0bb4_Elem* playerManagerGetGhost(PlayerManager* self, u32 i);
Unk_027e0bb4_Elem* playerManagerGetLocalPlayer(PlayerManager* self);
void playerManagerUpdateAll(PlayerManager* self, int a);
void playerManagerResetAll(PlayerManager* self);
void playerManagerStartAll(PlayerManager* self);
void playerManagerLoadAll(PlayerManager* self);
bool playerIndexLess(Unk_027e0bb4_Elem* a, Unk_027e0bb4_Elem* b);
}

// ---- the unit ----

// The one PlayerManager (src/unk_02091efc.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
// EVIDENCE: the one PlayerManager. Was data_027e0bb4.
PlayerManager* playerManager;
#include <nitro/dtcm_end.h>

// EVIDENCE: std::sort's comparison in playerManagerResetAll: by Player::index. Was func_ov002_021204c8.
bool playerIndexLess(Unk_027e0bb4_Elem* a, Unk_027e0bb4_Elem* b) {
    return a->index < b->index;
}

PlayerManager::PlayerManager()
    : unk_30(0), localPlayerIndex(0), unk_38(0), unk_23C(-1), unk_240(0) {
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 8; j++) {
            distances[i][j] = 0;
        }
    }
    ghosts.reserve(8);
    players.reserve(8);
    unk_0C.reserve(8);
    unk_18.reserve(8);
}

PlayerManager::~PlayerManager() {
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = players.begin(); it != players.end(); ++it) {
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

// EVIDENCE: calls load on every player; src/unk_02091efc.cpp calls it after adding them. Was func_ov002_02120258.
void playerManagerLoadAll(PlayerManager* self) {
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = self->players.begin(); it != self->players.end(); ++it) {
        (*it)->load();
    }
}

// EVIDENCE: calls start on every player and the race state's onStart; the start countdown
//   (RaceState::updateCountdown) calls it at 0. Was func_ov002_021201e0.
void playerManagerStartAll(PlayerManager* self) {
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = self->players.begin(); it != self->players.end(); ++it) {
        (*it)->start();
    }
    if (raceTrack->state != 0) {
        raceTrack->state->onStart();
    }
}

// EVIDENCE: clears the distances, sorts the players by index and calls reset on every player; the race's restart
//   and raceTrackResetToStart call it. Was func_ov002_021200f8.
void playerManagerResetAll(PlayerManager* self) {
    for (u32 i = 0; i < 8; i++) {
        for (u32 j = 0; j < 8; j++) {
            self->distances[i][j] = 0;
        }
    }
    std::sort(self->players.begin(), self->players.end(), playerIndexLess);
    std::sort(self->unk_0C.begin(), self->unk_0C.end(), playerIndexLess);
    for (std::vector<Unk_027e0bb4_Elem*>::iterator it = self->players.begin(); it != self->players.end(); ++it) {
        (*it)->reset();
    }
}

// EVIDENCE: calls update on every player and playerManagerUpdateDistances; updateRace calls it every frame. Was
//   func_ov002_02120084.
void playerManagerUpdateAll(PlayerManager* self, int a) {
    getPlayerCarMatrix(self->players[self->localPlayerIndex]);
    for (int i = 0; i < self->players.size(); i++) {
        Unk_027e0bb4_Elem* e = self->players[i];
        e->update(a);
        playerManagerUpdateDistances(self, e);
    }
}

// EVIDENCE: players[localPlayerIndex], the player playerManagerAddLocalPlayer added (the car audio, the camera and the
//   HUD follow it). Was func_ov002_02120074.
Unk_027e0bb4_Elem* playerManagerGetLocalPlayer(PlayerManager* self) {
    return self->players[self->localPlayerIndex];
}

// EVIDENCE: ghosts[i]; the result screens read ghosts 0..2's recordings as the gold, silver and bronze times. Was
//   func_ov002_02120068.
Unk_027e0bb4_Elem* playerManagerGetGhost(PlayerManager* self, u32 i) {
    return self->ghosts[i];
}

// EVIDENCE: news a LocalPlayer with the next index, adds it and makes it the local one (localPlayerIndex). Was
//   func_ov002_0211feec.
Unk_027e0bb4_Elem* playerManagerAddLocalPlayer(PlayerManager* self) {
    Unk_027e0bb4_Elem* e = new LocalPlayer(self->players.size());
    self->players.push_back(e);
    self->unk_0C.push_back(e);
    self->unk_18.push_back(e);
    self->localPlayerIndex = self->players.size() - 1;
    return e;
}

// EVIDENCE: news a NetworkPlayer with the next index and adds it. Was func_ov002_0211fd7c.
Unk_027e0bb4_Elem* playerManagerAddNetworkPlayer(PlayerManager* self) {
    Unk_027e0bb4_Elem* e = new NetworkPlayer(self->players.size());
    self->players.push_back(e);
    self->unk_0C.push_back(e);
    self->unk_18.push_back(e);
    return e;
}

// EVIDENCE: news a GhostPlayer with the next index and adds it to the players and ghosts; flag makes it unk_23C.
//   Was func_ov002_0211fb90.
Unk_027e0bb4_Elem* playerManagerAddGhost(PlayerManager* self, BOOL flag) {
    Unk_027e0bb4_Elem* e = new GhostPlayer(self->players.size());
    self->ghosts.push_back(e);
    self->players.push_back(e);
    self->unk_0C.push_back(e);
    self->unk_18.push_back(e);
    if (flag) {
        self->unk_23C = self->players.size() - 1;
    }
    return e;
}

struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec operator-(const VecFx32& o) const {
        return Unk_020738a0_Vec(x - o.x, y - o.y, z - o.z);
    }
};

// EVIDENCE: fills p's row and column of distances with the squared distances between the players' cars. Was
//   func_ov002_0211fa40.
void playerManagerUpdateDistances(PlayerManager* self, Unk_027e0bb4_Elem* p) {
    const VecFx32& a = *(const VecFx32*)getPlayerCarMatrix(p)->m[3];
    fx32 ax = a.x;
    fx32 ay = a.y;
    fx32 az = a.z;
    u32 idx = p->index;
    for (int i = 0; i < self->players.size(); i++) {
        Unk_027e0bb4_Elem* other = self->players[i];
        if ((u32)i > idx) {
            const VecFx32& b = *(const VecFx32*)getPlayerCarMatrix(other)->m[3];
            Unk_020738a0_Vec d = Unk_020738a0_Vec(ax, ay, az) - b;
            fx64 sum = 0;
            sum += ((fx64)d.x * d.x + 0x800LL) >> FX32_SHIFT;
            sum += ((fx64)d.y * d.y + 0x800LL) >> FX32_SHIFT;
            sum += ((fx64)d.z * d.z + 0x800LL) >> FX32_SHIFT;
            self->distances[idx][i] = sum;
        } else if ((u32)i == p->index) {
            self->distances[idx][i] = 0;
        } else {
            self->distances[idx][i] = self->distances[i][idx];
        }
    }
}
