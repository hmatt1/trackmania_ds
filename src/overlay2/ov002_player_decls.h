// The player's C function other units call (src/overlay2/ov002_player.cpp). Light: the class is only named here
// (src/overlay2/ov002_player.h has Player; it does not include this file, as src/car/local_player_update.cpp keeps its
// own declaration and sees that header).
#ifndef OV002_PLAYER_DECLS_H
#define OV002_PLAYER_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct Player;

extern "C" {
// the car's matrix (its model's; the position in the last row)
MtxFx43* getPlayerCarMatrix(Player* self);
}

#endif
