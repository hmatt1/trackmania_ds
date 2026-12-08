// data_027e0bb4: the players (a vector of Unk_027e0bb4_Elem, whose functions are in overlay 2).
#ifndef UNK_027E0BB4_H
#define UNK_027E0BB4_H

#include <nitro/types.h>

#include <vector>

struct Unk_027e0bb4_4C {
    u8 unk_000[0x28c];
    s32 unk_28C;
    u8 unk_290[4];
    u8 unk_294;
    u8 unk_295;
};

struct Unk_027e0bb4_D4 {
    u8 unk_00[0x16];
    u8 unk_16;
    u8 unk_17[0xb0 - 0x17];
    s32 unk_B0;  // a time the race result screens (src/unk_020bdbf0.cpp) compare
};

struct Unk_027e0bb4_Elem {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int a);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10(s32 a);
    u8 unk_04[4];
    s32 unk_08;
    u8 unk_0C[0x40];
    Unk_027e0bb4_4C* unk_4C;
    s32 unk_50;
    u8 unk_54[4];
    u32 unk_58;
    u8 unk_5C[0x44];
    s32 unk_A0;  // fx32; src/unk_020b1454.cpp shows it times 3.6
    u8 unk_A4[4];
    s32 unk_A8;
    u8 unk_AC;
    u8 unk_AD;
    u8 unk_AE[6];
    void* unk_B4;
    u8 unk_B8[0x1c];
    Unk_027e0bb4_D4* unk_D4;
    u8 unk_D8[0xe];
    u8 unk_E6;
};

// 0x244 bytes; its constructor and destructor are overlay 2's (src/unk_02091efc.cpp creates it).
struct Unk_027e0bb4 {
    std::vector<Unk_027e0bb4_Elem*> unk_00;
    u8 unk_0C[0x1c];
    u32 unk_28;  // how many 0x02120068 counts
    u8 unk_2C[8];
    s32 unk_34;
    u8 unk_38[0x23c - 0x38];
    s32 unk_23C;  // compared with an index by src/unk_020aa35c.cpp
    u8 unk_240[4];

    Unk_027e0bb4();
    ~Unk_027e0bb4();
};

extern "C" {
extern Unk_027e0bb4* data_027e0bb4;

Unk_027e0bb4_Elem* func_ov002_02120074(Unk_027e0bb4* p);
Unk_027e0bb4_Elem* func_ov002_02120068(Unk_027e0bb4* p, u32 i);
}

#endif
