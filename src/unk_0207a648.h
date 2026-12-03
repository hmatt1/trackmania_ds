#ifndef UNK_0207A648_H
#define UNK_0207A648_H

#include <nitro/types.h>

// An OBJ VRAM allocator (src/unk_0207a4c0.cpp): the graphics manager has two (unk_710[2], [0] main, [1] sub). The
// VRAM is cut into 32-byte units: unk_00 is a u16 per unit (0xf000 free; the first unit of a block holds its length,
// the others 0xfffe), unk_04 the number of units, unk_08 how many are free, unk_0C the engine.
struct Unk_0207a648 {
    Unk_0207a648();
    ~Unk_0207a648();
    u16* unk_00;
    u32 unk_04;
    u16 unk_08;
    int unk_0C;
};

extern "C" {
void func_0207a4c0(Unk_0207a648* p, u32 i);
u16 func_0207a4f8(Unk_0207a648* p, u32 n);
void func_0207a5f0(Unk_0207a648* p);
void func_0207a600(Unk_0207a648* p, void* vram, u32 size, int engine);
}

#endif
