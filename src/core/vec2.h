// FxVec2, the game's 2D vector (fx32), on its own: src/menus/ui_nodes.h (the texts) and src/menus/front_end_menu_item.h (overlay 3's
// menu item) use it. No instruction-mode pragmas: the including file chooses.
// Was Unk_Vec2.
// Names are placeholders except where the code shows what a thing is.
#ifndef FXVEC2_H
#define FXVEC2_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

// A 2D vector (fx32).
struct FxVec2 {
    fx32 x;
    fx32 y;
    FxVec2() {}
    FxVec2(fx32 x_, fx32 y_) : x(x_), y(y_) {}
    FxVec2(const FxVec2& other) : x(other.x), y(other.y) {}
    FxVec2& operator=(const FxVec2& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

#endif