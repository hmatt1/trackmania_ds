// 0x02042750..0x0204279c (.text), 0x020dd310..0x020dd334 (.data): one translation unit, ARM.
//
// GameState (src/core/game_state.h) has its vtable here, where its first non-inline virtual function is: the object
// starts with the copies of the inline functions the vtable needs (its destructors, vf3; vf5's copy is dropped for
// the one in src/race/race_state.cpp), then vf6 and vf2, in the reverse of their order here.
#include <nitro/types.h>

#include <nitro/code32.h>

#include "game_state.h"

void GameState::load(u32 flags) {
    loaded = 1;
}

void GameState::unload(u32 flags) {
    loaded = 0;
}

#include <nitro/codereset.h>
