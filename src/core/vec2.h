// Unk_Vec2, the game's 2D vector (fx32), on its own: src/unk_0208a960.h (the texts) and src/unk_020d1c4c.h (overlay 3's
// menu item) use it. No instruction-mode pragmas: the including file chooses.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_VEC2_H
#define UNK_VEC2_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

// A 2D vector (fx32).
struct Unk_Vec2 {
    fx32 x;
    fx32 y;
    Unk_Vec2() {}
    Unk_Vec2(fx32 x_, fx32 y_) : x(x_), y(y_) {}
    Unk_Vec2(const Unk_Vec2& other) : x(other.x), y(other.y) {}
    Unk_Vec2& operator=(const Unk_Vec2& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// Typedef for readability - mangles as Unk_Vec2 for ROM matching.
typedef Unk_Vec2 FxVec2;

#endif