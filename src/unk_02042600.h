// The save tables: Unk_02042600 holds ten objects derived from Unk_02042710 (entries 3i, 3i + 1, 3i + 2 for
// i = 0..2, and 9) and creates the one Unk_02042720 (data_020ffdc8). Its functions write each object's data through
// Unk_02041e40 to the object behind data_020f362c, and read it back through Unk_0204228c. Both put the bits through
// a shift register with the polynomial 0x04c11db7 (unk_04), and a 16-bit word (unk_10 / unk_14) at the start of
// every unk_14 / unk_18 bytes. src/unk_02041c40.cpp and src/unk_02041e40.cpp have the functions.
// Unk_02042710's and Unk_02042720's inline destructors are ARM code in the ROM: their classes are read in ARM mode.
#ifndef UNK_02042600_H
#define UNK_02042600_H

#include <nitro/types.h>
#include <string.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020f362c {
    virtual ~Unk_020f362c();
    virtual u32 vf2();
    virtual u32 vf3(u32 a, void* buf, u32 n);
    virtual int vf4(u32 a, void* buf, u32 n);
    virtual void vf5(u8 v);
};

struct Unk_020ffd2c {
    u32 unk_00;
    u32 unk_04;
    u8 unk_08[0x678];
    Unk_020ffd2c();
};

extern Unk_020f362c* data_020f362c;
extern Unk_020ffd2c* data_020ffd2c;

struct Unk_02042720;
extern Unk_02042720* data_020ffdc8;

extern "C" {
int func_020d147c(Unk_02042720* p);
int func_020d1af4(Unk_02042720* p);
}

// ---- Unk_02041e40, Unk_0204228c ----

struct Unk_02041e40 {
    u8* unk_00;
    u32 unk_04;
    u32 unk_08;  // bits written into unk_00
    u32 unk_0C;  // unk_00's size in bits
    u16 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 unk_20;
    u32 unk_24;
    u32 unk_28;

    Unk_02041e40(u32 c, u32 d) : unk_00(NULL), unk_04(0x04c11db7) { init(0x200, 0x3a44, 0x100, c, d); }
    void init(u32 size, u16 a, u32 b, u32 c, u32 d) {
        delete[] unk_00;
        unk_08 = 0;
        unk_0C = size << 3;
        unk_10 = a;
        unk_14 = b;
        unk_1C = c;
        unk_20 = 0;
        unk_24 = 1;
        unk_28 = 0;
        unk_18 = d;
        unk_00 = new u8[size];
        memset(unk_00, 0, size);
    }
    BOOL func_02041e40();
    void func_02041f34(u32 value, u32 n);
    void func_02041fcc(u8 value, u32 n);
};

struct Unk_0204228c {
    u8* unk_00;
    u32 unk_04;
    u32 unk_08;  // bits read from unk_00
    u32 unk_0C;  // unk_00's size in bits
    u32 unk_10;
    u16 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u8 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;

    Unk_0204228c() : unk_00(NULL), unk_04(0x04c11db7) {}
    void func_0204245c(u32 size, u16 a, u32 b, u32 c, u32 d);
    void func_02042354();
    u32 func_0204228c(u32 n);
};

// ---- Unk_02042720 and the objects of Unk_02042600 (vtables 0x020dd2e0, 0x020dd2f0) ----

#include <nitro/code32.h>

// Its vtable has four empty (pure) slots after the destructors; the classes built on it fill them.
struct Unk_02042710 {
    // From the derived constructors (src/unk_020c59f8.cpp): unk_04 0, unk_05 1.
    Unk_02042710() : unk_04(0), unk_05(1) {}
    virtual ~Unk_02042710() {}
    virtual void vf2() = 0;
    virtual void vf3(Unk_0204228c* r) = 0;
    virtual void vf4(Unk_02041e40* w) = 0;
    virtual u32 vf5() = 0;

    u8 unk_04;
    u8 unk_05;
};

// Its functions are at 0x020935fc..0x02093890 (draft: docs/drafts/unk_020935ac.cpp.txt).
struct Unk_02093828 {
    Unk_02093828();
    void func_02093808(u8 a, u8 b, s32 c, s32 d, s32 e);
    void func_02093718(const Unk_02093828& other);
    BOOL func_020936dc();
    void func_0209368c();
    void func_02093648(s32 v);
    void func_020935fc(u8 v);

    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;  // copied to Unk_020ffc58::unk_20 by 0x0204037c and 0x020404ac
    s32 unk_08;  // copied to Unk_020ffc58::unk_24
    s32 unk_0C;
    s32 unk_10;
    char unk_14[12];
    char unk_20[12];
    u32 unk_2C;  // 0x0209368c: the date (data_020f3630's vf6: year, month, day)
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;  // 0x0209368c: the time (vf7: hour, minute, second)
    u32 unk_3C;
    u32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    u8 unk_50;
    u8 unk_51;
    u8 unk_52;
};

struct Unk_02042720 {
    Unk_02042720() : unk_444(0) {}
    virtual ~Unk_02042720() {}

    u8 unk_004[0x440];
    u8 unk_444;
    u8 unk_445[0xb];
    Unk_02093828 unk_450[60];
    u32 unk_1800;
};

#include <nitro/codereset.h>

#define UNK_02042710_CLASS(name, size)              \
    struct name : Unk_02042710 {                    \
        name();                                     \
        virtual void vf2();                         \
        virtual void vf3(Unk_0204228c* r);          \
        virtual void vf4(Unk_02041e40* w);          \
        virtual u32 vf5();                          \
        u8 unk_08[(size) - 8];                      \
    }

UNK_02042710_CLASS(Unk_020b00a4, 0xa8);
UNK_02042710_CLASS(Unk_020cc8b0, 0x474);

// Three tables of flags (3 x 64, 48 and 49 bytes), saved and loaded one bit each; src/unk_020c59f8.cpp.
struct Unk_020c5cdc : Unk_02042710 {
    Unk_020c5cdc();
    virtual void vf2();
    virtual void vf3(Unk_0204228c* r);
    virtual void vf4(Unk_02041e40* w);
    virtual u32 vf5();
    u8 func_020c5aa0(u32 i, u32 j);
    void func_020c5a88(u32 i, u32 j, u8 v);
    u8 func_020c5a7c(u32 i);
    void func_020c5a68(u32 i, u8 v);
    u8 func_020c5a5c(u32 i);
    void func_020c5a48(u32 i, u8 v);

    u8 unk_06[3][64];
    u8 unk_C6[48];
    u8 unk_F6[49];
};
UNK_02042710_CLASS(Unk_020b5344, 0x80);

struct Unk_02042600_Entry {
    Unk_02042710* unk_00;
    u32 unk_04;  // where its data starts
    u32 unk_08;  // its data's size
    u32 unk_0C;  // the size of unk_00's object
    Unk_02042600_Entry() : unk_00(NULL), unk_04(0), unk_08(0), unk_0C(0) {}
};

struct Unk_02042600 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_02042600_Entry unk_04[10];

    Unk_02042600();
    ~Unk_02042600();
    void func_02042568(int a, int b);
    int func_020420f8();
    int func_02041d50();
    BOOL func_02041cf0();
    BOOL func_02041cc8();
    BOOL func_02041c78();
    BOOL func_02041c40();
};

extern "C" Unk_02042600* data_020f361c;

#endif
