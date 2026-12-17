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

// ShopBlockListScreen::setModelName (src/unk_020d0734.h has it inline, the key by value; the ROM calls the main module's
// copy). REVISIT: the car passes its own handles without a copy, which the by-value declaration cannot give; declared
// by its mangled name with the key by reference, as src/unk_ov002_0210f0e8.cpp does.
extern "C" void _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE(
    Visual3d* v, const NameId<GraphicsNames>& key);
#define setModel _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE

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
    u32 index;  // See src/unk_027e0bb4.h (Player::index). Was unk_50.
};

struct PlayerManager {
    std::vector<PlayerView*> players;  // See src/unk_ov002_0211fa40.cpp. Was unk_00.
    u8 unk_0C[0x34 - 0x0c];
    s32 localPlayerIndex;  // See src/unk_ov002_0211fa40.cpp. Was unk_34.
    u8 unk_38[4];
    fx64 distances[8][8];  // See src/unk_ov002_0211fa40.cpp. Was unk_3C.
    s32 lastRecordingGhost;  // See src/unk_ov002_0211fa40.cpp. Was unk_23C.
};

struct RaceTrack;
struct TrackScene;

// EVIDENCE: a view of Profile (saveTables' entry 3 * profile). Was Unk_ov002_0210bddc_SaveEntry.
struct ProfileView {
    u8 unk_00[0x22];
    u8 unk_22;
};

// EVIDENCE: a view of SaveTables (saveTables; the current profile at 0x02, the tables at 0x04). Was Unk_ov002_0210bddc_Save.
struct SaveTablesView {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    struct {
        ProfileView* unk_00;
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
extern SaveTablesView* saveTables;
extern ObjectPool visualShaderPool;

const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
s32 raceTrackGetFollowedPlayer(RaceTrack* self);
s32 trackSceneGetSurface(TrackScene* self, u32 idx);
void visualParticleSetTexture(VisualParticle* self, NameId<GraphicsNames> key);
}

// ---- the classes of the members ----

// A position (as src/unk_ov002_02120bf4.cpp's TrackSceneVec): a class with a copy constructor, passed by value
// through a copy.
// EVIDENCE: the vector type of PlayerCar's functions. Was Unk_ov002_0210bddc_Vec.
struct PlayerCarVec {
    fx32 x;
    fx32 y;
    fx32 z;
    PlayerCarVec() {}
    PlayerCarVec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
    PlayerCarVec(const PlayerCarVec& other) : x(other.x), y(other.y), z(other.z) {}
    PlayerCarVec& operator=(const PlayerCarVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
typedef PlayerCarVec Vec;

static inline Vec& posOf(VisualParticle* self) {
    return *(Vec*)&self->posX;
}

// The particle emitters of the previous object (0x0210a6e8..0x0210bdfc); only their counted base is known here.
struct SprayEmitter : virtual RefCounted {};
struct FineSmokeEmitter : virtual RefCounted {};

extern "C" {
void sprayEmitterReset(SprayEmitter* self);
void fineSmokeEmitterReset(FineSmokeEmitter* self);
void fineSmokeEmitterUpdate(FineSmokeEmitter* self, PlayerCarVec vel, BOOL on);
VisualParticle* fineSmokeEmitterCreateVisual(FineSmokeEmitter* self);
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

// The four wheels' visuals (main's destructor _ZN11Visual3dRefD1Ev; the name is src/unk_020052cc.cpp's).
// EVIDENCE: a counted pointer to a Visual3d, as src/unk_020052cc.cpp's. Was Unk_02005a3c.
struct Visual3dRef {
    UNK_OV002_0210BDDC_PTR(Visual3dRef, Visual3d)
    ~Visual3dRef();
};

// EVIDENCE: a counted pointer to a SprayEmitter (PlayerCar's sprays; destructor 0x0210cc18). Was Unk_ov002_0210bddc_P34.
struct SprayEmitterRef {
    UNK_OV002_0210BDDC_PTR(SprayEmitterRef, SprayEmitter)
    ~SprayEmitterRef() { release(); }
};

// EVIDENCE: a counted pointer to a FineSmokeEmitter (PlayerCar's fineSmokes; destructor 0x0210cc44). Was Unk_ov002_0210bddc_P3C.
struct FineSmokeEmitterRef {
    UNK_OV002_0210BDDC_PTR(FineSmokeEmitterRef, FineSmokeEmitter)
    ~FineSmokeEmitterRef() { release(); }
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
    s8 lampAlpha0;  // See src/unk_ov002_02120bf4.cpp ("blight": the brake lights here). Was unk_04.
    s8 lampAlpha1;  // See src/unk_ov002_02120bf4.cpp ("rlight": the reverse lights here). Was unk_05.
    s8 lampAlpha2;  // See src/unk_ov002_02120bf4.cpp ("hlight": 19 here). Was unk_06.
    s8 unk_07;
    u8 unk_08;
    fx32 unk_0C;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    NameId<GraphicsNames> paintModelName;  // See src/unk_ov002_02120bf4.cpp. Was unk_1C.
    u8 paletteVariant;  // See src/unk_ov002_02120bf4.cpp. Was unk_20.
    u32 paletteVram;  // See src/unk_ov002_02120bf4.cpp. Was unk_24.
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
          paletteVariant(0),
          paletteVram(0),
          unk_34(0),
          unk_38(0),
          unk_3C(0),
          unk_3E(0),
          unk_40(0) {
        lampAlpha0 = lampAlpha1 = lampAlpha2 = unk_07 = 0;
        unk_28 = unk_29 = unk_2A = unk_2B = -1;
    }
    virtual ~VisualShader();

    static void* operator new(size_t size) { return poolAlloc(&visualShaderPool, size, size); }
    static void operator delete(void* p, size_t size) { poolFree(&visualShaderPool, p, size, size); }
};

// REVISIT: Visual3d's shader holds the material (a RefPtr<Visual> in src/unk_020559dc.h).
static inline RefPtr<VisualShader>& matOf(Visual3d* self) {
    return *(RefPtr<VisualShader>*)&self->shader;
}

// ---- the car ----

// EVIDENCE: the class of Player::car (src/unk_ov002_02110e00.h has the players' view of it under this name): what
//   playerCarList->createCar makes for each player; it shows the car (body lods "Cars/<name>/<variant>/lod<n>",
//   wheels, hubs, shadow, spray and fine smoke, the network name tag). Was Unk_0210d6a4.
struct PlayerCar : RefCounted {
    // EVIDENCE: the constructor's player (the PlayerView whose index playerCarUpdate reads). Was unk_08.
    s32 player;
    RefPtr<Visual3d> body;  // EVIDENCE: the body, shown with lodModels[shownLod] (playerCarSetLod). Was unk_0C.
    RefPtr<Visual3d> shadow;  // EVIDENCE: "Cars/<name>/shadow". Was unk_10.
    Visual3dRef wheels[4];  // EVIDENCE: "Cars/<name>/lwheel" / "rwheel". Was unk_14.
    Visual3dRef hubs[4];  // EVIDENCE: "Cars/<name>/<variant>/fl" (fr, rl, rr), on one environment only. Was unk_24.
    SprayEmitterRef sprays[2];  // EVIDENCE: SprayEmitters (reset by playerCarResetParticles; never made). Was unk_34.
    FineSmokeEmitterRef fineSmokes[4];  // EVIDENCE: the wheels' FineSmokeEmitters, made in the constructor. Was unk_3C.
    RefPtr<EditorGridOverlay> fineSmokeVisuals[4];  // EVIDENCE: their elements (fineSmokeEmitterCreateVisual), placed under the wheels. Was unk_4C.
    RefPtr<EditorGridOverlay> sprayVisuals[2];  // EVIDENCE: removed from the layer with sprays in the destructor. Was unk_5C.
    RefPtr<VisualParticle> nameTextVisual;  // EVIDENCE: draws nameText with "network/font". Was unk_64.
    RefPtr<VisualParticle> nameBackingVisual;  // EVIDENCE: draws nameBacking with "hud/backing". Was unk_68.
    RefPtr<PlayerNameText> nameText;  // EVIDENCE: the player's name over the car in a network race. Was unk_6C.
    RefPtr<PlayerNameBacking> nameBacking;  // EVIDENCE: the quad behind it. Was unk_70.
    NameId<GraphicsNames> lodModels[4];  // EVIDENCE: the body's models "Cars/<name>/<variant>/lod<n>". Was unk_74.
    s32 shownLod;  // EVIDENCE: the lod playerCarSetLod last showed (4: no body). Was unk_84.
    MtxFx43 matrix;  // EVIDENCE: the car's transform the parts are placed from (playerCarUpdate, playerCarPlaceWheels). Was unk_88.
    // EVIDENCE: shadowDirX..Z: (1, -0x1b32, 0) normalized (constructor); playerCarUpdate moves the shadow by it times
    //   0x11f. Was unk_B8.
    fx32 shadowDirX;
    fx32 shadowDirY;  // EVIDENCE: see shadowDirX. Was unk_BC.
    fx32 shadowDirZ;  // EVIDENCE: see shadowDirX. Was unk_C0.
    // EVIDENCE: the wheels' matrices: setWheel (CarPhysics::updateWheels) or playerCarPlaceWheels fills them;
    //   playerCarUpdate copies them to wheels[i] and puts the fine smoke under them. Was unk_C4.
    MtxFx43 wheelMatrices[4];
    // EVIDENCE: the hubs' matrices (setHubMatrix: the wheel's matrix without its roll); playerCarUpdate copies them to
    //   hubs[i]. Was unk_184.
    MtxFx43 hubMatrices[4];
    // EVIDENCE: setWheel's last argument, CarWheel::getVisualCompression (updateWheels); CarRecording::writeFrame
    //   records it per wheel. Was unk_244.
    s32 wheelCompression[4];
    // EVIDENCE: setWheel's surface (the SurfaceType under the wheel, -1 none); trackSceneGetSurface(-1) at first.
    //   Was unk_254.
    s32 wheelSurface[4];
    // EVIDENCE: setWheel's contact (the wheel touches); a wheel's fine smoke is on only while it is set. Was unk_264.
    u8 wheelContact[4];
    // EVIDENCE: set when playerCarUpdate placed the wheels itself (playerCarPlaceWheels), cleared at its end.
    //   Was unk_268.
    u8 wheelsPlaced;
    // EVIDENCE: CarPhysics::forwardSpeed (LocalPlayer::update copies it); the front fine smoke needs it above
    //   frontSmokeSpeed. Was unk_26C.
    s32 forwardSpeed;
    // EVIDENCE: CarPhysics::sideSpeed (LocalPlayer::update copies it); the rear fine smoke starts beyond
    //   +-rearSmokeSideSpeed. Was unk_270.
    s32 sideSpeed;
    u8 visible;  // EVIDENCE: playerCarSetVisible's flag: the body and (lods 0..2) the shadow are shown with it. Was unk_274.
    // EVIDENCE: modelSizeX..Z: GraphicsManager::getModelSize of the lod 1 body (constructor); CarPhysics raises the
    //   corners' segments by half the height (modelSizeY). Was unk_278.
    fx32 modelSizeX;
    fx32 modelSizeY;  // EVIDENCE: see modelSizeX. Was unk_27C.
    fx32 modelSizeZ;  // EVIDENCE: see modelSizeX. Was unk_280.
    // EVIDENCE: eased toward the Gearbox's rpm by LocalPlayer::update; carAudio's engine sounds follow it. Was unk_284.
    s32 rpm;
    s32 gear;  // EVIDENCE: the Gearbox's gear (LocalPlayer::update); carAudio reads it. Was unk_288.
    // EVIDENCE: the wheels' turn this frame (speed / 60 over the radius, capped; CarPhysics::updateWheels); the
    //   network game sends it, NetworkPlayer::wheelStep. Was unk_28C.
    s32 wheelStep;
    // EVIDENCE: CarPhysics::steering (updateWheels); CarRecording::writeFrame records it (steering). Was unk_290.
    s32 steering;
    // EVIDENCE: playerCarSetBrakeLights' flag; the network game sends it (flag 27), the front fine smoke needs it.
    //   Was unk_294.
    u8 braking;
    // EVIDENCE: playerCarSetReverseLights' flag; the network game sends it (flag 28). Was unk_295.
    u8 reversing;
    u8 unk_296;
    // EVIDENCE: the shadow is placed and shown only while set: visible at lods 0..2 (playerCarSetLod). Was unk_297.
    u8 shadowShown;
    s32 unk_298;  // NOTE: counted down by playerCarUpdate; while not 0 the rear fine smoke is on; lods > 0 clear it
    // EVIDENCE: frontWheelX..Z: CarParams::frontWheel (constructor); playerCarPlaceWheels places the front wheels
    //   there. Was unk_29C.
    fx32 frontWheelX;
    fx32 frontWheelY;  // EVIDENCE: see frontWheelX. Was unk_2A0.
    fx32 frontWheelZ;  // EVIDENCE: see frontWheelX. Was unk_2A4.
    // EVIDENCE: rearWheelX..Z: CarParams::rearWheel (constructor); playerCarPlaceWheels places the rear wheels there.
    //   Was unk_2A8.
    fx32 rearWheelX;
    fx32 rearWheelY;  // EVIDENCE: see rearWheelX. Was unk_2AC.
    fx32 rearWheelZ;  // EVIDENCE: see rearWheelX. Was unk_2B0.
    // EVIDENCE: the wheels' roll angle playerCarPlaceWheels turns them by (wrapped at 2 pi); NetworkPlayer::update
    //   sets it (wheelAngle). Was unk_2B4.
    s32 wheelAngle;
    // EVIDENCE: CarPhysics::bodyRoll (applySuspension; the ghost from its recording); playerCarUpdate turns the body
    //   about matrix row 2 by it. Was unk_2B8.
    s32 bodyRoll;
    fx32 rpmMin;  // EVIDENCE: CarParams::rpmMin (constructor). Was unk_2BC.
    fx32 rpmMax;  // EVIDENCE: CarParams::rpmMax (constructor). Was unk_2C0.
    fx32 unk_2C4;  // NOTE: rpmMin * 1.25 (constructor); nothing in this unit reads it (session 20261217-143328 f15719/f15726: 0x2ee000 then 0x3e8000, the two writes of the constructor)
    // EVIDENCE: the lowest the body material's brake light level (lampAlpha0) goes (playerCarSetBrakeLights); 10 for
    //   environment 1. Was unk_2C8.
    u8 brakeLightMin;
    // EVIDENCE: the highest it goes (16; 23 for environment 1). Was unk_2C9.
    u8 brakeLightMax;
    u8 unk_2CA;
    u8 unk_2CB;  // NOTE: cleared by playerCarUpdate; while set, the smoke moves along row 2 and the rear smoke is on
    // EVIDENCE: set by setWheel (the physics gave the wheels' matrices this frame); playerCarUpdate copies
    //   wheelMatrices/hubMatrices then, else places the wheels itself; cleared at its end. Was unk_2CC.
    u8 wheelsSet;
    // EVIDENCE: lastMoveX..Z: how far the last placement moved the car (Player::placeCar, load, reset); the fine
    //   smoke's velocity. Was unk_2D0.
    fx32 lastMoveX;
    fx32 lastMoveY;  // EVIDENCE: see lastMoveX. Was unk_2D4.
    fx32 lastMoveZ;  // EVIDENCE: see lastMoveX. Was unk_2D8.
    // EVIDENCE: the forwardSpeed above which braking smokes the front wheels (0x26000; 0x2c000, 0x24000 by
    //   environment). Was unk_2DC.
    fx32 frontSmokeSpeed;
    // EVIDENCE: the |sideSpeed| beyond which the rear wheels smoke (0x14000; 0xc000, 0xa000 by environment).
    //   Was unk_2E0.
    fx32 rearSmokeSideSpeed;

    PlayerCar(int player_, int name, int variant);
    virtual ~PlayerCar();
};

// REVISIT: the main module's and the players' name of the car class (unk_020a58ac.h).
struct PlayerCarView : PlayerCar {
    void setWheel(int wheelIndex, const MtxFx43* wheelMatrix, u8 contact, s32 surface, s32 compression);
    void setHubMatrix(int wheelIndex, const MtxFx43* hubMatrix);
};

extern "C" {
// EVIDENCE: while unk_2CB is set playerCarUpdate gives the fine smoke the car's row 2 times this as velocity. Medium.
//   Was data_ov002_0212d138.
fx32 smokeDriftSpeed = 0x400;

void playerCarSetSkin(PlayerCar* car, s32 variant);
void playerCarPlaceWheels(PlayerCar* car);
void func_ov002_0210c26c(PlayerCar* car, int unused);
void playerCarSetVisible(PlayerCar* car, int visible);
void playerCarResetParticles(PlayerCar* car);
void playerCarSetLod(PlayerCar* car, u32 lod, int force);
void playerCarUpdate(PlayerCar* car);
void playerCarSetReverseLights(PlayerCar* car, BOOL on);
void playerCarSetBrakeLights(PlayerCar* car, BOOL on);
}

// Whether the player is the ghost (playerManager's lastRecordingGhost, -1 when none).
static inline BOOL isGhost(PlayerManager* self, s32 who) {
    s32 lastRecordingGhost = self->lastRecordingGhost;
    if (lastRecordingGhost < 0 || lastRecordingGhost >= self->players.size()) {
        return FALSE;
    }
    return who == (s32)self->players[lastRecordingGhost];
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
static inline void setSys(VisualParticle* self, ParticleSystem* system) {
    self->system = system;
}

static inline fx32 safeDiv(fx32 numer, fx32 denom) {
    fx32 r = 0;
    if (denom != 0) {
        r = FX_Div(numer, denom);
    }
    return r;
}

// REVISIT: an inline setter: the assignment written at the call keeps the counted pointer's address in a register.
static inline void setMat(Visual3d* self, Visual* shader) {
    self->shader = shader;
}

// REVISIT: graphicsManager read through an inline: `g = graphicsManager` written out gives `g` the first of the
// constructor's three spill slots (sp+28) instead of the ROM's last (sp+36).
static inline GraphicsManagerBase* gfx() {
    return graphicsManager;
}

// The id (index) of a player passed as an int. REVISIT: read through this inline in the network name test, the id
// is loaded again for the bit test after the call; written out there, the first load is reused.
static inline u32 playerId(int player) {
    return ((PlayerView*)player)->index;
}

// REVISIT: the body lods' index as an enum: the compiler does not fold the entry test of a loop over an enum-typed
// index (`cmp i, #4; bge` before the loop, kept in the ROM here and in the constructor); an `int` index loses it.
enum CarLod { CAR_LOD_0, CAR_LOD_1, CAR_LOD_2, CAR_LOD_3, CAR_LOD_COUNT };

PlayerCar::PlayerCar(int player_, int name, int variant)
    : player(player_),
      shownLod(1),
      wheelsPlaced(0),
      forwardSpeed(0),
      sideSpeed(0),
      visible(1),
      modelSizeX(0),
      modelSizeY(0),
      modelSizeZ(0),
      rpm(0),
      gear(0),
      wheelStep(0),
      steering(0),
      braking(0),
      reversing(0),
      shadowShown(1),
      unk_298(0),
      frontWheelX(0),
      frontWheelY(0),
      frontWheelZ(0),
      rearWheelX(0),
      rearWheelY(0),
      rearWheelZ(0),
      wheelAngle(0),
      bodyRoll(0),
      rpmMin(0x1f4000),
      rpmMax(0x1f40000),
      unk_2C4(0x2ee000),
      brakeLightMin(0),
      brakeLightMax(16),
      unk_2CB(0),
      wheelsSet(0),
      lastMoveX(0),
      lastMoveY(0),
      lastMoveZ(0),
      frontSmokeSpeed(0x26000),
      rearSmokeSideSpeed(0x14000) {
    const Unk_020069b8& carName = *(const Unk_020069b8*)name;
    s32 surface;
    PlayerManager* players = playerManager;
    GraphicsManagerBase* graphics = gfx();
    RefPtr<Layer> layer = application->getLayer(0);
    for (int i = 0; i < 4; i++) {
        wheelSurface[i] = 0;
        wheelCompression[i] = 0;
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
        graphics->loadModel(lodModels[i], FALSE);
        if (i == 0) {
            graphics->keepModel(lodModels[i], 0);
            graphics->getModelSize(lodModels[i], (VecFx32*)&modelSizeX);
        }
        i = n;
    }
    body->cull = 1;
    setModel(body, lodModels[0]);
    // REVISIT: Visual3d's shader holds the material; the counted pointer's code is the same for either type.
    setMat(body, (Visual*)new VisualShader());
    matOf(body)->lampAlpha0 = 0;
    matOf(body)->lampAlpha1 = 0;
    matOf(body)->lampAlpha2 = 0;
    if (this->player == (s32)players->players[players->localPlayerIndex] || isGhost(players, this->player)) {
        body->drawOrder = 14;
    } else {
        body->drawOrder = 21;
    }
    char buf[128];
    snprintf(buf, sizeof(buf), "Cars/%s/%d/lod1", ((Unk_020069b8&)carName).c_str(), variant);
    matOf(body)->paintModelName.assign(buf);
    layer->addVisual(body);

    const CarParams* params = vehicleConfig->getCarParams(carName);
    fx32 ratio = safeDiv(params->rearRadius, params->frontRadius);  // REVISIT: unused
    frontWheelX = params->frontWheel[0];
    frontWheelY = params->frontWheel[1];
    frontWheelZ = params->frontWheel[2];
    rearWheelX = params->rearWheel[0];
    rearWheelY = params->rearWheel[1];
    rearWheelZ = params->rearWheel[2];
    rpmMin = params->rpmMin;
    rpmMax = params->rpmMax;
    unk_2C4 = rpmMin + (rpmMin >> 2);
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
        wheels[i]->cull = 0;
        Visual3d* w = wheels[i];
        w->drawOrder = (i == 0 || i == 2) ? 16 : 18;
        layer->addVisual(wheels[i]);
        graphics->loadModel(NameId<GraphicsNames>(path), FALSE);
        if (i <= 1) {
            graphics->keepModel(NameId<GraphicsNames>(path), 0);
        }
        MTX_Identity43(&wheelMatrices[i]);
        wheelContact[i] = 1;
        wheelSurface[i] = surface;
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
            hubs[i]->cull = 0;
            Visual3d* hub = hubs[i];
            hub->drawOrder = (i == 0 || i == 2) ? 19 : 20;
            setMat(hubs[i], body->shader);
            layer->addVisual(hubs[i]);
            graphics->loadModel(NameId<GraphicsNames>(hubs[i]->modelName.c_str()), FALSE);
            graphics->keepModel(hubs[i]->modelName, 1);
        }
    }

    if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1))) {
        brakeLightMin = 10;
        brakeLightMax = 23;
        matOf(body)->lampAlpha0 = brakeLightMin;
        matOf(body)->lampAlpha2 = 19;
        frontSmokeSpeed = 0x2c000;
        rearSmokeSideSpeed = 0xc000;
    } else if (carName == Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0))) {
        frontSmokeSpeed = 0x24000;
        rearSmokeSideSpeed = 0xa000;
    }

    snprintf(buf, sizeof(buf), "Cars/%s/shadow", ((Unk_020069b8&)carName).c_str());
    NameId<GraphicsNames> shadowKey(buf);
    shadow = new (visual3dPool) Visual3d();
    setModel(shadow, shadowKey);
    shadow->shadowVolume = 1;
    shadow->visible = 1;
    shadow->cull = 0;
    if (this->player == (s32)players->players[players->localPlayerIndex] || isGhost(players, this->player)) {
        shadow->drawOrder = 16;
    } else {
        shadow->drawOrder = 24;
    }
    layer->addVisual(shadow);
    graphics->loadModel(shadowKey, FALSE);
    graphics->keepModel(shadowKey, 1);

    for (int i = 0; i < 4; i++) {
        FineSmokeEmitter* smoke = (FineSmokeEmitter*)::operator new(0x6c);
        if (smoke != 0) {
            smoke = _ZN16FineSmokeEmitterC1Ev(smoke);
        }
        fineSmokes[i] = smoke;
        fineSmokeVisuals[i] = fineSmokeEmitterCreateVisual(fineSmokes[i]);
        layer->addVisual(fineSmokeVisuals[i]);
    }

    NetworkGame* net = networkGame;
    SaveTablesView* save = saveTables;
    ProfileView* entry = save->unk_04[save->unk_02 * 3].unk_00;
    if (net->inNetworkGame && entry->unk_22 && net->getLocalPlayer() != playerId(player_) &&
        (net->racePlayerMask & (1 << playerId(player_)))) {
        nameText = new PlayerNameText((const u8*)net->getPlayerName(((PlayerView*)player_)->index), 0x3e - ((PlayerView*)player_)->index);
        nameTextVisual = new VisualParticle();
        setSys(nameTextVisual, nameText);
        visualParticleSetTexture(nameTextVisual, NameId<GraphicsNames>("network/font"));
        *(Vec*)&nameTextVisual->scaleX = Vec(0x3b85, 0x3b85, 0x3b85);
        nameTextVisual->visible = 0;
        layer->addVisual(nameTextVisual);
        nameBacking = new PlayerNameBacking((const u8*)net->getPlayerName(((PlayerView*)player_)->index), 0x34 - ((PlayerView*)player_)->index);
        nameBackingVisual = new VisualParticle();
        setSys(nameBackingVisual, nameBacking);
        visualParticleSetTexture(nameBackingVisual, NameId<GraphicsNames>("hud/backing"));
        *(Vec*)&nameBackingVisual->scaleX = Vec(0x3b85, 0x3b85, 0x3b85);
        nameBackingVisual->visible = 0;
        layer->addVisual(nameBackingVisual);
    }

    shadowDirX = FX32_ONE;
    shadowDirY = -0x1b32;
    shadowDirZ = 0;
    if (shadowDirX == 0 && shadowDirY == 0 && shadowDirZ == 0) {
        shadowDirX = 0;
        shadowDirY = 0;
        shadowDirZ = FX32_ONE;
    } else {
        VEC_Normalize((VecFx32*)&shadowDirX, (VecFx32*)&shadowDirX);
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

// EVIDENCE: like playerCarSetReverseLights for the body material's unk_04 (kept between brakeLightMin and
//   brakeLightMax) and braking. LocalPlayer's update (src/unk_01fff43c.cpp) passes (the brake key held
//   (input.brake) and a forward gear) or (the throttle key held (input.throttle) and reverse): the car is braking;
//   the network player passes the received braking flag. Was func_ov002_0210cbcc.
void playerCarSetBrakeLights(PlayerCar* car, BOOL on) {
    VisualShader* shader = matOf(car->body);
    car->braking = on;
    if (on) {
        shader->lampAlpha0 += 3;
    } else {
        shader->lampAlpha0 -= 3;
    }
    if (shader->lampAlpha0 > car->brakeLightMax) {
        shader->lampAlpha0 = car->brakeLightMax;
    }
    if (shader->lampAlpha0 < car->brakeLightMin) {
        shader->lampAlpha0 = car->brakeLightMin;
    }
}

// EVIDENCE: LocalPlayer's update calls it with (gear < 0) every frame (the network player with a flag of its
//   state): steps the body material's unk_05 up by 3 to 24 when on, down to 0 when off. Was func_ov002_0210cb80.
void playerCarSetReverseLights(PlayerCar* car, BOOL on) {
    VisualShader* shader = matOf(car->body);
    car->reversing = on;
    if (on) {
        shader->lampAlpha1 += 3;
    } else {
        shader->lampAlpha1 -= 3;
    }
    if (shader->lampAlpha1 > 24) {
        shader->lampAlpha1 = 24;
    }
    if (shader->lampAlpha1 < 0) {
        shader->lampAlpha1 = 0;
    }
}

// EVIDENCE: src/unk_020aa35c.cpp calls it for every car each frame: places the body, shadow, wheels, hubs, smoke
//   and name tag from matrix and the wheels' matrices. Was func_ov002_0210c45c.
void playerCarUpdate(PlayerCar* car) {
    RaceTrack* race = raceTrack;
    PlayerManager* players = playerManager;
    u8 shadow = car->shadowShown;
    s32 local = raceTrackGetFollowedPlayer(race);
    s32 distance;  // REVISIT: declared before idx for the registers
    s32 idx = ((PlayerView*)car->player)->index;
    if (local != idx) {
        distance = (s32)players->distances[local][idx];
        if (distance < 0x5000) {
            shadow = 0;
        }
        if (idx == 3 && (s32)players->distances[2][3] < 0x200) {
            distance = 0;
        }
        if (idx == 2 && (s32)players->distances[1][2] < 0x200) {
            distance = 0;
        }
        car->body->visible = car->visible && distance > 0x19a;
        if (!car->body->visible && car->shadow != 0) {
            car->shadow->visible = 0;
        }
    }
    if (car->body->visible) {
        MI_CpuCopyFast(&car->matrix, &car->body->matrix, sizeof(MtxFx43));
        if (car->bodyRoll != 0) {
            fx32 roll = car->bodyRoll;
            MtxFx43 rot;
            const VecFx32* axis = (const VecFx32*)car->matrix.m[2];
            fx16 s = FX_SinIdx(Unk_radToIdx(roll));
            fx16 c = FX_CosIdx(Unk_radToIdx(roll));
            MTX_RotAxis43(&rot, axis, s, c);
            MTX_Concat33((const MtxFx33*)&car->body->matrix, (const MtxFx33*)&rot, (MtxFx33*)&car->body->matrix);
        }
        car->body->alpha = 31;
        car->wheels[0]->alpha = 31;
        car->wheels[1]->alpha = 31;
        car->wheels[2]->alpha = 31;
        car->wheels[3]->alpha = 31;
        if (car->shadowShown) {
            MtxFx43* shadowMatrix = &car->shadow->matrix;
            MI_CpuCopyFast(&car->matrix, shadowMatrix, sizeof(MtxFx43));
            fx32 z = (fx32)(((fx64)car->shadowDirZ * 0x11fLL + 0x800) >> FX32_SHIFT);
            fx32 y = (fx32)(((fx64)car->shadowDirY * 0x11fLL + 0x800) >> FX32_SHIFT);
            fx32 x = (fx32)(((fx64)car->shadowDirX * 0x11fLL + 0x800) >> FX32_SHIFT);
            shadowMatrix->_30 += x;
            shadowMatrix->_31 += y;
            shadowMatrix->_32 += z;
            shadowMatrix->_31 -= 0x666;
            car->shadow->visible = shadow;
        }
        if (car->shownLod == 0) {
            posOf(car->fineSmokeVisuals[0]) = Vec(car->wheelMatrices[0]._30, car->wheelMatrices[0]._31 - 0x400, car->wheelMatrices[0]._32);
            posOf(car->fineSmokeVisuals[1]) = Vec(car->wheelMatrices[1]._30, car->wheelMatrices[1]._31 - 0x400, car->wheelMatrices[1]._32);
            posOf(car->fineSmokeVisuals[2]) = Vec(car->wheelMatrices[2]._30, car->wheelMatrices[2]._31 - 0x400, car->wheelMatrices[2]._32);
            posOf(car->fineSmokeVisuals[3]) = Vec(car->wheelMatrices[3]._30, car->wheelMatrices[3]._31 - 0x400, car->wheelMatrices[3]._32);
            Vec tmp;
            const Vec* v;
            if (car->unk_2CB) {
                tmp = Vec(FX_Mul(car->matrix._20, smokeDriftSpeed), FX_Mul(car->matrix._21, smokeDriftSpeed),
                          FX_Mul(car->matrix._22, smokeDriftSpeed));
                v = &tmp;
            } else {
                v = (const Vec*)&car->lastMoveX;
            }
            Vec vel = *v;
            BOOL front = car->forwardSpeed > car->frontSmokeSpeed && car->braking;
            BOOL rear = car->unk_298 != 0 || car->sideSpeed > car->rearSmokeSideSpeed || car->sideSpeed < -car->rearSmokeSideSpeed || car->unk_2CB;
            fineSmokeEmitterUpdate(car->fineSmokes[0], vel, front && car->wheelContact[0]);
            fineSmokeEmitterUpdate(car->fineSmokes[1], vel, front && car->wheelContact[1]);
            fineSmokeEmitterUpdate(car->fineSmokes[2], vel, rear && car->wheelContact[2]);
            fineSmokeEmitterUpdate(car->fineSmokes[3], vel, rear && car->wheelContact[3]);
            if (car->unk_298 != 0) {
                car->unk_298--;
            }
        }
        if (car->shownLod == 0) {
            if (car->wheelsSet) {
                for (int i = 0; i < 4; i++) {
                    if (car->wheels[i]->visible) {
                        MI_CpuCopyFast(&car->wheelMatrices[i], &car->wheels[i]->matrix, sizeof(MtxFx43));
                    }
                    if (car->hubs[i] != 0 && car->hubs[i]->visible) {
                        MI_CpuCopyFast(&car->hubMatrices[i], &car->hubs[i]->matrix, sizeof(MtxFx43));
                    }
                }
            } else if (!car->wheelsPlaced) {
                playerCarPlaceWheels(car);
                car->wheelsPlaced = 1;
            }
            car->wheels[0]->visible = 1;
            car->wheels[1]->visible = 1;
            car->wheels[2]->visible = 1;
            car->wheels[3]->visible = 1;
            if (car->hubs[0] != 0) {
                car->hubs[0]->visible = 1;
            }
            if (car->hubs[1] != 0) {
                car->hubs[1]->visible = 1;
            }
            if (car->hubs[2] != 0) {
                car->hubs[2]->visible = 1;
            }
            if (car->hubs[3] != 0) {
                car->hubs[3]->visible = 1;
            }
        }
    }
    if (car->nameTextVisual != 0) {
        car->nameText->updateFromPosition((VecFx32*)car->matrix.m[3]);
        car->nameBacking->updateFromPosition((VecFx32*)car->matrix.m[3]);
        posOf(car->nameTextVisual) = Vec(car->matrix._30, car->matrix._31 + 0xd1f, car->matrix._32);
        posOf(car->nameBackingVisual) = posOf(car->nameTextVisual);
        car->nameTextVisual->visible = car->body->visible;
        car->nameBackingVisual->visible = car->body->visible;
    }
    car->wheelsPlaced = 0;
    car->wheelsSet = 0;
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
        car->wheels[i]->visible = 0;
        if (car->hubs[i] != 0) {
            car->hubs[i]->visible = 0;
        }
    }
    // REVISIT: the ternary keeps the four tests (the plain comparison is computed once).
    car->fineSmokeVisuals[0]->visible = lod == 0 ? TRUE : FALSE;
    car->fineSmokeVisuals[1]->visible = lod == 0 ? TRUE : FALSE;
    car->fineSmokeVisuals[2]->visible = lod == 0 ? TRUE : FALSE;
    car->fineSmokeVisuals[3]->visible = lod == 0 ? TRUE : FALSE;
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
        car->shadow->visible = car->visible;
        car->shadowShown = car->visible;
    } else {
        car->shadow->visible = 0;
        car->shadowShown = 0;
    }
    if (lod == 4) {
        car->body->visible = 0;
        return;
    }
    car->body->visible = car->visible;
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
void playerCarSetVisible(PlayerCar* car, int visible) {
    car->visible = visible;
    playerCarSetLod(car, car->shownLod, 1);
}

void func_ov002_0210c26c(PlayerCar* car, int unused) {}

// EVIDENCE: the four wheels' matrices (wheelMatrices) from matrix, CarParams frontWheel/rearWheel (frontWheelX.., rearWheelX..,
//   x mirrored for the right side) and the spin angle wheelAngle (MTX_RotX43). Was func_ov002_0210c040.
void playerCarPlaceWheels(PlayerCar* car) {
    while (car->wheelAngle > 0x6488) {
        car->wheelAngle -= 0x6488;
    }
    fx32 wheelAngle = car->wheelAngle;
    MtxFx43 rot;
    MTX_RotX43(&rot, FX_SinIdx(Unk_radToIdx(wheelAngle)), FX_CosIdx(Unk_radToIdx(wheelAngle)));
    MtxFx43 wheelMatrix;
    MI_CpuCopyFast(&rot, &wheelMatrix, sizeof(MtxFx43));
    MTX_Concat43(&wheelMatrix, &car->matrix, &wheelMatrix);
    wheelMatrix._30 = car->frontWheelX;
    wheelMatrix._31 = car->frontWheelY;
    wheelMatrix._32 = car->frontWheelZ;
    MTX_MultVec43((VecFx32*)wheelMatrix.m[3], &car->matrix, (VecFx32*)wheelMatrix.m[3]);
    MI_CpuCopyFast(&wheelMatrix, &car->wheelMatrices[0], sizeof(MtxFx43));
    wheelMatrix._30 = car->frontWheelX;
    wheelMatrix._31 = car->frontWheelY;
    wheelMatrix._32 = car->frontWheelZ;
    wheelMatrix._30 = -wheelMatrix._30;
    MTX_MultVec43((VecFx32*)wheelMatrix.m[3], &car->matrix, (VecFx32*)wheelMatrix.m[3]);
    MI_CpuCopyFast(&wheelMatrix, &car->wheelMatrices[1], sizeof(MtxFx43));
    wheelMatrix._30 = car->rearWheelX;
    wheelMatrix._31 = car->rearWheelY;
    wheelMatrix._32 = car->rearWheelZ;
    MTX_MultVec43((VecFx32*)wheelMatrix.m[3], &car->matrix, (VecFx32*)wheelMatrix.m[3]);
    MI_CpuCopyFast(&wheelMatrix, &car->wheelMatrices[2], sizeof(MtxFx43));
    wheelMatrix._30 = car->rearWheelX;
    wheelMatrix._31 = car->rearWheelY;
    wheelMatrix._32 = car->rearWheelZ;
    wheelMatrix._30 = -wheelMatrix._30;
    MTX_MultVec43((VecFx32*)wheelMatrix.m[3], &car->matrix, (VecFx32*)wheelMatrix.m[3]);
    MI_CpuCopyFast(&wheelMatrix, &car->wheelMatrices[3], sizeof(MtxFx43));
}

void PlayerCarView::setHubMatrix(int wheelIndex, const MtxFx43* hubMatrix) {
    if (wheelIndex >= 4) {
        return;
    }
    MI_CpuCopyFast(hubMatrix, &hubMatrices[wheelIndex], sizeof(MtxFx43));
}

void PlayerCarView::setWheel(int wheelIndex, const MtxFx43* wheelMatrix, u8 contact, s32 surface, s32 compression) {
    if (wheelIndex >= 4) {
        return;
    }
    MI_CpuCopyFast(wheelMatrix, &wheelMatrices[wheelIndex], sizeof(MtxFx43));
    wheelContact[wheelIndex] = contact;
    wheelSurface[wheelIndex] = surface;
    wheelCompression[wheelIndex] = compression;
    wheelsSet = 1;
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
    matOf(car->body)->paintModelName.assign(buf);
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
