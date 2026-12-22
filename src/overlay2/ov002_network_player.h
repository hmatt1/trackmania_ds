// The network player's C functions (networkPlayer*, src/overlay2/ov002_network_player.cpp). Light: the classes are only
// named here.
#ifndef OV002_NETWORK_PLAYER_H
#define OV002_NETWORK_PLAYER_H

#include <nitro/types.h>

struct NetworkPlayer;
struct PackedPlayerState;

// REVISIT: members (main calls them by these names, src/network/network_game.cpp, with its view of the player).
// EVIDENCE: networkPlayerReceiveState: NetworkGame's message 4 and 5 handlers pass it a player's received state,
//   which it unpacks into the ring. For each state message that came, so most frames but not all (session
//   20261217-180351 from onPlayerState 0x02040758, 19,667 calls in 20,275 frames; -180352 from onAllStates 0x02040834,
//   19,847; -182354 with two remote players 3,480 in 2,344 frames, while networkPlayerUpdate ran 4,690). Was
//   func_ov002_02111d54.
// EVIDENCE: networkPlayerUpdate: the network game calls it for each remote player every frame; it places the car from
//   the ring's state (or eases it towards the next one) and steps the ring. receiveMessages (0x02041084) calls it each
//   frame (session 20261217-180351 20,274 calls in 20,275 race frames). Was func_ov002_02111f44.
// EVIDENCE: networkPlayerPark: puts the car at the fixed place (-2000 + 4 * index, -40, -2000); the network game
//   calls it for a player whose bit is set in its racePlayerMask but not in lastPlayerMask. Session 20261217-182354 (three
//   players, the third quits mid race): receiveMessages (0x020410b0) calls it every frame from f117227 with r0 = player
//   2's NetworkPlayer (1,064 calls to f118289; the other console from f48301, 1,169). Was func_ov002_02111d04.
extern "C" {
void networkPlayerPark(NetworkPlayer* self);
void networkPlayerReceiveState(NetworkPlayer* self, const PackedPlayerState* packed);
void networkPlayerUpdate(NetworkPlayer* self, u32 unused);
}

#endif
