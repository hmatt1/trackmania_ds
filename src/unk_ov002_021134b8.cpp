// Overlay 2, 0x021134b8..0x02116a2c (.text), 0x0212d420..0x0212d4bc (.data), 0x0212e598..0x0212e5bc (.bss), __sinit
// 0x0212c3d8 (.init, .ctor 0x0212c728): one translation unit, all ARM code.
//
// Unk_ov002_0212e598 (data_ov002_0212e598, 0x24c4 bytes): the race. It holds the track's pieces (unk_60, unk_5C of
// them, Unk_0210a098), a 20 x 20 x 20 grid of their indices (unk_25C, [y][x][z], 0xff for none), the start piece
// (unk_219C), the pieces near the camera (unk_23A0) and the nine closest pieces it shows in detail (unk_2444, their
// distances in unk_2468). func_ov002_02116030 loads the track, func_ov002_02113ed8 fills the grid, func_ov002_02113844
// and func_ov002_02113d18 make its checkpoints ("cp%d") and finish lines ("finish") as triggers.
//
// The two trigger classes (Unk_ov002_0212d420, the finish, and Unk_ov002_0212d458, a checkpoint) are gaTrigger's
// (src/unk_020a6b5c.cpp) twins with another part at 0xf4; their slots are the template-like copies at the end of the
// object (0x0211655c..0x02116a2c). Their pools are shared with the trigger list (src/unk_ov002_0210f770.cpp).
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
//
// Linked (2026-12-14). 51 of the 53 functions and the __sinit are C that matches; func_ov002_02113ed8 and
// func_ov002_02115c74 are stand-ins: C functions whose body is the ROM's instructions in an asm block
// (src/asm/unk_ov002_021134b8/, made by windows/asm_func.py --ov 2 without the prologue and epilogue). Their C drafts
// are under NONMATCHING, 23 rows off (the per-piece clear of seen[]) and 7 (bac and pl swap r6/r7):
// `python windows/match.py --ov 2 compile src/unk_ov002_021134b8.cpp build/match/nm -DNONMATCHING`.
#include <nitro.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020065f0.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_020578d4.h"
#include "unk_020a6154.h"
#include "unk_020a6a88.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// What a piece's unk_94 points to: its place (a matrix, the position in its last row).
struct Unk_ov002_0212e598_Node {
    u8 unk_00[0x20];
    MtxFx43 unk_20;
};

// What Unk_0209d25c_e598Elem::func_0209d150 gives (src/unk_020986dc.cpp's Unk_0209d25c_94); only what is used here.
struct Unk_ov002_0212e598_94 : virtual Unk_020065f0 {
    u8 unk_04[4];
    u8 unk_08;
    u8 unk_09[0x86 - 0x09];
    u8 unk_86_0 : 1;
    u8 unk_86_1 : 1;
    u8 unk_86_2 : 1;
    u8 unk_86_3 : 1;
    u8 unk_86_4 : 1;
    u8 unk_86_5 : 1;
};

// A piece of the track (0xc0 bytes; overlay 2's 0x0210a098 makes it); only what is used here.
struct Unk_0210a098 {
    s32 unk_00;  // its kind (0x39, 0x2d, 0x81 tested)
    u32 unk_04;
    u8 unk_08[0x1c];
    u8 unk_24;   // its index in func_ov002_021134b8's array
    u8 unk_25;   // its checkpoint number
    u8 unk_26[2];
    VecFx32 unk_28;
    VecFx32 unk_34;  // its place on the grid (whole numbers)
    u8 unk_40[0xc];
    VecFx32 unk_4C;
    fx32 unk_58;
    u8 unk_5C;
    u8 unk_5D[0x94 - 0x5d];
    Unk_ov002_0212e598_Node* unk_94;
    u8 unk_98[4];
    u8 unk_9C;   // its turn (0..3)
    u8 unk_9D;
    u8 unk_9E[0xb0 - 0x9e];
    s32 unk_B0;  // set: it stands on pillars
    u8 unk_B4[0xc0 - 0xb4];

    ~Unk_0210a098();
};

// The main module's class with the counted getter of a piece's unk_94 (src/unk_020986dc.cpp).
// REVISIT: the pieces are read through a cast to it.
struct Unk_0209d25c_e598Elem {
    Unk_0203fb84_T<Unk_ov002_0212e598_94> func_0209d150();
};

static inline Unk_0209d25c_e598Elem* Unk_ov002_0212e598_elem(Unk_0210a098* e) {
    return (Unk_0209d25c_e598Elem*)e;
}

// What overlay 2's 0x02126ee4 gives for a kind.
struct Unk_ov002_0212e598_Entry {
    u8 unk_00;
    u8 unk_01[7];
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A[0x3c - 0x0a];
    fx32 unk_3C;
    fx32 unk_40;
    fx32 unk_44;
    fx32 unk_48;
};

// What overlay 2's 0x02126f2c gives for an id: the piece's size (unk_08 x unk_09 x unk_0A cells).
struct Unk_ov002_0212e598_Info {
    u8 unk_00[8];
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
};

struct Unk_ov002_0212e678 {
    Unk_ov002_0212e598_Entry* func_ov002_02126ee4(s32 id);
    Unk_ov002_0212e598_Info* func_ov002_02126f2c(s32 id);
};

// The object at unk_58 (src/unk_02006588.h's Unk_02006588); only what is used here.
struct Unk_ov002_0212e598_58 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(BOOL a);
    virtual void vf9(s32 a);
    virtual void vf10(s32 a, u8 b);
    virtual BOOL vf11();
    u8 unk_04[0x40 - 0x04];
    u32 unk_40;
};

// One of data_027e0bac's items (overlay 2's 0x0211dc34 gives them).
struct Unk_ov002_0212e598_Item {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual MtxFx43* vf8();
    virtual fx32 vf9();
};

struct Unk_ov002_0212e598_Bac {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C;
};

struct Unk_ov002_0212e598_Bb8 {
    u8 unk_00[0xe8];
    VecFx32 unk_E8;
};

struct Unk_ov002_0212e598_Player {
    u8 unk_00[0x94];
    VecFx32 unk_94;
};

struct Unk_ov002_0212e598_Players {
    Unk_ov002_0212e598_Player** unk_00;  // a std::vector's start
    u8 unk_04[0x34 - 0x04];
    s32 unk_34;  // the index of the player on this console
};

struct Unk_ov002_0212e598_3634_1C {
    u8 unk_00[0xe5];
    u8 unk_E5;
};

struct Unk_ov002_0212e598_3634 {
    u8 unk_00[0x1c];
    Unk_ov002_0212e598_3634_1C* unk_1C;
};

// The received track (data_020f3618); only what is used here.
struct Unk_ov002_0212e598_3618 {
    u8 unk_000[0xb7];
    u8 unk_0B7;
    u8 unk_0B8[0xd8 - 0xb8];
    u8 unk_0D8[0x8d8 - 0xd8];
    s32 unk_8D8;
};

struct Unk_ov002_0212e598_04a0 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual s32 vf13();
};

struct Unk_020ffc60 {
    u8 unk_00[0x10];
    s32 unk_10;
    void func_0209d5dc();
};

struct Unk_027e0ba8 {
    void func_020aa35c();
};

struct Unk_020b86ec {
    u8 unk_00[0x30];
    void func_020b7f84(s32 v);
};

// The HUD (src/unk_ov002_0212e5c0.h's Unk_0212e5c0); unk_264 is an Unk_020b86ec.
struct Unk_ov002_0212e598_Hud {
    u8 unk_000[0x264];
    Unk_020b86ec unk_264;
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

struct Unk_ov002_0212e518;

// The part of a checkpoint (src/unk_020aac48.cpp).
struct Unk_020aac9c {
    s32 unk_00;
    u8 unk_04;

    Unk_020aac9c(Unk_020a6154* base, const char* name, const MtxFx43* m);
    void func_020aac48(const MtxFx43* m);
    void func_020aac4c(const VecFx32* v);
    void func_020aac50(const MtxFx43* m);
    void func_020aac5c();
    void func_020aac60(int i);
    void func_020aac64(int i);
    void func_020aac68(int i);
};

// The part of a finish line; its functions are overlay 2's 0x0212679c..0x021267d0 (src/unk_ov002_0212437c.cpp,
// C linkage there).
struct Unk_ov002_021267d0 {
    u32 unk_00;
};

struct Unk_ov002_0212e598;

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_0212e678* data_ov002_0212e678;
extern Unk_ov002_0212e518* data_ov002_0212e518;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_ov002_0212e598_Hud* data_ov002_0212e5c0;
extern void* data_ov002_0212e778;
extern u8 data_ov002_0212e244;
extern Unk_ov002_0212e598_Bac* data_027e0bac;
extern Unk_ov002_0212e598_Bb8* data_027e0bb8;
extern Unk_ov002_0212e598_Players* data_027e0bb4;
extern Unk_027e0ba8* data_027e0ba8;
extern Unk_ov002_0212e598_04a0* data_027e04a0;
extern Unk_020ffc60* data_020ffc60;
extern Unk_ov002_0212e598_3634* data_020f3634;
extern Unk_ov002_0212e598_3618* data_020f3618;

const char* func_02094bb4(Unk_020ffc58* p);
const char* func_02094c00(Unk_020ffc58* p);

void func_ov002_021267d0(Unk_ov002_021267d0* p, Unk_020a6154* base, const char* name, const MtxFx43* m);
void func_ov002_021267b4(Unk_ov002_021267d0* p, int i);
void func_ov002_021267b0(Unk_ov002_021267d0* p, int i);
void func_ov002_021267ac(Unk_ov002_021267d0* p, int i);
void func_ov002_021267a8(Unk_ov002_021267d0* p);
void func_ov002_021267a4(Unk_ov002_021267d0* p, const MtxFx43* m);
void func_ov002_021267a0(Unk_ov002_021267d0* p, const VecFx32* v);
void func_ov002_0212679c(Unk_ov002_021267d0* p, const MtxFx43* m);

void func_ov002_02110230(Unk_ov002_0212e518* p, Unk_020a6154* t);
void func_ov002_0210fc08(Unk_ov002_0212e518* p);
BOOL func_ov002_02106a20(Unk_0210a098* e);
BOOL func_ov002_02106bc0(Unk_0210a098* e);
BOOL func_ov002_02106c34(Unk_0210a098* e);
BOOL func_ov002_02106c90(Unk_0210a098* e);
void func_ov002_02106cec(Unk_0210a098* e, s32* x, s32* y, s32* z);
void func_ov002_02107bb4(Unk_0210a098* e, VecFx32* v, BOOL a);
void func_ov002_02108330(Unk_0210a098* e, int a);
void func_ov002_02108380(Unk_0210a098* e, int a, u8 b);
void func_ov002_02108438(Unk_0210a098* e, int a);
void func_ov002_02108b6c(Unk_0210a098* e, int a);
u8* func_ov002_021284e0(u8 turn, Unk_ov002_0212e598_Info* info);
void func_ov002_0212a9d8(void* p, Unk_02093828* rec, const char* name, std::vector<u32>* v);
void func_ov002_021297f0(void* p, Unk_02093828* rec, void* data, u16 size, std::vector<u32>* out);
void func_ov002_02120d64(Unk_ov002_0212e598_Bb8* p, Unk_ov002_0212e598_94* q);
void func_ov002_02121ee4(Unk_ov002_0212e598_Bb8* p);
void func_ov002_021200f8(Unk_ov002_0212e598_Players* p);
Unk_ov002_0212e598_Item* func_ov002_0211dc34(Unk_ov002_0212e598_Bac* p, s32 i);
s32 func_ov002_0211d9b8(Unk_ov002_0212e598_Bac* p);
void func_ov002_0211d9c8(Unk_ov002_0212e598_Bac* p, s32 a);
void func_ov002_0211dc4c(Unk_ov002_0212e598_Bac* p, s32 a, s32 b);
void func_ov002_0211dcf8(Unk_ov002_0212e598_Bac* p, void* t, VecFx32* v, s32 a);
void* func_ov002_021108fc(Unk_ov002_0212e598_Player* p);
void func_ov002_02118028(Unk_ov002_02119484* p);
void func_ov002_0211b8d8(Unk_ov002_0212e598_Hud* p);
void func_ov002_0211d328(Unk_ov002_0212e598_Hud* p, u8 a);
void func_ov002_0211d3ac(Unk_ov002_0212e598_Hud* p, BOOL a);
}

// ---- the triggers ----

// REVISIT: as in src/unk_ov002_0210f770.cpp (the same names, which the link needs): the two pools of triggers,
// class templates' static members; whose classes they are is not known. Defined in the reverse of that file's order:
// this object's __sinit makes the 10-block pool first.
template <int N>
struct Unk_ov002_0212e528_T {
    static Unk_020fbef4 s_pool;
};

template <int N>
Unk_020fbef4 Unk_ov002_0212e528_T<N>::s_pool(15, "gaTrigger");

template <int N>
struct Unk_ov002_0212e560_T {
    static Unk_020fbef4 s_pool;
};

template <int N>
Unk_020fbef4 Unk_ov002_0212e560_T<N>::s_pool(10, "gaTrigger");

// REVISIT: the two trigger classes are written as class templates (with a dummy parameter), as the plane and box
// triggers of src/unk_ov002_0211e7ac.cpp: their functions come after all of this file's own with std::string's
// destructor inlined in each D0, which is how class templates' members come out. The byte vf10/vf11 read and write is
// each one's static member.

// A checkpoint (vtable 0x0212d458, 0xfc bytes).
template <int N>
struct Unk_ov002_0212d458_T : Unk_020a6154 {
    Unk_020a6a88 unk_80;
    Unk_020aac9c unk_F4;

    Unk_ov002_0212d458_T(const char* name, const MtxFx43* m) : Unk_020a6154(name, m), unk_80(m), unk_F4(this, name, m) {}
    virtual ~Unk_ov002_0212d458_T() {}
    virtual void vf2(const VecFx32* v) {
        Unk_020a6154::vf2(v);
        unk_80.func_020a68b4(v);
        unk_F4.func_020aac4c(v);
    }
    virtual void vf3(const MtxFx43* m) {
        Unk_020a6154::vf3(m);
        unk_F4.func_020aac48(m);
    }
    virtual void vf4(fx32 s) { unk_80.func_020a68d0(); }
    virtual void vf5(int i, const VecFx32* v) {
        unk_80.func_020a6a18(i, v);
        unk_78 &= ~(1 << i);
    }
    virtual void vf6(int i, const VecFx32* v) {
        if (unk_7E_0) {
            s32 bit = 1 << i;
            u8 b = 0;
            if (unk_80.func_020a68d4(v, i, &b)) {
                if (!(unk_78 & bit)) {
                    unk_F4.func_020aac68(i);
                    unk_78 |= bit;
                } else {
                    unk_F4.func_020aac64(i);
                }
            } else if (unk_78 & bit) {
                unk_78 &= ~bit;
                unk_F4.func_020aac60(i);
            }
        } else {
            unk_78 = 0;
        }
    }
    virtual void vf8() {
        Unk_020a6154::vf8();
        unk_80.func_020a674c(&unk_40);
        unk_F4.func_020aac50(&unk_40);
        unk_78 = 0;
    }
    virtual void vf7() { unk_F4.func_020aac5c(); }
    virtual void vf9(const MtxFx43* m) { unk_80.vf0(m); }
    virtual u8 vf10() { return s_unk; }
    virtual void vf11(u8 v);

    static void* operator new(size_t size) {
        return func_0207a784(&Unk_ov002_0212e528_T<0>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        func_0207a6e4(&Unk_ov002_0212e528_T<0>::s_pool, p, size, size);
    }

    static u8 s_unk;
};

template <int N>
u8 Unk_ov002_0212d458_T<N>::s_unk;

typedef Unk_ov002_0212d458_T<0> Unk_ov002_0212d458;

// A finish line (vtable 0x0212d420, 0xf8 bytes).
template <int N>
struct Unk_ov002_0212d420_T : Unk_020a6154 {
    Unk_020a6a88 unk_80;
    Unk_ov002_021267d0 unk_F4;

    Unk_ov002_0212d420_T(const char* name, const MtxFx43* m) : Unk_020a6154(name, m), unk_80(m) {
        func_ov002_021267d0(&unk_F4, this, name, m);
    }
    virtual ~Unk_ov002_0212d420_T() {}
    virtual void vf2(const VecFx32* v) {
        Unk_020a6154::vf2(v);
        unk_80.func_020a68b4(v);
        func_ov002_021267a0(&unk_F4, v);
    }
    virtual void vf3(const MtxFx43* m) {
        Unk_020a6154::vf3(m);
        func_ov002_0212679c(&unk_F4, m);
    }
    virtual void vf4(fx32 s) { unk_80.func_020a68d0(); }
    virtual void vf5(int i, const VecFx32* v) {
        unk_80.func_020a6a18(i, v);
        unk_78 &= ~(1 << i);
    }
    virtual void vf6(int i, const VecFx32* v) {
        if (unk_7E_0) {
            s32 bit = 1 << i;
            u8 b = 0;
            if (unk_80.func_020a68d4(v, i, &b)) {
                if (!(unk_78 & bit)) {
                    func_ov002_021267b4(&unk_F4, i);
                    unk_78 |= bit;
                } else {
                    func_ov002_021267b0(&unk_F4, i);
                }
            } else if (unk_78 & bit) {
                unk_78 &= ~bit;
                func_ov002_021267ac(&unk_F4, i);
            }
        } else {
            unk_78 = 0;
        }
    }
    virtual void vf8() {
        Unk_020a6154::vf8();
        unk_80.func_020a674c(&unk_40);
        func_ov002_021267a4(&unk_F4, &unk_40);
        unk_78 = 0;
    }
    virtual void vf7() { func_ov002_021267a8(&unk_F4); }
    virtual void vf9(const MtxFx43* m) { unk_80.vf0(m); }
    virtual u8 vf10() { return s_unk; }
    virtual void vf11(u8 v) { s_unk = v; }

    static void* operator new(size_t size) {
        return func_0207a784(&Unk_ov002_0212e560_T<0>::s_pool, size, size);
    }
    static void operator delete(void* p, size_t size) {
        func_0207a6e4(&Unk_ov002_0212e560_T<0>::s_pool, p, size, size);
    }

    static u8 s_unk;
};

template <int N>
u8 Unk_ov002_0212d420_T<N>::s_unk;

typedef Unk_ov002_0212d420_T<0> Unk_ov002_0212d420;

// ---- the race ----

struct Unk_ov002_0212e598 {
    fx32 unk_0000;                       // how far pieces show in detail (squared, 0x1000..0x9000)
    Unk_02093828 unk_0004;               // the track's record
    Unk_ov002_0212e598_58* unk_0058;
    u32 unk_005C;                        // the number of pieces
    Unk_0210a098* unk_0060[127];         // the pieces
    u8 unk_025C[20][20][20];             // the grid: the pieces' indices, [y][x][z]
    Unk_0210a098* unk_219C;              // the start
    Unk_0210a098* unk_21A0;              // the piece the car is on
    u8 unk_21A4[0x23a0 - 0x21a4];
    Unk_0210a098* unk_23A0[5];           // the pieces near the car
    u8 unk_23B4[127];
    s32 unk_2434;                        // how many pieces show in detail at most
    VecFx32 unk_2438;                    // where func_ov002_021149b8 last looked from
    Unk_0210a098* unk_2444[9];           // the pieces shown in detail
    u32 unk_2468[9];                     // their distances
    u8 unk_248C;
    u8 unk_248D;
    s32 unk_2490;                        // an error from loading the track
    u32 unk_2494;                        // the next piece func_ov002_021149b8 looks at
    u8 unk_2498;                         // the number of checkpoints
    s32 unk_249C;                        // the last checkpoint passed
    u8 unk_24A0;
    s32 unk_24A4;
    u8 unk_24A8;
    u8 unk_24A9;
    s32 unk_24AC;
    s32 unk_24B0;
    s32 unk_24B4;                        // the player followed (< 0: this console's)
    s32 unk_24B8;
    s32 unk_24BC;
    s32 unk_24C0;

    Unk_ov002_0212e598();
    ~Unk_ov002_0212e598();
};

Unk_ov002_0212e598* data_ov002_0212e598;

// REVISIT: unused (the link drops it); it only steers the size sort's heapsort to the ROM's .bss order: the destructor
// chain entry of the pool the __sinit makes first (0x0212e59c) before the other's (0x0212e5a8)
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "The .bss order is the size sort's heapsort").
static u32 Unk_ov002_0212e598_unused[4];

extern "C" {
s32 func_ov002_021134b8(Unk_ov002_0212e598* p, Unk_0210a098* e, u8* out);
void func_ov002_02113654(Unk_ov002_0212e598* p, Unk_0210a098* e);
void func_ov002_02113844(Unk_ov002_0212e598* p);
void func_ov002_02113d18(Unk_ov002_0212e598* p);
s32 func_ov002_02113d88(Unk_ov002_0212e598* p);
s32 func_ov002_02113de8(Unk_ov002_0212e598* p);
Unk_0210a098* func_ov002_02113e48(Unk_ov002_0212e598* p);
void func_ov002_02113ed8(Unk_ov002_0212e598* p);
void func_ov002_02114368(Unk_ov002_0212e598* p, Unk_0210a098** list, BOOL fill);
void func_ov002_021144d8(Unk_ov002_0212e598* p, BOOL a);
void func_ov002_02114624(Unk_ov002_0212e598* p);
void func_ov002_021147f8(Unk_ov002_0212e598* p, Unk_0210a098* e, u32 d);
void func_ov002_021149b8(Unk_ov002_0212e598* p, VecFx32* pos, BOOL reset);
Unk_0210a098* func_ov002_02114f44(Unk_ov002_0212e598* p, VecFx32* pos);
s32 func_ov002_021150ac(Unk_ov002_0212e598* p, Unk_0210a098* e);
void func_ov002_021150e4(Unk_ov002_0212e598* p, VecFx32* pos, VecFx32* dir);
Unk_0210a098* func_ov002_02115730(Unk_ov002_0212e598* p, s32 i, s32* c0, s32* c1);
BOOL func_ov002_0211584c(Unk_ov002_0212e598* p, VecFx32* pos);
BOOL func_ov002_021159f8(Unk_ov002_0212e598* p, s32* c, Unk_0210a098* e);
void func_ov002_02115b14(Unk_ov002_0212e598* p, s32 a);
void func_ov002_02115b54(Unk_ov002_0212e598* p, s32 a);
void func_ov002_02115bac(Unk_ov002_0212e598* p);
void func_ov002_02115bec(Unk_ov002_0212e598* p, s32 a);
s32 func_ov002_02115bf8(Unk_ov002_0212e598* p);
void func_ov002_02115c18(Unk_ov002_0212e598* p);
void func_ov002_02115c74(Unk_ov002_0212e598* p);
BOOL func_ov002_02116030(Unk_ov002_0212e598* p);
#ifndef NONMATCHING
// What the asm stand-ins call by their symbol names.
void _ZN18Unk_ov002_0212e67819func_ov002_02126ee4El();
void _ZN21Unk_0209d25c_e598Elem13func_0209d150Ev();
void _ZN18Unk_ov002_0212e67819func_ov002_02126f2cEl();
void _ZN18Unk_ov002_02119484C1Ev();
void _Znwm();
void _ZN12Unk_027e0ba813func_020aa35cEv();
void _ZN12Unk_020f35e013func_0203e140Ev();
void _ZN12Unk_020b86ec13func_020b7f84El();
#endif
}

// ---- inline helpers ----

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// How many pieces show in detail at most: 4 in one mode, else 7.
static inline s32 Unk_ov002_0212e598_maxDetail() {
    Unk_020ffc58* g = data_020ffc58;
    s32 n = 7;
    if (g->unk_20 == 1 && g->unk_28 == 0 && g->unk_2C == 3) {
        n = 4;
    }
    return n;
}

// fx32 to a whole number, rounding to the nearest (as src/unk_020986dc.cpp's func_02098820_round).
static inline s32 Unk_ov002_0212e598_round(fx32 v) {
    fx32 sign = v < 0 ? -0xfff : (v > 0 ? 0x1000 : 0);
    switch (sign) {
    case 0:
        v = 0;
        break;
    case 0x1000:
        v = (v + 0x800) >> 12;
        break;
    case -0xfff:
        v = ((v - 0x7ff) >> 12) + 1;
        break;
    }
    return v;
}

static inline int Unk_ov002_0212e598_radToIdx(fx32 rad) {
    s32 r = FX_ModS32(rad, 0x6488);
    return r * 0xffff / 0x6488;
}

static inline fx32 Unk_ov002_0212e598_mul(fx32 a, fx32 b) {
    return (fx32)(((fx64)a * b + 0x800) >> 12);
}

static inline Unk_0210a098* Unk_ov002_0212e598_start(Unk_ov002_0212e598* p) {
    if (p->unk_219C == 0) {
        for (u32 i = 0; i < p->unk_005C; i++) {
            if (func_ov002_02106c90(p->unk_0060[i]) || func_ov002_02106bc0(p->unk_0060[i])) {
                p->unk_219C = p->unk_0060[i];
                return p->unk_219C;
            }
        }
        return 0;
    }
    return p->unk_219C;
}

// REVISIT: the goto gives the ROM's shape (the index kept in its register, 0 when not found).
static inline s32 Unk_ov002_0212e598_indexOf(Unk_ov002_0212e598* p, Unk_0210a098* e) {
    u32 i;
    for (i = 0; i < p->unk_005C; i++) {
        if (p->unk_0060[i] == e) {
            goto found;
        }
    }
    i = 0;
found:
    return i;
}

static inline s32 Unk_ov002_0212e598_player(Unk_ov002_0212e598* p) {
    s32 i = p->unk_24B4;
    if (i < 0) {
        i = data_027e0bb4->unk_34;
    }
    return i;
}

static inline void Unk_ov002_0212e598_clearNear(Unk_ov002_0212e598* p) {
    for (u8 i = 0; i < 5; i++) {
        if (p->unk_23A0[i] != 0) {
            func_ov002_02108b6c(p->unk_23A0[i], 0);
            p->unk_23A0[i] = 0;
        }
    }
}

// The current profile record's unk_14[i] (as src/unk_020986dc.cpp's Unk_0209d25c_recValue).
static inline s32 Unk_ov002_0212e598_recValue(s32 i) {
    return *(i + (s32*)((u8*)data_020f361c->unk_04[data_020f361c->unk_02 * 3].unk_00 + 0x14));
}

// REVISIT: a vector with a copying constructor (as src/unk_020986dc.cpp's Unk_0209d25c_Vec).
struct Unk_ov002_0212e598_Vec : VecFx32 {
    Unk_ov002_0212e598_Vec(const VecFx32& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};

// REVISIT: only for the ROM's code in func_ov002_02113ed8, the grid cell [y][x][z] written as byte arithmetic: through
// the inline the compiler neither hoists the grid's z part out of the x loop nor reassociates the pillars' y (direct
// indexing does both); with p->unk_025C[y][x][z] in it the grid's +0x25c goes into the row pointer, the ROM adds it at
// each access (as here, with the 0x25c next to z).
static inline u8& Unk_ov002_0212e598_cell(Unk_ov002_0212e598* p, s32 x, s32 y, s32 z) {
    return ((u8*)p + y * 400 + x * 20)[z + 0x25c];
}

// ---- the unit ----

// The functions come out in the reverse of their order here. The two stand-ins (func_ov002_02113ed8 and
// func_ov002_02115c74) are C functions whose body is one asm block, not `asm` functions: an `asm` function is
// written at once and needs a `#pragma defer_codegen off` flush before it, and that flush writes
// func_ov002_02113844 (which sets the finish's s_unk) early, putting the two s_unk statics before the
// destructor-chain records in .bss. A deferred C function keeps the file's data in one batch, as in the ROM.

Unk_ov002_0212e598::Unk_ov002_0212e598()
    : unk_0058(0), unk_005C(0), unk_219C(0), unk_248C(0), unk_248D(0), unk_2494(0), unk_2498(0), unk_24A0(1),
      unk_24A4(0), unk_24A8(0), unk_24A9(0), unk_24AC(1), unk_24B0(0), unk_24B4(-1) {
    Unk_020ffc58* g = data_020ffc58;
    memset(unk_0060, 0, sizeof(unk_0060));
    unk_0000 = 0x2000;
    unk_2490 = 0;
    s32 n = 7;
    if (g->unk_20 == 1 && g->unk_28 == 0 && g->unk_2C == 3) {
        n = 4;
    }
    unk_2434 = n;
    memset(unk_2444, 0, sizeof(unk_2444));
    memset(unk_2468, 0, sizeof(unk_2468));
    for (s32 i = 0; i < 5; i++) {
        unk_23A0[i] = 0;
    }
    Unk_ov002_0212e598_Bac* bac = data_027e0bac;
    // REVISIT: the loop is a stand-in for whatever control flow put the index's load after the record's (as
    // src/unk_020986dc.cpp's constructor; compiler notes, "Argument before the object"): without it g->unk_20 is
    // loaded first, into r3 instead of g's r4.
    s32 idx = 0;
    for (int k = 0; k < 1; k++) {
        idx = g->unk_20;
    }
    s32 v = Unk_ov002_0212e598_recValue(idx);
    if (v == 0) {
        func_ov002_0211d9c8(bac, 1);
    } else if (v == 1) {
        func_ov002_0211d9c8(bac, 3);
    } else {
        func_ov002_0211d9c8(bac, 2);
    }
    unk_24B8 = 0x400;
    unk_24BC = 0x800;
    unk_24C0 = 0x100;
    memset(unk_025C, 0xff, sizeof(unk_025C));
    memset(unk_23B4, 0, sizeof(unk_23B4));
}

// Loads the track: from a file (the mode's "%s/%s/%d" or "pla/%s/%d"), or a saved or received one in the editor's
// mode 6. The pieces of kind 0x39 come first in mode 2. FALSE when the save could not be read (unk_2490 the error).
BOOL func_ov002_02116030(Unk_ov002_0212e598* p) {
    Unk_020ffc58* g = data_020ffc58;
    if (g->unk_10 != 6 && g->unk_10 != 7) {
    data_ov002_0212e244 = 0;
    std::vector<u32> list;
    if (g->unk_28 != 6) {
        char name[64];
        if (g->unk_10 != 8) {
            snprintf(name, 64, "%s/%s/%d", func_02094c00(g), func_02094bb4(g), g->unk_2C);
        } else {
            snprintf(name, 64, "pla/%s/%d", func_02094bb4(g), g->unk_2C);
        }
        func_ov002_0212a9d8(data_ov002_0212e778, &p->unk_0004, name, &list);
    } else {
        u16 size = 0;
        void* data;
        Unk_ov002_0212e598_3618* r = data_020f3618;
        if (r->unk_0B7 != 0) {
            size = r->unk_8D8;
            data = r->unk_0D8;
        } else {
            Unk_02042720* save = data_020ffdc8;
            s32 error;
            data = save->func_020d18e8(g->unk_2C, &size, &error);
            if (error != 0) {
                p->unk_2490 = error;
                return FALSE;
            }
            save->func_020d199c(g->unk_2C, &p->unk_0004);
        }
        func_ov002_021297f0(data_ov002_0212e778, &p->unk_0004, data, size, &list);
    }
    // REVISIT: the record's first byte read once (the ROM compares the loaded byte, not unk_24AC).
    u8 kind = p->unk_0004.unk_00;
    p->unk_24AC = kind;
    p->unk_24A9 = kind != 1;
    p->unk_005C = list.size();
    u32 n = 0;
    BOOL mode2 = data_020ffc58->unk_20 == 2;
    if (mode2) {
        for (u32 i = 0; i < p->unk_005C; i++) {
            Unk_0210a098* e = (Unk_0210a098*)list[i];
            if (e->unk_00 == 0x39) {
                p->unk_0060[n++] = e;
            }
        }
    }
    for (u32 i = 0; i < p->unk_005C; i++) {
        if (!mode2 || ((Unk_0210a098*)list[i])->unk_00 != 0x39) {
            p->unk_0060[n++] = (Unk_0210a098*)list[i];
        }
    }
    func_ov002_02113ed8(p);
    if (Unk_ov002_0212e598_start(p) != 0 && data_027e0bb8 != 0) {
        func_ov002_02120d64(data_027e0bb8, Unk_ov002_0212e598_elem(p->unk_219C)->func_0209d150().ptr);
    }
    }
    return TRUE;
}

Unk_ov002_0212e598::~Unk_ov002_0212e598() {
    Unk_020ffc58* g = data_020ffc58;
    if (g->unk_10 != 7 && g->unk_10 != 6 && unk_005C != 0) {
        for (u32 i = 0; i < unk_005C; i++) {
            delete unk_0060[i];
            unk_0060[i] = 0;
        }
    }
    unk_005C = 0;
    memset(unk_0060, 0, sizeof(unk_0060));
}

// Restarts the race at the start.
// REVISIT: asm stand-in (src/asm/unk_ov002_021134b8/func_ov002_02115c74.inc, the ROM's instructions in an asm block). The C draft is
// 7 rows off as C: `bac` and `pl` swap r6/r7 (over 400 variants, all declaration orders, helpers); see the notes in the draft. Compile with -DNONMATCHING to test C changes.
#ifdef NONMATCHING
void func_ov002_02115c74(Unk_ov002_0212e598* p) {
    Unk_020f35e0* se = data_020f35e0;
    se->func_0203e140();
    se->unk_28 = 0;
    Unk_ov002_0212e598_Players* players = data_027e0bb4;
    func_ov002_021200f8(players);
    func_ov002_0211b8d8(data_ov002_0212e5c0);
    p->unk_24B0 = 0;
    data_ov002_0212e5c0->unk_264.func_020b7f84(p->unk_24B0);
    // REVISIT: declaration order only for registers; still 7 rows off (bac and pl swap r6/r7; with bac declared first
    // p moves to r6 instead). Also tried without effect (2026-12-14, ~400 variants): every order of the locals declared
    // at the top (with an idx local), inline helpers for the two calls (with and without copies of their parameters),
    // a member getter on the players and on the race, a std::vector for the players, a local copy of p, statement
    // splits of the calls' arguments, and the one-pass loop stand-in around bac, pl or the index; pl always comes out
    // in the highest register.
    Unk_ov002_0212e598_Player* pl;
    Unk_ov002_0212e598_Bac* bac = data_027e0bac;
    pl = players->unk_00[Unk_ov002_0212e598_player(p)];
    func_ov002_0211dc4c(bac, func_ov002_0211d9b8(bac), 1);
    func_ov002_0211dcf8(bac, func_ov002_021108fc(pl), &pl->unk_94, 0);
    data_027e0ba8->func_020aa35c();
    func_ov002_02121ee4(data_027e0bb8);
    func_ov002_021200f8(players);
    data_027e0ba8->func_020aa35c();
    func_ov002_0210fc08(data_ov002_0212e518);
    func_ov002_02118028(Unk_ov002_02119484_getInstance());
    for (s32 i = 0; i < 5; i++) {
        p->unk_23A0[i] = 0;
    }
    if (p->unk_219C != 0) {
        p->unk_219C = 0;
    }
    p->unk_21A0 = 0;
    if (Unk_ov002_0212e598_start(p) == 0) {
        return;
    }
    func_ov002_02120d64(data_027e0bb8, Unk_ov002_0212e598_elem(p->unk_219C)->func_0209d150().ptr);
    func_ov002_02115730(p, Unk_ov002_0212e598_indexOf(p, p->unk_219C), 0, 0);
    p->unk_2434 = Unk_ov002_0212e598_maxDetail();
    p->unk_0000 = 0x2000;
    if (p->unk_248D == 0) {
        func_ov002_021149b8(p, &p->unk_219C->unk_28, TRUE);
    }
}
#else
void func_ov002_02115c74(Unk_ov002_0212e598* p) {
    asm {
#include "asm/unk_ov002_021134b8/func_ov002_02115c74.inc"
    }
}
#endif


void func_ov002_02115c18(Unk_ov002_0212e598* p) {
    Unk_ov002_0212e598_clearNear(p);
}

s32 func_ov002_02115bf8(Unk_ov002_0212e598* p) {
    return Unk_ov002_0212e598_player(p);
}

void func_ov002_02115bec(Unk_ov002_0212e598* p, s32 a) {
    p->unk_24B4 = a;
}

void func_ov002_02115bac(Unk_ov002_0212e598* p) {
    p->unk_24A8 = 1;
    func_ov002_02115c74(p);
    func_ov002_0211d3ac(data_ov002_0212e5c0, p->unk_24A4 == 0);
}

// A checkpoint was passed (src/unk_020aac48.cpp).
void func_ov002_02115b54(Unk_ov002_0212e598* p, s32 a) {
    if (p->unk_24A4 == 1) {
        return;
    }
    p->unk_249C = a;
    u8 n = p->unk_0060[a]->unk_25;
    if (p->unk_0058 != 0) {
        p->unk_0058->vf10(a, n);
    }
    func_ov002_0211d328(data_ov002_0212e5c0, n);
}

// The finish line was crossed (src/unk_ov002_0212437c.cpp).
void func_ov002_02115b14(Unk_ov002_0212e598* p, s32 a) {
    if (p->unk_24A4 == 1) {
        return;
    }
    if (p->unk_0058 == 0) {
        return;
    }
    p->unk_0058->vf9(a);
}

// Whether a piece with e's index is within one cell of c.
BOOL func_ov002_021159f8(Unk_ov002_0212e598* p, s32* c, Unk_0210a098* e) {
    u8 idx = Unk_ov002_0212e598_indexOf(p, e);
    u8 x = c[0];
    u8 y = c[1];
    u8 z = c[2];
    if (x != 0) {
        x--;
    }
    if (y != 0) {
        y--;
    }
    if (z != 0) {
        z--;
    }
    u8 x1 = x + 2;
    u8 y1 = y + 2;
    u8 z1 = z + 2;
    if (x1 >= 20) {
        x1 = 19;
    }
    if (y1 >= 20) {
        y1 = 19;
    }
    if (z1 >= 20) {
        z1 = 19;
    }
    for (u8 j = y; j <= y1; j++) {
        for (u8 k = x; k <= x1; k++) {
            for (u8 l = z; l <= z1; l++) {
                if (idx == p->unk_025C[j][k][l]) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

// The piece under pos (searched downwards) becomes the current one.
BOOL func_ov002_0211584c(Unk_ov002_0212e598* p, VecFx32* pos) {
    s32 x = Unk_ov002_0212e598_round(FX_Div(pos->x, 0x20000));
    s32 y = Unk_ov002_0212e598_round(FX_Div(pos->y, 0x8000));
    s32 z = Unk_ov002_0212e598_round(FX_Div(pos->z, 0x20000));
    u8 idx = p->unk_025C[y][x][z];
    // REVISIT: y-- in the index: the ROM multiplies y each time instead of stepping the row pointer.
    while (idx == 0xff && y >= 0) {
        idx = p->unk_025C[y--][x][z];
    }
    if (idx == 0xff) {
        return FALSE;
    }
    func_ov002_02115730(p, idx, 0, 0);
    return TRUE;
}

// Piece i becomes the current one: the near pieces not within a cell of c1 (the piece's place when 0) let go.
Unk_0210a098* func_ov002_02115730(Unk_ov002_0212e598* p, s32 i, s32* c0, s32* c1) {
    Unk_0210a098* e = p->unk_0060[i];
    for (u8 j = 0; j < 5; j++) {
        if (e == p->unk_23A0[j]) {
            return e;
        }
    }
    if (c1 == 0) {
        c1 = (s32*)&e->unk_34;
    }
    for (u8 j = 0; j < 5; j++) {
        if (p->unk_23A0[j] != 0 && !func_ov002_021159f8(p, c1, p->unk_23A0[j])) {
            func_ov002_02108b6c(p->unk_23A0[j], 0);
            p->unk_23A0[j] = 0;
        }
    }
    u8 slot = 0xff;
    for (u8 j = 0; j < 5; j++) {
        if (p->unk_23A0[j] == 0) {
            slot = j;
            break;
        }
    }
    func_ov002_02108b6c(e, 1);
    if (e != 0) {
        func_ov002_02108380(e, 0, 0);
    }
    p->unk_23A0[slot] = e;
    return e;
}

// A frame: the camera's place (or pos) decides the detailed pieces; the piece under pos + dir * 1.5 (or a cell above
// or below it) becomes the current one.
void func_ov002_021150e4(Unk_ov002_0212e598* p, VecFx32* pos, VecFx32* dir) {
    Unk_020ffc58* g = data_020ffc58;
    if (g->unk_10 == 6 || g->unk_10 == 7) {
        Unk_ov002_0212e598_Bac* bac = data_027e0bac;
        Unk_ov002_0212e598_Item* it = func_ov002_0211dc34(bac, func_ov002_0211d9b8(bac));
        if (p->unk_248D != 0) {
            if (it->vf9() < 0xf33) {
                MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
                func_ov002_021149b8(p, (VecFx32*)&m->_30, FALSE);
            } else {
                func_ov002_021149b8(p, pos, TRUE);
                p->unk_248D = 0;
            }
        } else {
            p->unk_248D = 0;
            if (data_020f3634->unk_1C->unk_E5 != 0) {
                func_ov002_021149b8(p, pos, FALSE);
            } else {
                func_ov002_021149b8(p, (VecFx32*)&it->vf8()->_30, FALSE);
            }
        }
    } else {
        p->unk_248D = 0;
        func_ov002_021149b8(p, pos, FALSE);
    }
    fx32 qx = pos->x;
    fx32 qy = pos->y;
    fx32 qz = pos->z;
    // REVISIT: the direction copied through a constructor after pos's components (gives the ROM's interleaving).
    Unk_ov002_0212e598_Vec d(*dir);
    if (d.x == 0 && d.y == 0 && d.z == 0) {
        d.x = 0;
        d.y = 0;
        d.z = 0x1000;
    } else {
        VEC_Normalize(&d, &d);
    }
    qx += (fx32)(((fx64)d.x * 0x6000LL + 0x800) >> 12);
    qy += (fx32)(((fx64)d.y * 0x6000LL + 0x800) >> 12);
    qz += (fx32)(((fx64)d.z * 0x6000LL + 0x800) >> 12);
    s32 c1[3];
    s32 c0[3];
    s32 x = Unk_ov002_0212e598_round(FX_Div(qx, 0x20000));
    s32 y = Unk_ov002_0212e598_round(FX_Div(qy, 0x8000));
    s32 z = Unk_ov002_0212e598_round(FX_Div(qz, 0x20000));
    c1[0] = x;
    c1[1] = y;
    c1[2] = z;
    c0[0] = Unk_ov002_0212e598_round(FX_Div(pos->x, 0x20000));
    c0[1] = Unk_ov002_0212e598_round(FX_Div(pos->y, 0x8000));
    c0[2] = Unk_ov002_0212e598_round(FX_Div(pos->z, 0x20000));
    if (x >= 0 && x < 20 && y >= 0 && y < 20 && z >= 0 && z < 20) {
        u8 idx = p->unk_025C[y][x][z];
        if (idx != 0xff) {
            if (p->unk_0060[idx] == p->unk_21A0) {
                return;
            }
            p->unk_21A0 = func_ov002_02115730(p, idx, c0, c1);
            return;
        }
    }
    // REVISIT: the cell above/below is assigned in the condition: the ROM computes y + 1 after the x checks and indexes
    // with it.
    s32 yy;
    if (x >= 0 && x < 20 && (yy = y + 1) >= 0 && yy < 20 && z >= 0 && z < 20) {
        u8 idx = p->unk_025C[yy][x][z];
        if (idx != 0xff) {
            p->unk_21A0 = func_ov002_02115730(p, idx, c0, c1);
            return;
        }
    }
    if (x >= 0 && x < 20 && (yy = y - 1) >= 0 && yy < 20 && z >= 0 && z < 20) {
        u8 idx = p->unk_025C[yy][x][z];
        if (idx != 0xff) {
            p->unk_21A0 = func_ov002_02115730(p, idx, c0, c1);
            return;
        }
    }
    p->unk_21A0 = 0;
}

// REVISIT: written out (as the inline is, without the goto): through the inline the returns are not predicated.
s32 func_ov002_021150ac(Unk_ov002_0212e598* p, Unk_0210a098* e) {
    for (u32 i = 0; i < p->unk_005C; i++) {
        if (p->unk_0060[i] == e) {
            return i;
        }
    }
    return 0;
}

// The piece at pos, or 0.
Unk_0210a098* func_ov002_02114f44(Unk_ov002_0212e598* p, VecFx32* pos) {
    s32 x = Unk_ov002_0212e598_round(FX_Div(pos->x, 0x20000));
    s32 y = Unk_ov002_0212e598_round(FX_Div(pos->y, 0x8000));
    s32 z = Unk_ov002_0212e598_round(FX_Div(pos->z, 0x20000));
    u8 idx = p->unk_025C[y][x][z];
    return idx != 0xff ? p->unk_0060[idx] : 0;
}

// Looks at the next eight pieces (all with reset) from pos: those near enough show in detail.
void func_ov002_021149b8(Unk_ov002_0212e598* p, VecFx32* pos, BOOL reset) {
    u32 last = p->unk_2494 + 7;
    if (last >= p->unk_005C) {
        last = p->unk_005C - 1;
    }
    if (reset) {
        p->unk_2494 = 0;
        last = p->unk_005C - 1;
        for (s32 i = 0; i < 9; i++) {
            if (p->unk_2444[i] != 0) {
                func_ov002_02108330(p->unk_2444[i], 0);
            }
        }
        memset(p->unk_2444, 0, sizeof(p->unk_2444));
        memset(p->unk_2468, 0, sizeof(p->unk_2468));
    }
    Unk_020ffc58* g = data_020ffc58;
    fx32 cx = FX_Div(pos->x, 0x20000);
    fx32 cy = FX_Div(pos->y, 0x8000);
    fx32 cz = FX_Div(pos->z, 0x20000);
    BOOL editor = TRUE;
    if (g->unk_10 != 6 && g->unk_10 != 7) {
        editor = FALSE;
    }
    for (s32 i = p->unk_2494; i <= (s32)last; i++) {
        Unk_0210a098* e = p->unk_0060[i];
        if (e->unk_9D != 0) {
            func_ov002_02108380(e, 0, 0);
            continue;
        }
        // REVISIT: a reference: the ROM takes the field's address before reading z and y through it.
        const VecFx32& c = e->unk_4C;
        fx32 dx = cx - c.x;
        fx32 dz = cz - c.z;
        fx32 d2 = Unk_ov002_0212e598_mul(dx, dx) + Unk_ov002_0212e598_mul(dz, dz) - e->unk_58;
        if (d2 < 0) {
            d2 = 0x1000;
        }
        fx32 lim = 0x4000;
        if (editor) {
            lim = 0x7000;
        } else if (p->unk_2434 == 7) {
            lim = 0x3000;
        }
        BOOL far = TRUE;
        if (p->unk_248D == 0 && d2 <= p->unk_0000) {
            fx32 dy = cy - c.y;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < lim || e->unk_5C == 0) {
                far = FALSE;
            }
        }
        if (far == TRUE) {
            fx32 s = FX_Sqrt(d2);
            if (s < 0) {
                s = 0;
            } else if (s >= 0xf000) {
                s = 0xf000;
            }
            func_ov002_02108380(e, far, s >> 12);
        } else {
            func_ov002_02108380(e, far, 0);
        }
        if (far) {
            func_ov002_021147f8(p, e, (d2 + 0x800) >> 12);
        }
    }
    BOOL moved;
    if (VEC_Distance(pos, &p->unk_2438) > 0x8000 || reset) {
        moved = TRUE;
    } else {
        moved = FALSE;
    }
    if (moved) {
        p->unk_2438.x = pos->x;
        p->unk_2438.y = pos->y;
        p->unk_2438.z = pos->z;
    }
    s32 t = data_027e04a0->vf13();
    if (t > 2000) {
        s32 n = 7;
        if (g->unk_20 == 1 && g->unk_28 == 0 && g->unk_2C == 3) {
            n = 4;
        }
        p->unk_2434++;
        if (p->unk_2434 >= n) {
            p->unk_2434 = n;
            p->unk_0000 -= 0x1000;
            if (p->unk_0000 < 0x1000) {
                p->unk_0000 = 0x1000;
            }
        }
    } else if (moved && t < 0x744) {
        p->unk_0000 += 0x1000;
        if (p->unk_0000 > 0x9000) {
            p->unk_0000 = 0x9000;
            p->unk_2434--;
            if (p->unk_2434 < 0) {
                p->unk_2434 = 0;
            }
        }
    }
    if (p->unk_005C > 14) {
        func_ov002_02114624(p);
    }
    p->unk_2494 = last + 1;
    if (p->unk_2494 >= p->unk_005C) {
        p->unk_2494 = 0;
    }
    if (reset) {
        data_020f35e0->func_0203dc64(1)->func_020578f0();
        data_020f35e0->func_0203dc64(0)->func_020578f0();
    } else {
        data_020f35e0->func_0203dc64(1)->func_01ff9950();
    }
}

// e (at distance d) shows in detail, in place of the farthest one if all nine are taken.
void func_ov002_021147f8(Unk_ov002_0212e598* p, Unk_0210a098* e, u32 d) {
    BOOL flag = Unk_ov002_0212e598_elem(e)->func_0209d150()->unk_86_5;
    if (!flag) {
        Unk_ov002_0212e598_elem(e)->func_0209d150()->unk_08 = 0x22;
        return;
    }
    for (s32 i = 0; i < 9; i++) {
        if (p->unk_2444[i] == e) {
            func_ov002_02108330(e, 0);
            p->unk_2444[i] = 0;
            p->unk_2468[i] = 0;
            break;
        }
    }
    BOOL found = FALSE;
    s32 j = -1;
    for (s32 i = 0; i < 9; i++) {
        if (p->unk_2468[i] == 0) {
            p->unk_2444[i] = e;
            p->unk_2468[i] = d;
            found = TRUE;
            break;
        }
        if (p->unk_2468[i] < d) {
            j = i;
        }
    }
    if (!found && j == -1) {
        return;
    }
    if (found) {
        return;
    }
    func_ov002_02108330(p->unk_2444[j], 0);
    p->unk_2444[j] = e;
    p->unk_2468[j] = d;
}

// The detailed pieces, nearest first: the first unk_2434 + 1 at the finest level, two more at the next.
// REVISIT: one count n for both loops, declared at the top (C style): with a count of its own declared in the
// second loop that loop's count, constants and the array's address come out in other registers (15 rows).
void func_ov002_02114624(Unk_ov002_0212e598* p) {
    s32 n;
    for (s32 i = 0; i < 9; i++) {
        if (p->unk_2444[i] != 0) {
            func_ov002_02108380(p->unk_2444[i], 2, 0);
        }
    }
    u8 used[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (p->unk_2434 != 0) {
        n = 0;
        BOOL more;
        do {
            more = FALSE;
            u32 bestVal = 0;
            s32 best = -1;
            for (s32 i = 0; i < 9; i++) {
                if (p->unk_2444[i] != 0 && !used[i] && p->unk_2468[i] > bestVal) {
                    bestVal = p->unk_2468[i];
                    best = i;
                }
            }
            if (best != -1) {
                used[best] = 1;
                func_ov002_02108380(p->unk_2444[best], 3, 0);
                if (++n <= p->unk_2434) {
                    more = TRUE;
                }
            }
        } while (more);
    }
    n = 0;
    BOOL more;
    do {
        more = FALSE;
        u32 bestVal = 0;
        s32 best = -1;
        for (s32 i = 0; i < 9; i++) {
            if (p->unk_2444[i] != 0 && !used[i] && p->unk_2468[i] > bestVal) {
                bestVal = p->unk_2468[i];
                best = i;
            }
        }
        if (best != -1) {
            used[best] = 1;
            func_ov002_02108330(p->unk_2444[best], 1);
            if (++n <= 2) {
                more = TRUE;
            }
        }
    } while (more);
}

void func_ov002_021144d8(Unk_ov002_0212e598* p, BOOL a) {
    if (p->unk_0058 == 0) {
        return;
    }
    if (!p->unk_0058->vf11()) {
        return;
    }
    Unk_020ffc58* g = data_020ffc58;
    Unk_020ffc60* h = data_020ffc60;
    if (g->unk_10 != 6 && (a != 0 || p->unk_0058->unk_40 == 0) && h->unk_10 != 0) {
        h->func_0209d5dc();
    }
    Unk_ov002_0212e598_Bac* bac = data_027e0bac;
    func_ov002_0211dc34(bac, 1)->vf6();
    func_ov002_0211dc34(bac, 2)->vf6();
    bac->unk_2C = 0;
    bac->unk_28 = 0;
    func_ov002_02118028(Unk_ov002_02119484_getInstance());
    p->unk_0058->vf8(a);
    if (p->unk_248D == 0) {
        func_ov002_021149b8(p, &data_027e0bb8->unk_E8, TRUE);
    }
    func_ov002_02121ee4(data_027e0bb8);
}

// Takes the track's pieces from list (127 entries, 0 for none); the kind 0x39 first in mode 2.
void func_ov002_02114368(Unk_ov002_0212e598* p, Unk_0210a098** list, BOOL fill) {
    memset(p->unk_0060, 0, sizeof(p->unk_0060));
    memset(p->unk_025C, 0, sizeof(p->unk_025C));
    p->unk_005C = 0;
    p->unk_219C = 0;
    p->unk_21A0 = 0;
    s32 i;
    for (i = 0; i < 5; i++) {
        p->unk_23A0[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        p->unk_2444[i] = 0;
        p->unk_2468[i] = 0;
    }
    BOOL mode2 = FALSE;
    if (data_020ffc58->unk_20 == 2) {
        mode2 = TRUE;
    }
    if (mode2) {
        for (s32 j = 0; j < 127; j++) {
            if (list[j] != 0 && list[j]->unk_00 == 0x39) {
                p->unk_0060[p->unk_005C++] = list[j];
                func_ov002_02108330(list[j], 0);
            }
        }
    }
    for (s32 j = 0; j < 127; j++) {
        if (list[j] != 0 && (!mode2 || list[j]->unk_00 != 0x39)) {
            p->unk_0060[p->unk_005C++] = list[j];
            func_ov002_02108330(list[j], 0);
        }
    }
    if (fill) {
        func_ov002_02113ed8(p);
    }
}


// Fills the grid with the pieces (and their pillars) and gives the pieces of a kind their variants.
// REVISIT: asm stand-in (src/asm/unk_ov002_021134b8/func_ov002_02113ed8.inc, the ROM's instructions in an asm block). The C draft is
// 23 rows off as C: in its third part the ROM clears seen[0..8] inside the loop through a register
// holding the array (r7), the draft through sp + offset, and the address and `cat` swap r7/r8; see the notes in the draft. Compile with -DNONMATCHING to test C changes.
#ifdef NONMATCHING
void func_ov002_02113ed8(Unk_ov002_0212e598* p) {
    memset(p->unk_025C, 0xff, sizeof(p->unk_025C));
    memset(p->unk_23B4, 0, sizeof(p->unk_23B4));
    for (u8 i = 0; i < p->unk_005C; i++) {
        Unk_0210a098* e = p->unk_0060[i];
        s32 gx, gy, gz;
        func_ov002_02106cec(e, &gx, &gy, &gz);
        Unk_ov002_0212e598_Info* info = data_ov002_0212e678->func_ov002_02126f2c(e->unk_04);
        u8* shape = func_ov002_021284e0(e->unk_9C, info);
        u8 turn = e->unk_9C;
        s32 w = info->unk_08;
        s32 d = info->unk_0A;
        // REVISIT: the swap reads the width again (the ROM keeps the loaded width in a register for it).
        if (turn == 1 || turn == 3) {
            w = d;
            d = info->unk_08;
        }
        if (e->unk_B0 != 0) {
            BOOL mode2 = data_020ffc58->unk_20 == 2 ? TRUE : FALSE;
            s32 kind = e->unk_00;
            for (s32 y = 0; y < gy; y++) {
                s32 k = 0;
                for (s32 z = 0; z < d; z++) {
                    for (s32 x = 1 - w; x <= 0; x++) {
                        u8 idx;
                        if (mode2 && kind == 0x2d && (idx = Unk_ov002_0212e598_cell(p, gx + x, y, gz + z)) != 0xff &&
                            p->unk_0060[idx]->unk_00 == 0x39) {
                            k++;
                            func_ov002_02107bb4(e, &e->unk_28, TRUE);
                        } else if (shape[k++] != 0) {
                            Unk_ov002_0212e598_cell(p, gx + x, y, gz + z) = i;
                        }
                    }
                }
            }
        }
        s32 k = 0;
        for (s32 h = 0; h < info->unk_09; h++) {
            for (s32 z = 0; z < d; z++) {
                for (s32 x = 1 - w; x <= 0; x++) {
                    if (shape[k++] != 0) {
                        Unk_ov002_0212e598_cell(p, gx + x, gy + h, gz + z) = i;
                    }
                }
            }
        }
    }
    u8 seen[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    Unk_ov002_0212e678* cat = data_ov002_0212e678;
    s32 b = 0;
    s32 a = 0;
    // REVISIT: b declared before a only for their registers. Still 23 rows off here: the ROM clears seen[] below through
    // the array's address in a register (r7, as the initializer above does), this build through sp + offset, and the
    // address and cat swap r7/r8. No form tried gave the register: a pointer copy (also through a one-pass loop), *s++,
    // seen[k++], an inline clear function, a struct with a clear() member or constructor, a loop over j (not unrolled),
    // or the array declared in the loop (its own stack slot: the ROM has one array).
    for (u32 i = 0; i < p->unk_005C; i++) {
        seen[0] = 0;
        seen[1] = 0;
        seen[2] = 0;
        seen[3] = 0;
        seen[4] = 0;
        seen[5] = 0;
        seen[6] = 0;
        seen[7] = 0;
        seen[8] = 0;
        Unk_ov002_0212e598_Entry* ent = cat->func_ov002_02126ee4(p->unk_0060[i]->unk_00);
        a += ent->unk_08;
        s32 n = 0;
        for (u32 j = 0; j < p->unk_005C; j++) {
            if (ent->unk_00 == p->unk_0060[j]->unk_00) {
                n++;
            }
        }
        if (n == 1) {
            b += ent->unk_09;
            func_ov002_02108438(p->unk_0060[i], 0);
        } else if (func_ov002_021134b8(p, p->unk_0060[i], seen)) {
            b += ent->unk_09;
            for (u8 j = 0; j < 9; j++) {
                if (seen[j] == 0) {
                    func_ov002_02108438(p->unk_0060[i], j);
                    if (p->unk_23B4[i] < j) {
                        p->unk_23B4[i] = j;
                    }
                    break;
                }
            }
        } else {
            b += 1;
            func_ov002_02108438(p->unk_0060[i], 0);
        }
    }
}
#else
void func_ov002_02113ed8(Unk_ov002_0212e598* p) {
    u32 frame[22];
    asm {
#include "asm/unk_ov002_021134b8/func_ov002_02113ed8.inc"
    }
}
#endif


Unk_0210a098* func_ov002_02113e48(Unk_ov002_0212e598* p) {
    return Unk_ov002_0212e598_start(p);
}

s32 func_ov002_02113de8(Unk_ov002_0212e598* p) {
    s32 n = 0;
    for (u32 i = 0; i < p->unk_005C; i++) {
        if (func_ov002_02106c90(p->unk_0060[i]) || func_ov002_02106bc0(p->unk_0060[i])) {
            n++;
        }
    }
    return n;
}

s32 func_ov002_02113d88(Unk_ov002_0212e598* p) {
    s32 n = 0;
    for (u32 i = 0; i < p->unk_005C; i++) {
        if (func_ov002_02106c34(p->unk_0060[i]) || func_ov002_02106bc0(p->unk_0060[i])) {
            n++;
        }
    }
    return n;
}

// Makes the finish lines.
void func_ov002_02113d18(Unk_ov002_0212e598* p) {
    for (u32 i = 0; i < p->unk_005C; i++) {
        if (func_ov002_02106c34(p->unk_0060[i]) || func_ov002_02106bc0(p->unk_0060[i])) {
            func_ov002_02113654(p, p->unk_0060[i]);
        }
    }
}

// REVISIT: the checkpoint's vf11 is here in the ROM, among the file's own functions: an explicit specialization.
template <>
void Unk_ov002_0212d458_T<0>::vf11(u8 v) {
    s_unk = v;
}

// Makes the checkpoints ("cp<n>"), numbering them in their order; the start gets the next number.
void func_ov002_02113844(Unk_ov002_0212e598* p) {
    // REVISIT: g read after the store (the ROM's order).
    p->unk_2498 = 0;
    Unk_020ffc58* g = data_020ffc58;
    for (u32 i = 0; i < p->unk_005C; i++) {
        if (func_ov002_02106a20(p->unk_0060[i])) {
            // REVISIT: the one-pass loop is the loop stand-in (docs/2026-11-30_mwcc_compiler_behaviour.md, "a call's
            // second argument loaded before its first"): it makes the piece's kind come before the table's pointer, as
            // in the ROM. The original probably had an inline getter with a test in it.
            s32 id;
            for (int k = 0; k < 1; k++) {
                id = p->unk_0060[i]->unk_00;
            }
            Unk_ov002_0212e598_Entry* ent = data_ov002_0212e678->func_ov002_02126ee4(id);
            Unk_0210a098* e = p->unk_0060[i];
            u8 kind = e->unk_00;
            e->unk_25 = p->unk_2498;
            p->unk_2498++;
            MtxFx43 m;
            VecFx32 v;
            char name[20];
            MI_CpuCopyFast(&p->unk_0060[i]->unk_94->unk_20, &m, sizeof(MtxFx43));
            const VecFx32& t = *(VecFx32*)p->unk_0060[i]->unk_94->unk_20.m[3];
            m.m[3][0] = t.x;
            m.m[3][1] = t.y;
            m.m[3][2] = t.z;
            if (g->unk_20 == 0 && kind == 0x81) {
                MTX_Identity43(&m);
                VecFx32 axis;
                axis.x = -0xfff;
                axis.y = 0;
                axis.z = 0;
                fx16 sn = FX_SinIdx(Unk_ov002_0212e598_radToIdx(0x1922));
                fx16 cs = FX_CosIdx(Unk_ov002_0212e598_radToIdx(0x1922));
                MTX_RotAxis43(&m, &axis, sn, cs);
                const VecFx32& t2 = *(VecFx32*)p->unk_0060[i]->unk_94->unk_20.m[3];
                m.m[3][0] = t2.x;
                m.m[3][1] = t2.y;
                m.m[3][2] = t2.z;
            }
            fx32 s = ent->unk_44;
            m.m[0][0] = Unk_ov002_0212e598_mul(m.m[0][0], s);
            m.m[0][1] = Unk_ov002_0212e598_mul(m.m[0][1], s);
            m.m[0][2] = Unk_ov002_0212e598_mul(m.m[0][2], s);
            s = ent->unk_48;
            m.m[1][0] = Unk_ov002_0212e598_mul(m.m[1][0], s);
            m.m[1][1] = Unk_ov002_0212e598_mul(m.m[1][1], s);
            m.m[1][2] = Unk_ov002_0212e598_mul(m.m[1][2], s);
            v.z = ent->unk_3C;
            v.x = 0;
            v.y = 0;
            MTX_MultVec33(&v, (MtxFx33*)&m, &v);
            m.m[3][0] += v.x;
            m.m[3][1] += ent->unk_40;
            m.m[3][2] += ent->unk_3C;
            snprintf(name, 20, "cp%d", p->unk_2498 - 1);
            Unk_ov002_0212d458* cp = new Unk_ov002_0212d458(name, &m);
            cp->vf11(1);
            func_ov002_02110230(data_ov002_0212e518, cp);
            cp->unk_F4.unk_00 = i;
        }
    }
    if (func_ov002_02106bc0(Unk_ov002_0212e598_start(p))) {
        u8 n = p->unk_2498;
        Unk_ov002_0212e598_start(p)->unk_25 = n;
        p->unk_2498++;
    }
}

// Makes the finish line of piece e.
void func_ov002_02113654(Unk_ov002_0212e598* p, Unk_0210a098* e) {
    if (e == 0) {
        return;
    }
    Unk_ov002_0212e598_Entry* ent = data_ov002_0212e678->func_ov002_02126ee4(e->unk_00);
    MtxFx43 m;
    MI_CpuCopyFast(&e->unk_94->unk_20, &m, sizeof(MtxFx43));
    const VecFx32& t = *(VecFx32*)e->unk_94->unk_20.m[3];
    m.m[3][0] = t.x;
    m.m[3][1] = t.y;
    m.m[3][2] = t.z;
    fx32 s = ent->unk_44;
    m.m[0][0] = Unk_ov002_0212e598_mul(m.m[0][0], s);
    m.m[0][1] = Unk_ov002_0212e598_mul(m.m[0][1], s);
    m.m[0][2] = Unk_ov002_0212e598_mul(m.m[0][2], s);
    s = ent->unk_48;
    m.m[1][0] = Unk_ov002_0212e598_mul(m.m[1][0], s);
    m.m[1][1] = Unk_ov002_0212e598_mul(m.m[1][1], s);
    m.m[1][2] = Unk_ov002_0212e598_mul(m.m[1][2], s);
    VecFx32 v;
    v.z = ent->unk_3C;
    v.x = 0;
    v.y = 0;
    MTX_MultVec33(&v, (MtxFx33*)&m, &v);
    m.m[3][0] += v.x;
    m.m[3][1] += ent->unk_40;
    m.m[3][2] += v.z;
    // REVISIT: held as the base class: through the finish line's own type its vf11 copy comes right after this
    // function instead of with the class's other copies at the end.
    Unk_020a6154* f = new Unk_ov002_0212d420("finish", &m);
    f->vf11(1);
    func_ov002_02110230(data_ov002_0212e518, f);
}

// Whether another piece of e's kind is within a cell of e (on e's row); out[that piece's unk_24] = 1 for each.
s32 func_ov002_021134b8(Unk_ov002_0212e598* p, Unk_0210a098* e, u8* out) {
    s32 found = 0;
    s32 y;
    s32 x;
    const VecFx32& c = e->unk_34;
    u8 kind = e->unk_00;
    // REVISIT: found, y and x declared before the reference only for the ROM's stack slots.
    for (y = c.y; y < c.y + 1; y++) {
        for (x = 0; x < 20; x++) {
            for (s32 z = 0; z < 20; z++) {
                u8 idx = p->unk_025C[y][x][z];
                if (idx != 0 && p->unk_0060[idx] == e) {
                    s32 x0 = x > 0 ? x - 1 : x;
                    s32 z0 = z > 0 ? z - 1 : z;
                    s32 x1 = x0 + 2;
                    if (x1 >= 20) {
                        x1 = 19;
                    }
                    s32 z1 = z0 + 2;
                    if (z1 >= 20) {
                        z1 = 19;
                    }
                    for (s32 i = x0; i <= x1; i++) {
                        for (s32 j = z0; j <= z1; j++) {
                            u8 k = p->unk_025C[y][i][j];
                            if (k != 0xff) {
                                Unk_0210a098* o = p->unk_0060[k];
                                if (o != e && kind == o->unk_00) {
                                    found = 1;
                                    out[o->unk_24] = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}

