// Unk_0207841c: the graphics manager's palette slots (0x06c: OBJ, 0x294: BG; [0] main, [1] sub). Sixteen slots of
// 16 colours each in the palette memory at unk_108, shared by count: unk_000 says which palette (an Unk_020711d4
// and one of its 16) a slot holds, unk_0C0 links the free slots, unk_100 is the first free one and unk_104 how many
// are taken. src/unk_02078244.cpp has the functions (C names: the graphics manager declares them so).
#ifndef UNK_0207841C_H
#define UNK_0207841C_H

#include <nitro/types.h>

struct Unk_020711d4;

struct Unk_0207841c_E {
    void* unk_00;  // the palette object
    s32 unk_04;    // which of its palettes
    s32 unk_08;    // how many use the slot
};

struct Unk_0207841c {
    Unk_0207841c();
    ~Unk_0207841c();
    Unk_0207841c_E unk_000[16];
    s32 unk_0C0[16];
    s32 unk_100;
    s32 unk_104;
    u16* unk_108;
    u8 unk_10C[4];
    u8 unk_110;  // set by func_02078244: all 16 slots taken (unk_104 = 16)
};

extern "C" {
BOOL func_02078244(Unk_0207841c* p, BOOL on);
void func_020782bc(Unk_0207841c* p, s32 i);
s32 func_02078308(Unk_0207841c* p, void* key, s32 id, const void* src, u8 any);
s32 func_02078394(Unk_0207841c* p, Unk_020711d4* q, int i, u8 b);
void func_020783d4(Unk_0207841c* p);
void func_020783e0(Unk_0207841c* p, void* pltt);
}

#endif
