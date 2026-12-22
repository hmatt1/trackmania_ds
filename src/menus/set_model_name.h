// ShopBlockListScreen::setModelName (0x020cff7c, the main module's copy; src/menus/shop_block_list_screen.h has it
// inline, the key by value) as overlay 2 calls it: PlayerCar (src/overlay2/ov002_player_car.cpp), the track pieces
// (src/overlay2/ov002_track_piece.cpp) and TriggerMarker (src/overlay2/ov002_trigger_marker.cpp).
#ifndef SET_MODEL_NAME_H
#define SET_MODEL_NAME_H

#include "name_table.h"

struct Visual3d;

// REVISIT: the callers hand it their own handles (a member, or the address their caller passed for a by-value
// parameter) without a copy, which the by-value declaration cannot give; declared by its mangled name with the key by
// reference. One declaration for the three units (each had its own until 2026-12-21).
extern "C" void _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE(
    Visual3d* v, const NameId<GraphicsNames>& key);

#endif
