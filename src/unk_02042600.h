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

// The tables of the game's progression and shops (src/unk_020bc444.cpp reads them from the scripts
// "config/<name>"): the platform (unk_08) and puzzle (unk_1AC) levels, 15 each (a * 3 + b), the races (unk_44, 90),
// the three lists of blocks (unk_1E8, counts unk_4E8), the tracks (unk_4F4) and skins (unk_5B8) of the shops.
// unk_04 holds flags (0x020bc444 sets one; bits 1, 2 and 3 are tested).
struct Unk_020ffd2c_Platform {
    u8 unk_00;  // its index
    u8 unk_01;  // its difficulty (an index into "practice", "easy", ... "custom"; 7 none)
    u8 unk_02[6];
    s16 unk_08;
};
struct Unk_020ffd2c_Race {
    u8 unk_00;  // its index
    u8 unk_01;  // its difficulty
    u8 unk_02;
    u8 unk_03[3];
    s16 unk_06;
};
struct Unk_020ffd2c_Puzzle {
    u8 unk_00;  // its index
    u8 unk_01;  // its difficulty
    u8 unk_02[3];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s16 unk_14;
};
struct Unk_020ffd2c_Block {
    s16 unk_00;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    char* unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
};
struct Unk_020ffd2c_Track {
    u8 unk_00;
    s16 unk_02;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    char* unk_10;
};
struct Unk_020ffd2c_Skin {
    u8 unk_00;
    s16 unk_02;
    s32 unk_04;
    u8 unk_08;
    u8 unk_09;
    char* unk_0C;
};
struct Unk_020ffd2c {
    u8 unk_00;
    u32 unk_04;
    Unk_020ffd2c_Platform* unk_08[15];
    Unk_020ffd2c_Race* unk_44[90];
    Unk_020ffd2c_Puzzle* unk_1AC[15];
    Unk_020ffd2c_Block* unk_1E8[3][64];
    u32 unk_4E8[3];
    Unk_020ffd2c_Track* unk_4F4[48];
    u32 unk_5B4;
    Unk_020ffd2c_Skin* unk_5B8[49];
    u32 unk_67C;
    Unk_020ffd2c();
};

extern Unk_020f362c* data_020f362c;
extern Unk_020ffd2c* data_020ffd2c;

struct Unk_02042720;
extern Unk_02042720* data_020ffdc8;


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
    void func_020cc4f4(const void* p, u32 n);  // ARM: src/unk_020cb8b8.cpp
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
    void func_020cc728(u32 n, void* p);  // ARM: src/unk_020cb8b8.cpp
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

// The type of the record's unk_04. It is an enumeration: where the ROM copies a record member by member into a local
// (0x020c06c4, src/unk_020bdbf0.cpp) it drops only the copies of bytes 0..3, which an enum at 4 gives and s32 does
// not (docs/2026-12-07_object_020bdbf0_notes.md, 0x020c06c4).
// REVISIT: no enumerator's name is known, so the values stay numbers and assignments from numbers cast.
enum Unk_02093828_04 { Unk_02093828_04_0 };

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
    Unk_02093828_04 unk_04;  // copied to Unk_020ffc58::unk_20 by 0x0204037c and 0x020404ac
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

// The table of 60 records (Unk_02093828) and two save buffers (src/unk_020d0da0.cpp, all ARM code). The records are
// read back from a buffer's bits (unk_1800: the bit position); the buffers go through Unk_02041e40 / Unk_0204228c to
// 0xd00 + slot * 0x1fc of the object behind data_020f362c (0x8500 + slot * 0x1fc: the second copy).
struct Unk_02042720 {
    Unk_02042720() : unk_444(0) {}
    virtual ~Unk_02042720() {}

    // One bit from buf at unk_1800. readBits goes through it: with the bit's expression written in readBits' loop the
    // 1-bit read of 0x020d0ec8 takes other scratch registers.
    u32 readBit(const u8* buf) {
        u32 b = (buf[unk_1800 >> 3] & (1u << (unk_1800 & 7))) >> (unk_1800 & 7);
        unk_1800++;
        return b;
    }

    // n bits from buf at unk_1800, the first one lowest.
    u32 readBits(const u8* buf, u32 n) {
        u32 v = 0;
        for (u32 i = 0; i < n; i++) {
            v |= readBit(buf) << i;
        }
        return v;
    }

    u32 func_020d0da0(const u8* buf);
    void func_020d0ec8(const u8* buf, Unk_02093828* out);
    void func_020d1434(u8* dst, const u8* src);
    void func_020d145c(int a);
    int func_020d147c();
    int func_020d1584();
    void func_020d174c(int a, u32 n, const u8* src);
    u8* func_020d17bc(int a, u16* size, s32* error, u8 second);
    u8* func_020d18e8(int a, u16* size, s32* error);
    void func_020d199c(int a, Unk_02093828* out);
    u8 func_020d19e0(int a);
    s32 func_020d1a30(int a);
    BOOL func_020d1a80();
    u32 func_020d1ab0();
    int func_020d1ad8();
    int func_020d1af4();

    u8 unk_004[0x21c];
    u8 unk_220[0x21c];
    u32 unk_43C;
    u32 unk_440;
    u8 unk_444;
    u32 unk_448;
    u16 unk_44C;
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

// The first save table (src/unk_020af860.cpp): vf5 gives 22; overlay code reads and sets the fields through the
// plain functions there.
struct Unk_020b00a4 : Unk_02042710 {
    Unk_020b00a4();
    virtual ~Unk_020b00a4();
    virtual void vf2();
    virtual void vf3(Unk_0204228c* r);
    virtual void vf4(Unk_02041e40* w);
    virtual u32 vf5();

    u8 unk_06;
    s32 unk_08;  // 3 bits; 7 is kept as -1
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
    s32 unk_14[3];
    u8 unk_20[8];  // unk_26, unk_27 are not saved
    s32 unk_28;    // 2 bits; 3 is kept as 0
    u8 unk_2C;
    char unk_2D[11];     // a text of up to 10 characters
    char unk_38[8][11];  // eight more
    u8 unk_90;
    s32 unk_94;
    s32 unk_98[3];
    s32 unk_A4;
};
// The third save table (src/unk_020cb8b8.cpp). The 15-entry tables are indexed a * 3 + b (a < 5, b < 3), the 90-entry
// ones b * 15 + a * 5 + c; "mode" arguments go through one mapping to 0..4 (src/unk_020cb8b8.cpp).
struct Unk_020cc8b0 : Unk_02042710 {
    Unk_020cc8b0();
    virtual void vf2();
    virtual void vf3(Unk_0204228c* r);
    virtual void vf4(Unk_02041e40* w);
    virtual u32 vf5();
    void func_020cb8f0(u32 kind, u32 n, u32* p3, u32* p4, u8* p5);
    void func_020cb994();
    void func_020cb9ac();
    void func_020cb9c0();
    u32 func_020cb9d4();
    void func_020cba28(u32 i);
    BOOL func_020cba44(u32 kind, u32* p3, u32* p4, u8* p5);
    u32 func_020cbb68();
    BOOL func_020cbc14();
    void func_020cbc9c(int mode);
    void func_020cbcf0(int mode);
    void func_020cbd44(int mode);
    void func_020cbd98(int mode, s32 v);
    BOOL func_020cbdf4(u32 a, u32 b, s32 v);
    s32 func_020cbe50(u32 a, u32 b);
    BOOL func_020cbe6c(int mode, u32 a, u32 b, u8 v);
    u8 func_020cbed0(int mode, u32 a, u32 b);
    BOOL func_020cbf18(u32 a, u32 b, u32 c, s32 v);
    s32 func_020cbf78(u32 a, u32 b, u8 c);
    u8 func_020cbfa8(int mode, u32 a, u32 b, u8 c);
    u32 func_020cc070(u32 a, int mode, u32 b, u32 c, u8 d);
    u32 func_020cc164(u32 a, int mode);
    u32 func_020cc1c0(u32 v);
    u32 func_020cc200(u32 v, u32 kind);
    u32 func_020cc2a4(u32 kind);

    s32 unk_08[5];
    u32 unk_1C[3];
    u32 unk_28[5];
    u32 unk_3C[3];
    u32 unk_48;
    u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C[3][4];
    s32 unk_8C[90];
    u8 unk_1F4[15];
    s32 unk_204[15];
    u8 unk_240[90];
    u8 unk_29A[15];
    u8 unk_2A9[15];
    u16 unk_2B8[90];
    u16 unk_36C[15];
    u16 unk_38A[15];
    u16 unk_3A8[90];
    u8 unk_45C;
    u32 unk_460[3];
    u32 unk_46C;
    u32 unk_470;
};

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
// The fourth save table (src/unk_020b5208.cpp): 60 slots of 10 bits; data_020f361c->unk_04[9]. vf5 gives 410.
struct Unk_020b5344 : Unk_02042710 {
    Unk_020b5344();
    virtual ~Unk_020b5344();
    virtual void vf2();
    virtual void vf3(Unk_0204228c* r);
    virtual void vf4(Unk_02041e40* w);
    virtual u32 vf5();

    u16 unk_06[60];
};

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
