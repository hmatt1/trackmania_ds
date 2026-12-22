// The player car's C functions (playerCar*, src/overlay2/ov002_player_car.cpp; PlayerCar is src/overlay2/ov002_player.h's).
// Light: the class is only named here.
#ifndef OV002_PLAYER_CAR_H
#define OV002_PLAYER_CAR_H

#include <nitro/types.h>

struct PlayerCar;

extern "C" {
void playerCarSetSkin(PlayerCar* car, s32 variant);
void playerCarPlaceWheels(PlayerCar* car);
void func_ov002_0210c26c(PlayerCar* car, int unused);
void playerCarSetVisible(PlayerCar* car, int visible);
void playerCarResetParticles(PlayerCar* car);
void playerCarSetLod(PlayerCar* car, u32 lod, int force);
void playerCarUpdate(PlayerCar* car);
void playerCarSetReverseLights(PlayerCar* car, BOOL on);
void playerCarSetBrakeLights(PlayerCar* car, BOOL on);
}

#endif
