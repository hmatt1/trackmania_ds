// Overlay 2, 0x0210bdfc..0x0210e5cc (.text), 0x0212d138..0x0212d210 (.data): one translation unit, mixed ARM & Thumb.
//
// Unk_0210d6a4 (0x2e4 bytes): a car's visuals in the race (src/unk_020aa35c.cpp makes one per player). It loads the
// body's lods ("Cars/<name>/<variant>/lod<n>"), the four wheels ("lwheel"/"rwheel"), the four hubs (fl, fr, rl, rr, on
// one environment only), the shadow and, in a network race, the player's name over the car ("network/font",
// "hud/backing"). It puts them on layer 0 of data_020f35e0 and moves them each frame (func_ov002_0210c45c) from the
// car's matrix (unk_88) and the wheels' matrices the physics hand it (Unk_020a58ac_304::func_0210bfb8/func_0210c00c,
// main's name for this class). The object starts at 0x0210bdfc: 0x0210bddc and 0x0210bdec are virtual base thunks of
// the object before (its vtable slots 0x0212d0cc/0x0212d0d0). It ends with the destructor of the car's material
// Unk_027e0bb8_9C_18 (ARM, the class's key function; src/unk_ov002_02120bf4.cpp makes one too) and its thunks.
// The ARM functions come in the reverse of their order here, then the Thumb counted pointers' destructors, the
// destructor, the constructor with the copies of the arrays' constructors, then Unk_027e0bb8_9C_18's destructors.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <stdio.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
// REVISIT: the models' handles' default constructor as an ARM explicit specialization: its copy (0x0210e4d0, for the
// array unk_74) is ARM, among the Thumb copies of the other arrays' constructors.
#include <nitro/code32.h>
template <>
inline Unk_020069b8_T<Unk_020f35f0>::Unk_020069b8_T() : id(-1) {}
#include <nitro/codereset.h>
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_02077390.h"
#include "unk_020ffc58.h"
#include "unk_0203ff90.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// ShopBlockListScreen::func_020cff7c (src/unk_020d0734.h has it inline, the key by value; the ROM calls the main module's
// copy). REVISIT: the car passes its own handles without a copy, which the by-value declaration cannot give; declared
// by its mangled name with the key by reference, as src/unk_ov002_0210f0e8.cpp does.
extern "C" void _ZN19ShopBlockListScreen13func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E(
    elVisual3d* v, const Unk_020069b8_T<Unk_020f35f0>& key);
#define setModel _ZN19ShopBlockListScreen13func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E

struct Unk_020a0210 : Unk_02077374_Sys {
    u8 unk_14[0x28 - 0x14];
    Unk_020a0210(const u8* text, u8 id);
    virtual ~Unk_020a0210();
    virtual void vf0(u32 frame);
    void func_020a0004(VecFx32* pos);
};

struct Unk_020cf6a8 : Unk_02077374_Sys {
    u8 unk_14[0x28 - 0x14];
    Unk_020cf6a8(const u8* text, u8 id);
    virtual ~Unk_020cf6a8();
    virtual void vf0(u32 frame);
    void func_020cf49c(VecFx32* pos);
};

struct CarParams;
struct VehicleConfig {
    const CarParams* getCarParams(const Unk_020069b8& name);
};

// The vehicle's numbers (src/unk_020ffca8_car.h); only what this unit reads.
struct CarParams {
    fx32 frontRadius;
    fx32 rearRadius;
    u8 unk_08[0x5c - 0x08];
    fx32 frontWheel[3];
    fx32 rearWheel[3];
    u8 unk_74[0xa8 - 0x74];
    fx32 rpmMin;
    fx32 rpmMax;
};

struct Unk_027e0bb4_Elem {
    u8 unk_00[0x50];
    u32 unk_50;
};

struct PlayerManager {
    std::vector<Unk_027e0bb4_Elem*> players;  // See src/unk_ov002_0211fa40.cpp. Was unk_00.
    u8 unk_0C[0x34 - 0x0c];
    s32 localPlayerIndex;  // See src/unk_ov002_0211fa40.cpp. Was unk_34.
    u8 unk_38[4];
    fx64 distances[8][8];  // See src/unk_ov002_0211fa40.cpp. Was unk_3C.
    s32 unk_23C;
};

struct RaceTrack;
struct TrackScene;

struct Unk_ov002_0210bddc_SaveEntry {
    u8 unk_00[0x22];
    u8 unk_22;
};

struct Unk_ov002_0210bddc_Save {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    struct {
        Unk_ov002_0210bddc_SaveEntry* unk_00;
        u32 unk_04;
        u32 unk_08;
        u32 unk_0C;
    } unk_04[10];
};

extern "C" {
extern VehicleConfig* vehicleConfig;
extern PlayerManager* playerManager;
extern TrackScene* trackScene;
extern RaceTrack* raceTrack;
extern Unk_ov002_0210bddc_Save* saveTables;
extern Unk_020fbef4 data_020ff974;

const char* raceSetupGetEnvironmentName(RaceSetup* p, s32 n);
s32 raceTrackGetFollowedPlayer(RaceTrack* p);
s32 func_ov002_02122b50(TrackScene* self, u32 idx);
void func_ov002_0210af48(elVisualParticle* p, Unk_020069b8_T<Unk_020f35f0> key);
}

// ---- the classes of the members ----

// A position (as src/unk_ov002_02120bf4.cpp's Unk_027e0bb8_Vec): a class with a copy constructor, passed by value
// through a copy.
struct Unk_ov002_0210bddc_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_ov002_0210bddc_Vec() {}
    Unk_ov002_0210bddc_Vec(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    Unk_ov002_0210bddc_Vec(const Unk_ov002_0210bddc_Vec& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_ov002_0210bddc_Vec& operator=(const Unk_ov002_0210bddc_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
typedef Unk_ov002_0210bddc_Vec Vec;

static inline Vec& posOf(elVisualParticle* p) {
    return *(Vec*)&p->unk_1C;
}

// The particle emitters of the previous object (0x0210a6e8..0x0210bdfc); only their counted base is known here.
struct Unk_ov002_0210af58 : virtual Unk_020065f0 {};
struct Unk_ov002_0210ba58 : virtual Unk_020065f0 {};

extern "C" {
void func_ov002_0210af58(Unk_ov002_0210af58* p);
void func_ov002_0210b7b4(Unk_ov002_0210ba58* p);
void func_ov002_0210b7e4(Unk_ov002_0210ba58* p, Unk_ov002_0210bddc_Vec v, BOOL on);
elVisualParticle* func_ov002_0210b58c(Unk_ov002_0210ba58* p);
// REVISIT: the emitter's constructor (src/unk_ov002_0210b578.cpp) by its symbol name, called on raw memory as the
// ROM does; the class here is only a view of it.
Unk_ov002_0210ba58* _ZN18Unk_ov002_0210ba58C1Ev(void* p);
}

// REVISIT: counted pointers written as non-template classes: their copies (the constructors 0x0210e4dc..0x0210e4f4,
// the destructors 0x0210cc18, 0x0210cc44) are Thumb while the template copy 0x0210e4d0 is ARM (every template copy
// takes the mode at the end of the file).
#define UNK_OV002_0210BDDC_PTR(Name, T)                                                                              \
    T* ptr;                                                                                                          \
    void release() {                                                                                                 \
        if (ptr != 0) {                                                                                              \
            Unk_020065f0& p = *ptr;                                                                                  \
            p.refCount--;                                                                                            \
            if (p.refCount == 0) {                                                                                   \
                delete &p;                                                                                           \
            }                                                                                                        \
        }                                                                                                            \
    }                                                                                                                \
    Name() : ptr(0) {}                                                                                               \
    Name& operator=(T* p) {                                                                                          \
        if (ptr != p) {                                                                                              \
            if (ptr != 0) {                                                                                          \
                Unk_020065f0& b = *ptr;                                                                              \
                b.refCount--;                                                                                        \
                if (b.refCount == 0) {                                                                               \
                    delete &b;                                                                                       \
                }                                                                                                    \
            }                                                                                                        \
            ptr = p;                                                                                                 \
            if (ptr != 0) {                                                                                          \
                ptr->refCount++;                                                                                     \
            }                                                                                                        \
        }                                                                                                            \
        return *this;                                                                                                \
    }                                                                                                                \
    T* operator->() const { return ptr; }                                                                            \
    operator T*() const { return ptr; }

// The four wheels' visuals (main's destructor _ZN12Unk_02005a3cD1Ev; the name is src/unk_020052cc.cpp's).
struct Unk_02005a3c {
    UNK_OV002_0210BDDC_PTR(Unk_02005a3c, elVisual3d)
    ~Unk_02005a3c();
};

struct Unk_ov002_0210bddc_P34 {
    UNK_OV002_0210BDDC_PTR(Unk_ov002_0210bddc_P34, Unk_ov002_0210af58)
    ~Unk_ov002_0210bddc_P34() { release(); }
};

struct Unk_ov002_0210bddc_P3C {
    UNK_OV002_0210BDDC_PTR(Unk_ov002_0210bddc_P3C, Unk_ov002_0210ba58)
    ~Unk_ov002_0210bddc_P3C() { release(); }
};

// REVISIT: the name only: main's copy 0x0209d370, which the array destructor calls, is named for this type.
struct Unk_0209d25c_128;
template <>
struct Unk_0203fb84_T<Unk_0209d25c_128> {
    UNK_OV002_0210BDDC_PTR(Unk_0203fb84_T, elVisualParticle)
    ~Unk_0203fb84_T();
};

// The car's material (src/unk_ov002_02120bf4.cpp makes one too); its destructor is this unit's.
struct Unk_027e0bb8_9C_18 : virtual Unk_020065f0 {
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    u8 unk_08;
    fx32 unk_0C;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    Unk_020069b8_T<Unk_020f35f0> unk_1C;
    u8 unk_20;
    u32 unk_24;
    s8 unk_28;
    s8 unk_29;
    s8 unk_2A;
    s8 unk_2B;
    Unk_020069b8_T<Unk_020f35f0> unk_2C;
    Unk_020069b8_T<Unk_020f35f0> unk_30;
    u8 unk_34;
    u32 unk_38;
    u8 unk_3C;
    u16 unk_3E;
    u32 unk_40;

    Unk_027e0bb8_9C_18()
        : unk_08(0),
          unk_0C(FX32_ONE),
          unk_10(FX32_ONE),
          unk_14(FX32_ONE),
          unk_18(FX32_ONE),
          unk_20(0),
          unk_24(0),
          unk_34(0),
          unk_38(0),
          unk_3C(0),
          unk_3E(0),
          unk_40(0) {
        unk_04 = unk_05 = unk_06 = unk_07 = 0;
        unk_28 = unk_29 = unk_2A = unk_2B = -1;
    }
    virtual ~Unk_027e0bb8_9C_18();

    static void* operator new(size_t size) { return func_0207a784(&data_020ff974, size, size); }
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020ff974, p, size, size); }
};

// REVISIT: elVisual3d's unk_18 holds the material.
static inline Unk_0203fb84_T<Unk_027e0bb8_9C_18>& matOf(elVisual3d* v) {
    return *(Unk_0203fb84_T<Unk_027e0bb8_9C_18>*)&v->unk_18;
}

// ---- the car ----

struct Unk_0210d6a4 : Unk_020065f0 {
    s32 unk_08;  // the player (Unk_027e0bb4_Elem*)
    Unk_0203fb84_T<elVisual3d> unk_0C;  // the body
    Unk_0203fb84_T<elVisual3d> unk_10;  // the shadow
    Unk_02005a3c unk_14[4];             // the wheels
    Unk_02005a3c unk_24[4];
    Unk_ov002_0210bddc_P34 unk_34[2];
    Unk_ov002_0210bddc_P3C unk_3C[4];
    Unk_0203fb84_T<Unk_0209d25c_128> unk_4C[4];
    Unk_0203fb84_T<Unk_0209d25c_128> unk_5C[2];
    Unk_0203fb84_T<elVisualParticle> unk_64;
    Unk_0203fb84_T<elVisualParticle> unk_68;
    Unk_0203fb84_T<Unk_020a0210> unk_6C;
    Unk_0203fb84_T<Unk_020cf6a8> unk_70;
    Unk_020069b8_T<Unk_020f35f0> unk_74[4];  // the bodies' models (lod)
    s32 unk_84;                               // the lod shown
    MtxFx43 unk_88;
    fx32 unk_B8;
    fx32 unk_BC;
    fx32 unk_C0;
    MtxFx43 unk_C4[4];
    MtxFx43 unk_184[4];
    s32 unk_244[4];
    s32 unk_254[4];
    u8 unk_264[4];
    u8 unk_268;
    s32 unk_26C;
    s32 unk_270;
    u8 unk_274;
    fx32 unk_278;
    fx32 unk_27C;
    fx32 unk_280;
    s32 unk_284;
    s32 unk_288;
    s32 unk_28C;
    s32 unk_290;
    u8 unk_294;
    u8 unk_295;
    u8 unk_296;
    u8 unk_297;
    s32 unk_298;
    fx32 unk_29C;
    fx32 unk_2A0;
    fx32 unk_2A4;
    fx32 unk_2A8;
    fx32 unk_2AC;
    fx32 unk_2B0;
    s32 unk_2B4;
    s32 unk_2B8;
    fx32 unk_2BC;
    fx32 unk_2C0;
    fx32 unk_2C4;
    u8 unk_2C8;
    u8 unk_2C9;
    u8 unk_2CA;
    u8 unk_2CB;
    u8 unk_2CC;
    fx32 unk_2D0;
    fx32 unk_2D4;
    fx32 unk_2D8;
    fx32 unk_2DC;
    fx32 unk_2E0;

    Unk_0210d6a4(int player, int name, int variant);
    virtual ~Unk_0210d6a4();
};

// REVISIT: the main module's and the players' name of the car class (unk_020a58ac.h).
struct Unk_020a58ac_304 : Unk_0210d6a4 {
    void func_0210bfb8(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v);
    void func_0210c00c(int i, const MtxFx43* m);
};

extern "C" {
fx32 data_ov002_0212d138 = 0x400;

void func_ov002_0210bdfc(Unk_0210d6a4* car, s32 variant);
void func_ov002_0210c040(Unk_0210d6a4* car);
void func_ov002_0210c26c(Unk_0210d6a4* car, int a);
void func_ov002_0210c270(Unk_0210d6a4* car, int a);
void func_ov002_0210c288(Unk_0210d6a4* car);
void func_ov002_0210c2f4(Unk_0210d6a4* car, u32 lod, int force);
void func_ov002_0210c45c(Unk_0210d6a4* car);
void func_ov002_0210cb80(Unk_0210d6a4* car, BOOL on);
void func_ov002_0210cbcc(Unk_0210d6a4* car, BOOL on);
}

// Whether the player is the ghost (playerManager's unk_23C, -1 when none).
static inline BOOL isGhost(PlayerManager* p, s32 who) {
    s32 g = p->unk_23C;
    if (g < 0 || g >= p->players.size()) {
        return FALSE;
    }
    return who == (s32)p->players[g];
}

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

// ---- the unit ----

#include <nitro/code32.h>
Unk_027e0bb8_9C_18::~Unk_027e0bb8_9C_18() {}
#include <nitro/codereset.h>

// As src/unk_ov002_02120bf4.cpp's setParticleSys.
static inline void setSys(elVisualParticle* e, Unk_02077374_Sys* p) {
    e->unk_18 = p;
}

static inline fx32 safeDiv(fx32 a, fx32 b) {
    fx32 r = 0;
    if (b != 0) {
        r = FX_Div(a, b);
    }
    return r;
}

// REVISIT: an inline setter: the assignment written at the call keeps the counted pointer's address in a register.
static inline void setMat(elVisual3d* v, Unk_020578d4* m) {
    v->unk_18 = m;
}

// REVISIT: data_020e54c4 read through an inline: `g = data_020e54c4` written out gives `g` the first of the
// constructor's three spill slots (sp+28) instead of the ROM's last (sp+36).
static inline Unk_020dd5c8* gfx() {
    return data_020e54c4;
}

// The id (unk_50) of a player passed as an int. REVISIT: read through this inline in the network name test, the id
// is loaded again for the bit test after the call; written out there, the first load is reused.
static inline u32 playerId(int p) {
    return ((Unk_027e0bb4_Elem*)p)->unk_50;
}

// REVISIT: the body lods' index as an enum: the compiler does not fold the entry test of a loop over an enum-typed
// index (`cmp i, #4; bge` before the loop, kept in the ROM here and in the constructor); an `int` index loses it.
enum CarLod { CAR_LOD_0, CAR_LOD_1, CAR_LOD_2, CAR_LOD_3, CAR_LOD_COUNT };

Unk_0210d6a4::Unk_0210d6a4(int player, int name, int variant)
    : unk_08(player),
      unk_84(1),
      unk_268(0),
      unk_26C(0),
      unk_270(0),
      unk_274(1),
      unk_278(0),
      unk_27C(0),
      unk_280(0),
      unk_284(0),
      unk_288(0),
      unk_28C(0),
      unk_290(0),
      unk_294(0),
      unk_295(0),
      unk_297(1),
      unk_298(0),
      unk_29C(0),
      unk_2A0(0),
      unk_2A4(0),
      unk_2A8(0),
      unk_2AC(0),
      unk_2B0(0),
      unk_2B4(0),
      unk_2B8(0),
      unk_2BC(0x1f4000),
      unk_2C0(0x1f40000),
      unk_2C4(0x2ee000),
      unk_2C8(0),
      unk_2C9(16),
      unk_2CB(0),
      unk_2CC(0),
      unk_2D0(0),
      unk_2D4(0),
      unk_2D8(0),
      unk_2DC(0x26000),
      unk_2E0(0x14000) {
    const Unk_020069b8& carName = *(const Unk_020069b8*)name;
    s32 surface;
    PlayerManager* players = playerManager;
    Unk_020dd5c8* g = gfx();
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    for (int i = 0; i < 4; i++) {
        unk_254[i] = 0;
        unk_244[i] = 0;
    }
    MTX_Identity43(&unk_88);
    unk_0C = new (data_020f56f4) elVisual3d();
    for (CarLod i = CAR_LOD_0; i < CAR_LOD_COUNT;) {
        CarLod n = (CarLod)(i + 1);
        int lod = n;
        if (n >= 2) {
            lod = 3;
        }
        char path[128];
        snprintf(path, sizeof(path), "Cars/%s/%d/lod%d", ((Unk_020069b8&)carName).func_020444e4(), variant, lod);
        unk_74[i].func_020443bc(path);
        g->vf33(unk_74[i], FALSE);
        if (i == 0) {
            g->vf52(unk_74[i], 0);
            g->vf54(unk_74[i], (VecFx32*)&unk_278);
        }
        i = n;
    }
    unk_0C->unk_86_5 = 1;
    setModel(unk_0C, unk_74[0]);
    // REVISIT: elVisual3d's unk_18 holds the material; the counted pointer's code is the same for either type.
    setMat(unk_0C, (Unk_020578d4*)new Unk_027e0bb8_9C_18());
    matOf(unk_0C)->unk_04 = 0;
    matOf(unk_0C)->unk_05 = 0;
    matOf(unk_0C)->unk_06 = 0;
    if (unk_08 == (s32)players->players[players->localPlayerIndex] || isGhost(players, unk_08)) {
        unk_0C->unk_08 = 14;
    } else {
        unk_0C->unk_08 = 21;
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "Cars/%s/%d/lod1", ((Unk_020069b8&)carName).func_020444e4(), variant);
    matOf(unk_0C)->unk_1C.func_020443bc(buf);
    layer->func_02057ba4(unk_0C);

    const CarParams* c = vehicleConfig->getCarParams(carName);
    fx32 ratio = safeDiv(c->rearRadius, c->frontRadius);  // REVISIT: unused
    unk_29C = c->frontWheel[0];
    unk_2A0 = c->frontWheel[1];
    unk_2A4 = c->frontWheel[2];
    unk_2A8 = c->rearWheel[0];
    unk_2AC = c->rearWheel[1];
    unk_2B0 = c->rearWheel[2];
    unk_2BC = c->rpmMin;
    unk_2C0 = c->rpmMax;
    unk_2C4 = unk_2BC + (unk_2BC >> 2);
    surface = func_ov002_02122b50(trackScene, -1);

    char path[128];
    for (u32 i = 0; i < 4; i++) {
        const char* wheel;
        if (i == 0 || i == 2) {
            wheel = "lwheel";
        } else {
            wheel = "rwheel";
        }
        snprintf(path, sizeof(path), "Cars/%s/%s", ((Unk_020069b8&)carName).func_020444e4(), wheel);
        unk_14[i] = new (data_020f56f4) elVisual3d();
        setModel(unk_14[i], Unk_020069b8_T<Unk_020f35f0>(path));
        unk_14[i]->unk_86_5 = 0;
        elVisual3d* w = unk_14[i];
        w->unk_08 = (i == 0 || i == 2) ? 16 : 18;
        layer->func_02057ba4(unk_14[i]);
        g->vf33(Unk_020069b8_T<Unk_020f35f0>(path), FALSE);
        if (i <= 1) {
            g->vf52(Unk_020069b8_T<Unk_020f35f0>(path), 0);
        }
        MTX_Identity43(&unk_C4[i]);
        unk_264[i] = 1;
        unk_254[i] = surface;
        if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0))) {
            unk_24[i] = new (data_020f56f4) elVisual3d();
            switch (i) {
            case 0:
                sprintf(path, "Cars/%s/%d/fl", ((Unk_020069b8&)carName).func_020444e4(), variant);
                break;
            case 1:
                sprintf(path, "Cars/%s/%d/fr", ((Unk_020069b8&)carName).func_020444e4(), variant);
                break;
            case 2:
                sprintf(path, "Cars/%s/%d/rl", ((Unk_020069b8&)carName).func_020444e4(), variant);
                break;
            case 3:
                sprintf(path, "Cars/%s/%d/rr", ((Unk_020069b8&)carName).func_020444e4(), variant);
                break;
            }
            setModel(unk_24[i], Unk_020069b8_T<Unk_020f35f0>(path));
            unk_24[i]->unk_86_5 = 0;
            elVisual3d* h = unk_24[i];
            h->unk_08 = (i == 0 || i == 2) ? 19 : 20;
            setMat(unk_24[i], unk_0C->unk_18);
            layer->func_02057ba4(unk_24[i]);
            g->vf33(Unk_020069b8_T<Unk_020f35f0>(unk_24[i]->unk_1C.func_020444e4()), FALSE);
            g->vf52(unk_24[i]->unk_1C, 1);
        }
    }

    if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1))) {
        unk_2C8 = 10;
        unk_2C9 = 23;
        matOf(unk_0C)->unk_04 = unk_2C8;
        matOf(unk_0C)->unk_06 = 19;
        unk_2DC = 0x2c000;
        unk_2E0 = 0xc000;
    } else if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0))) {
        unk_2DC = 0x24000;
        unk_2E0 = 0xa000;
    }

    snprintf(buf, sizeof(buf), "Cars/%s/shadow", ((Unk_020069b8&)carName).func_020444e4());
    Unk_020069b8_T<Unk_020f35f0> shadowKey(buf);
    unk_10 = new (data_020f56f4) elVisual3d();
    setModel(unk_10, shadowKey);
    unk_10->unk_86_1 = 1;
    unk_10->unk_10 = 1;
    unk_10->unk_86_5 = 0;
    if (unk_08 == (s32)players->players[players->localPlayerIndex] || isGhost(players, unk_08)) {
        unk_10->unk_08 = 16;
    } else {
        unk_10->unk_08 = 24;
    }
    layer->func_02057ba4(unk_10);
    g->vf33(shadowKey, FALSE);
    g->vf52(shadowKey, 1);

    for (int i = 0; i < 4; i++) {
        Unk_ov002_0210ba58* e = (Unk_ov002_0210ba58*)::operator new(0x6c);
        if (e != 0) {
            e = _ZN18Unk_ov002_0210ba58C1Ev(e);
        }
        unk_3C[i] = e;
        unk_4C[i] = func_ov002_0210b58c(unk_3C[i]);
        layer->func_02057ba4(unk_4C[i]);
    }

    Unk_020f3618* net = data_020f3618;
    Unk_ov002_0210bddc_Save* save = saveTables;
    Unk_ov002_0210bddc_SaveEntry* entry = save->unk_04[save->unk_02 * 3].unk_00;
    if (net->unk_B7 && entry->unk_22 && net->func_020410f4() != playerId(player) &&
        (net->unk_BE & (1 << playerId(player)))) {
        unk_6C = new Unk_020a0210((const u8*)net->func_02041104(((Unk_027e0bb4_Elem*)player)->unk_50), 0x3e - ((Unk_027e0bb4_Elem*)player)->unk_50);
        unk_64 = new elVisualParticle();
        setSys(unk_64, unk_6C);
        func_ov002_0210af48(unk_64, Unk_020069b8_T<Unk_020f35f0>("network/font"));
        *(Vec*)&unk_64->unk_28 = Vec(0x3b85, 0x3b85, 0x3b85);
        unk_64->unk_10 = 0;
        layer->func_02057ba4(unk_64);
        unk_70 = new Unk_020cf6a8((const u8*)net->func_02041104(((Unk_027e0bb4_Elem*)player)->unk_50), 0x34 - ((Unk_027e0bb4_Elem*)player)->unk_50);
        unk_68 = new elVisualParticle();
        setSys(unk_68, unk_70);
        func_ov002_0210af48(unk_68, Unk_020069b8_T<Unk_020f35f0>("hud/backing"));
        *(Vec*)&unk_68->unk_28 = Vec(0x3b85, 0x3b85, 0x3b85);
        unk_68->unk_10 = 0;
        layer->func_02057ba4(unk_68);
    }

    unk_B8 = FX32_ONE;
    unk_BC = -0x1b32;
    unk_C0 = 0;
    if (unk_B8 == 0 && unk_BC == 0 && unk_C0 == 0) {
        unk_B8 = 0;
        unk_BC = 0;
        unk_C0 = FX32_ONE;
    } else {
        VEC_Normalize((VecFx32*)&unk_B8, (VecFx32*)&unk_B8);
    }
}

Unk_0210d6a4::~Unk_0210d6a4() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    for (int i = 0; i < 4; i++) {
        if (unk_24[i] != 0) {
            layer->func_02057a10(unk_24[i]);
        }
        layer->func_02057a10(unk_14[i]);
        unk_24[i] = 0;
        unk_14[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (unk_4C[i] != 0) {
            layer->func_02057a10(unk_4C[i]);
        }
        unk_4C[i] = 0;
        unk_3C[i] = 0;
    }
    for (int i = 0; i < 2; i++) {
        if (unk_5C[i] != 0) {
            layer->func_02057a10(unk_5C[i]);
        }
        unk_5C[i] = 0;
        unk_34[i] = 0;
    }
    layer->func_02057a10(unk_68);
    unk_68 = 0;
    unk_70 = 0;
    layer->func_02057a10(unk_64);
    unk_64 = 0;
    unk_6C = 0;
    layer->func_02057a10(unk_10);
    unk_10 = 0;
    layer->func_02057a10(unk_0C);
    unk_0C = 0;
}

#include <nitro/code32.h>

void func_ov002_0210cbcc(Unk_0210d6a4* car, BOOL on) {
    Unk_027e0bb8_9C_18* m = matOf(car->unk_0C);
    car->unk_294 = on;
    if (on) {
        m->unk_04 += 3;
    } else {
        m->unk_04 -= 3;
    }
    if (m->unk_04 > car->unk_2C9) {
        m->unk_04 = car->unk_2C9;
    }
    if (m->unk_04 < car->unk_2C8) {
        m->unk_04 = car->unk_2C8;
    }
}

void func_ov002_0210cb80(Unk_0210d6a4* car, BOOL on) {
    Unk_027e0bb8_9C_18* m = matOf(car->unk_0C);
    car->unk_295 = on;
    if (on) {
        m->unk_05 += 3;
    } else {
        m->unk_05 -= 3;
    }
    if (m->unk_05 > 24) {
        m->unk_05 = 24;
    }
    if (m->unk_05 < 0) {
        m->unk_05 = 0;
    }
}

void func_ov002_0210c45c(Unk_0210d6a4* car) {
    RaceTrack* race = raceTrack;
    PlayerManager* players = playerManager;
    u8 shadow = car->unk_297;
    s32 local = raceTrackGetFollowedPlayer(race);
    s32 d;  // REVISIT: declared before idx for the registers
    s32 idx = ((Unk_027e0bb4_Elem*)car->unk_08)->unk_50;
    if (local != idx) {
        d = (s32)players->distances[local][idx];
        if (d < 0x5000) {
            shadow = 0;
        }
        if (idx == 3 && (s32)players->distances[2][3] < 0x200) {
            d = 0;
        }
        if (idx == 2 && (s32)players->distances[1][2] < 0x200) {
            d = 0;
        }
        car->unk_0C->unk_10 = car->unk_274 && d > 0x19a;
        if (!car->unk_0C->unk_10 && car->unk_10 != 0) {
            car->unk_10->unk_10 = 0;
        }
    }
    if (car->unk_0C->unk_10) {
        MI_CpuCopyFast(&car->unk_88, &car->unk_0C->unk_20, sizeof(MtxFx43));
        if (car->unk_2B8 != 0) {
            fx32 a = car->unk_2B8;
            MtxFx43 rot;
            const VecFx32* axis = (const VecFx32*)car->unk_88.m[2];
            fx16 s = FX_SinIdx(Unk_radToIdx(a));
            fx16 c = FX_CosIdx(Unk_radToIdx(a));
            MTX_RotAxis43(&rot, axis, s, c);
            MTX_Concat33((const MtxFx33*)&car->unk_0C->unk_20, (const MtxFx33*)&rot, (MtxFx33*)&car->unk_0C->unk_20);
        }
        car->unk_0C->unk_85 = 31;
        car->unk_14[0]->unk_85 = 31;
        car->unk_14[1]->unk_85 = 31;
        car->unk_14[2]->unk_85 = 31;
        car->unk_14[3]->unk_85 = 31;
        if (car->unk_297) {
            MtxFx43* m = &car->unk_10->unk_20;
            MI_CpuCopyFast(&car->unk_88, m, sizeof(MtxFx43));
            fx32 z = (fx32)(((fx64)car->unk_C0 * 0x11fLL + 0x800) >> FX32_SHIFT);
            fx32 y = (fx32)(((fx64)car->unk_BC * 0x11fLL + 0x800) >> FX32_SHIFT);
            fx32 x = (fx32)(((fx64)car->unk_B8 * 0x11fLL + 0x800) >> FX32_SHIFT);
            m->_30 += x;
            m->_31 += y;
            m->_32 += z;
            m->_31 -= 0x666;
            car->unk_10->unk_10 = shadow;
        }
        if (car->unk_84 == 0) {
            posOf(car->unk_4C[0]) = Vec(car->unk_C4[0]._30, car->unk_C4[0]._31 - 0x400, car->unk_C4[0]._32);
            posOf(car->unk_4C[1]) = Vec(car->unk_C4[1]._30, car->unk_C4[1]._31 - 0x400, car->unk_C4[1]._32);
            posOf(car->unk_4C[2]) = Vec(car->unk_C4[2]._30, car->unk_C4[2]._31 - 0x400, car->unk_C4[2]._32);
            posOf(car->unk_4C[3]) = Vec(car->unk_C4[3]._30, car->unk_C4[3]._31 - 0x400, car->unk_C4[3]._32);
            Vec tmp;
            const Vec* v;
            if (car->unk_2CB) {
                tmp = Vec(FX_Mul(car->unk_88._20, data_ov002_0212d138), FX_Mul(car->unk_88._21, data_ov002_0212d138),
                          FX_Mul(car->unk_88._22, data_ov002_0212d138));
                v = &tmp;
            } else {
                v = (const Vec*)&car->unk_2D0;
            }
            Vec vel = *v;
            BOOL front = car->unk_26C > car->unk_2DC && car->unk_294;
            BOOL rear = car->unk_298 != 0 || car->unk_270 > car->unk_2E0 || car->unk_270 < -car->unk_2E0 || car->unk_2CB;
            func_ov002_0210b7e4(car->unk_3C[0], vel, front && car->unk_264[0]);
            func_ov002_0210b7e4(car->unk_3C[1], vel, front && car->unk_264[1]);
            func_ov002_0210b7e4(car->unk_3C[2], vel, rear && car->unk_264[2]);
            func_ov002_0210b7e4(car->unk_3C[3], vel, rear && car->unk_264[3]);
            if (car->unk_298 != 0) {
                car->unk_298--;
            }
        }
        if (car->unk_84 == 0) {
            if (car->unk_2CC) {
                for (int i = 0; i < 4; i++) {
                    if (car->unk_14[i]->unk_10) {
                        MI_CpuCopyFast(&car->unk_C4[i], &car->unk_14[i]->unk_20, sizeof(MtxFx43));
                    }
                    if (car->unk_24[i] != 0 && car->unk_24[i]->unk_10) {
                        MI_CpuCopyFast(&car->unk_184[i], &car->unk_24[i]->unk_20, sizeof(MtxFx43));
                    }
                }
            } else if (!car->unk_268) {
                func_ov002_0210c040(car);
                car->unk_268 = 1;
            }
            car->unk_14[0]->unk_10 = 1;
            car->unk_14[1]->unk_10 = 1;
            car->unk_14[2]->unk_10 = 1;
            car->unk_14[3]->unk_10 = 1;
            if (car->unk_24[0] != 0) {
                car->unk_24[0]->unk_10 = 1;
            }
            if (car->unk_24[1] != 0) {
                car->unk_24[1]->unk_10 = 1;
            }
            if (car->unk_24[2] != 0) {
                car->unk_24[2]->unk_10 = 1;
            }
            if (car->unk_24[3] != 0) {
                car->unk_24[3]->unk_10 = 1;
            }
        }
    }
    if (car->unk_64 != 0) {
        car->unk_6C->func_020a0004((VecFx32*)car->unk_88.m[3]);
        car->unk_70->func_020cf49c((VecFx32*)car->unk_88.m[3]);
        posOf(car->unk_64) = Vec(car->unk_88._30, car->unk_88._31 + 0xd1f, car->unk_88._32);
        posOf(car->unk_68) = posOf(car->unk_64);
        car->unk_64->unk_10 = car->unk_0C->unk_10;
        car->unk_68->unk_10 = car->unk_0C->unk_10;
    }
    car->unk_268 = 0;
    car->unk_2CC = 0;
    car->unk_2CB = 0;
}

void func_ov002_0210c2f4(Unk_0210d6a4* car, u32 lod, int force) {
    if (car->unk_84 == lod && !force) {
        return;
    }
    car->unk_84 = lod;
    for (int i = 0; i < 4; i++) {
        car->unk_14[i]->unk_10 = 0;
        if (car->unk_24[i] != 0) {
            car->unk_24[i]->unk_10 = 0;
        }
    }
    // REVISIT: the ternary keeps the four tests (the plain comparison is computed once).
    car->unk_4C[0]->unk_10 = lod == 0 ? TRUE : FALSE;
    car->unk_4C[1]->unk_10 = lod == 0 ? TRUE : FALSE;
    car->unk_4C[2]->unk_10 = lod == 0 ? TRUE : FALSE;
    car->unk_4C[3]->unk_10 = lod == 0 ? TRUE : FALSE;
    if (lod != 0) {
        func_ov002_0210b7b4(car->unk_3C[0]);
        func_ov002_0210b7b4(car->unk_3C[1]);
        func_ov002_0210b7b4(car->unk_3C[2]);
        func_ov002_0210b7b4(car->unk_3C[3]);
    }
    if (lod != 0) {
        car->unk_298 = 0;
        if (car->unk_34[0] != 0) {
            func_ov002_0210af58(car->unk_34[0]);
        }
        if (car->unk_34[1] != 0) {
            func_ov002_0210af58(car->unk_34[1]);
        }
    }
    if (lod <= 2) {
        car->unk_10->unk_10 = car->unk_274;
        car->unk_297 = car->unk_274;
    } else {
        car->unk_10->unk_10 = 0;
        car->unk_297 = 0;
    }
    if (lod == 4) {
        car->unk_0C->unk_10 = 0;
        return;
    }
    car->unk_0C->unk_10 = car->unk_274;
    setModel(car->unk_0C, car->unk_74[lod]);
}

void func_ov002_0210c288(Unk_0210d6a4* car) {
    if (car->unk_34[0] != 0) {
        func_ov002_0210af58(car->unk_34[0]);
    }
    if (car->unk_34[1] != 0) {
        func_ov002_0210af58(car->unk_34[1]);
    }
    if (car->unk_3C[0] != 0) {
        func_ov002_0210b7b4(car->unk_3C[0]);
    }
    if (car->unk_3C[1] != 0) {
        func_ov002_0210b7b4(car->unk_3C[1]);
    }
    if (car->unk_3C[2] != 0) {
        func_ov002_0210b7b4(car->unk_3C[2]);
    }
    if (car->unk_3C[3] != 0) {
        func_ov002_0210b7b4(car->unk_3C[3]);
    }
}

void func_ov002_0210c270(Unk_0210d6a4* car, int a) {
    car->unk_274 = a;
    func_ov002_0210c2f4(car, car->unk_84, 1);
}

void func_ov002_0210c26c(Unk_0210d6a4* car, int a) {}

void func_ov002_0210c040(Unk_0210d6a4* car) {
    while (car->unk_2B4 > 0x6488) {
        car->unk_2B4 -= 0x6488;
    }
    fx32 a = car->unk_2B4;
    MtxFx43 rot;
    MTX_RotX43(&rot, FX_SinIdx(Unk_radToIdx(a)), FX_CosIdx(Unk_radToIdx(a)));
    MtxFx43 m;
    MI_CpuCopyFast(&rot, &m, sizeof(MtxFx43));
    MTX_Concat43(&m, &car->unk_88, &m);
    m._30 = car->unk_29C;
    m._31 = car->unk_2A0;
    m._32 = car->unk_2A4;
    MTX_MultVec43((VecFx32*)m.m[3], &car->unk_88, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[0], sizeof(MtxFx43));
    m._30 = car->unk_29C;
    m._31 = car->unk_2A0;
    m._32 = car->unk_2A4;
    m._30 = -m._30;
    MTX_MultVec43((VecFx32*)m.m[3], &car->unk_88, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[1], sizeof(MtxFx43));
    m._30 = car->unk_2A8;
    m._31 = car->unk_2AC;
    m._32 = car->unk_2B0;
    MTX_MultVec43((VecFx32*)m.m[3], &car->unk_88, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[2], sizeof(MtxFx43));
    m._30 = car->unk_2A8;
    m._31 = car->unk_2AC;
    m._32 = car->unk_2B0;
    m._30 = -m._30;
    MTX_MultVec43((VecFx32*)m.m[3], &car->unk_88, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[3], sizeof(MtxFx43));
}

void Unk_020a58ac_304::func_0210c00c(int i, const MtxFx43* m) {
    if (i >= 4) {
        return;
    }
    MI_CpuCopyFast(m, &unk_184[i], sizeof(MtxFx43));
}

void Unk_020a58ac_304::func_0210bfb8(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v) {
    if (i >= 4) {
        return;
    }
    MI_CpuCopyFast(m, &unk_C4[i], sizeof(MtxFx43));
    unk_264[i] = contact;
    unk_254[i] = surface;
    unk_244[i] = v;
    unk_2CC = 1;
}

// REVISIT: the lod loop steps the index through the next index (i = n) and its index is a CarLod (see there).
void func_ov002_0210bdfc(Unk_0210d6a4* car, s32 variant) {
    const char* name = raceSetupGetEnvironmentName(raceSetup, raceSetup->environment);
    for (CarLod i = CAR_LOD_0; i < CAR_LOD_COUNT;) {
        CarLod n = (CarLod)(i + 1);
        int lod = n;
        if (n >= 2) {
            lod = 3;
        }
        char path[128];
        snprintf(path, sizeof(path), "Cars/%s/%d/lod%d", name, variant, lod);
        car->unk_74[i].func_020443bc(path);
        i = n;
    }
    setModel(car->unk_0C, car->unk_74[car->unk_84]);
    char buf[128];
    snprintf(buf, sizeof(buf), "Cars/%s/%d/lod1", name, variant);
    matOf(car->unk_0C)->unk_1C.func_020443bc(buf);
    if (raceSetup->environment != 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            sprintf(buf, "Cars/%s/%d/fl", name, variant);
            break;
        case 1:
            sprintf(buf, "Cars/%s/%d/fr", name, variant);
            break;
        case 2:
            sprintf(buf, "Cars/%s/%d/rl", name, variant);
            break;
        case 3:
            sprintf(buf, "Cars/%s/%d/rr", name, variant);
            break;
        }
        setModel(car->unk_24[i], Unk_020069b8_T<Unk_020f35f0>(buf));
    }
}
