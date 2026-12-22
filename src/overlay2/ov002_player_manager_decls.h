// The player manager's global and C functions (playerManager*, src/overlay2/ov002_player_manager.cpp). Light: the
// classes are only named here (src/race/player_manager.h has PlayerManager and PlayerView, and includes this file; the
// owner has its own and includes only this).
#ifndef OV002_PLAYER_MANAGER_DECLS_H
#define OV002_PLAYER_MANAGER_DECLS_H

#include <nitro/types.h>

struct PlayerManager;
struct PlayerView;

extern "C" {
extern PlayerManager* playerManager;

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
}

#endif
