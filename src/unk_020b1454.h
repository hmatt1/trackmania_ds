// The race object's HUD parts (data_ov002_0212e5c0 + 0x2c, 0x04, 0x3c and 0x1ac): src/unk_020b1454.cpp,
// src/unk_020b179c.cpp, src/unk_020b1e1c.cpp and src/unk_020b223c.cpp. No instruction-mode pragmas: the including
// file chooses.
#ifndef UNK_020B1454_H
#define UNK_020B1454_H

#include <nitro/types.h>

#include "unk_0203df5c.h"
#include "unk_0208a960.h"
#include "unk_02070894.h"

struct Unk_0212e5c0;

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct Unk_ov002_0210f04c {
    u8 unk_00[0x54];

    Unk_ov002_0210f04c();
    ~Unk_ov002_0210f04c();
    void func_0210e9ac(s32 v);
    void func_0210eb34(u8 show);
    void func_0210ec5c();
    void func_0210ed60(const Unk_Vec2& pos, int a, int b, int c, int d, int e);
};

// Three digit sprites (race + 0x2c).
struct Unk_020b1770 {
    typedef Unk_02070894::H H;

    u8 unk_00;
    u8 unk_01;
    Unk_0203fb84_T<Unk_02070894> unk_04[3];

    Unk_020b1770();
    ~Unk_020b1770();
    void func_020b1454();
    void func_020b1574(u8 show);
    void func_020b1594();
    void func_020b1598();
    void func_020b1628(int mode);
};

// Five digit sprites (race + 0x04): unk_04 (-1 for none) of unk_08.
struct Unk_020b1de4 {
    typedef Unk_02070894::H H;

    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    s32 unk_08;
    fx32 unk_0C;
    Unk_0203fb84_T<Unk_02070894> unk_10[5];

    Unk_020b1de4();
    ~Unk_020b1de4();
    void func_020b179c(u32 n);
    void func_020b19b8();
    void func_020b1adc();
    void func_020b1aec(u8 show);
    void func_020b1b38();
    void func_020b1bcc(int mode);
};

// Three texts (race + 0x3c); func_020b1e1c shows a text for unk_04 frames.
struct Unk_020b2228 {
    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    u8 unk_08;
    Unk_Ptr<Unk_0208fd8c> unk_0C;
    Unk_Ptr<Unk_0208fd8c> unk_10;
    Unk_Ptr<Unk_0208fd8c> unk_14;

    Unk_020b2228();
    ~Unk_020b2228();
    void func_020b1e1c(const char* text, u8 flag, s32 frames);
    void func_020b1e8c(u8 show);
    void func_020b1eb0();
    void func_020b1efc();
    void func_020b1f00();
    void func_020b1f04(int mode);
};

// The texts "TargetText" and "BestText" and two counters (race + 0x1ac).
struct Unk_020b2548 {
    u8 unk_00;
    u8 unk_01;
    Unk_Ptr<Unk_0208fd8c> unk_04;
    Unk_ov002_0210f04c unk_08;
    Unk_Ptr<Unk_0208fd8c> unk_5C;
    Unk_ov002_0210f04c unk_60;

    Unk_020b2548();
    ~Unk_020b2548();
    void func_020b223c(s32 v);
    void func_020b2258(u8 show);
    void func_020b2290();
    void func_020b2294();
    void func_020b22a8(int mode);
};

// The race object's two layers (unk_6F4, unk_6F8).
extern "C" {
Unk_Ptr<Unk_02090a08> func_020b218c(Unk_0212e5c0* p);
Unk_Ptr<Unk_02090a08> func_020b21ac(Unk_0212e5c0* p);
}

#endif
