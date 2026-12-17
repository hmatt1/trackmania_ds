// 0x020986dc..0x0209d39c (.text), 0x020db3fc..0x020db45c (.rodata), 0x020e1b90..0x020e1c24 (.data): one translation
// unit, Thumb with three ARM functions (inside code32.h blocks).
//
// PuzzleMode, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x56), derived from
// RaceState. It loads "puz/%s/%d" and "tracks/prebuild%d" and works on a 20 x 20 grid of pieces (overlay 2's
// objects); the strings "StadiumEnvironment", "DesertEnvironment" and "RallyEnvironment" name the environments.
// The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_trig.h>
#include <nitro/fx/fx_mtx43.h>
#include <nitro/fx/fx_mtx33.h>

#include <vector>
#include <stdio.h>

#include "unk_02006588.h"
#include "unk_0203df5c.h"
#include "unk_020578d4.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_0208a344.h"
#include "unk_020f35d0.h"
#include "unk_020935ac.h"
#include "unk_020f5728.h"
#include "unk_020e54c0.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc44.h"
#include "unk_02042750.h"
#include "unk_02077390.h"
#include "unk_020ffc58.h"
#include "unk_020d1ff8.h"
#include "unk_027e0bb4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// A point.
// REVISIT: guessed, as Unk_020598f8_Vec in src/unk_020598f8.h: a vector class whose constructor takes the components
// (evaluated z, y, x) gives the constructor's member order and the eye's sums in func_020996a8; the original's vector
// type is not known.
struct Unk_0209d25c_Vec : VecFx32 {
    Unk_0209d25c_Vec() {}
    Unk_0209d25c_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_0209d25c_Vec(const Unk_0209d25c_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    // dot and lenSq as in the game's vector (src/unk_020567e0.cpp): 0x0209a0a8's `unk_EC.lenSq()` copies the
    // components to the stack y before x, as the ROM does.
    fx32 dot(const Unk_0209d25c_Vec& o) const {
        return FX32_CAST(((s64)x * o.x + (s64)y * o.y + (s64)z * o.z + 0x800LL) >> FX32_SHIFT);
    }
    fx32 lenSq() const {
        return dot(*this);
    }
    Unk_0209d25c_Vec& operator-=(const Unk_0209d25c_Vec& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    Unk_0209d25c_Vec& operator*=(fx32 s) {
        x = (fx32)(((fx64)x * s + 0x800) >> 12);
        y = (fx32)(((fx64)y * s + 0x800) >> 12);
        z = (fx32)(((fx64)z * s + 0x800) >> 12);
        return *this;
    }
    Unk_0209d25c_Vec& operator+=(const Unk_0209d25c_Vec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

inline Unk_0209d25c_Vec operator+(const Unk_0209d25c_Vec& a, const Unk_0209d25c_Vec& b) {
    return Unk_0209d25c_Vec(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Unk_0209d25c_Vec operator-(const Unk_0209d25c_Vec& a, const Unk_0209d25c_Vec& b) {
    return Unk_0209d25c_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// REVISIT: guessed: built by the constructor (arguments evaluated z, y, x). With fx64c, 0x0209a588's
// `hit = (far - near) * t; hit += near;` matches; with fx32, 0x020994c8's lerp comes closest (normdiff 65 -> 43).
inline Unk_0209d25c_Vec operator*(const Unk_0209d25c_Vec& a, fx32 s) {
    return Unk_0209d25c_Vec((fx32)(((fx64)a.x * s + 0x800) >> 12), (fx32)(((fx64)a.y * s + 0x800) >> 12),
                            (fx32)(((fx64)a.z * s + 0x800) >> 12));
}

inline Unk_0209d25c_Vec operator*(const Unk_0209d25c_Vec& a, fx64c t) {
    return Unk_0209d25c_Vec(FX_Mul32x64cInline(a.x, t), FX_Mul32x64cInline(a.y, t), FX_Mul32x64cInline(a.z, t));
}

// a - b for 0x020994c8's lerps.
// REVISIT: a stand-in. The ROM makes each lerp's z difference first, then x, each right after its load of unk_70,
// before the first product; only copies passed by value and changed in place, z first, give that order (operator-
// and `-=` give x first or leave the differences to the products).
inline Unk_0209d25c_Vec Unk_0209d25c_diff(Unk_0209d25c_Vec a, Unk_0209d25c_Vec b) {
    a.z -= b.z;
    a.y -= b.y;
    a.x -= b.x;
    return a;
}

inline Unk_0209d25c_Vec operator-(const Unk_0209d25c_Vec& a) {
    return Unk_0209d25c_Vec(-a.x, -a.y, -a.z);
}


struct Unk_020e061c_I {
    virtual void vf0(int a);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};

struct Unk_020debe8 {
    virtual ~Unk_020debe8();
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
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};
template <class T>
struct Unk_020dec44_T {
    static T* s_instance;
};

// The sound names' table (src/unk_0203ddb0.cpp).
struct Unk_0203ddb0 {
    u8 unk_00[0x1c];
    u8 unk_1C[8];
    u8 unk_24[8];
    u8 unk_2C[0xc];
    u8 unk_38[4];
    u8 unk_3C[4];
    u8 unk_40[0x68 - 0x40];
    Unk_0203ddb0();
};

// A piece on the grid (0xc0 bytes; overlay 2's 0x0210a098 makes it, 0x02109b38 is its destructor).
struct Unk_0210a098 {
    s32 unk_00;
    u32 unk_04;
    u8 unk_08[0x20];
    Unk_0209d25c_Vec unk_28;
    fx32 unk_34;
    s32 unk_38;
    u8 unk_3C[4];
    Unk_0209d25c_Vec unk_40;
    VecFx32 unk_4C;

    // REVISIT: inline getters (the ROM takes the fields' addresses before it reads them); names are placeholders.
    const Unk_0209d25c_Vec& getUnk28() const { return unk_28; }
    const Unk_0209d25c_Vec& getUnk40() const { return unk_40; }
    const VecFx32& getUnk4C() const { return unk_4C; }
    u8 unk_58[0x44];
    u8 unk_9C;
    u8 unk_9D;
    u8 unk_9E;
    u8 unk_9F;
    u8 unk_A0[0xc0 - 0xa0];

    Unk_0210a098(u32 id, VecFx32* pos, int c);
    Unk_0210a098(const Unk_0210a098& o);
    ~Unk_0210a098();
};

// What overlay 2's 0x02126ee4 gives for an id.
struct Unk_02126ee4_Entry {
    u8 unk_00[4];
    u32 unk_04;
    u8 unk_08[0x2c];
    s32 unk_34;
    s32 unk_38;
};

// What overlay 2's 0x02126f2c gives for an id.
struct Unk_02126f2c_Info {
    u8 unk_00[8];
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
};

struct Unk_ov002_0212e598 {
    u8 unk_0000[4];
    Unk_02093828 unk_0004;
    u8 unk_0004_end[0x248d - 0x04 - sizeof(Unk_02093828)];
    u8 unk_248D;
    u8 unk_248E[0x24a4 - 0x248e];
    s32 unk_24A4;
    u8 unk_24A8[8];
    s32 unk_24B0;
};

struct Unk_ov002_0212e240_8_8 {
    u8 unk_00[0x4f];
    u8 unk_4F;
};

struct Unk_ov002_0212e240_8 {
    u8 unk_00[8];
    Unk_ov002_0212e240_8_8* unk_08;
};

struct Unk_ov002_0212e240 {
    void* unk_000;  // the PuzzleMode (vf3 sets it)
    u8 unk_004[4];
    Unk_ov002_0212e240_8* unk_008;
    u8 unk_00C[0x74 - 0xc];
    s32 unk_074;
    u8 unk_078[0x12c - 0x78];
    s32 unk_12C;
    u8 unk_130[0x148 - 0x130];
    u8 unk_148;
    u8 unk_149;
    u8 unk_14A[2];
    s32 unk_14C;
    s32 unk_150;

    Unk_ov002_0212e240();

    ~Unk_ov002_0212e240();
};

// The grid of pieces (overlay 2's 0x02126548 is its destructor).
struct Unk_ov002_0212e674 {
    u8 unk_0000[0x2170];
    s32 unk_2170;
    u8 unk_2174[0x2180 - 0x2174];

    Unk_ov002_0212e674();
    ~Unk_ov002_0212e674();
};

// One of cameraManager's items (overlay 2's 0x0211dc34 gives them).
struct Unk_027e0bac_Item {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
};

struct CameraManager;
struct Unk_027e0bb8;
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// unk_58's object; only what this file uses.
struct Unk_0209d25c_58 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03[0x21];
    u32 unk_24;
    u32 unk_28;

    Unk_0209d25c_58();
    ~Unk_0209d25c_58() {
        unk_28 = 0;
        unk_24 = 0;
    }
};

// The save tables' record of the current profile (SaveTables::tables[profile * 3]); only what this file reads.
// REVISIT: which of the SaveTable classes this is is not known; the name is read through a cast.
struct Unk_02098704_Rec {
    u8 unk_00[0xc];
    u8 unk_0C;
    u8 unk_0D[7];
    s32 unk_14[3];
    u8 unk_20[0xd];
    char unk_2D[12];
};

// REVISIT: the 12-byte name is copied as a struct (a byte loop in the ROM); what the original had is not known.
struct Unk_02098704_Name {
    char unk_00[12];
};

// What unk_54 points to (another of the classes 0x02042b70 creates); only what this file reads.
// Its fields start in RaceState's tail padding (0x46).
struct Unk_0209d25c_54 : RaceState {
    u8 unk_46;
    u8 unk_47[0x12];
    u8 unk_59;

    virtual void vf13();
};

// The two kinds of unk_54 (0x5c bytes each); the names are their constructors' addresses.
// Its vf11 (0x020986fc) is this file's code in the ROM, the rest of it overlay 2's (src/unk_ov002_0212426c.h; the
// destructor declared here keeps its vtable out of this object).
struct Unk_ov002_0212426c : Unk_0209d25c_54 {
    Unk_ov002_0212426c();
    virtual ~Unk_ov002_0212426c();
    virtual BOOL canRestart();
};

struct Unk_020b1410 : Unk_0209d25c_54 {
    Unk_020b1410();
};

// What StateMachine::getState returns for states 0x6b and 0x6c; only what this file reads.
// REVISIT: read through a cast; which class it is is not known.
struct Unk_0209d25c_Dlg : GameState {
    u8 unk_10[0xb4 - 0x10];
    s32 unk_B4;
};

// unk_128's object is Unk_0209d25c_128 (unk_020d1ff8.h).


// What Unk_0209d25c_e598Elem::unk_94 points to.
struct Unk_0209d25c_94 : virtual Unk_020065f0 {
    u8 unk_04[4];
};

// An element of overlay 2's 0x0212e598 list (Unk_ov002_0212e598_Elem in src/unk_020052cc.cpp); only what this file
// uses. Its counted getter is this file's ARM code.
struct Unk_0209d25c_e598Elem {
    u8 unk_00[0x28];
    Unk_0209d25c_Vec unk_28;
    u8 unk_34[0x60];
    Unk_0209d25c_94* unk_94;

    // REVISIT: an inline getter as Unk_0210a098's; the name is a placeholder.
    const Unk_0209d25c_Vec& getUnk28() const { return unk_28; }

    Unk_0203fb84_T<Unk_0209d25c_94> func_0209d150();
};

struct Unk_ov002_0212e5c0;

// Static functions of two menu classes (src/unk_020ced8c.cpp, src/unk_020ca6cc.cpp); only what this file calls.
struct Unk_020cf070 {
    static s32 func_020cede0();
};

struct Unk_020cabfc {
    static u8 func_020ca7bc();
};

extern "C" {
extern Unk_020e061c_I* data_020ffc48;
extern Unk_ov002_0212e5c0* data_ov002_0212e5c0;
extern u8 data_ov002_0212e244;
void func_020942c0(Unk_020ffc58* p, s32 mode, s32 a, s32 b, s32 c, s32 d);
const char* func_02094bb4(Unk_020ffc58* p);
void cameraManagerSetSwitchEnabled(CameraManager* p, int a);
void func_ov002_02116eb4(Unk_ov002_02119484* p, int a);
void func_ov002_0211b50c(Unk_ov002_0212e5c0* p);
void func_ov002_0211b320(Unk_ov002_0212e5c0* p);
void func_ov002_0211b318(Unk_ov002_0212e5c0* p);
void func_ov002_02104000(Unk_ov002_0212e240* p);
void func_ov002_0212a9d8(void* p, Unk_02093828* rec, const char* name, std::vector<u32>* v);
Unk_0209d25c_e598Elem* func_ov002_02113e48(Unk_ov002_0212e598* p);
void func_ov002_02120d64(Unk_027e0bb8* p, Unk_0209d25c_94* q);
extern Unk_0203ddb0* data_020f35dc;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern CameraManager* cameraManager;
extern Unk_027e0bb8* data_027e0bb8;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_020dd464* data_027e04a0;
extern Unk_ov002_0212e240* data_ov002_0212e240;
extern void* data_ov002_0212e518;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern void* data_ov002_0212e678;
extern void* data_ov002_0212e778;

int func_0208a368(const char* a, const char* b);
char* func_0208a398(char* str);
void func_ov002_0212547c(void* p, int a);
void func_0203da28(Unk_020f35d0* p, fx32 seconds);
void func_02097604(s32 error, BOOL now, s32 next, s32 how);
void func_0209763c(s32 next, s32 job, BOOL now, s32 how);

}
struct Unk_ov002_0212e678 {
    Unk_02126ee4_Entry* func_ov002_02126ee4(s32 id);
    Unk_02126f2c_Info* func_ov002_02126f2c(s32 id);
    bool func_ov002_02126e44(s32 id);
    s32 func_ov002_02126efc(s32 index);
};
static inline Unk_02126ee4_Entry* func_ov002_02126ee4(void* table, u32 id) {
    return ((Unk_ov002_0212e678*)table)->func_ov002_02126ee4((s32)id);
}
static inline Unk_02126f2c_Info* func_ov002_02126f2c(void* table, u32 id) {
    return ((Unk_ov002_0212e678*)table)->func_ov002_02126f2c((s32)id);
}
static inline BOOL func_ov002_02126e44(void* table, u32 id) {
    return ((Unk_ov002_0212e678*)table)->func_ov002_02126e44((s32)id);
}
static inline u32 func_ov002_02126efc(void* table, s32 index) {
    return (u32)((Unk_ov002_0212e678*)table)->func_ov002_02126efc(index);
}
extern "C" {
void func_ov002_021039a0(Unk_ov002_0212e240* p, int a);
void func_ov002_0210373c(Unk_ov002_0212e240* p, s32 mode);
void func_ov002_02103fdc(Unk_ov002_0212e240* p);
void func_ov002_02103f2c(Unk_ov002_0212e240* p);
void func_ov002_02101e68(Unk_ov002_0212e240* p, int a, int b);
void func_ov002_0210ae80(void* p, u8 a);
void func_ov002_0210a774(void* p);
void func_ov002_0210faa0(void* p);
void func_ov002_02114368(Unk_ov002_0212e598* p, void* a, int b);
void func_ov002_02113d18(Unk_ov002_0212e598* p);
void func_ov002_02113844(Unk_ov002_0212e598* p);
void func_ov002_021149b8(Unk_ov002_0212e598* p, VecFx32* pos, int b);
void func_ov002_02123d88(Unk_0209d25c_54* p);
void func_ov002_021297f0(void* p, Unk_02093828* rec, void* data, u16 size, std::vector<u32>* out);
void* func_ov002_02129c60(void* p, Unk_02093828* rec, void* a, void* buf, u32 size);
void func_ov002_0212632c(void* p, std::vector<u32>* v, int b);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline const char* func_02098704_name() {
    return ((Unk_02098704_Rec*)saveTables->tables[saveTables->profile * 3].table)->unk_2D;
}

// fx32 to a whole number, rounding to the nearest.
// REVISIT: the shape (a sign, then a switch on it) is only what gives the ROM's code; the original is not known.
static inline s32 func_02098820_round(fx32 v) {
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

// A whole number as fx32 through a double.
// REVISIT: the ROM converts the constants at run time (_dfix), which a double local gives; what the original wrote
// is not known.
static inline fx32 Unk_toFx(int a) {
    double d = a << 12;
    return (fx32)(d + 0.5);
}

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_0205383c.cpp (with a bool
// the sine's and the cosine's copies each test the sign, as the ROM does).
static inline int Unk_radToIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// a / b, 0 when b is 0.
static inline fx32 Unk_ratio(fx32 a, fx32 b) {
    if (b == 0) {
        return 0;
    }
    return FX_Div(a, b);
}

// Where between c and p the value k is (0 to 0x1000 inside).
static inline fx32 Unk_cross(fx32 p, fx32 c, fx32 k) {
    fx32 d = p - c;
    fx32 n = k - c;
    if (d == 0) {
        return 0;
    }
    return FX_Div(n, d);
}

static inline fx32 Unk_lerp(fx32 a, fx32 b, fx32 t) {
    return a + (fx32)(((fx64)(b - a) * t + 0x800) >> 12);
}

extern "C" {
BOOL func_ov002_02125124(void* grid, Unk_0210a098* p);
BOOL func_ov002_02124d94(void* grid, Unk_0210a098* p);
s32 func_ov002_0212574c(void* grid);
Unk_0210a098* func_ov002_02124f30(void* grid, Unk_0210a098* p);
void func_ov002_021034cc(Unk_ov002_0212e240* ui, Unk_0210a098* p);
BOOL func_ov002_02125788(void* grid, Unk_0210a098* p, int a, s32 k);
void func_ov002_02125cf8(void* grid, Unk_0210a098* p, int a, s32 k);
void func_ov002_021090bc(Unk_0210a098* p, u8 rot, VecFx32* pos);
Unk_0210a098* func_ov002_02125414(void* grid, VecFx32* pos);
BOOL func_ov002_02124d00(void* grid);
void func_ov002_021096e8(Unk_0210a098* p, VecFx32* pos);
BOOL func_ov002_02105a6c(Unk_ov002_0212e240* ui, s32 x, s32 y, BOOL a);
void func_ov002_02101d0c(Unk_ov002_0212e240* ui, int a);
void func_ov002_02101cd0(Unk_ov002_0212e240* ui, int a);
BOOL func_ov002_02125360(void* grid, VecFx32* pos);
void func_ov002_0210ab34(Unk_0209d25c_58* p, VecFx32* pos, VecFx32* old);
void func_ov002_02125c80(void* grid, VecFx32* pos, int a, int b);
void func_ov002_0212a4fc(void* p, void* grid, Unk_02093828* rec);
void func_ov002_02103554(Unk_ov002_0212e240* ui, Unk_0210a098* p);
void func_ov002_02109394(Unk_0210a098* p, int dir);
void func_ov002_02123db0(Unk_0209d25c_54* p, int a, VecFx32* pos, u8 rot);
void func_ov002_021247a8(Unk_ov002_0212e674* grid, int a);
void func_ov002_02103fbc(Unk_ov002_0212e240* ui);
void cameraManagerSwitchTo(CameraManager* p, int index, int a);
void func_ov002_02115c18(Unk_ov002_0212e598* p);
void func_ov002_02118028(Unk_ov002_02119484* p);
void func_ov002_02103e24(Unk_ov002_0212e240* ui, int a);
void func_ov002_0212647c(Unk_ov002_0212e674* grid);
void func_ov002_02121ee4(Unk_027e0bb8* p);
BOOL func_ov002_02105c3c(Unk_ov002_0212e240* ui, int a);
Unk_027e0bac_Item* cameraManagerGetCamera(CameraManager* p, int index);
void cameraManagerFadeTo(CameraManager* p, s32 a, s32 b);
void func_ov002_02116ee4(Unk_ov002_02119484* p, int a);
void MIi_CpuCopyFast(const void* src, void* dst, u32 size);
}

static inline Unk_ov002_0212e674* Unk_ov002_0212e674_getInstance() {
    if (data_ov002_0212e674 == 0) {
        data_ov002_0212e674 = new Unk_ov002_0212e674();
    }
    return data_ov002_0212e674;
}

static inline Unk_ov002_0212e240* Unk_ov002_0212e240_getInstance() {
    if (data_ov002_0212e240 == 0) {
        data_ov002_0212e240 = new Unk_ov002_0212e240();
    }
    return data_ov002_0212e240;
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// REVISIT: an inline taking the piece gives the ROM's order (the piece read before the table); its name is a
// placeholder for overlay 2's 0x02126e44.
static inline BOOL Unk_0210a098_isE44(Unk_0210a098* p) {
    u32 id = 0;
    for (int i = 0; i < 1; i++) {
        id = p->unk_00;
    }
    return func_ov002_02126e44(data_ov002_0212e678, id);
}

// How high a piece can go (fx32).
static inline fx32 Unk_0210a098_maxHeight(Unk_0210a098* p) {
    void* table = data_ov002_0212e678;
    Unk_02126f2c_Info* info = func_ov002_02126f2c(table, p->unk_04);
    Unk_02126ee4_Entry* e = func_ov002_02126ee4(table, p->unk_00);
    fx32 h = (fx32)(((fx64)Unk_toFx(20 - info->unk_09) * FX32_CONST(8) + 0x800) >> 12);
    if (func_ov002_02126e44(table, p->unk_00)) {
        h = (fx32)((double)((16 - info->unk_09) << 15) + 0.5);
    }
    if (e->unk_38 == 0) {
        h = 0;
    }
    return h;
}

extern "C" void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);
extern "C" void func_ov002_02105b08(Unk_ov002_0212e240* p, fx32 t);

// ---- the unit ----

// EVIDENCE: the puzzle mode (state 0x56): it loads the puzzle "puz/%s/%d" (and "tracks/prebuild%d"), keeps a 20 x 20
//   grid of pieces and runs its test drive in unk_54 (state 0x98's class, overlay 2's Unk_ov002_0212426c, "the
//   puzzle editor's test drive"). Was Unk_0209d25c.
struct PuzzleMode : RaceState {
    s32 unk_48;
    fx32 unk_4C;
    s32 unk_50;
    Unk_0209d25c_54* unk_54;
    Unk_0209d25c_58* unk_58;
    fx32 unk_5C;
    fx32 unk_60;
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    Unk_0209d25c_Vec unk_70;
    Unk_0209d25c_Vec unk_7C;
    s32 unk_88;
    s32 unk_8C;
    Unk_0209d25c_Vec unk_90;
    Unk_0209d25c_Vec unk_9C;
    s32 unk_A8;  // the mode: 0..4
    u8 unk_AC[0xdc - 0xac];
    u8 unk_DC;
    u8 unk_DD;
    s32 unk_E0;
    u8 unk_E4;
    u8 unk_E5;
    u8 unk_E6;
    u8 unk_E7;
    u8 unk_E8;
    Unk_0209d25c_Vec unk_EC;
    u8 unk_F8;
    u8 unk_F9;
    u8 unk_FA;
    u8 unk_FB;
    u8 unk_FC;
    s32 unk_100;  // the state
    Unk_0210a098* unk_104;
    Unk_0210a098* unk_108;
    Unk_0210a098* unk_10C;
    VecFx32 unk_110;
    u8 unk_11C;
    u8 unk_11D;
    u8 unk_11E;
    u8 unk_11F;
    s32 unk_120;
    u8 unk_124;
    Unk_0203fb84_T<Unk_0209d25c_128> unk_128;
    Unk_0203fb84_T<Unk_020578d4> unk_12C;

    PuzzleMode();
    virtual ~PuzzleMode();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void unload(u32 flags);
    virtual void restart(BOOL arg);
    virtual void onFinishLine(int arg);
    virtual void onCheckpoint(int index, int arg);
    virtual BOOL canRestart();

    void func_0209a834(u32 arg);
    Unk_0210a098* pickPiece();
    void lookAtPiece();
    BOOL func_0209a6ec(Unk_0210a098* p);
    void func_0209a588(fx32 h, s32* outX, s32* outZ);
    void func_0209a0a8(int dir);
    BOOL func_02099d98(int a);
    BOOL func_02099b7c();
    BOOL func_020999e0();
    BOOL func_02099864();
    void func_020996a8(int a);
    void func_020994c8(MtxFx43* m);
    void func_02099444();
    void func_020993c0();
    void func_02099398();
    void func_02099304();
    void func_020992bc();
    void func_02099054();
    void func_02098ff8();
    void func_02098f6c();
    void func_02098ee8(int arg);
    void func_02098e98(s32 next, BOOL a, BOOL b);
    void func_02098dd0(s32 slot, BOOL b);
    void func_02098cf0(s32 slot);
    void func_02098c94(fx32 a, int b);
    void func_02098b48(int mode);
    void func_02098ad8();
    void func_02098994(u32 id, BOOL keep);
    BOOL func_02098820(s32 x, s32 y);
    void func_02098704();

    // REVISIT: func_02098e98's body, which vf3 has inline (vf3 comes before it in the source); a placeholder name.
    void next(s32 n, BOOL a, BOOL b) {
        unk_FB = a;
        unk_FC = b;
        func_02091a18(data_020ffc44, b ? 0x3f : 0, a ? 0x3f : 0, 246);
        unk_FA = 1;
        unk_100 = n;
    }
};

PuzzleMode::PuzzleMode()
    : RaceState(0x56), unk_48(0), unk_4C(0x1000), unk_50(0), unk_54(0), unk_58(0), unk_5C(0x5f000), unk_60(0xc000),
      unk_64(0), unk_68(0), unk_70(0x140000, 0, 0x140000), unk_7C(unk_70), unk_88(0x7fffffff), unk_8C(0x7fffffff),
      unk_90(0, 0, 0x1000), unk_9C(0x140000, 0x59a, 0x140000), unk_A8(4), unk_DC(0), unk_DD(0), unk_E0(0), unk_E4(0),
      unk_E5(0), unk_E7(0), unk_F9(0), unk_FB(0), unk_FC(0), unk_100(0x98), unk_104(0), unk_108(0), unk_11D(0),
      unk_11E(0) {
}

PuzzleMode::~PuzzleMode() {
}

#include <nitro/code32.h>
Unk_0203fb84_T<Unk_0209d25c_94> Unk_0209d25c_e598Elem::func_0209d150() {
    return unk_94;
}
#include <nitro/codereset.h>

// .rodata 0x020db3fc: the key masks read by 0x0209a834, two layouts chosen by unk_11E (values from arm9.bin).
// REVISIT: the name is ours and the slot meanings are unknown.
// Not static: overlay 2 reads it too (0x02105af8, 0x02105fc4, 0x02106364 load 0x020db424, its [0][10]).
extern const u32 Unk_0209d25c_keys[2][12];
const u32 Unk_0209d25c_keys[2][12] = {
    {0x80, 0x40, 0x20, 0x10, 8, 0, 0, 4, 0, 0, 0x200, 0x100},
    {2, 0x400, 0x800, 1, 8, 0, 0, 4, 0, 0, 0x100, 0x200},
};

// The current profile record's unk_14[i].
// REVISIT: an inline (the ROM loads i before the record); the name is a placeholder.
static inline s32 Unk_0209d25c_recValue(s32 i) {
    return *(i + ((Unk_02098704_Rec*)saveTables->tables[saveTables->profile * 3].table)->unk_14);
}

// Keeps the camera target inside the grid.
// REVISIT: an inline; the name is a placeholder.
static inline void Unk_0209d25c_clamp(Unk_0209d25c_Vec* v) {
    if (v->x < 0) {
        v->x = 0;
    } else if (v->x > 0x27f000) {
        v->x = 0x27f000;
    }
    if (v->z < 0) {
        v->z = 0;
    } else if (v->z > 0x27f000) {
        v->z = 0x27f000;
    }
}

// Places overlay 2's 0x021149b8 at the camera.
// REVISIT: an inline; the name is a placeholder.
static inline void Unk_0209d25c_toCamera(int b) {
    MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
    func_ov002_021149b8(data_ov002_0212e598, (VecFx32*)&m->_30, b);
}

// The piece under the touch point (searched from 0xa0000 down in 0x8000 steps).
// REVISIT: an inline (its four copies in 0x0209a834 have their own stack slots); the name is a placeholder.
inline Unk_0210a098* PuzzleMode::pickPiece() {
    fx32 h = 0xa0000;
    BOOL done = FALSE;
    Unk_0210a098* p = 0;
    while (!done && p == 0) {
        s32 gx;
        s32 gz;
        func_0209a588(h, &gx, &gz);
        VecFx32 v;
        v.x = Unk_toFx(gx);
        v.y = h;
        v.z = Unk_toFx(gz);
        p = func_ov002_02125414(data_ov002_0212e674, &v);
        h -= 0x8000;
        if (h < 0) {
            done = TRUE;
        }
    }
    return p;
}

// Points unk_70 at the held piece's grid cell, or at unk_9C.
// REVISIT: an inline; the name is a placeholder.
inline void PuzzleMode::lookAtPiece() {
    Unk_0210a098* p = unk_108;
    if (p == 0) {
        p = unk_104;
    }
    if (p != 0) {
        const VecFx32& c = p->getUnk4C();
        unk_70.x = (fx32)(((fx64)c.x * FX32_CONST(32) + 0x800) >> 12);
        unk_70.y = (fx32)(((fx64)c.y * FX32_CONST(8) + 0x800) >> 12);
        unk_70.z = (fx32)(((fx64)c.z * FX32_CONST(32) + 0x800) >> 12);
    } else {
        unk_70.x = unk_9C.x;
        unk_70.y = unk_9C.y;
        unk_70.z = unk_9C.z;
    }
}


void PuzzleMode::enter(int arg) {
    unk_FA = 0;
    Unk_020ffc58* g = data_020ffc58;
    if (arg == 0x70) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        func_ov002_02101e68(ui, 0x15, 0);
        func_ov002_02103e24(ui, 1);
        if (ui->unk_150 >= 0) {
            func_020942c0(g, 6, ui->unk_150, 6, 3, 3);
            data_020f35d0->unk_2C[1] = 1;
            func_020935ac(1, 0x56, 1);
            return;
        }
        func_02091a58(data_020ffc44, 0x3f, 0x3f, 0xf6);
        return;
    }
    func_02091a58(data_020ffc44, 0x3f, 0x3f, 0xf6);
    if (arg == 0x6f) {
        if (Unk_020cf070::func_020cede0() == 0) {
            unk_F9 = 1;
            next(0x71, 1, 1);
        } else if (Unk_020cf070::func_020cede0() == 1) {
            unk_F9 = 0;
            next(0x70, 1, 1);
        } else if (Unk_020cf070::func_020cede0() == 2) {
            Unk_ov002_0212e240* ui = data_ov002_0212e240;
            unk_F9 = 0;
            func_ov002_02101e68(ui, 0x15, 0);
            func_ov002_02103e24(ui, 1);
        }
        return;
    }
    if (arg == 0x50 || arg == 0x56) {
        if (!unk_E4 && unk_E6) {
            unk_54->unk_46 = 1;
        }
        if (unk_E5) {
            return;
        }
        func_ov002_02103e24(data_ov002_0212e240, 1);
        return;
    }
    data_ov002_0212e244 = 1;
    if (arg == 0x55) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        if (!unk_F8) {
            func_020996a8(1);
            func_ov002_02101e68(ui, 0x15, 0);
            func_ov002_02103e24(ui, 1);
            if (!unk_F9) {
                return;
            }
            unk_F9 = 0;
            next(0x70, 1, 1);
            return;
        }
        next(5, 1, 1);
        return;
    }
    if (arg == 0x71) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        if (!unk_F8) {
            if (ui->unk_14C >= 0) {
                func_02098dd0((u8)ui->unk_14C, 1);
                ui->unk_14C = -1;
                return;
            }
            func_020996a8(1);
            func_ov002_02101e68(ui, 0x15, 0);
            func_ov002_02103e24(ui, 1);
            if (!unk_F9) {
                return;
            }
            unk_F9 = 0;
            if (Unk_020cabfc::func_020ca7bc()) {
                return;
            }
            next(0x70, 1, 1);
            return;
        }
        if (Unk_020cabfc::func_020ca7bc()) {
            next(0x6b, 1, 1);
            return;
        }
        if (ui->unk_14C >= 0) {
            func_02098dd0((u8)ui->unk_14C, 1);
            ui->unk_14C = -1;
            return;
        }
        next(5, 1, 1);
        return;
    }
    if (arg == 0x6a) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        if (ui->unk_148) {
            restart(1);
            func_02098704();
        }
        func_ov002_02101e68(ui, 0x15, 0);
        func_ov002_02103e24(ui, 1);
        return;
    }
    if (arg == 0x6d) {
        func_ov002_02103e24(data_ov002_0212e240, 1);
        return;
    }
    if (arg == 0x97) {
        func_ov002_02103e24(data_ov002_0212e240, 1);
        return;
    }
    if (arg == 0x6e) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        if (ui->unk_149) {
            func_02099054();
            return;
        }
        func_ov002_02101e68(ui, 0x15, 0);
        func_ov002_02103e24(ui, 1);
        return;
    }
    if (arg == 0x2c) {
        Unk_027e0bb4_Elem* it = func_ov002_02120074(data_027e0bb4);
        if (data_ov002_0212e598->unk_24A4 == 2) {
            it->vf4(0);
            unk_E5 = 0;
            unk_54->unk_46 = 0;
            func_02099054();
            return;
        }
        it->vf8();
        for (s32 i = 0; i < (s32)data_027e0bb4->unk_00.size(); i++) {
            data_027e0bb4->unk_00[i]->vf4(0);
        }
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        func_ov002_02116eb4(Unk_ov002_02119484_getInstance(), 0);
        Unk_ov002_0212e5c0* q = data_ov002_0212e5c0;
        func_ov002_0211b50c(q);
        func_ov002_0211b320(q);
        unk_54->unk_46 = 1;
        return;
    }
    if (arg == 0x2d) {
        Unk_027e0bb4_Elem* it = func_ov002_02120074(data_027e0bb4);
        it->vf8();
        it->vf4(0);
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        func_ov002_02116eb4(Unk_ov002_02119484_getInstance(), 0);
        Unk_ov002_0212e5c0* q = data_ov002_0212e5c0;
        func_ov002_0211b50c(q);
        func_ov002_0211b320(q);
        unk_54->unk_46 = 1;
        return;
    }
    if (arg == 0x6b) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        switch (((Unk_0209d25c_Dlg*)stateMachine->getState(0x6b))->unk_B4) {
        case 0:
            unk_F8 = 1;
            next(0x71, 1, 1);
            return;
        case 1:
            next(5, 1, 1);
            return;
        case 2:
            func_ov002_02101e68(ui, 0x15, 0);
            func_ov002_02103e24(ui, 1);
            return;
        }
        return;
    }
    if (arg == 0x6c) {
        Unk_ov002_0212e240* ui = data_ov002_0212e240;
        switch (((Unk_0209d25c_Dlg*)stateMachine->getState(0x6c))->unk_B4) {
        case 1:
            next(5, 1, 1);
            return;
        case 0:
        case 2:
            func_ov002_02101e68(ui, 0x15, 0);
            func_ov002_02103e24(ui, 1);
            return;
        }
        return;
    }
    data_020e54c4->vf4(1);
    unk_11E = ((Unk_02098704_Rec*)saveTables->tables[saveTables->profile * 3].table)->unk_0C == 0;
    unk_E4 = g->unk_10 == 7;
    Unk_ov002_0212e674_getInstance();
    unk_54 = 0;
    unk_A8 = 4;
    unk_DC = 0;
    unk_DD = 0;
    unk_E0 = 0;
    unk_E5 = 0;
    unk_E6 = 0;
    unk_E7 = 0;
    unk_11D = 0;
    unk_F8 = 0;
    unk_108 = 0;
    unk_10C = 0;
    unk_104 = 0;
    unk_E8 = 0;
    unk_70.x = 0x140000;
    unk_70.y = 0;
    unk_70.z = 0x140000;
    unk_9C.x = 0x140000;
    unk_9C.y = 0x59a;
    unk_9C.z = 0x140000;
    unk_5C = 0x5f000;
    unk_60 = 0xc000;
    unk_64 = 0;
    unk_68 = 0;
    CameraManager* items = cameraManager;
    // REVISIT: the loop is a stand-in for whatever control flow put the index's load first (compiler notes,
    // "Argument before the object").
    s32 idx = 0;
    for (int i = 0; i < 1; i++) {
        idx = g->unk_20;
    }
    s32 v = Unk_0209d25c_recValue(idx);
    unk_6C = 2;
    if (v == 0) {
        unk_6C = 1;
    } else if (v == 1) {
        unk_6C = 3;
    }
    unk_128 = new Unk_0209d25c_128(this);
    unk_12C = new elVisualParticle();
    // REVISIT: unk_128 is the particle's system; read through casts.
    Unk_02077374_Sys* sys = (Unk_02077374_Sys*)unk_128.ptr;
    elVisualParticle* part = (elVisualParticle*)unk_12C.ptr;
    part->unk_18 = sys;
    // REVISIT: the ROM sets unk_28..unk_30 as one vector (through its address).
    *(Unk_0209d25c_Vec*)&((elVisualParticle*)unk_12C.ptr)->unk_28 = Unk_0209d25c_Vec(0x1000, 0x1000, 0x1000);
    unk_12C->unk_10 = 1;
    unk_12C->unk_08 = 4;
    ((elVisualParticle*)unk_12C.ptr)->unk_34 = 1;
    data_020f35e0->func_0203dc64(0)->func_02057ba4(unk_12C.ptr);
    data_020f35e0->func_0203dc64(0)->func_020578f0();
    Unk_02093828* rec = &data_ov002_0212e598->unk_0004;
    rec->func_02093808(1, 0, g->unk_20, g->unk_24, 2);
    rec->unk_01 = 0;
    func_ov002_0211b320(data_ov002_0212e5c0);
    if (!unk_E4) {
        unk_54 = new Unk_ov002_0212426c();
    } else {
        unk_54 = new Unk_020b1410();
    }
    for (s32 i = 0; i < (s32)data_027e0bb4->unk_00.size(); i++) {
        data_027e0bb4->unk_00[i]->vf4(0);
    }
    Unk_ov002_0212e240_getInstance();
    data_ov002_0212e240->unk_000 = this;
    func_ov002_02104000(data_ov002_0212e240);
    if (unk_58 != 0) {
        func_ov002_0210a774(unk_58);
    } else {
        unk_58 = new Unk_0209d25c_58();
    }
    func_02098b48(3);
    unk_11F = data_020e54c0->vf9();
    cameraManagerSwitchTo(items, 5, 1);
    func_ov002_02116eb4(Unk_ov002_02119484_getInstance(), 0);
    func_020996a8(1);
    unk_124 = 0;
    std::vector<u32> list;
    if (unk_E4) {
        func_ov002_0211b318(data_ov002_0212e5c0);
        char name[200];
        snprintf(name, 200, "puz/%s/%d", func_02094bb4(g), g->unk_2C);
        func_ov002_0212a9d8(data_ov002_0212e778, rec, name, &list);
        func_ov002_0212632c(data_ov002_0212e674, &list, 1);
        func_ov002_02123d88(unk_54);
        Unk_0209d25c_toCamera(1);
        Unk_0209d25c_e598Elem* e = func_ov002_02113e48(data_ov002_0212e598);
        if (e != 0) {
            func_ov002_02120d64(data_027e0bb8, e->func_0209d150().ptr);
            unk_9C = e->getUnk28();
            Unk_0210a098* p = unk_108;
            if (p == 0) {
                p = unk_104;
            }
            if (p != 0) {
                const VecFx32& c = p->getUnk4C();
                unk_70.x = (fx32)(((fx64)c.x * FX32_CONST(32) + 0x800) >> 12);
                unk_70.y = (fx32)(((fx64)c.y * FX32_CONST(8) + 0x800) >> 12);
                unk_70.z = (fx32)(((fx64)c.z * FX32_CONST(32) + 0x800) >> 12);
            } else {
                unk_70.x = unk_9C.x;
                unk_70.y = unk_9C.y;
                unk_70.z = unk_9C.z;
            }
            func_020996a8(1);
        }
    } else if (g->unk_2C < 0) {
        char name[50];
        snprintf(name, 50, "tracks/prebuild%d", g->unk_20);
        func_ov002_0212a9d8(data_ov002_0212e778, rec, name, &list);
        func_ov002_0212632c(data_ov002_0212e674, &list, 0);
        func_ov002_02123d88(unk_54);
        Unk_0209d25c_toCamera(1);
        func_02098704();
    } else {
        func_02098cf0(g->unk_2C);
    }
    func_020996a8(1);
    Unk_0209d25c_toCamera(0);
}

void PuzzleMode::leave(int arg) {
}

void PuzzleMode::unload(u32 flags) {
    if (unk_58 != 0) {
        delete unk_58;
    }
    unk_58 = 0;
    if (unk_54 != 0) {
        delete unk_54;
    }
    unk_54 = 0;
    if (unk_104 != 0) {
        delete unk_104;
    }
    unk_104 = 0;
    data_020f35e0->func_0203dc64(0)->func_02057a10(unk_12C);
    unk_12C = 0;
    unk_128 = 0;
    delete data_ov002_0212e674;
    data_ov002_0212e674 = 0;
    delete data_ov002_0212e240;
    data_ov002_0212e240 = 0;
}

void PuzzleMode::restart(BOOL arg) {
    if (unk_E5 == 0) {
        unk_108 = 0;
        unk_10C = 0;
        unk_EC.x = 0;
        unk_EC.y = 0;
        unk_EC.z = 0;
        unk_E8 = 0;
        func_ov002_0212547c(data_ov002_0212e674, 0);
        func_ov002_0210a774(unk_58);
        unk_124 = 1;
        data_ov002_0212e598->unk_0004.func_02093648(0);
        data_ov002_0212e598->unk_0004.func_020935fc(0xff);
        data_020e54c4->vf40();
        Unk_020dec44_T<Unk_020debe8>::s_instance->vf16();
        return;
    }
    unk_54->restart(arg);
}

void PuzzleMode::onCheckpoint(int index, int arg) {
    if (unk_E4 || unk_54->unk_59) {
        unk_54->onCheckpoint(index, arg);
    }
}

void PuzzleMode::onFinishLine(int arg) {
    if (unk_E4 || unk_54->unk_59) {
        unk_54->onFinishLine(arg);
    }
}

void PuzzleMode::update(int arg) {
    unk_120++;
    if (unk_FA) {
        if (data_020ffc44->unk_1D) {
            return;
        }
        if (unk_FB) {
            func_ov002_02103fbc(data_ov002_0212e240);
        }
        if (unk_FC) {
            func_ov002_02103f2c(data_ov002_0212e240);
        }
        if (unk_100 == 5) {
            data_020f35d0->unk_2C[1] = 1;
            func_020935ac(0, 5, 1);
            return;
        }
        stateMachine->setNextState(unk_100);
        return;
    }
    if (unk_E5) {
        unk_E5 = unk_54->unk_46 == 0;
        if (!unk_E5 || unk_E6) {
        unk_E5 = 0;
        unk_E6 = 0;
        if (unk_54->unk_59) {
            Unk_02093828* rec = &data_ov002_0212e598->unk_0004;
            s32 v = data_020ffc58->unk_18;
            if (rec->unk_10 == 0 || v < rec->unk_10) {
                rec->func_02093648(v);
            }
        }
        func_ov002_02120074(data_027e0bb4)->vf4(0);
        func_ov002_021247a8(data_ov002_0212e674, 1);
        MIi_CpuCopyFast(unk_AC, cameraManagerGetCamera(cameraManager, 5)->vf8(), 0x30);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        func_ov002_02115c18(data_ov002_0212e598);
        func_ov002_02118028(Unk_ov002_02119484_getInstance());
        func_ov002_02103e24(data_ov002_0212e240, 1);
        func_020996a8(1);
        // REVISIT: the second camera pointer as a named local of an inner block: it then takes sp+0 and the first
        // call's temporary sp+4, as in the ROM; as two temporaries they are slotted in creation order.
        MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
        func_ov002_021149b8(data_ov002_0212e598, (VecFx32*)&m->_30, 0);
        Unk_020dd464* gm = data_027e04a0;
        if (gm->unk_008 != 0) {
            gm->func_01ff8484((Unk_020538ec*)gm->unk_008, 0);
        }
        {
        Unk_0203fb84_T<Unk_02057d90> c = data_020f35e0->func_0203dc64(0);
        m = &c->unk_28->unk_28;
        }
        func_ov002_021149b8(data_ov002_0212e598, (VecFx32*)&m->_30, 1);
        func_02098b48(3);
        } else {
            unk_54->update(arg);
        }
        return;
    }
    func_ov002_0212647c(data_ov002_0212e674);
    func_ov002_02121ee4(data_027e0bb8);
    if (!func_ov002_02105c3c(data_ov002_0212e240, arg)) {
        func_0209a834(arg);
    }
    MtxFx43 m;
    MTX_Identity43(&m);
    m._31 = -0x4fff;
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    data_020f5728->func_0205af28(&m);
    Unk_ov002_0212e240* ui = data_ov002_0212e240;
    if (ui->unk_008 != 0 && ui->unk_008->unk_08->unk_4F) {
        unk_128->unk_18 = 1;
        Unk_0209d25c_128* c = unk_128;
        c->unk_1C.x = unk_9C.x;
        c->unk_1C.y = unk_9C.y;
        c->unk_1C.z = unk_9C.z;
    }
}
void PuzzleMode::func_0209a834(u32 arg) {
    BOOL moved;
    BOOL place;
    BOOL ok;
    Unk_020f35d0* snd;
    Unk_ov002_0212e240* ui;
    fx32 dt;
    fx32 speed;
    // REVISIT: the grid as a struct's field: it is then slotted after the scalars of the inner blocks (sp+36), as in
    // the ROM; as a plain pointer it takes the first slot.
    struct { void* p; } grid;
    Unk_020e54c0* in;
    s32 x;
    s32 y;
    s32 gx;
    s32 gz;
    in = data_020e54c0;
    grid.p = data_ov002_0212e674;
    snd = data_020f35d0;
    ui = data_ov002_0212e240;
    moved = TRUE;
    place = FALSE;
    double d = arg << 12;
    dt = (fx32)(((fx64)(fx32)(d + 0.5) * 0x44 + 0x800) >> 12);
    if (!in->vf9()) {
        goto released;
    }
    {
        y = 0;
        in->vf10(0, &x, &y);
        if (in->vf2(Unk_0209d25c_keys[unk_11E][10])) {
            s32 mode = unk_A8;
            if (mode == 2 || mode == 4 || (mode == 1 && unk_104 == 0 && !unk_E7) || (mode == 3 && !unk_E8) ||
                mode == 0) {
                if (func_ov002_02105a6c(ui, x, y, 1)) {
                    unk_11F = in->vf9();
                    func_ov002_02101d0c(ui, 0);
                    return;
                }
                if (unk_88 != 0x7fffffff) {
                    fx32 k = (fx32)(((fx64)dt * FX32_ONE + 0x800) >> 12);
                    unk_64 = unk_64 + (fx32)(((fx64)k * Unk_toFx(unk_88 - x) + 0x800) >> 12);
                    unk_68 = unk_68 - (fx32)(((fx64)k * Unk_toFx(y - unk_8C) + 0x800) >> 12);
                    if (unk_68 > 0x800) {
                        unk_68 = 0x800;
                    }
                    if (unk_68 < -0x7ff) {
                        unk_68 = -0x7ff;
                    }
                }
                func_020996a8(1);
                unk_88 = x;
                unk_8C = y;
                unk_11F = in->vf9();
                func_ov002_02101d0c(ui, 0);
                return;
            }
        }
        unk_88 = x;
        unk_8C = y;
    }
    ok = TRUE;
    if (func_ov002_02105a6c(ui, unk_88, unk_8C, ok)) {
        ok = FALSE;
        if (unk_A8 == 1) {
            Unk_0210a098* p = unk_104;
            if (p != 0) {
                delete p;
                unk_104 = 0;
            }
        }
    }
    if (unk_A8 == 3) {
        if (!ok) {
            unk_11F = in->vf9();
            return;
        }
        if (unk_108 == 0 && unk_10C == 0) {
            unk_10C = pickPiece();
            if (unk_10C != 0 && unk_10C->unk_9F) {
                unk_10C = 0;
            }
        } else if (unk_10C != 0) {
            Unk_0210a098* p = pickPiece();
            if (p != 0 && p->unk_9F) {
                p = 0;
            }
            unk_10C = p;
        } else if (unk_108 != 0) {
            if (unk_11F == 0) {
                Unk_0210a098* p = pickPiece();
                if (p != 0 && !p->unk_9F) {
                    if (p != unk_108) {
                        unk_108 = 0;
                        unk_10C = p;
                        unk_E8 = 1;
                        func_ov002_021039a0(ui, 0);
                        unk_11F = in->vf9();
                        return;
                    }
                    const Unk_0209d25c_Vec& pp = unk_108->getUnk28();
                    fx32 px = pp.x;
                    fx32 pz = pp.z;
                    func_0209a588(pp.y, &gx, &gz);
                    unk_EC.x = px - Unk_toFx(gx);
                    unk_EC.y = 0;
                    unk_EC.z = pz - Unk_toFx(gz);
                } else {
                    unk_9C = unk_108->getUnk28();
                    unk_EC.x = 0;
                    unk_EC.y = 0;
                    unk_EC.z = 0;
                    unk_108 = 0;
                    unk_10C = 0;
                    func_ov002_021039a0(ui, 0);
                    unk_11F = in->vf9();
                    return;
                }
            } else {
                unk_E8 = 1;
                const Unk_0209d25c_Vec& pp = unk_108->getUnk28();
                fx32 px = pp.x;
                fx32 py = pp.y;
                fx32 pz = pp.z;
                func_0209a588(py, &gx, &gz);
                s32 nx = (unk_EC.x + Unk_toFx(gx)) >> 12;
                gx = nx;
                s32 nz = (unk_EC.z + Unk_toFx(gz)) >> 12;
                gz = nz;
                if (px != Unk_toFx(nx) || pz != Unk_toFx(nz)) {
                    func_ov002_021039a0(ui, 0);
                    if (ui->unk_074 != 26) {
                        func_ov002_02101e68(ui, 26, 0);
                    }
                    func_ov002_021096e8(unk_108, &unk_9C);
                    if (unk_120 >= 5) {
                        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
                        unk_120 = 0;
                    }
                } else if (py != unk_9C.y) {
                    func_ov002_021096e8(unk_108, &unk_9C);
                }
            }
        }
    } else {
        func_0209a588(unk_9C.y, &gx, &gz);
    }
    if (ok) {
        ok = func_02098820(gx / 32, gz / 32);
    }
    if (!ok) {
        goto done;
    }
    if (unk_E7 && unk_104 == 0) {
        func_ov002_02101e68(data_ov002_0212e240, 23, 0);
        unk_104 = new Unk_0210a098(-1, &unk_9C, 0);
        unk_EC.x = 0;
        unk_EC.y = 0;
        unk_EC.z = 0;
    }
    if (unk_9C.x == Unk_toFx(gx) && unk_9C.z == Unk_toFx(gz) &&
        (unk_A8 != 0 || func_ov002_02125360(grid.p, &unk_9C)) && (unk_A8 != 2 || unk_11F)) {
        goto done;
    }
    {
        VecFx32 old;
        old.x = unk_9C.x;
        old.y = unk_9C.y;
        old.z = unk_9C.z;
        unk_9C.x = Unk_toFx(gx);
        unk_9C.z = Unk_toFx(gz);
        if (unk_A8 == 0) {
            if (func_ov002_02124d00(grid.p)) {
                goto done;
            }
            if (data_020ffc58->unk_20 == 2) {
                u8 t = unk_58->unk_02;
                if (t == 0) {
                    unk_9C.y = 0;
                    unk_60 = 0xc000;
                    unk_70.y = 0;
                } else if (t == 45 && unk_9C.y > 0x78000) {
                    unk_9C.y = 0x7859a;
                    unk_60 = unk_9C.y + 0xc000;
                    unk_70.y = unk_9C.y;
                }
            }
            func_ov002_0210ab34(unk_58, &unk_9C, &old);
            snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
            goto done;
        }
    }
    if (unk_A8 == 1) {
        if (unk_104 == 0) {
            Unk_ov002_0212e240* u = data_ov002_0212e240;
            s32 id = u->unk_12C;
            if (id != 0) {
                func_ov002_02101e68(u, 22, 0);
                func_02098994(id, 0);
                data_ov002_0212e240->unk_12C = 0;
                unk_EC = unk_104->getUnk40();
            }
        }
        if (unk_104 != 0) {
            s32 nx;
            s32 nz;
            const Unk_0209d25c_Vec& pp = unk_104->getUnk28();
            fx32 px = pp.x;
            fx32 pz = pp.z;
            nx = (unk_EC.x + Unk_toFx(gx)) >> 12;
            gx = nx;
            nz = (unk_EC.z + Unk_toFx(gz)) >> 12;
            gz = nz;
            if (px != Unk_toFx(nx) || pz != Unk_toFx(nz)) {
                Unk_0209d25c_Vec v = unk_9C - unk_EC;
                func_ov002_021096e8(unk_104, &v);
            }
        }
        if (unk_120 >= 5) {
            snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
            unk_120 = 0;
        }
        goto done;
    }
    if (unk_A8 != 2) {
        goto done;
    }
    if (!func_ov002_02125360(grid.p, &unk_9C)) {
        goto done;
    }
    {
        Unk_0210a098* q = func_ov002_02125414(grid.p, &unk_9C);
        if (q->unk_9F) {
            goto done;
        }
        func_ov002_021034cc(data_ov002_0212e240, q);
    }
    func_ov002_02125c80(grid.p, &unk_9C, 1, 0);
    unk_124 = 1;
    data_ov002_0212e598->unk_0004.func_02093648(0);
    data_ov002_0212e598->unk_0004.func_020935fc(0xff);
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_3C);
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
    goto done;

released:
    unk_88 = 0x7fffffff;
    unk_8C = 0x7fffffff;
    if (unk_E7) {
        func_02099054();
        unk_11F = in->vf9();
        return;
    }
    if (unk_A8 == 1) {
        if (unk_104 == 0) {
            goto done;
        }
        func_ov002_02101e68(data_ov002_0212e240, 0, 0);
        if (!func_0209a6ec(unk_104)) {
            delete unk_104;
        } else {
            unk_108 = unk_104;
            unk_110 = unk_108->getUnk28();
            unk_11C = unk_108->unk_9C;
            unk_9C = unk_104->getUnk28();
        }
        unk_104 = 0;
        lookAtPiece();
        func_020996a8(1);
        unk_11F = in->vf9();
        return;
    }
    if (unk_A8 == 0) {
        if (unk_11F && unk_58->unk_01) {
            lookAtPiece();
            func_020996a8(1);
            unk_124 = 1;
            data_ov002_0212e598->unk_0004.func_02093648(0);
            data_ov002_0212e598->unk_0004.func_020935fc(0xff);
        }
        func_ov002_0210a774(unk_58);
        goto done;
    }
    if (unk_A8 != 3) {
        goto done;
    }
    if (unk_10C != 0) {
        unk_108 = unk_10C;
        unk_110 = unk_108->getUnk28();
        unk_11C = unk_108->unk_9C;
        unk_10C = 0;
        unk_E8 = 0;
        func_ov002_021039a0(ui, 1);
        func_ov002_02101d0c(ui, 0);
        func_ov002_02101e68(ui, 25, 0);
        unk_9C = unk_108->getUnk28();
        lookAtPiece();
        func_020996a8(1);
        unk_11F = in->vf9();
        return;
    }
    if (!unk_11F || unk_108 == 0) {
        goto done;
    }
    if (unk_110.x != unk_9C.x || unk_110.y != unk_9C.y || unk_110.z != unk_9C.z || unk_11C != unk_108->unk_9C) {
        if (!func_02099864()) {
            func_ov002_021090bc(unk_108, unk_11C, &unk_110);
            unk_9C = unk_108->getUnk28();
            Unk_020f35d0* s2 = data_020f35d0;
            s2->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
        }
        lookAtPiece();
        func_020996a8(1);
    }
    func_ov002_021039a0(ui, 1);
    func_ov002_02101e68(ui, 25, 0);
    unk_E8 = 0;
    unk_11F = in->vf9();
    return;

done:
    unk_11F = in->vf9();
    speed = (fx32)(((fx64)FX_Div(unk_5C - 0x28000, 0x6e000) * 0xd2000 + 0x800) >> 12) + 0x41000;
    speed = (fx32)(((fx64)speed * dt + 0x800) >> 12);
    unk_E0 = 0;
    if (in->vf2(Unk_0209d25c_keys[unk_11E][10])) {
        if (unk_104 != 0 || unk_108 != 0) {
            unk_E0 = 3;
        } else {
            unk_E0 = 4;
        }
        if (unk_104 == 0 && !unk_E7) {
            func_ov002_02101cd0(ui, 1);
        }
    } else {
        func_ov002_02101cd0(ui, 0);
    }
    if (in->vf4(Unk_0209d25c_keys[unk_11E][0])) {
        switch (unk_E0) {
        case 3:
        case 4:
            place = func_020999e0();
            moved = FALSE;
            break;
        }
    } else if (in->vf2(Unk_0209d25c_keys[unk_11E][0])) {
        if (unk_E0 == 0) {
            unk_70 += Unk_0209d25c_Vec((fx32)(((fx64)unk_90.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)unk_90.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)unk_90.z * speed + 0x800) >> 12));
            Unk_0209d25c_clamp(&unk_70);
        }
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][1])) {
        switch (unk_E0) {
        case 3:
        case 4:
            place = func_02099b7c();
            moved = FALSE;
            break;
        }
    } else if (in->vf2(Unk_0209d25c_keys[unk_11E][1])) {
        if (unk_E0 == 0) {
            unk_70 -= Unk_0209d25c_Vec((fx32)(((fx64)unk_90.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)unk_90.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)unk_90.z * speed + 0x800) >> 12));
            Unk_0209d25c_clamp(&unk_70);
        }
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][2])) {
        if (unk_E0 == 3 && (unk_104 != 0 || unk_108 != 0)) {
            func_0209a0a8(0);
        }
    } else if (in->vf2(Unk_0209d25c_keys[unk_11E][2])) {
        if (unk_E0 == 0) {
            Unk_0209d25c_Vec side((fx32)((0x800 - (fx64)unk_90.z * FX32_ONE) >> 12), 0,
                                  (fx32)(((fx64)unk_90.x * FX32_ONE + 0x800) >> 12));
            unk_70 += Unk_0209d25c_Vec((fx32)(((fx64)side.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.z * speed + 0x800) >> 12));
            Unk_0209d25c_clamp(&unk_70);
        }
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][3])) {
        if (unk_E0 == 3 && (unk_104 != 0 || unk_108 != 0)) {
            func_0209a0a8(1);
        }
    } else if (in->vf2(Unk_0209d25c_keys[unk_11E][3])) {
        if (unk_E0 == 0) {
            Unk_0209d25c_Vec side((fx32)((0x800 - (fx64)unk_90.z * FX32_ONE) >> 12), 0,
                                  (fx32)(((fx64)unk_90.x * FX32_ONE + 0x800) >> 12));
            unk_70 -= Unk_0209d25c_Vec((fx32)(((fx64)side.x * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.y * speed + 0x800) >> 12),
                                       (fx32)(((fx64)side.z * speed + 0x800) >> 12));
            Unk_0209d25c_clamp(&unk_70);
        }
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][5])) {
        if (!in->vf2(Unk_0209d25c_keys[unk_11E][11])) {
            func_02099054();
            return;
        }
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][4])) {
        if (in->vf2(Unk_0209d25c_keys[unk_11E][11])) {
            return;
        }
        if (!unk_E4) {
            unk_108 = 0;
            unk_10C = 0;
            data_020ffc48->vf3();
            func_ov002_0210faa0(data_ov002_0212e518);
            Unk_ov002_0212e598* p598 = data_ov002_0212e598;
            func_ov002_02114368(p598, data_ov002_0212e674, 0);
            func_ov002_02113d18(p598);
            func_ov002_02113844(p598);
            stateMachine->setNextState(110);
            func_ov002_02103f2c(data_ov002_0212e240);
            return;
        }
        func_ov002_02103fdc(data_ov002_0212e240);
        stateMachine->setNextState(80);
        return;
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][6])) {
        lookAtPiece();
        func_020996a8(1);
    } else if (in->vf4(Unk_0209d25c_keys[unk_11E][7])) {
        unk_DC = !unk_DC;
        unk_128->unk_19 = unk_DC;
    } else {
        moved = FALSE;
    }
    if (moved) {
        func_020996a8(1);
    }
    if (place && unk_104 != 0) {
        // REVISIT: the new piece's move written out here (not an inline helper): its vector is then a block local of
        // this function, slotted before the pieces' search vectors that the inline pickPiece adds (sp+132), as in the
        // ROM. The second test is the ROM's.
        if (unk_104 != 0) {
            Unk_0209d25c_Vec v = unk_9C - unk_EC;
            func_ov002_021096e8(unk_104, &v);
        }
    }
    if (in->vf4(0x2000)) {
        func_ov002_0212a4fc(data_ov002_0212e778, grid.p, &data_ov002_0212e598->unk_0004);
    }
    MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
    func_ov002_021149b8(data_ov002_0212e598, (VecFx32*)&m->_30, 0);
}

BOOL PuzzleMode::func_0209a6ec(Unk_0210a098* p) {
    s32 k;
    BOOL ok;
    Unk_020f35d0* snd = data_020f35d0;
    void* grid = data_ov002_0212e674;
    Unk_ov002_0212e240* ui = data_ov002_0212e240;
    if (func_ov002_02124d00(grid)) {
        return FALSE;
    }
    if (!func_ov002_02125124(grid, p)) {
        return FALSE;
    }
    if (unk_E4 && func_ov002_02124d94(grid, p)) {
        return FALSE;
    }
    k = func_ov002_0212574c(grid);
    ok = TRUE;
    if (func_ov002_02124f30(grid, p)) {
        for (Unk_0210a098* q = func_ov002_02124f30(grid, p); q != 0; q = func_ov002_02124f30(grid, p)) {
            if (q->unk_9F) {
                ok = FALSE;
                break;
            }
            func_ov002_021034cc(ui, q);
            if (!func_ov002_02125788(grid, q, 1, k)) {
                break;
            }
        }
    }
    if (ok) {
        func_ov002_02125cf8(grid, p, 1, k);
        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_38);
        func_ov002_02103554(ui, p);
        func_ov002_021039a0(ui, 1);
        func_02098b48(3);
    } else {
        return FALSE;
    }
    unk_124 = 1;
    data_ov002_0212e598->unk_0004.func_02093648(0);
    data_ov002_0212e598->unk_0004.func_020935fc(0xff);
    return TRUE;
}

void PuzzleMode::func_0209a588(fx32 h, s32* outX, s32* outZ) {
    Unk_020538ec* cam = data_020f35e0->func_0203dc64(0)->unk_28;
    Unk_0209d25c_Vec nearPos;
    Unk_0209d25c_Vec farPos;
    data_020e54c4->vf7((u32)cam, unk_88, unk_8C, &nearPos, &farPos);
    fx64c t = FX_DivFx64c(nearPos.y - h, nearPos.y - farPos.y);
    Unk_0209d25c_Vec hit = (farPos - nearPos) * t;
    hit += nearPos;
    s32 x = func_02098820_round(hit.x);
    s32 z = func_02098820_round(hit.z);
    x += x >= 0 ? 16 : -16;
    z += z >= 0 ? 16 : -16;
    *outX = x / 32 * 32;
    *outZ = z / 32 * 32;
}

void PuzzleMode::func_0209a0a8(int dir) {
    Unk_0210a098* p = unk_108;
    if (p == 0) {
        p = unk_104;
    }
    if (p == 0) {
        return;
    }
    Unk_0209d25c_Vec pos;
    pos = p->getUnk28();
    Unk_0209d25c_Vec off(unk_EC);
    void* grid = data_ov002_0212e674;
    void* table = data_ov002_0212e678;
    BOOL square = TRUE;
    BOOL wide = FALSE;
    if (p->unk_00 != -1) {
        Unk_02126f2c_Info* info = func_ov002_02126f2c(table, func_ov002_02126ee4(table, p->unk_00)->unk_04);
        square = info->unk_08 == info->unk_0A;
        wide = info->unk_0A > info->unk_08;
    }
    if (!square) {
        u8 rot = p->unk_9C;
        if (wide) {
            if (rot == 0 || rot == 3) {
                Unk_0209d25c_Vec v = p->getUnk28() + p->getUnk40();
                func_ov002_021096e8(p, &v);
            } else {
                Unk_0209d25c_Vec v = p->getUnk28() - p->getUnk40();
                func_ov002_021096e8(p, &v);
            }
        } else if (rot <= 1) {
            Unk_0209d25c_Vec v = p->getUnk28() + p->getUnk40();
            func_ov002_021096e8(p, &v);
        } else {
            Unk_0209d25c_Vec v = p->getUnk28() - p->getUnk40();
            func_ov002_021096e8(p, &v);
        }
    }
    func_ov002_02109394(p, dir);
    if (!square) {
        u8 rot = p->unk_9C;
        if (wide) {
            if (rot == 3 || rot == 0) {
                Unk_0209d25c_Vec v = p->getUnk28() - p->getUnk40();
                func_ov002_021096e8(p, &v);
            } else {
                Unk_0209d25c_Vec v = p->getUnk28() + p->getUnk40();
                func_ov002_021096e8(p, &v);
            }
        } else if (rot == 2 || rot == 3) {
            Unk_0209d25c_Vec v = p->getUnk28() + p->getUnk40();
            func_ov002_021096e8(p, &v);
        } else {
            Unk_0209d25c_Vec v = p->getUnk28() - p->getUnk40();
            func_ov002_021096e8(p, &v);
        }
        if (unk_EC.lenSq() != 0) {
            if (unk_108 != 0) {
                const Unk_0209d25c_Vec& pp = p->getUnk28();
                fx32 px = pp.x;
                fx32 pz = pp.z;
                s32 gx;
                s32 gz;
                func_0209a588(pp.y, &gx, &gz);
                unk_EC.x = px - (fx32)((double)(gx << 12) + 0.5);
                unk_EC.y = 0;
                unk_EC.z = pz - (fx32)((double)(gz << 12) + 0.5);
            } else if (rot == 0 || rot == 3) {
                unk_EC = p->getUnk40();
            } else {
                unk_EC = -p->getUnk40();
            }
        }
    }
    if (!func_ov002_02125124(grid, p)) {
        Unk_020f35d0* snd = data_020f35d0;
        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_1C);
        func_ov002_02109394(p, dir == 0);
        if (square) {
            return;
        }
        func_ov002_021096e8(p, &pos);
        unk_EC = off;
        return;
    }
    if (!square) {
        unk_9C = p->getUnk28();
    }
    if (unk_11F == 0 && unk_108 != 0) {
        if (!func_02099864()) {
            func_ov002_021090bc(unk_108, unk_11C, &unk_110);
            unk_9C = unk_108->unk_28;
            unk_EC = off;
            Unk_020f35d0* snd = data_020f35d0;
            snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
            return;
        }
        unk_124 = 1;
        data_ov002_0212e598->unk_0004.func_02093648(0);
        data_ov002_0212e598->unk_0004.func_020935fc(0xff);
    }
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_40);
}

// Unk_0210a098_isE44 with the table the caller already holds (0x02099d98).
// REVISIT: the same stand-in: the one-trip loop makes the piece's id before the table is loaded.
static inline BOOL Unk_0210a098_isE44In(void* table, Unk_0210a098* p) {
    u32 id = 0;
    for (int i = 0; i < 1; i++) {
        id = p->unk_00;
    }
    return func_ov002_02126e44(table, id);
}

BOOL PuzzleMode::func_02099d98(int up) {
    BOOL moved = FALSE;
    Unk_0210a098* q = unk_108;
    if (q != 0) {
        Unk_0209d25c_Vec pos(unk_9C);
        Unk_0209d25c_Vec target(unk_70);
        fx32 dist = unk_60;
        // REVISIT: stand-ins. The table pointer as a field of a local struct takes its stack slot after the two
        // vectors (sp+40), as in the ROM; as a plain local it sits right after `dist`. The one-trip loop makes
        // the id before the table is loaded, which keeps `q` in r0 through the copies above.
        struct {
            void* p;
        } table;
        table.p = data_ov002_0212e678;
        u32 id;
        for (int i = 0; i < 1; i++) {
            id = q->unk_00;
        }
        Unk_02126ee4_Entry* e = func_ov002_02126ee4(table.p, id);
        if (up) {
            fx32 lim = Unk_0210a098_maxHeight(unk_108);
            if (func_ov002_02124d00(data_ov002_0212e674) && Unk_0210a098_isE44In(table.p, unk_108)) {
                lim = 0;
            }
            if (unk_9C.y < lim) {
                unk_60 += 0x8000;
                unk_70.y += 0x8000;
                unk_9C.y += 0x8000;
                moved = TRUE;
            }
        } else {
            fx32 lim = 0x2000;
            if (e->unk_34 == 0) {
                lim = 0x859a;
            }
            if (unk_108->unk_00 == 45 && data_020ffc58->unk_20 == 2) {
                VecFx32 v;
                const VecFx32* src = &unk_108->unk_28;
                v.x = src->x;
                v.y = src->y;
                v.z = src->z;
                for (s32 i = unk_108->unk_38; i >= 0; i--) {
                    double y = i << 15;
                    v.y = (fx32)(y + 0.5);
                    Unk_0210a098* r = func_ov002_02125414(data_ov002_0212e674, &v);
                    if (r != 0 && r->unk_00 == 57) {
                        if (i <= 1) {
                            lim = r->unk_28.y + 0x8000;
                        } else {
                            lim = r->unk_28.y + 0x10000;
                        }
                        break;
                    }
                }
            }
            if (unk_9C.y > lim) {
                unk_60 -= 0x8000;
                unk_70.y -= 0x8000;
                unk_9C.y -= 0x8000;
                moved = TRUE;
            }
        }
        if (moved) {
            func_ov002_021096e8(unk_108, &unk_9C);
            if (!func_02099864()) {
                unk_9C = pos;
                unk_60 = dist;
                unk_70 = target;
                moved = FALSE;
                func_ov002_021096e8(unk_108, &unk_9C);
                Unk_020f35d0* snd = data_020f35d0;
                snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
            } else {
                func_020996a8(1);
                Unk_020f35d0* snd = data_020f35d0;
                snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
                unk_124 = 1;
                data_ov002_0212e598->unk_0004.func_02093648(0);
                data_ov002_0212e598->unk_0004.func_020935fc(0xff);
            }
        } else {
            Unk_020f35d0* snd = data_020f35d0;
            snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
        }
    }
    return moved;
}

BOOL PuzzleMode::func_02099b7c() {
    if (unk_11F == 0 && unk_108 != 0) {
        return func_02099d98(1);
    }
    fx32 lim = 0x98000;
    Unk_0210a098* p = unk_104;
    if (p != 0 && p->unk_00 != -1) {
        lim = Unk_0210a098_maxHeight(p);
    }
    p = unk_108;
    if (p != 0) {
        lim = Unk_0210a098_maxHeight(p);
        if (func_ov002_02124d00(data_ov002_0212e674) && Unk_0210a098_isE44(unk_108)) {
            lim = 0;
        }
    }
    BOOL moved = FALSE;
    if (unk_9C.y < lim) {
        moved = TRUE;
        unk_9C.y += 0x8000;
        unk_60 += 0x8000;
        unk_70.y += 0x8000;
        Unk_020f35d0* snd = data_020f35d0;
        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
    } else {
        Unk_020f35d0* snd = data_020f35d0;
        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
    }
    if (moved) {
        func_020996a8(1);
    }
    return moved;
}

BOOL PuzzleMode::func_020999e0() {
    fx32 lim = 0x2000;
    if (unk_11F == 0 && unk_108 != 0) {
        return func_02099d98(0);
    }
    Unk_0210a098* p = unk_104;
    if ((p != 0 && p->unk_00 != -1) || unk_108 != 0) {
        Unk_0210a098* q = unk_108;
        if (q == 0) {
            q = p;
        }
        if (func_ov002_02126ee4(data_ov002_0212e678, q->unk_00)->unk_34 == 0) {
            lim = 0x859a;
        }
        if (q->unk_00 == 45 && data_020ffc58->unk_20 == 2) {
            VecFx32 v;
            const VecFx32* src = &q->unk_28;
            v.x = src->x;
            v.y = src->y;
            v.z = src->z;
            for (s32 i = q->unk_38; i >= 0; i--) {
                double y = i << 15;
                v.y = (fx32)(y + 0.5);
                Unk_0210a098* r = func_ov002_02125414(data_ov002_0212e674, &v);
                if (r != 0 && r->unk_00 == 57) {
                    if (i <= 1) {
                        lim = r->unk_28.y + 0x8000;
                    } else {
                        lim = r->unk_28.y + 0x10000;
                    }
                    break;
                }
            }
        }
    }
    BOOL moved = FALSE;
    if (unk_9C.y > lim) {
        moved = TRUE;
        unk_60 -= 0x8000;
        unk_70.y -= 0x8000;
        unk_9C.y -= 0x8000;
        Unk_020f35d0* snd = data_020f35d0;
        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
    } else {
        Unk_020f35d0* snd = data_020f35d0;
        snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
    }
    if (moved) {
        func_020996a8(1);
    }
    return moved;
}

BOOL PuzzleMode::func_02099864() {
    void* grid = data_ov002_0212e674;
    Unk_ov002_0212e240* ui = data_ov002_0212e240;
    if (!func_ov002_02125124(grid, unk_108)) {
        return FALSE;
    }
    if (unk_E4 && func_ov002_02124d94(grid, unk_108)) {
        return FALSE;
    }
    s32 k = func_ov002_0212574c(grid);
    BOOL ok = TRUE;
    if (func_ov002_02124f30(grid, unk_108)) {
        for (Unk_0210a098* q = func_ov002_02124f30(grid, unk_108); q != 0; q = func_ov002_02124f30(grid, unk_108)) {
            if (q->unk_9F) {
                ok = FALSE;
                break;
            }
            func_ov002_021034cc(ui, q);
            if (!func_ov002_02125788(grid, q, 1, k)) {
                break;
            }
        }
    }
    if (ok) {
        Unk_0210a098* n = new Unk_0210a098(*unk_108);
        func_ov002_021090bc(unk_108, unk_11C, &unk_110);
        func_ov002_02125788(grid, unk_108, 1, k);
        func_ov002_02125cf8(grid, n, 1, k);
        unk_108 = n;
        unk_110 = unk_108->unk_28;
        unk_11C = unk_108->unk_9C;
        unk_124 = 1;
        data_ov002_0212e598->unk_0004.func_02093648(0);
        data_ov002_0212e598->unk_0004.func_020935fc(0xff);
    } else {
        unk_9C = unk_108->unk_28;
    }
    return ok;
}

void PuzzleMode::func_020996a8(int a) {
    MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
    VecFx32 v;
    fx32 dist = unk_5C;
    v.x = 0;
    v.y = dist;
    v.z = dist;
    MtxFx43 ry;
    fx32 yaw = unk_64;
    MTX_RotY43(&ry, FX_SinIdx(Unk_radToIdx(yaw)), FX_CosIdx(Unk_radToIdx(yaw)));
    MtxFx43 rx;
    fx32 pitch = unk_68;
    MTX_RotX43(&rx, FX_SinIdx(Unk_radToIdx(pitch)), FX_CosIdx(Unk_radToIdx(pitch)));
    MTX_MultVec33(&v, (MtxFx33*)&rx, &v);
    MTX_MultVec33(&v, (MtxFx33*)&ry, &v);
    VecFx32 eye;
    VecFx32 up;
    up.x = 0;
    up.y = 0x1000;
    up.z = 0;
    // REVISIT: the sums are made z first (as an inline's arguments would be); the original's form is not known.
    fx32 ez = v.z + unk_70.z;
    fx32 ey = v.y + unk_70.y;
    fx32 ex = v.x + unk_70.x;
    eye.x = ex;
    eye.y = ey;
    eye.z = ez;
    func_01ff9748(m, &eye, &unk_70, &up);
    if (a) {
        func_020994c8(m);
    }
    unk_90 = Unk_0209d25c_Vec(0, 0, 0x1000);
    MTX_MultVec33(&unk_90, (MtxFx33*)&ry, &unk_90);
}

void PuzzleMode::func_020994c8(MtxFx43* m) {
    Unk_0209d25c_Vec p;
    p.x = m->_30;
    p.y = m->_31;
    p.z = m->_32;
    fx32 t = 0;
    fx32 r;

    // REVISIT: a stand-in. p.y is not read again after this test (the lerps' y work is dead), so subtracting in
    // place changes nothing the function does; it is what makes mwcc load p.y with p.x and p.z at the top, keep
    // the denominator in r6 and spill unk_70.y, as the ROM does. `p.y - unk_70.y` as the argument: 16 more rows.
    p.y -= unk_70.y;
    r = Unk_ratio(Unk_toFx(168) - unk_70.y, p.y);
    if (r > 0 && r < 0x1000) {
        t = r;
        // The difference is bound to a reference in all four lerps: with its address taken, the stores into it
        // survive the first round of dead-code removal, so the third lerp still has the x and y products the
        // fourth one's difference reads when the sign word of t is made a shared value (the ROM's `asrs r3, r2`
        // before `asrs r1, r0` there). The fourth lerp's own x and y products are dead at once. As a plain local
        // both lerps have the fourth's order.
        const Unk_0209d25c_Vec& d = Unk_0209d25c_diff(p, unk_70);
        p = unk_70 + d * t;
    }

    r = Unk_ratio(Unk_toFx(-128) - unk_70.x, p.x - unk_70.x);
    if (r > 0 && r < 0x1000) {
        t = r;
        const Unk_0209d25c_Vec& d = Unk_0209d25c_diff(p, unk_70);
        p = unk_70 + d * t;
    }

    r = Unk_ratio(Unk_toFx(704) - unk_70.x, p.x - unk_70.x);
    if (r > 0 && r < 0x1000) {
        t = r;
        const Unk_0209d25c_Vec& d = Unk_0209d25c_diff(p, unk_70);
        p = unk_70 + d * t;
    }

    r = Unk_ratio(Unk_toFx(-128) - unk_70.z, p.z - unk_70.z);
    if (r > 0 && r < 0x1000) {
        t = r;
        const Unk_0209d25c_Vec& d = Unk_0209d25c_diff(p, unk_70);
        p = unk_70 + d * t;
    }

    r = Unk_ratio(Unk_toFx(704) - unk_70.z, p.z - unk_70.z);
    if (r > 0 && r < 0x1000) {
        t = r;
    }
    func_ov002_02105b08(data_ov002_0212e240, t);
}

void PuzzleMode::func_02099444() {
    if (unk_A8 == 3) {
        unk_108 = 0;
        unk_10C = 0;
        func_ov002_021039a0(data_ov002_0212e240, 0);
    }
    unk_124 = 1;
    data_ov002_0212e598->unk_0004.func_02093648(0);
    data_ov002_0212e598->unk_0004.func_020935fc(0xff);
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_38);
}

void PuzzleMode::func_020993c0() {
    if (unk_A8 == 3) {
        unk_108 = 0;
        unk_10C = 0;
        func_ov002_021039a0(data_ov002_0212e240, 0);
    }
    unk_124 = 1;
    data_ov002_0212e598->unk_0004.func_02093648(0);
    data_ov002_0212e598->unk_0004.func_020935fc(0xff);
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_38);
}

void PuzzleMode::func_02099398() {
    unk_DC = !unk_DC;
    unk_128->unk_19 = unk_DC;
}

void PuzzleMode::func_02099304() {
    Unk_0210a098* p = unk_108;
    if (p == 0) {
        p = unk_104;
    }
    if (p != 0) {
        VecFx32* v = &p->unk_4C;
        unk_70.x = (fx32)(((fx64)v->x * FX32_CONST(32) + 0x800) >> 12);
        unk_70.y = (fx32)(((fx64)v->y * FX32_CONST(8) + 0x800) >> 12);
        unk_70.z = (fx32)(((fx64)v->z * FX32_CONST(32) + 0x800) >> 12);
    } else {
        unk_70.x = unk_9C.x;
        unk_70.y = unk_9C.y;
        unk_70.z = unk_9C.z;
    }
    func_020996a8(1);
}

void PuzzleMode::func_020992bc() {
    if (unk_104 != 0) {
        delete unk_104;
        unk_104 = 0;
    }
    unk_E7 = 1;
    func_02098b48(1);
    data_020ffc48->vf3();
}

void PuzzleMode::func_02099054() {
    Unk_ov002_0212e598* p598 = data_ov002_0212e598;
    if (unk_E7) {
        unk_E7 = 0;
        unk_54->unk_59 = 0;
        if (unk_104 != 0) {
            Unk_0209d25c_Vec pos(unk_9C);
            ((fx32*)&pos)[1] += 0x2000;  // REVISIT: indexed so the ROM's reload of pos.y comes out
            func_ov002_02123db0(unk_54, 1, &pos, unk_104->unk_9C);
            delete unk_104;
            unk_104 = 0;
        } else {
            func_02098b48(3);
            return;
        }
    } else {
        unk_54->unk_59 = 1;
        data_020ffc58->unk_18 = p598->unk_0004.unk_10;
        func_ov002_02123db0(unk_54, 0, &unk_9C, 0);
        if (data_ov002_0212e674->unk_2170 == 0) {
            return;
        }
        p598->unk_24B0 = 0;
    }
    unk_108 = 0;
    unk_10C = 0;
    func_ov002_021247a8(data_ov002_0212e674, 0);
    func_ov002_02103fdc(data_ov002_0212e240);
    data_027e04a0->func_01ff897c();
    data_020e54c4->vf40();
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf16();
    if (p598->unk_24A4 == 0) {
        func_ov002_02120074(data_027e0bb4)->vf4(1);
    }
    p598->unk_248D = 1;
    MIi_CpuCopyFast(&data_020f35e0->func_0203dc64(0)->unk_28->unk_28, unk_AC, 0x30);
    unk_54->vf13();
    CameraManager* items = cameraManager;
    // REVISIT: the loop is a stand-in for whatever control flow put the index's load first (compiler notes,
    // "Argument before the object").
    s32 idx = 0;
    for (int i = 0; i < 1; i++) {
        idx = data_020ffc58->unk_20;
    }
    s32 v = Unk_0209d25c_recValue(idx);
    unk_6C = 2;
    if (v == 0) {
        unk_6C = 1;
    } else if (v == 1) {
        unk_6C = 3;
    }
    MIi_CpuCopyFast(unk_AC, cameraManagerGetCamera(items, 5)->vf8(), 0x30);
    cameraManagerGetCamera(items, 1)->vf6();
    cameraManagerGetCamera(items, 2)->vf6();
    cameraManagerGetCamera(items, 3)->vf6();
    cameraManagerFadeTo(items, unk_6C, 0x666);
    func_ov002_02116ee4(Unk_ov002_02119484_getInstance(), 0);
    unk_E5 = !unk_E5;
}

void PuzzleMode::func_02098ff8() {
    func_ov002_02123d88(unk_54);
    MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
    func_ov002_021149b8(data_ov002_0212e598, (VecFx32*)&m->_30, 1);
}

void PuzzleMode::func_02098f6c() {
    unk_F8 = 0;
    if (unk_E4 || !unk_124 || progression->cheats) {
        func_02098e98(0x6c, 0, 1);
    } else {
        func_02098e98(0x6b, 0, 1);
    }
}

void PuzzleMode::func_02098ee8(int arg) {
    unk_F8 = 0;
    if (unk_124 == 0) {
        func_02098e98(0x70, 1, 1);
        return;
    }
    func_ov002_02101e68(data_ov002_0212e240, 17, 0);
    func_02098e98(0x6f, 0, 1);
}

void PuzzleMode::func_02098e98(s32 next, BOOL a, BOOL b) {
    unk_FB = a;
    unk_FC = b;
    func_02091a18(data_020ffc44, b ? 0x3f : 0, a ? 0x3f : 0, 246);
    unk_FA = 1;
    unk_100 = next;
}

void PuzzleMode::func_02098dd0(s32 slot, BOOL b) {
    u8 buf[0x250];
    Unk_02042720* save = data_020ffdc8;
    save->func_020d1ad8();
    Unk_020ffc58* list = data_020ffc58;
    Unk_02093828* rec = &data_ov002_0212e598->unk_0004;
    rec->func_0209368c();
    rec->unk_04 = (Unk_02093828_04)list->unk_20;
    rec->unk_08 = list->unk_24;
    // REVISIT: the ROM reads the profile table, then makes the destination, then indexes the table; the loop is the
    // stand-in that orders it (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
    SaveTables* t = saveTables;
    Unk_02098704_Name* dst;
    for (int i = 0; i < 1; i++) {
        dst = (Unk_02098704_Name*)rec->unk_20;
    }
    *dst = *(Unk_02098704_Name*)((Unk_02098704_Rec*)t->tables[t->profile * 3].table)->unk_2D;
    void* r = func_ov002_02129c60(data_ov002_0212e778, rec, data_ov002_0212e674, buf, 0x250);
    ((Unk_020cc8b0*)saveTables->tables[saveTables->profile * 3 + 2].table)->func_020cb994();
    unk_124 = 0;
    save->func_020d174c(slot, (u32)r, buf);
    if (b) {
        func_0209763c(0x56, 2, 1, 3);
    }
}

void PuzzleMode::func_02098cf0(s32 slot) {
    restart(TRUE);
    Unk_02042720* save = data_020ffdc8;
    u16 size;
    s32 error;
    void* data = save->func_020d18e8(slot, &size, &error);
    if (error) {
        func_ov002_02103fdc(data_ov002_0212e240);
        func_0203da28(data_020f35d0, 0);
        func_02097604(error, 0, 5, 0);
        func_02098e98(0x55, 1, 1);
        return;
    }
    std::vector<u32> v;
    Unk_02093828* rec = &data_ov002_0212e598->unk_0004;
    func_ov002_021297f0(data_ov002_0212e778, rec, data, size, &v);
    save->func_020d199c(slot, rec);
    func_ov002_0212632c(data_ov002_0212e674, &v, 0);
    unk_124 = 0;
}

void PuzzleMode::func_02098c94(fx32 a, int b) {
    unk_5C = a;
    func_020996a8(b);
    MtxFx43* m = &data_020f35e0->func_0203dc64(0)->unk_28->unk_28;
    func_ov002_021149b8(data_ov002_0212e598, (VecFx32*)&m->_30, 0);
}

void PuzzleMode::func_02098b48(int mode) {
    Unk_ov002_0212e240* ui = data_ov002_0212e240;
    switch (mode) {
    case 1:
        {
            // REVISIT: the loop is a stand-in for whatever control flow put the argument's load first (compiler
            // notes, "Argument before the object").
            int v = 0;
            for (int i = 0; i < 1; i++) {
                v = ui->unk_12C;
            }
            func_ov002_0210ae80(unk_58, (u8)v);
        }
        func_ov002_021039a0(ui, 0);
        if (unk_A8 != 1) {
            unk_108 = 0;
            unk_10C = 0;
            unk_EC.x = 0;
            unk_EC.y = 0;
            unk_EC.z = 0;
            unk_A8 = 1;
            func_ov002_0210373c(ui, unk_A8);
        }
        break;
    case 0:
        func_ov002_021039a0(ui, 0);
        if (unk_A8 != 0) {
            unk_A8 = 0;
            func_ov002_0210a774(unk_58);
            unk_108 = 0;
            unk_10C = 0;
            if (unk_104 != 0) {
                delete unk_104;
                unk_104 = 0;
            }
            func_ov002_0210373c(ui, unk_A8);
        }
        break;
    case 2:
        func_ov002_021039a0(ui, 0);
        if (unk_A8 != 2) {
            unk_108 = 0;
            unk_10C = 0;
            unk_A8 = 2;
            func_ov002_0210373c(ui, unk_A8);
        }
        break;
    case 3:
        unk_EC.x = 0;
        unk_EC.y = 0;
        unk_EC.z = 0;
        if (unk_A8 == 3) {
            unk_108 = 0;
            unk_10C = 0;
            func_ov002_021039a0(ui, 0);
        } else {
            unk_A8 = 3;
            func_ov002_0210373c(ui, unk_A8);
        }
        break;
    }
}

void PuzzleMode::func_02098ad8() {
    unk_108 = 0;
    unk_10C = 0;
    data_020ffc48->vf3();
    func_ov002_0210faa0(data_ov002_0212e518);
    Unk_ov002_0212e598* p = data_ov002_0212e598;
    func_ov002_02114368(p, data_ov002_0212e674, 0);
    func_ov002_02113d18(p);
    func_ov002_02113844(p);
    stateMachine->setNextState(110);
    func_ov002_02103f2c(data_ov002_0212e240);
}

void PuzzleMode::func_02098994(u32 id, BOOL keep) {
    if (id == 0) {
        unk_EC.x = 0;
        unk_EC.y = 0;
        unk_EC.z = 0;
        if (unk_104 != 0) {
            delete unk_104;
            unk_104 = 0;
        }
        return;
    }
    func_02098b48(1);
    if (keep || unk_104 != 0) {
        return;
    }
    void* table = data_ov002_0212e678;
    Unk_02126ee4_Entry* e = func_ov002_02126ee4(table, id);
    Unk_02126f2c_Info* info = func_ov002_02126f2c(table, e->unk_04);
    fx32 h = (fx32)(((fx64)Unk_toFx(20 - info->unk_09) * FX32_CONST(8) + 0x800) >> 12);
    if (func_ov002_02126e44(table, id)) {
        h = (fx32)((double)((16 - info->unk_09) << 15) + 0.5);
    }
    if (e->unk_38 == 0) {
        h = 0;
        unk_60 = 0xc000;
        unk_70.y = h;
    }
    fx32 lo = 0x59a;
    if (e->unk_34 == 0) {
        lo = 0x859a;
    }
    if (unk_9C.y > h + 0x59a) {
        unk_9C.y = h + 0x59a;
    }
    if (unk_9C.y < lo) {
        unk_9C.y = lo;
    }
    unk_104 = new Unk_0210a098(id, &unk_9C, 0);
}

BOOL PuzzleMode::func_02098820(s32 x, s32 y) {
    if (unk_104 != 0) {
        x -= func_02098820_round(FX_Div(unk_EC.x, FX32_CONST(32)));
        y -= func_02098820_round(FX_Div(unk_EC.z, FX32_CONST(32)));
    }
    if (x < 0 || x >= 20 || y < 0 || y >= 20) {
        return FALSE;
    }
    s32 mode = unk_A8;
    if (mode == 2 || mode == 4 || mode == 0) {
        return TRUE;
    }
    u32 id = 0;
    s32 rot = 0;
    if (mode == 1) {
        if (unk_104 != 0) {
            id = unk_104->unk_04;
            rot = unk_104->unk_9C;
        } else {
            s32 sel = data_ov002_0212e240->unk_12C;
            if (sel != 0) {
                id = func_ov002_02126efc(data_ov002_0212e678, sel);
            }
        }
    } else if (unk_108 != 0) {
        id = unk_108->unk_04;
        rot = unk_108->unk_9C;
    }
    Unk_02126f2c_Info* info = func_ov002_02126f2c(data_ov002_0212e678, id);
    rot &= 1;
    s32 w = rot ? info->unk_0A : info->unk_08;
    s32 h = rot ? info->unk_08 : info->unk_0A;
    if (x - (w - 1) >= 0 && y < 20 - (h - 1)) {
        return TRUE;
    }
    return FALSE;
}

void PuzzleMode::func_02098704() {
    Unk_020ffc58* list = data_020ffc58;
    Unk_ov002_0212e598* p = data_ov002_0212e598;
    if ((u8)p->unk_0004.unk_20[0] == 0) {
        func_0208a388(p->unk_0004.unk_20, func_02098704_name());
    }
    const char* env;
    if (list->unk_20 == 0) {
        env = "StadiumEnvironment";
    } else if (list->unk_20 == 1) {
        env = "DesertEnvironment";
    } else if (list->unk_20 == 2) {
        env = "RallyEnvironment";
    }
    s32 i = 1;
    BOOL done = FALSE;
    char buf[0x100];
    do {
        Unk_020ffbe0* texts = data_020ffbe0;
        func_0208a344(buf, 0x100, "%s%d", func_0208a4a4(texts, func_0208a4c8(texts, env)), i);
        func_0208a398(buf);
        Unk_02042720* save = data_020ffdc8;
        Unk_02093828 rec;
        BOOL used;
        s32 j = 0;
        if (save->func_020d1ad8() > 0) {
            do {
                save->func_020d199c(j, &rec);
                if (func_0208a368(rec.unk_14, buf) == 0) {
                    used = TRUE;
                    goto found;
                }
                j++;
            } while (j < save->func_020d1ad8());
        }
        used = FALSE;
    found:
        if (!used) {
            done = TRUE;
        }
        i++;
    } while (!done);
    func_0208a388(p->unk_0004.unk_14, buf);
}

#include <nitro/code32.h>
// Overlay 2's vtable (0x0212dcd8) and Unk_020b1410's (0x020e2ec8, src/unk_020b1070.cpp) have this in their vf11 slots.
BOOL Unk_ov002_0212426c::canRestart() {
    return unk_23;
}

BOOL PuzzleMode::canRestart() {
    return unk_54->canRestart();
}
#include <nitro/codereset.h>
