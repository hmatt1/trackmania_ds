// Overlay 2, 0x0210bdfc..0x0210e5cc (.text), 0x0212d138..0x0212d210 (.data): one translation unit, mixed ARM & Thumb.
//
// PlayerCar (0x2e4 bytes): a car's visuals in the race (src/unk_020aa35c.cpp makes one per player). It loads the
// body's lods ("Cars/<name>/<variant>/lod<n>"), the four wheels ("lwheel"/"rwheel"), the four hubs (fl, fr, rl, rr, on
// one environment only), the shadow and, in a network race, the player's name over the car ("network/font",
// "hud/backing"). It puts them on layer 0 of application and moves them each frame (playerCarUpdate) from the
// car's matrix (matrix) and the wheels' matrices the physics hand it (PlayerCarView::setWheel/setHubMatrix,
// main's name for this class). The object starts at 0x0210bdfc: 0x0210bddc and 0x0210bdec are virtual base thunks of
// the object before (its vtable slots 0x0212d0cc/0x0212d0d0). It ends with the destructor of the car's material
// VisualShader (ARM, the class's key function; src/unk_ov002_02120bf4.cpp makes one too) and its thunks.
// The ARM functions come in the reverse of their order here, then the Thumb counted pointers' destructors, the
// destructor, the constructor with the copies of the arrays' constructors, then VisualShader's destructors.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <stdio.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
// REVISIT: the models' handles' default constructor as an ARM explicit specialization: its copy (0x0210e4d0, for the
// array lodModels) is ARM, among the Thumb copies of the other arrays' constructors.
#include <nitro/code32.h>
template <>
inline NameId<GraphicsNames>::NameId() : id(-1) {}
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
extern "C" void _ZN19ShopBlockListScreen13func_020cff7cEP8Visual3d6NameIdI13GraphicsNamesE(
    Visual3d* v, const NameId<GraphicsNames>& key);
#define setModel _ZN19ShopBlockListScreen13func_020cff7cEP8Visual3d6NameIdI13GraphicsNamesE

struct PlayerNameText : ParticleSystem {
    u8 unk_14[0x28 - 0x14];
    PlayerNameText(const u8* text, u8 id);
    virtual ~PlayerNameText();
    virtual void update(u32 frame);
    void updateFromPosition(VecFx32* pos);
};

struct PlayerNameBacking : ParticleSystem {
    u8 unk_14[0x28 - 0x14];
    PlayerNameBacking(const u8* text, u8 id);
    virtual ~PlayerNameBacking();
    virtual void update(u32 frame);
    void updateFromPosition(VecFx32* pos);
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

struct PlayerView {
    u8 unk_00[0x50];
    u32 unk_50;
};

struct PlayerManager {
    std::vector<PlayerView*> players;  // See src/unk_ov002_0211fa40.cpp. Was unk_00.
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
extern ObjectPool visualShaderPool;

const char* raceSetupGetEnvironmentName(RaceSetup* p, s32 n);
s32 raceTrackGetFollowedPlayer(RaceTrack* p);
s32 trackSceneGetSurface(TrackScene* self, u32 idx);
void visualParticleSetTexture(VisualParticle* p, NameId<GraphicsNames> key);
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

static inline Vec& posOf(VisualParticle* p) {
    return *(Vec*)&p->posX;
}

// The particle emitters of the previous object (0x0210a6e8..0x0210bdfc); only their counted base is known here.
struct SprayEmitter : virtual RefCounted {};
struct FineSmokeEmitter : virtual RefCounted {};

extern "C" {
void sprayEmitterReset(SprayEmitter* p);
void fineSmokeEmitterReset(FineSmokeEmitter* p);
void fineSmokeEmitterUpdate(FineSmokeEmitter* p, Unk_ov002_0210bddc_Vec v, BOOL on);
VisualParticle* fineSmokeEmitterCreateVisual(FineSmokeEmitter* p);
// REVISIT: the emitter's constructor (src/unk_ov002_0210b578.cpp) by its symbol name, called on raw memory as the
// ROM does; the class here is only a view of it.
FineSmokeEmitter* _ZN16FineSmokeEmitterC1Ev(void* p);
}

// REVISIT: counted pointers written as non-template classes: their copies (the constructors 0x0210e4dc..0x0210e4f4,
// the destructors 0x0210cc18, 0x0210cc44) are Thumb while the template copy 0x0210e4d0 is ARM (every template copy
// takes the mode at the end of the file).
#define UNK_OV002_0210BDDC_PTR(Name, T)                                                                              \
    T* ptr;                                                                                                          \
    void release() {                                                                                                 \
        if (ptr != 0) {                                                                                              \
            RefCounted& p = *ptr;                                                                                  \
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
                RefCounted& b = *ptr;                                                                              \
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
    UNK_OV002_0210BDDC_PTR(Unk_02005a3c, Visual3d)
    ~Unk_02005a3c();
};

struct Unk_ov002_0210bddc_P34 {
    UNK_OV002_0210BDDC_PTR(Unk_ov002_0210bddc_P34, SprayEmitter)
    ~Unk_ov002_0210bddc_P34() { release(); }
};

struct Unk_ov002_0210bddc_P3C {
    UNK_OV002_0210BDDC_PTR(Unk_ov002_0210bddc_P3C, FineSmokeEmitter)
    ~Unk_ov002_0210bddc_P3C() { release(); }
};

// REVISIT: the name only: main's copy 0x0209d370, which the array destructor calls, is named for this type.
struct EditorGridOverlay;
template <>
struct RefPtr<EditorGridOverlay> {
    UNK_OV002_0210BDDC_PTR(RefPtr, VisualParticle)
    ~RefPtr();
};

// The car's material (src/unk_ov002_02120bf4.cpp makes one too); its destructor is this unit's.
// EVIDENCE: see src/unk_ov002_02120bf4.cpp (blocks of the "elVisualShader" pool). Was Unk_027e0bb8_9C_18.
struct VisualShader : virtual RefCounted {
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    u8 unk_08;
    fx32 unk_0C;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    NameId<GraphicsNames> unk_1C;
    u8 unk_20;
    u32 unk_24;
    s8 unk_28;
    s8 unk_29;
    s8 unk_2A;
    s8 unk_2B;
    NameId<GraphicsNames> unk_2C;
    NameId<GraphicsNames> unk_30;
    u8 unk_34;
    u32 unk_38;
    u8 unk_3C;
    u16 unk_3E;
    u32 unk_40;

    VisualShader()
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
    virtual ~VisualShader();

    static void* operator new(size_t size) { return poolAlloc(&visualShaderPool, size, size); }
    static void operator delete(void* p, size_t size) { poolFree(&visualShaderPool, p, size, size); }
};

// REVISIT: Visual3d's unk_18 holds the material.
static inline RefPtr<VisualShader>& matOf(Visual3d* v) {
    return *(RefPtr<VisualShader>*)&v->unk_18;
}

// ---- the car ----

// EVIDENCE: the class of Player::car (src/unk_ov002_02110e00.h has the players' view of it under this name): what
//   playerCarList->func_020aa4fc makes for each player; it shows the car (body lods "Cars/<name>/<variant>/lod<n>",
//   wheels, hubs, shadow, spray and fine smoke, the network name tag). Was Unk_0210d6a4.
struct PlayerCar : RefCounted {
    s32 unk_08;  // the player (PlayerView*)
    RefPtr<Visual3d> body;  // EVIDENCE: the body, shown with lodModels[shownLod] (playerCarSetLod). Was unk_0C.
    RefPtr<Visual3d> shadow;  // EVIDENCE: "Cars/<name>/shadow". Was unk_10.
    Unk_02005a3c wheels[4];  // EVIDENCE: "Cars/<name>/lwheel" / "rwheel". Was unk_14.
    Unk_02005a3c hubs[4];  // EVIDENCE: "Cars/<name>/<variant>/fl" (fr, rl, rr), on one environment only. Was unk_24.
    Unk_ov002_0210bddc_P34 sprays[2];  // EVIDENCE: SprayEmitters (reset by playerCarResetParticles; never made). Was unk_34.
    Unk_ov002_0210bddc_P3C fineSmokes[4];  // EVIDENCE: the wheels' FineSmokeEmitters, made in the constructor. Was unk_3C.
    RefPtr<EditorGridOverlay> fineSmokeVisuals[4];  // EVIDENCE: their elements (fineSmokeEmitterCreateVisual), placed under the wheels. Was unk_4C.
    RefPtr<EditorGridOverlay> sprayVisuals[2];  // EVIDENCE: removed from the layer with sprays in the destructor. Was unk_5C.
    RefPtr<VisualParticle> nameTextVisual;  // EVIDENCE: draws nameText with "network/font". Was unk_64.
    RefPtr<VisualParticle> nameBackingVisual;  // EVIDENCE: draws nameBacking with "hud/backing". Was unk_68.
    RefPtr<PlayerNameText> nameText;  // EVIDENCE: the player's name over the car in a network race. Was unk_6C.
    RefPtr<PlayerNameBacking> nameBacking;  // EVIDENCE: the quad behind it. Was unk_70.
    NameId<GraphicsNames> lodModels[4];  // EVIDENCE: the body's models "Cars/<name>/<variant>/lod<n>". Was unk_74.
    s32 shownLod;  // EVIDENCE: the lod playerCarSetLod last showed (4: no body). Was unk_84.
    MtxFx43 matrix;  // EVIDENCE: the car's transform the parts are placed from (playerCarUpdate, playerCarPlaceWheels). Was unk_88.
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
    u8 visible;  // EVIDENCE: playerCarSetVisible's flag: the body and (lods 0..2) the shadow are shown with it. Was unk_274.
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

    PlayerCar(int player, int name, int variant);
    virtual ~PlayerCar();
};

// REVISIT: the main module's and the players' name of the car class (unk_020a58ac.h).
struct PlayerCarView : PlayerCar {
    void setWheel(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v);
    void setHubMatrix(int i, const MtxFx43* m);
};

extern "C" {
fx32 data_ov002_0212d138 = 0x400;

void playerCarSetSkin(PlayerCar* car, s32 variant);
void playerCarPlaceWheels(PlayerCar* car);
void func_ov002_0210c26c(PlayerCar* car, int a);
void playerCarSetVisible(PlayerCar* car, int a);
void playerCarResetParticles(PlayerCar* car);
void playerCarSetLod(PlayerCar* car, u32 lod, int force);
void playerCarUpdate(PlayerCar* car);
void playerCarSetReverseLights(PlayerCar* car, BOOL on);
void func_ov002_0210cbcc(PlayerCar* car, BOOL on);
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
VisualShader::~VisualShader() {}
#include <nitro/codereset.h>

// As src/unk_ov002_02120bf4.cpp's setParticleSys.
static inline void setSys(VisualParticle* e, ParticleSystem* p) {
    e->system = p;
}

static inline fx32 safeDiv(fx32 a, fx32 b) {
    fx32 r = 0;
    if (b != 0) {
        r = FX_Div(a, b);
    }
    return r;
}

// REVISIT: an inline setter: the assignment written at the call keeps the counted pointer's address in a register.
static inline void setMat(Visual3d* v, Visual* m) {
    v->unk_18 = m;
}

// REVISIT: graphicsManager read through an inline: `g = graphicsManager` written out gives `g` the first of the
// constructor's three spill slots (sp+28) instead of the ROM's last (sp+36).
static inline GraphicsManagerBase* gfx() {
    return graphicsManager;
}

// The id (unk_50) of a player passed as an int. REVISIT: read through this inline in the network name test, the id
// is loaded again for the bit test after the call; written out there, the first load is reused.
static inline u32 playerId(int p) {
    return ((PlayerView*)p)->unk_50;
}

// REVISIT: the body lods' index as an enum: the compiler does not fold the entry test of a loop over an enum-typed
// index (`cmp i, #4; bge` before the loop, kept in the ROM here and in the constructor); an `int` index loses it.
enum CarLod { CAR_LOD_0, CAR_LOD_1, CAR_LOD_2, CAR_LOD_3, CAR_LOD_COUNT };

PlayerCar::PlayerCar(int player, int name, int variant)
    : unk_08(player),
      shownLod(1),
      unk_268(0),
      unk_26C(0),
      unk_270(0),
      visible(1),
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
    GraphicsManagerBase* g = gfx();
    RefPtr<Layer> layer = application->getLayer(0);
    for (int i = 0; i < 4; i++) {
        unk_254[i] = 0;
        unk_244[i] = 0;
    }
    MTX_Identity43(&matrix);
    body = new (visual3dPool) Visual3d();
    for (CarLod i = CAR_LOD_0; i < CAR_LOD_COUNT;) {
        CarLod n = (CarLod)(i + 1);
        int lod = n;
        if (n >= 2) {
            lod = 3;
        }
        char path[128];
        snprintf(path, sizeof(path), "Cars/%s/%d/lod%d", ((Unk_020069b8&)carName).c_str(), variant, lod);
        lodModels[i].assign(path);
        g->loadModel(lodModels[i], FALSE);
        if (i == 0) {
            g->keepModel(lodModels[i], 0);
            g->getModelSize(lodModels[i], (VecFx32*)&unk_278);
        }
        i = n;
    }
    body->unk_86_5 = 1;
    setModel(body, lodModels[0]);
    // REVISIT: Visual3d's unk_18 holds the material; the counted pointer's code is the same for either type.
    setMat(body, (Visual*)new VisualShader());
    matOf(body)->unk_04 = 0;
    matOf(body)->unk_05 = 0;
    matOf(body)->unk_06 = 0;
    if (unk_08 == (s32)players->players[players->localPlayerIndex] || isGhost(players, unk_08)) {
        body->unk_08 = 14;
    } else {
        body->unk_08 = 21;
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "Cars/%s/%d/lod1", ((Unk_020069b8&)carName).c_str(), variant);
    matOf(body)->unk_1C.assign(buf);
    layer->addVisual(body);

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
    surface = trackSceneGetSurface(trackScene, -1);

    char path[128];
    for (u32 i = 0; i < 4; i++) {
        const char* wheel;
        if (i == 0 || i == 2) {
            wheel = "lwheel";
        } else {
            wheel = "rwheel";
        }
        snprintf(path, sizeof(path), "Cars/%s/%s", ((Unk_020069b8&)carName).c_str(), wheel);
        wheels[i] = new (visual3dPool) Visual3d();
        setModel(wheels[i], NameId<GraphicsNames>(path));
        wheels[i]->unk_86_5 = 0;
        Visual3d* w = wheels[i];
        w->unk_08 = (i == 0 || i == 2) ? 16 : 18;
        layer->addVisual(wheels[i]);
        g->loadModel(NameId<GraphicsNames>(path), FALSE);
        if (i <= 1) {
            g->keepModel(NameId<GraphicsNames>(path), 0);
        }
        MTX_Identity43(&unk_C4[i]);
        unk_264[i] = 1;
        unk_254[i] = surface;
        if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0))) {
            hubs[i] = new (visual3dPool) Visual3d();
            switch (i) {
            case 0:
                sprintf(path, "Cars/%s/%d/fl", ((Unk_020069b8&)carName).c_str(), variant);
                break;
            case 1:
                sprintf(path, "Cars/%s/%d/fr", ((Unk_020069b8&)carName).c_str(), variant);
                break;
            case 2:
                sprintf(path, "Cars/%s/%d/rl", ((Unk_020069b8&)carName).c_str(), variant);
                break;
            case 3:
                sprintf(path, "Cars/%s/%d/rr", ((Unk_020069b8&)carName).c_str(), variant);
                break;
            }
            setModel(hubs[i], NameId<GraphicsNames>(path));
            hubs[i]->unk_86_5 = 0;
            Visual3d* h = hubs[i];
            h->unk_08 = (i == 0 || i == 2) ? 19 : 20;
            setMat(hubs[i], body->unk_18);
            layer->addVisual(hubs[i]);
            g->loadModel(NameId<GraphicsNames>(hubs[i]->unk_1C.c_str()), FALSE);
            g->keepModel(hubs[i]->unk_1C, 1);
        }
    }

    if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1))) {
        unk_2C8 = 10;
        unk_2C9 = 23;
        matOf(body)->unk_04 = unk_2C8;
        matOf(body)->unk_06 = 19;
        unk_2DC = 0x2c000;
        unk_2E0 = 0xc000;
    } else if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0))) {
        unk_2DC = 0x24000;
        unk_2E0 = 0xa000;
    }

    snprintf(buf, sizeof(buf), "Cars/%s/shadow", ((Unk_020069b8&)carName).c_str());
    NameId<GraphicsNames> shadowKey(buf);
    shadow = new (visual3dPool) Visual3d();
    setModel(shadow, shadowKey);
    shadow->unk_86_1 = 1;
    shadow->unk_10 = 1;
    shadow->unk_86_5 = 0;
    if (unk_08 == (s32)players->players[players->localPlayerIndex] || isGhost(players, unk_08)) {
        shadow->unk_08 = 16;
    } else {
        shadow->unk_08 = 24;
    }
    layer->addVisual(shadow);
    g->loadModel(shadowKey, FALSE);
    g->keepModel(shadowKey, 1);

    for (int i = 0; i < 4; i++) {
        FineSmokeEmitter* e = (FineSmokeEmitter*)::operator new(0x6c);
        if (e != 0) {
            e = _ZN16FineSmokeEmitterC1Ev(e);
        }
        fineSmokes[i] = e;
        fineSmokeVisuals[i] = fineSmokeEmitterCreateVisual(fineSmokes[i]);
        layer->addVisual(fineSmokeVisuals[i]);
    }

    NetworkGame* net = networkGame;
    Unk_ov002_0210bddc_Save* save = saveTables;
    Unk_ov002_0210bddc_SaveEntry* entry = save->unk_04[save->unk_02 * 3].unk_00;
    if (net->inNetworkGame && entry->unk_22 && net->getLocalPlayer() != playerId(player) &&
        (net->unk_BE & (1 << playerId(player)))) {
        nameText = new PlayerNameText((const u8*)net->getPlayerName(((PlayerView*)player)->unk_50), 0x3e - ((PlayerView*)player)->unk_50);
        nameTextVisual = new VisualParticle();
        setSys(nameTextVisual, nameText);
        visualParticleSetTexture(nameTextVisual, NameId<GraphicsNames>("network/font"));
        *(Vec*)&nameTextVisual->scaleX = Vec(0x3b85, 0x3b85, 0x3b85);
        nameTextVisual->unk_10 = 0;
        layer->addVisual(nameTextVisual);
        nameBacking = new PlayerNameBacking((const u8*)net->getPlayerName(((PlayerView*)player)->unk_50), 0x34 - ((PlayerView*)player)->unk_50);
        nameBackingVisual = new VisualParticle();
        setSys(nameBackingVisual, nameBacking);
        visualParticleSetTexture(nameBackingVisual, NameId<GraphicsNames>("hud/backing"));
        *(Vec*)&nameBackingVisual->scaleX = Vec(0x3b85, 0x3b85, 0x3b85);
        nameBackingVisual->unk_10 = 0;
        layer->addVisual(nameBackingVisual);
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

PlayerCar::~PlayerCar() {
    RefPtr<Layer> layer = application->getLayer(0);
    for (int i = 0; i < 4; i++) {
        if (hubs[i] != 0) {
            layer->removeVisual(hubs[i]);
        }
        layer->removeVisual(wheels[i]);
        hubs[i] = 0;
        wheels[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (fineSmokeVisuals[i] != 0) {
            layer->removeVisual(fineSmokeVisuals[i]);
        }
        fineSmokeVisuals[i] = 0;
        fineSmokes[i] = 0;
    }
    for (int i = 0; i < 2; i++) {
        if (sprayVisuals[i] != 0) {
            layer->removeVisual(sprayVisuals[i]);
        }
        sprayVisuals[i] = 0;
        sprays[i] = 0;
    }
    layer->removeVisual(nameBackingVisual);
    nameBackingVisual = 0;
    nameBacking = 0;
    layer->removeVisual(nameTextVisual);
    nameTextVisual = 0;
    nameText = 0;
    layer->removeVisual(shadow);
    shadow = 0;
    layer->removeVisual(body);
    body = 0;
}

#include <nitro/code32.h>

// NOTE: like playerCarSetReverseLights for the body material's unk_04 (between unk_2C8 and unk_2C9) and unk_294;
//   LocalPlayer's update passes (unk_C1 and a forward gear) or (unk_C0 and reverse): perhaps the brake lights, but
//   the two player bytes are not named.
void func_ov002_0210cbcc(PlayerCar* car, BOOL on) {
    VisualShader* m = matOf(car->body);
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

// EVIDENCE: LocalPlayer's update calls it with (gear < 0) every frame (the network player with a flag of its
//   state): steps the body material's unk_05 up by 3 to 24 when on, down to 0 when off. Was func_ov002_0210cb80.
void playerCarSetReverseLights(PlayerCar* car, BOOL on) {
    VisualShader* m = matOf(car->body);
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

// EVIDENCE: src/unk_020aa35c.cpp calls it for every car each frame: places the body, shadow, wheels, hubs, smoke
//   and name tag from matrix and the wheels' matrices. Was func_ov002_0210c45c.
void playerCarUpdate(PlayerCar* car) {
    RaceTrack* race = raceTrack;
    PlayerManager* players = playerManager;
    u8 shadow = car->unk_297;
    s32 local = raceTrackGetFollowedPlayer(race);
    s32 d;  // REVISIT: declared before idx for the registers
    s32 idx = ((PlayerView*)car->unk_08)->unk_50;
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
        car->body->unk_10 = car->visible && d > 0x19a;
        if (!car->body->unk_10 && car->shadow != 0) {
            car->shadow->unk_10 = 0;
        }
    }
    if (car->body->unk_10) {
        MI_CpuCopyFast(&car->matrix, &car->body->unk_20, sizeof(MtxFx43));
        if (car->unk_2B8 != 0) {
            fx32 a = car->unk_2B8;
            MtxFx43 rot;
            const VecFx32* axis = (const VecFx32*)car->matrix.m[2];
            fx16 s = FX_SinIdx(Unk_radToIdx(a));
            fx16 c = FX_CosIdx(Unk_radToIdx(a));
            MTX_RotAxis43(&rot, axis, s, c);
            MTX_Concat33((const MtxFx33*)&car->body->unk_20, (const MtxFx33*)&rot, (MtxFx33*)&car->body->unk_20);
        }
        car->body->unk_85 = 31;
        car->wheels[0]->unk_85 = 31;
        car->wheels[1]->unk_85 = 31;
        car->wheels[2]->unk_85 = 31;
        car->wheels[3]->unk_85 = 31;
        if (car->unk_297) {
            MtxFx43* m = &car->shadow->unk_20;
            MI_CpuCopyFast(&car->matrix, m, sizeof(MtxFx43));
            fx32 z = (fx32)(((fx64)car->unk_C0 * 0x11fLL + 0x800) >> FX32_SHIFT);
            fx32 y = (fx32)(((fx64)car->unk_BC * 0x11fLL + 0x800) >> FX32_SHIFT);
            fx32 x = (fx32)(((fx64)car->unk_B8 * 0x11fLL + 0x800) >> FX32_SHIFT);
            m->_30 += x;
            m->_31 += y;
            m->_32 += z;
            m->_31 -= 0x666;
            car->shadow->unk_10 = shadow;
        }
        if (car->shownLod == 0) {
            posOf(car->fineSmokeVisuals[0]) = Vec(car->unk_C4[0]._30, car->unk_C4[0]._31 - 0x400, car->unk_C4[0]._32);
            posOf(car->fineSmokeVisuals[1]) = Vec(car->unk_C4[1]._30, car->unk_C4[1]._31 - 0x400, car->unk_C4[1]._32);
            posOf(car->fineSmokeVisuals[2]) = Vec(car->unk_C4[2]._30, car->unk_C4[2]._31 - 0x400, car->unk_C4[2]._32);
            posOf(car->fineSmokeVisuals[3]) = Vec(car->unk_C4[3]._30, car->unk_C4[3]._31 - 0x400, car->unk_C4[3]._32);
            Vec tmp;
            const Vec* v;
            if (car->unk_2CB) {
                tmp = Vec(FX_Mul(car->matrix._20, data_ov002_0212d138), FX_Mul(car->matrix._21, data_ov002_0212d138),
                          FX_Mul(car->matrix._22, data_ov002_0212d138));
                v = &tmp;
            } else {
                v = (const Vec*)&car->unk_2D0;
            }
            Vec vel = *v;
            BOOL front = car->unk_26C > car->unk_2DC && car->unk_294;
            BOOL rear = car->unk_298 != 0 || car->unk_270 > car->unk_2E0 || car->unk_270 < -car->unk_2E0 || car->unk_2CB;
            fineSmokeEmitterUpdate(car->fineSmokes[0], vel, front && car->unk_264[0]);
            fineSmokeEmitterUpdate(car->fineSmokes[1], vel, front && car->unk_264[1]);
            fineSmokeEmitterUpdate(car->fineSmokes[2], vel, rear && car->unk_264[2]);
            fineSmokeEmitterUpdate(car->fineSmokes[3], vel, rear && car->unk_264[3]);
            if (car->unk_298 != 0) {
                car->unk_298--;
            }
        }
        if (car->shownLod == 0) {
            if (car->unk_2CC) {
                for (int i = 0; i < 4; i++) {
                    if (car->wheels[i]->unk_10) {
                        MI_CpuCopyFast(&car->unk_C4[i], &car->wheels[i]->unk_20, sizeof(MtxFx43));
                    }
                    if (car->hubs[i] != 0 && car->hubs[i]->unk_10) {
                        MI_CpuCopyFast(&car->unk_184[i], &car->hubs[i]->unk_20, sizeof(MtxFx43));
                    }
                }
            } else if (!car->unk_268) {
                playerCarPlaceWheels(car);
                car->unk_268 = 1;
            }
            car->wheels[0]->unk_10 = 1;
            car->wheels[1]->unk_10 = 1;
            car->wheels[2]->unk_10 = 1;
            car->wheels[3]->unk_10 = 1;
            if (car->hubs[0] != 0) {
                car->hubs[0]->unk_10 = 1;
            }
            if (car->hubs[1] != 0) {
                car->hubs[1]->unk_10 = 1;
            }
            if (car->hubs[2] != 0) {
                car->hubs[2]->unk_10 = 1;
            }
            if (car->hubs[3] != 0) {
                car->hubs[3]->unk_10 = 1;
            }
        }
    }
    if (car->nameTextVisual != 0) {
        car->nameText->updateFromPosition((VecFx32*)car->matrix.m[3]);
        car->nameBacking->updateFromPosition((VecFx32*)car->matrix.m[3]);
        posOf(car->nameTextVisual) = Vec(car->matrix._30, car->matrix._31 + 0xd1f, car->matrix._32);
        posOf(car->nameBackingVisual) = posOf(car->nameTextVisual);
        car->nameTextVisual->unk_10 = car->body->unk_10;
        car->nameBackingVisual->unk_10 = car->body->unk_10;
    }
    car->unk_268 = 0;
    car->unk_2CC = 0;
    car->unk_2CB = 0;
}

// EVIDENCE: shows lodModels[lod] on the body (none for 4), the shadow up to lod 2, the smoke at lod 0 only;
//   src/unk_020aa35c.cpp chooses it for each car. Was func_ov002_0210c2f4.
void playerCarSetLod(PlayerCar* car, u32 lod, int force) {
    if (car->shownLod == lod && !force) {
        return;
    }
    car->shownLod = lod;
    for (int i = 0; i < 4; i++) {
        car->wheels[i]->unk_10 = 0;
        if (car->hubs[i] != 0) {
            car->hubs[i]->unk_10 = 0;
        }
    }
    // REVISIT: the ternary keeps the four tests (the plain comparison is computed once).
    car->fineSmokeVisuals[0]->unk_10 = lod == 0 ? TRUE : FALSE;
    car->fineSmokeVisuals[1]->unk_10 = lod == 0 ? TRUE : FALSE;
    car->fineSmokeVisuals[2]->unk_10 = lod == 0 ? TRUE : FALSE;
    car->fineSmokeVisuals[3]->unk_10 = lod == 0 ? TRUE : FALSE;
    if (lod != 0) {
        fineSmokeEmitterReset(car->fineSmokes[0]);
        fineSmokeEmitterReset(car->fineSmokes[1]);
        fineSmokeEmitterReset(car->fineSmokes[2]);
        fineSmokeEmitterReset(car->fineSmokes[3]);
    }
    if (lod != 0) {
        car->unk_298 = 0;
        if (car->sprays[0] != 0) {
            sprayEmitterReset(car->sprays[0]);
        }
        if (car->sprays[1] != 0) {
            sprayEmitterReset(car->sprays[1]);
        }
    }
    if (lod <= 2) {
        car->shadow->unk_10 = car->visible;
        car->unk_297 = car->visible;
    } else {
        car->shadow->unk_10 = 0;
        car->unk_297 = 0;
    }
    if (lod == 4) {
        car->body->unk_10 = 0;
        return;
    }
    car->body->unk_10 = car->visible;
    setModel(car->body, car->lodModels[lod]);
}

// EVIDENCE: resets the spray and fine smoke emitters (sprayEmitterReset, fineSmokeEmitterReset); the local player
//   calls it. Was func_ov002_0210c288.
void playerCarResetParticles(PlayerCar* car) {
    if (car->sprays[0] != 0) {
        sprayEmitterReset(car->sprays[0]);
    }
    if (car->sprays[1] != 0) {
        sprayEmitterReset(car->sprays[1]);
    }
    if (car->fineSmokes[0] != 0) {
        fineSmokeEmitterReset(car->fineSmokes[0]);
    }
    if (car->fineSmokes[1] != 0) {
        fineSmokeEmitterReset(car->fineSmokes[1]);
    }
    if (car->fineSmokes[2] != 0) {
        fineSmokeEmitterReset(car->fineSmokes[2]);
    }
    if (car->fineSmokes[3] != 0) {
        fineSmokeEmitterReset(car->fineSmokes[3]);
    }
}

// EVIDENCE: sets visible and shows the current lod again (playerCarSetLod with force). Was func_ov002_0210c270.
void playerCarSetVisible(PlayerCar* car, int a) {
    car->visible = a;
    playerCarSetLod(car, car->shownLod, 1);
}

void func_ov002_0210c26c(PlayerCar* car, int a) {}

// EVIDENCE: the four wheels' matrices (unk_C4) from matrix, CarParams frontWheel/rearWheel (unk_29C.., unk_2A8..,
//   x mirrored for the right side) and the spin angle unk_2B4 (MTX_RotX43). Was func_ov002_0210c040.
void playerCarPlaceWheels(PlayerCar* car) {
    while (car->unk_2B4 > 0x6488) {
        car->unk_2B4 -= 0x6488;
    }
    fx32 a = car->unk_2B4;
    MtxFx43 rot;
    MTX_RotX43(&rot, FX_SinIdx(Unk_radToIdx(a)), FX_CosIdx(Unk_radToIdx(a)));
    MtxFx43 m;
    MI_CpuCopyFast(&rot, &m, sizeof(MtxFx43));
    MTX_Concat43(&m, &car->matrix, &m);
    m._30 = car->unk_29C;
    m._31 = car->unk_2A0;
    m._32 = car->unk_2A4;
    MTX_MultVec43((VecFx32*)m.m[3], &car->matrix, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[0], sizeof(MtxFx43));
    m._30 = car->unk_29C;
    m._31 = car->unk_2A0;
    m._32 = car->unk_2A4;
    m._30 = -m._30;
    MTX_MultVec43((VecFx32*)m.m[3], &car->matrix, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[1], sizeof(MtxFx43));
    m._30 = car->unk_2A8;
    m._31 = car->unk_2AC;
    m._32 = car->unk_2B0;
    MTX_MultVec43((VecFx32*)m.m[3], &car->matrix, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[2], sizeof(MtxFx43));
    m._30 = car->unk_2A8;
    m._31 = car->unk_2AC;
    m._32 = car->unk_2B0;
    m._30 = -m._30;
    MTX_MultVec43((VecFx32*)m.m[3], &car->matrix, (VecFx32*)m.m[3]);
    MI_CpuCopyFast(&m, &car->unk_C4[3], sizeof(MtxFx43));
}

void PlayerCarView::setHubMatrix(int i, const MtxFx43* m) {
    if (i >= 4) {
        return;
    }
    MI_CpuCopyFast(m, &unk_184[i], sizeof(MtxFx43));
}

void PlayerCarView::setWheel(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v) {
    if (i >= 4) {
        return;
    }
    MI_CpuCopyFast(m, &unk_C4[i], sizeof(MtxFx43));
    unk_264[i] = contact;
    unk_254[i] = surface;
    unk_244[i] = v;
    unk_2CC = 1;
}

// EVIDENCE: sets the car's models to skin variant ("Cars/<env>/<variant>/lod1..3", the wheel hubs "fl".."rr" in the
//   stadium), the path the skin shop and the vehicle select use for a colour ("cars/<name>/<skin>/"); HotSeatRace
//   passes each turn's player's. Was func_ov002_0210bdfc.
// REVISIT: the lod loop steps the index through the next index (i = n) and its index is a CarLod (see there).
void playerCarSetSkin(PlayerCar* car, s32 variant) {
    const char* name = raceSetupGetEnvironmentName(raceSetup, raceSetup->environment);
    for (CarLod i = CAR_LOD_0; i < CAR_LOD_COUNT;) {
        CarLod n = (CarLod)(i + 1);
        int lod = n;
        if (n >= 2) {
            lod = 3;
        }
        char path[128];
        snprintf(path, sizeof(path), "Cars/%s/%d/lod%d", name, variant, lod);
        car->lodModels[i].assign(path);
        i = n;
    }
    setModel(car->body, car->lodModels[car->shownLod]);
    char buf[128];
    snprintf(buf, sizeof(buf), "Cars/%s/%d/lod1", name, variant);
    matOf(car->body)->unk_1C.assign(buf);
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
        setModel(car->hubs[i], NameId<GraphicsNames>(buf));
    }
}
