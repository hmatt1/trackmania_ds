// The network layer (data_020ffc5c), and the objects that wait until every player has answered a message:
// Unk_020418d0 (0x020416bc..0x02041998) and its table Unk_02041ab0 (0x02041998..0x02041c40), each a file of its
// own (calls between the three are never inlined, though most of the functions are one line).
#ifndef UNK_020416BC_H
#define UNK_020416BC_H

#include <nitro/types.h>

#include <vector>

#include "unk_020065f0.h"

// The network layer (data_020ffc5c).
struct Unk_020ffc5c {
    u8 unk_00;  // set: the second backend (data_020ffadc); Unk_020418d0 then waits 0x78 frames instead of 0x3c
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;  // a bit per player (second backend)
    s32 unk_10[4];  // frames left per player (second backend; 0x438 when a message comes)
    u32 unk_20;  // counts calls of func_02095484 while the first backend's vf30 gives 0
    Unk_020ffc5c();
    int func_02095370();
    BOOL func_02095580();
    u16 func_02095428();
    BOOL func_02095484();
    void func_020953c0(int a);
    void func_020955d8(void* buf, u32 size, int a);
    void* func_02095678(u32* from, u32* size);
    void func_02095640();
};

extern "C" Unk_020ffc5c* data_020ffc5c;

// Waits until every player has answered a message.
struct Unk_020418d0 : virtual Unk_020065f0 {
    u32 unk_04;  // a bit per player that has answered
    s32 unk_08;  // what it sends
    u8 unk_0C;
    u8 unk_0D;
    s32 unk_10;  // frames until it sends again

    Unk_020418d0(s32 a);
    BOOL func_020416bc(void* msg, u32 from);
    u8 func_02041704();
    void func_0204182c();
    void func_020418b8();
};

// A table of 0x16 of them (Unk_020f3618::unk_A4).
struct Unk_02041ab0 {
    std::vector<Unk_0203fb84_T<Unk_020418d0> > unk_00;

    Unk_02041ab0();
    void func_02041a08(int i);
    void func_020419f4(int i);
    BOOL func_020419dc(int i);
    BOOL func_020419c0(int i, void* msg, u32 from);
    void func_020419ac(int i);
    u8 func_02041998(int i);
};

#endif
