// Unk_020f3618 (data_020f3618): the network game's state. src/unk_0203ff90.cpp has its functions and says what its
// fields hold.
#ifndef UNK_0203FF90_H
#define UNK_0203FF90_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_020416bc.h"

struct Unk_027e0bb4_Elem;

// A player's two direction vectors, packed to 16 bits a component.
struct Unk_020f3618_14_0C {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
};

// A player's state as sent in messages 4 and 5.
struct Unk_020f3618_14 {
    fx32 unk_00;  // position
    fx32 unk_04;
    fx32 unk_08;
    Unk_020f3618_14_0C unk_0C;
    u32 unk_18;  // flags
    u16 unk_1C;
    Unk_020f3618_14() : unk_18(0), unk_1C(0) {}
};

// A player's name: up to 10 characters (cleared by 0x02041114), in 12 bytes.
struct Unk_020f3618_00 {
    char unk_00[12];
};

struct Unk_020f3618_8DC {
    s32 unk_00;
    u16 unk_04;
    u8 unk_06[9];
    u8 unk_0F;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
};

struct Unk_020f3618;
typedef BOOL (Unk_020f3618::*Unk_020f3618_Handler)(void* msg, u32 from);

struct Unk_020f3618 {
    std::vector<Unk_020f3618_00> unk_00;
    u32 unk_0C;  // this player's index
    u32 unk_10;
    Unk_020f3618_14 unk_14[4];
    u8 unk_94;
    u8 unk_95;
    std::vector<Unk_020f3618_Handler> unk_98;
    Unk_02041ab0 unk_A4;
    u8 unk_B0;
    u8 unk_B1;
    u8 unk_B2;
    u8 unk_B3;
    u8 unk_B4;
    u8 unk_B5;
    u8 unk_B6;
    u8 unk_B7;
    u8 unk_B8;
    u16 unk_BA;
    u16 unk_BC;
    u16 unk_BE;
    u16 unk_C0;
    u8 unk_C2;
    u8 unk_C3;
    u8 unk_C4;
    u8 unk_C5;
    u8 unk_C6;
    u8 unk_C7;
    u8 unk_C8[0x10];
    u8 unk_D8[0x8d8 - 0xd8];  // passed to func_020d0ec8 by func_0204037c
    s32 unk_8D8;
    Unk_020f3618_8DC unk_8DC;
    u32 unk_8F0[4];
    u8 unk_900[0xc];
    s32 unk_90C;
    u8 unk_910;
    s32 unk_914[5];
    s32 unk_928;
    s32 unk_92C[4];

    Unk_020f3618();
    BOOL func_0203ff90(s32* out);
    void func_02040044();
    static u32 func_02040064();
    void func_0204006c();
    void func_0204009c();
    void func_020400a8();
    void func_020400b4();
    void func_020400c0();
    BOOL func_020401ac(void* msg, u32 from);
    void func_02040250();
    void func_0204037c();
    void func_020404ac(BOOL a);
    u8 func_020406c0();
    void func_02040708();
    BOOL func_0204071c(void* msg, u32 from);
    BOOL func_020407dc(void* msg, u32 from);
    void func_020408d8(u32 i, Unk_027e0bb4_Elem* p);
    void func_02040b5c(u32 n);
    void func_02040f28(u32 n);
    void func_02040f70(u32 n);
    void func_020410d0();
    void func_020410e4();
    u32 func_020410f4();
    void func_020410fc(u32 a);
    Unk_020f3618_00* func_02041104(int i);
    void func_02041114(int i, const char* name);
    void func_02041170();
};

extern "C" Unk_020f3618* data_020f3618;

#endif
