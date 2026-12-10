// Unk_0209d25c_128: a particle system (Unk_02077374_Sys) that draws a box at a piece's place and a grid of lines
// (src/unk_020d1ff8.cpp). Unk_0209d25c (src/unk_020986dc.cpp) creates it and keeps it in its unk_128.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D1FF8_H
#define UNK_020D1FF8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02077390.h"

struct Unk_0209d25c;
struct Unk_0210a098;

struct Unk_0209d25c_128 : Unk_02077374_Sys {
    Unk_0209d25c* unk_14;  // the owner
    u8 unk_18;             // set by the owner each frame it wants the box drawn; vf3 clears it
    u8 unk_19;             // draw the grid too
    u8 unk_1A;
    VecFx32 unk_1C;        // where the box goes when the owner has no piece for it
    fx32 unk_28;           // the box's alpha as fx32, going between 1 and 15
    u8 unk_2C;             // the alpha is rising

    Unk_0209d25c_128(Unk_0209d25c* owner);
    virtual ~Unk_0209d25c_128();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual void vf3(VecFx32* right, VecFx32* up);

    void func_020d290c();
    void func_020d261c(Unk_0210a098* p);
    void func_020d24e0(BOOL top);
    void func_020d2288();
    void func_020d20c4();
};

#endif
