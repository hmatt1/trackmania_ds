// Unk_02077d68: the graphics manager's character areas (0x4bc[6]): an area of VRAM cut into unk_1C slots of unk_28
// bytes, each holding one character of an MapCharacters and shared by count. unk_00 links the free slots (0xffff
// ends the list, unk_18 is the first), unk_04 is each slot's count, unk_08 the characters object each slot holds,
// unk_14 the releases asked for until the next func_02077968, unk_20 the VRAM, unk_24 how many slots are taken,
// unk_2C the screen. src/unk_0207789c.cpp has the functions (C names: the graphics manager declares them so).
#ifndef UNK_02077D68_H
#define UNK_02077D68_H

#include <nitro/types.h>

#include <vector>

#include "unk_020065f0.h"

struct MapCharacters;

struct Unk_02077d68 {
    Unk_02077d68();
    ~Unk_02077d68();
    u16* unk_00;
    u32* unk_04;
    std::vector<Unk_0203fb84_T<MapCharacters> > unk_08;
    u16* unk_14;
    u16 unk_18;
    u32 unk_1C;
    u8* unk_20;
    s32 unk_24;
    u32 unk_28;
    s32 unk_2C;
};

extern "C" {
void func_0207789c(Unk_02077d68* p, u16 i);
void func_02077944(Unk_02077d68* p);
void func_02077968(Unk_02077d68* p);
void func_02077a34(Unk_02077d68* p, u16 i, BOOL later);
u16 func_02077ae0(Unk_02077d68* p, MapCharacters* q, u16 n);
void func_02077b94(Unk_02077d68* p, int engine, void* vram, u32 size, u32 slot, int first);
void func_02077d18(Unk_02077d68* p);
}

#endif
