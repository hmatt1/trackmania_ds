// Overlay 2, 0x02120bf4..0x021231bc (.text), 0x0212b76c..0x0212b784 (.rodata), 0x0212db24..0x0212dc8c (.data),
// DTCM .bss 0x027e0bb8 (trackScene): one translation unit, mixed ARM & Thumb. The Thumb __sinit at 0x0212c6f8 (.ctor 0x0212c734, .bss
// 0x0212e668..0x0212e670: two u16, 0x1922 and 0x4b66, that nothing in .text reads) is not this file's: its
// template copies are ARM, so the file ends in ARM and its __sinit would be ARM too (every template copy and
// the __sinit take the mode at the end of the file). It is left to a gap object.
//
// TrackScene: track/environment config & scene manager (skybox, backdrop,
// lighting, fog, ground plane, particle system, surface tables).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_trig.h>
#include <nitro/fx/fx_vec.h>
#include <nitro/fx/fx_mtx43.h>
#include <stdio.h>
#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_02053a78.h"
#include "unk_020559dc.h"
struct CollisionMeshTable { typedef GraphicsNames Tag; };
#include "unk_0205e334.h"
#include "unk_02060a0c.h"
#include "unk_02077390.h"
#include "unk_020ffc58.h"

extern "C" {
extern ObjectPool visualShaderPool;
extern const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
extern const char* raceSetupGetTimeOfDayName(RaceSetup* self);
extern const char* raceSetupGetGroundName(RaceSetup* self);
extern void mtxBasisFromDirection(MtxFx43* dst, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);
extern void visualParticleSetTexture(VisualParticle* self, NameId<GraphicsNames> key);
}

static inline void setParticleSys(VisualParticle* self, ParticleSystem* system) {
    self->system = system;
}
struct ShopBlockListScreen {
    static void setModelName(Visual3d* visual, NameId<GraphicsNames> key);
};

struct GroundParticles : ParticleSystem {
    FxColor unk_14;
    GroundParticles(const char* name);
    virtual ~GroundParticles();
    virtual void update(u32 frame);
};

struct TrackPieceCatalog {
    void loadLayout(const char* envName);
    void loadPieceData(const char* envName);
};
extern "C" TrackPieceCatalog* trackPieceCatalog;

struct RaceTrack {
    u8 unk_00[0x24a4];
    u32 replayMode;  // See src/unk_ov002_021134b8.cpp. Was unk_24A4.
};
extern "C" RaceTrack* raceTrack;

// 0x4c-byte object allocated from visualShaderPool (inlined ctor in trackSceneSetStartModel).
// EVIDENCE: its operator new / delete take 0x4c-byte blocks from visualShaderPool, the ObjectPool named
//   "elVisualShader" (src/unk_02088b78.cpp), the el prefix dropped as for Visual3d; it is set as a Visual3d's
//   unk_18. Was Unk_027e0bb8_9C_18.
struct VisualShader : virtual RefCounted {
    // EVIDENCE: lampAlpha0..2: the alpha (0..31) of the lamp materials of kind 0..2: LampMaterial (src/unk_02088b78.cpp)
    //   puts byte 4 + kind into the material's polygon alpha and draws nothing while it is 0; kind 0 is "blight" /
    //   "StartRed", 1 "rlight" / "StartAmber", 2 "hlight" / "StartGreen" (src/unk_02071d9c.cpp). The start lights
    //   below and PlayerCar's brake and reverse lights (src/unk_ov002_0210bdfc.cpp) set them. Was unk_04.
    s8 lampAlpha0;
    s8 lampAlpha1;  // EVIDENCE: see lampAlpha0 (kind 1). Was unk_05.
    s8 lampAlpha2;  // EVIDENCE: see lampAlpha0 (kind 2). Was unk_06.
    s8 unk_07;
    u8 unk_08;
    fx32 unk_0C;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    // EVIDENCE: for the "matt" material the 3D context takes the palette from this model (ModelTable) when it is not
    //   -1 (loadModelSlot, src/unk_02071d9c.cpp); PlayerCar assigns it a name. Was unk_1C.
    s32 paintModelName;
    // EVIDENCE: the palette variant the 3D context fills ("matt", Model::fillPaletteVariant) when it differs from the
    //   one it last filled (drawVisual3dContext). Was unk_20.
    u8 paletteVariant;
    // EVIDENCE: the palette VRAM the 3D context allocates for "matt" on first load and keeps here; later loads reuse
    //   it (PaletteMaterial, loadModelSlot). Was unk_24.
    u32 paletteVram;
    s8 unk_28;
    s8 unk_29;
    s8 unk_2A;
    s8 unk_2B;
    s32 unk_2C;
    s32 unk_30;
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
          paintModelName(-1),
          paletteVariant(0),
          paletteVram(0),
          unk_2C(-1),
          unk_30(-1),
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

// See src/unk_020dd5b8.h (VisualContext). Was Unk_027e0bb8_9C_0C.
struct VisualContext {
    virtual ~VisualContext();
};

// EVIDENCE: a partial view of Visual3d (src/unk_020559dc.h); the start piece's model. Was Unk_027e0bb8_9C.
struct Visual3dView : virtual RefCounted {
    u8 unk_04[0x08];
    VisualContext* context;  // See src/unk_020578d4.h (Visual). Was unk_0C.
    u8 unk_10[0x08];
    RefPtr<VisualShader> shader;  // See src/unk_020559dc.h (Visual3d). Was unk_18.
    void setShader(VisualShader* shader_) { shader = shader_; }
};

// EVIDENCE: the vector type of TrackScene's functions. Was Unk_027e0bb8_Vec.
struct TrackSceneVec {
    fx32 x;
    fx32 y;
    fx32 z;
    TrackSceneVec() {}
    TrackSceneVec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
    TrackSceneVec(const TrackSceneVec& other) : x(other.x), y(other.y), z(other.z) {}
    TrackSceneVec(const VecFx32& other) : x(other.x), y(other.y), z(other.z) {}
    TrackSceneVec& operator=(const TrackSceneVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    TrackSceneVec& operator=(const CollisionVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    TrackSceneVec& operator=(const VecFx32& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    void normalize() {
        if (x == 0 && y == 0 && z == 0) {
            x = 0;
            y = 0;
            z = FX32_ONE;
        } else {
            VEC_Normalize((VecFx32*)this, (VecFx32*)this);
        }
    }
};

// NOTE: the 12 values trackSceneLoad stores (0..11) match the 12 surface names below; not named, nothing reads them.
// REVISIT: the element type of unk_04 is not known. It is a 4-byte type other than long/unsigned long: the ROM has
// the overlay's own __vec_deleter copies for it (0x02122d74..0x021231bc), while unk_10's calls go to main's
// __vec_deleter<unsigned long> (msl_thread.o). An enum gives the copies their own names and the same code.
enum Unk_027e0bb8_E04 { UNK_027E0BB8_E04_MAX = 0x7fffffff };

// REVISIT: the name only. The ROM's array constructor/destructor pointers for backdrop are main's
// _ZN11Visual3dRefD1Ev (0x02005a3c, src/unk_020052cc.cpp) and a Thumb default constructor at 0x0210e4f4, so the four
// visuals' counted pointer is a class with the name unk_020052cc.cpp gives it; its body is RefPtr's.
// EVIDENCE: a counted pointer to a Visual3d, as src/unk_020052cc.cpp's. Was Unk_02005a3c.
struct Visual3dRef {
    Visual3d* ptr;

    void release() {
        if (ptr != 0) {
            RefCounted& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
    Visual3dRef() : ptr(0) {}
    ~Visual3dRef() { release(); }
    Visual3dRef& operator=(Visual3d* p) {
        if (ptr != p) {
            if (ptr != 0) {
                RefCounted& b = *ptr;
                b.refCount--;
                if (b.refCount == 0) {
                    delete &b;
                }
            }
            ptr = p;
            if (ptr != 0) {
                ptr->refCount++;
            }
        }
        return *this;
    }
    Visual3d* operator->() const { return ptr; }
    operator Visual3d*() const { return ptr; }
};

// EVIDENCE: builds and runs the track's surroundings: its lighting from "config/tracks" (tracks["<env>_<tod>"]),
//   the sky "Sky/%s/sky_%s", the ground's particles "misc/%s/%s", the ground plane, the "Tracks/%s/textureBatch",
//   the piece catalog of the environment and four backdrop models (StadiumSide/StadiumScreen, dunes, hills).
//   InGameMode::enter makes it and calls trackSceneLoad. Was Unk_027e0bb8.
struct TrackScene {
    RefPtr<Visual3d> sky;  // EVIDENCE: the "Sky/%s/sky_%s" model (trackSceneLoad), turned and moved by trackSceneUpdateSky. Was unk_00.
    std::vector<Unk_027e0bb8_E04> unk_04;  // NOTE: 12 entries set to 0..11 by trackSceneLoad (as surfaces); nothing reads it
    std::vector<u32> surfaces;  // EVIDENCE: 12 surface numbers (0..11, trackSceneLoad); trackSceneGetSurface reads them. Was unk_10.
    FxColor fogColor;  // EVIDENCE: the fog colour (trackSceneSetLights: graphicsManager setFog); config/tracks entry's numbers 0..2. Was unk_1C.
    FxColor material0Ambient;  // EVIDENCE: setMaterialColors(0, ...)'s ambient (GraphicsManager::materialAmbient[0]); numbers 3..5. Was unk_2C.
    FxColor material0Diffuse;  // EVIDENCE: setMaterialColors(0, ...)'s diffuse (materialDiffuse[0]); numbers 6..8; FineSmokeEmitter tints by it. Was unk_3C.
    FxColor material0Specular;  // EVIDENCE: setMaterialColors(0, ...)'s specular (materialSpecular[0]); numbers 9..11. Was unk_4C.
    FxColor groundColor;  // EVIDENCE: config/tracks entry's numbers 12..14; GroundParticles (src/unk_0209f470.cpp) takes it as the vertex colour of its ground quads. Was unk_5C.
    FxColor material1Ambient;  // EVIDENCE: setMaterialColors(1, ...)'s ambient (materialAmbient[1]); numbers 15..17. Was unk_6C.
    FxColor material1Diffuse;  // EVIDENCE: setMaterialColors(1, ...)'s diffuse (materialDiffuse[1]); numbers 18..20. Was unk_7C.
    FxColor material1Specular;  // EVIDENCE: setMaterialColors(1, ...)'s specular (materialSpecular[1]); numbers 21..23. Was unk_8C.
    RefPtr<Visual3dView> startModel;  // EVIDENCE: the start piece's model (trackSceneSetStartModel; RaceState::updateCountdown lights its VisualShader per countdown step). Was unk_9C.
    RefPtr<VisualParticle> groundParticles;  // EVIDENCE: the particle visual of "misc/<ground>/<ground>" (raceSetupGetGroundName). Was unk_A0.
    TrackSceneVec unk_A4;
    Visual3dRef backdrop[4];  // EVIDENCE: the four models trackSceneCreate*Backdrop place around the track. Was unk_B0.
    RefPtr<CollisionShape> groundCollision;  // EVIDENCE: the collision world's plane of normal (0, 1, 0) (createPlane), added (addShape) and removed (removeShape). Was unk_C0.
    // EVIDENCE: where the players' cars are put (Player::load, reset, placeAtStart copy it); set by
    //   trackSceneSetStartPoint. Was unk_C4.
    MtxFx43 startMatrix;
    fx32 skyAngle;  // EVIDENCE: the sky's Y turn; trackSceneUpdateSky adds skySpinSpeed and wraps at 0x6488 (2 pi). Was unk_F4.
    fx32 skySpinSpeed;  // EVIDENCE: config/tracks entry's 25th number * 0x29, added to skyAngle each frame. Was unk_F8.
    u32 balloonVariant;  // EVIDENCE: random 0..2 in modes 1 and 8 (trackSceneLoadConfig); trackPieceSetPosition picks "balloon"/"balloonF"/"balloonFB" (and the "zeppelin" ones) by it. Was unk_FC.
    NameId<GeneralNames> unk_100;

    TrackScene();
    ~TrackScene();
};

// Unused surface names in .data (0x0212db40..0x0212db98).
// REVISIT: a stand-in that puts the names in the string pool; the link drops the array. With trackScene defined
// after it, one array of twelve gives the ROM's order of the three 8-byte name tables in .rodata (0x0212b76c
// stadium, 0x0212b774 desert, 0x0212b77c rally): the size sort's order of equal-size items depends on every item of
// the batch (docs/2026-11-30_mwcc_compiler_behaviour.md, "Order of data"). Before trackScene was defined here,
// two arrays of six did it.
static const char* const s_surfaceNames[] = {
    "Tarmac", "Grass", "Gravel", "Sand", "Rumble", "Dirt",
    "Wood", "SpeedBoost", "SpeedTrap", "LoopDeLoop", "HalfLoop", "Stone"
};

// The one TrackScene (src/unk_02091efc.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
// EVIDENCE: the one TrackScene. Was data_027e0bb8.
TrackScene* trackScene;
#include <nitro/dtcm_end.h>


extern "C" void trackSceneLoadConfig(TrackScene* self);
extern "C" void trackSceneCreateStadiumBackdrop(TrackScene* self);
extern "C" void trackSceneCreateDesertBackdrop(TrackScene* self);
extern "C" void trackSceneCreateRallyBackdrop(TrackScene* self);
extern "C" void trackSceneUpdateSky(TrackScene* self, const VecFx32* pos);
extern "C" void trackSceneSetLights(TrackScene* self);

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

static inline void rotY43(fx32 rad, MtxFx43* m) {
    MTX_RotY43(m, FX_SinIdx(Unk_radToIdx(rad)), FX_CosIdx(Unk_radToIdx(rad)));
}

// REVISIT: the visual's matrix through an inline accessor; `&v->matrix` written at the call swaps the matrix
// pointer's register with the sign test's / cosine's (4 rows in each of the four users).
static inline MtxFx43* mtxOf(Visual3d* self) {
    return &self->matrix;
}


// EVIDENCE: see the class. Was Unk_027e0bb8::Unk_027e0bb8.
TrackScene::TrackScene()
    : fogColor(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      material0Ambient(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      material0Diffuse(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      material0Specular(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      groundParticles(0),
      unk_A4(0, FX32_ONE, 0),
      skyAngle(0),
      skySpinSpeed(1),
      balloonVariant(0) {
    MTX_Identity43(&startMatrix);
    trackSceneLoadConfig(this);
}

TrackScene::~TrackScene() {
}

// EVIDENCE: surfaces[idx] (the last for an index past the end, then the first if negative, else 0); PlayerCar's
//   constructor (src/unk_ov002_0210bdfc.cpp) starts its wheels' surface with trackSceneGetSurface(trackScene, -1), the
//   slot setWheel fills with CarPhysics's wheel surface. Was func_ov002_02122b50.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: its only caller was PlayerCar::PlayerCar, once per
//   car made (7 calls, f2605..5107).
extern "C" s32 trackSceneGetSurface(TrackScene* self, u32 idx) {
    u32 sz = self->surfaces.size();
    if (sz == 0) {
        return 0;
    }
    if (idx >= sz) {
        return self->surfaces[-1];
    }
    s32 val = (s32)self->surfaces[idx];
    if (val < 0) {
        val = (s32)self->surfaces[-1];
        if (val < 0) {
            val = (s32)self->surfaces[0];
            if (val < 0) {
                return 0;
            }
        }
    }
    return val;
}

// EVIDENCE: loads the sky, the ground particles, the lights, the ground plane, the texture batch, the piece catalog
//   (loadLayout, loadPieceData) and the environment's backdrop (src/unk_02091efc.cpp, starting a race). Was
//   func_ov002_021224f4.
extern "C" void trackSceneLoad(TrackScene* self) {
    RaceSetup* cfg = raceSetup;
    RefPtr<Layer> layer = application->getLayer(0);
    GraphicsManagerBase* gfx = graphicsManager;

    char buf[128];
    snprintf(buf, sizeof(buf), "Sky/%s/sky_%s", raceSetupGetEnvironmentShortName(cfg), raceSetupGetTimeOfDayName(cfg));
    self->sky = new (visual3dPool) Visual3d();
    ShopBlockListScreen::setModelName(self->sky, NameId<GraphicsNames>(buf));
    self->sky->drawOrder = 11;
    *(TrackSceneVec*)&self->sky->scaleX = TrackSceneVec(0x1b85, 0x1800, 0x1b85);
    layer->addVisual(self->sky);
    gfx->loadModel(NameId<GraphicsNames>(buf), FALSE);
    gfx->keepModel(NameId<GraphicsNames>(buf), 0);

    self->unk_04.resize(12);
    self->surfaces.resize(12);
    for (u32 i = 0; i < 12; i++) {
        self->surfaces[i] = i;
        self->unk_04[i] = (Unk_027e0bb8_E04)i;
    }

    snprintf(buf, sizeof(buf), "misc/%s/%s", raceSetupGetGroundName(cfg), raceSetupGetGroundName(cfg));
    RefPtr<ParticleSystem> sim(new GroundParticles(buf));
    self->groundParticles = new VisualParticle();
    setParticleSys(self->groundParticles, sim);
    visualParticleSetTexture(self->groundParticles, NameId<GraphicsNames>(buf));
    *(TrackSceneVec*)&self->groundParticles->scaleX = TrackSceneVec(FX32_ONE, FX32_ONE, FX32_ONE);
    self->groundParticles->visible = 1;
    self->groundParticles->drawOrder = 4;
    self->groundParticles->drawImmediately = 1;
    gfx->loadModel(self->groundParticles->textureName, FALSE);
    gfx->keepModel(self->groundParticles->textureName, 0);
    application->getLayer(0)->addVisual(self->groundParticles);
    application->getLayer(0)->sortVisuals();

    trackSceneSetLights(self);

    TrackSceneVec normal(0, FX32_ONE, 0);
    if (cfg->environment == 0) {
        self->groundCollision = CollisionWorldHolder<CollisionWorldBase>::s_instance->createPlane((const VecFx32*)&normal, 0, -1, 1);
    } else if (cfg->environment == 1) {
        self->groundCollision = CollisionWorldHolder<CollisionWorldBase>::s_instance->createPlane((const VecFx32*)&normal, 0, -1, 3);
    } else {
        self->groundCollision = CollisionWorldHolder<CollisionWorldBase>::s_instance->createPlane((const VecFx32*)&normal, 0, -1, 1);
    }
    CollisionWorldHolder<CollisionWorldBase>::s_instance->addShape(self->groundCollision);

    snprintf(buf, sizeof(buf), "Tracks/%s/textureBatch", raceSetupGetEnvironmentShortName(cfg));
    gfx->loadModel(NameId<GraphicsNames>(buf), FALSE);
    gfx->keepModel(NameId<GraphicsNames>(buf), 1);

    TrackPieceCatalog* pieces = trackPieceCatalog;
    pieces->loadLayout(raceSetupGetEnvironmentShortName(cfg));
    pieces = trackPieceCatalog;
    pieces->loadPieceData(raceSetupGetEnvironmentShortName(cfg));

    if (cfg->environment == 0) {
        trackSceneCreateStadiumBackdrop(self);
    } else if (cfg->environment == 1) {
        trackSceneCreateDesertBackdrop(self);
    } else {
        trackSceneCreateRallyBackdrop(self);
    }

    Camera* cam = application->getLayer(0)->camera;
    cam->farClip = 0x578000;
    cam->nearClip = FX32_ONE;
}

// EVIDENCE: sets the four lights' directions and the colours read from config/tracks (gfx vf10/vf48/vf49). Was
//   func_ov002_0212233c.
extern "C" void trackSceneSetLights(TrackScene* self) {
    GraphicsManagerBase* gfx = graphicsManager;

    TrackSceneVec dir0(-0xfff, -0x13ff, 0);
    dir0.normalize();
    gfx->setLight(0, (const VecFx32*)&dir0, &FxColor());
    gfx->setLight(1, (const VecFx32*)&dir0, &FxColor());

    TrackSceneVec dir1(0x800, -0x1a65, 0x800);
    dir1.normalize();
    gfx->setLight(2, (const VecFx32*)&dir1, &FxColor());
    gfx->setLight(3, (const VecFx32*)&dir1, &FxColor());

    gfx->setMaterialColors(0, 3, self->material0Ambient, self->material0Diffuse, self->material0Specular);
    gfx->setMaterialColors(1, 12, self->material1Ambient, self->material1Diffuse, self->material1Specular);
    gfx->setFog(1, self->fogColor, 1, 0x60);
}

extern "C" void func_ov002_02122338(TrackScene*) {
}

// EVIDENCE: removes what trackSceneLoad added (sky, particles, ground plane, backdrop). Was func_ov002_021220d8.
extern "C" void trackSceneUnload(TrackScene* self) {
    std::vector<Unk_027e0bb8_E04> empty0;
    self->unk_04.swap(empty0);
    std::vector<u32> empty1;
    self->surfaces.swap(empty1);

    RefPtr<Layer> layer = application->getLayer(0);
    layer->removeVisual(self->sky);
    self->sky = 0;

    if (self->groundParticles != 0) {
        application->getLayer(0)->removeVisual(self->groundParticles);
        self->groundParticles = 0;
    }

    if (self->groundCollision != 0) {
        CollisionWorldHolder<CollisionWorldBase>::s_instance->removeShape(self->groundCollision);
    }
    self->groundCollision = 0;

    for (int i = 0; i < 4; i++) {
        if (self->backdrop[i] != 0) {
            application->getLayer(0)->removeVisual(self->backdrop[i]);
        }
        self->backdrop[i] = 0;
    }
}


#include <nitro/code32.h>

// EVIDENCE: per frame (src/unk_01fffa74.cpp, RaceTrack): moves the sky with the camera and turns two lights to
//   the camera's direction. Was func_ov002_02121ee4.
extern "C" void trackSceneUpdate(TrackScene* self) {
    GraphicsManagerBase* gfx = graphicsManager;
    Camera* cam = application->getLayer(0)->camera;
    trackSceneUpdateSky(self, (const VecFx32*)&cam->matrix.m[3]);

    TrackSceneVec dir(cam->matrix._20, 0, cam->matrix._22);
    dir.normalize();

    TrackSceneVec light1Dir(dir.x, -0x2665, dir.z);
    light1Dir.normalize();
    gfx->setLight(1, (const VecFx32*)&light1Dir, &FxColor(0x385, 0x385, 0x385, 0x385));

    TrackSceneVec light2Dir(dir.x, -0x665, dir.z);
    light2Dir.normalize();
    gfx->setLight(2, (const VecFx32*)&light2Dir, &FxColor(0x68f, 0x68f, 0x68f, 0x68f));
}

// EVIDENCE: turns the sky by skySpinSpeed and puts it at pos (at height 0). Was func_ov002_02121d94.
extern "C" void trackSceneUpdateSky(TrackScene* self, const VecFx32* pos) {
    self->skyAngle += self->skySpinSpeed;
    if (self->skyAngle >= 0x6488) {
        self->skyAngle = 0;
    }
    rotY43(self->skyAngle, mtxOf(self->sky));
    *(TrackSceneVec*)&self->sky->matrix._30 = *pos;
    self->sky->matrix._31 = 0;
}

// EVIDENCE: places "tracks/sta/StadiumSide" and "tracks/sta/StadiumScreen" around the track (environment 0). Was
//   func_ov002_02121a80.
extern "C" void trackSceneCreateStadiumBackdrop(TrackScene* self) {
    const char* names[2] = { "tracks/sta/StadiumSide", "tracks/sta/StadiumScreen" };
    TrackSceneVec offsets[4] = {
        TrackSceneVec( 0x1e0000, 0, 0),
        TrackSceneVec(-0x1fffff, 0, 0),
        TrackSceneVec(0, 0, -0x1d7fff),
        TrackSceneVec(0, 0,  0x1d8000)
    };
    for (int i = 0; i < 4; i++) {
        self->backdrop[i] = new (visual3dPool) Visual3d();
        ShopBlockListScreen::setModelName(self->backdrop[i], NameId<GraphicsNames>(names[i >> 1]));
        self->backdrop[i]->drawOrder = 21;
        if (i == 1 || i == 3) {
            rotY43(0x3244, mtxOf(self->backdrop[i]));
        }
        *(TrackSceneVec*)&self->backdrop[i]->matrix._30 = TrackSceneVec(offsets[i].x + 0x140000, offsets[i].y, offsets[i].z + 0x140000);
        self->backdrop[i]->cull = 0;
        application->getLayer(0)->addVisual(self->backdrop[i]);
        graphicsManager->loadModel(self->backdrop[i]->modelName, FALSE);
    }
}

// EVIDENCE: places "misc/desertsand/lg_dune" and "sm_dune" around the track (environment 1). Was
//   func_ov002_02121774.
extern "C" void trackSceneCreateDesertBackdrop(TrackScene* self) {
    const char* names[2] = { "misc/desertsand/lg_dune", "misc/desertsand/sm_dune" };
    TrackSceneVec offsets[4] = {
        TrackSceneVec( 0x271000, 0, 0),
        TrackSceneVec(-0x270fff, 0, 0),
        TrackSceneVec(0, 0, -0x270fff),
        TrackSceneVec(0, 0,  0x271000)
    };
    for (int i = 0; i < 4; i++) {
        self->backdrop[i] = new (visual3dPool) Visual3d();
        ShopBlockListScreen::setModelName(self->backdrop[i], NameId<GraphicsNames>(names[i >> 1]));
        self->backdrop[i]->drawOrder = 21;
        if (i == 1 || i == 3) {
            rotY43(0x3244, mtxOf(self->backdrop[i]));
        }
        *(TrackSceneVec*)&self->backdrop[i]->matrix._30 = TrackSceneVec(offsets[i].x + 0x140000, offsets[i].y, offsets[i].z + 0x140000);
        self->backdrop[i]->cull = 0;
        application->getLayer(0)->addVisual(self->backdrop[i]);
        graphicsManager->loadModel(self->backdrop[i]->modelName, FALSE);
    }
}

// EVIDENCE: places "misc/rallygrass/bighill" and "smallhill" around the track (environment 2). Was
//   func_ov002_0212145c.
extern "C" void trackSceneCreateRallyBackdrop(TrackScene* self) {
    const char* names[2] = { "misc/rallygrass/bighill", "misc/rallygrass/smallhill" };
    TrackSceneVec offsets[4] = {
        TrackSceneVec( 0x24e000, 0, 0),
        TrackSceneVec(-0x24dfff, 0, 0),
        TrackSceneVec(0, 0, -0x243fff),
        TrackSceneVec(0, 0,  0x244000)
    };
    for (int i = 0; i < 4; i++) {
        self->backdrop[i] = new (visual3dPool) Visual3d();
        ShopBlockListScreen::setModelName(self->backdrop[i], NameId<GraphicsNames>(names[i >> 1]));
        self->backdrop[i]->drawOrder = 21;
        if (i == 1 || i == 3) {
            rotY43(0x3244, mtxOf(self->backdrop[i]));
        }
        *(TrackSceneVec*)&self->backdrop[i]->matrix._30 = TrackSceneVec(offsets[i].x + 0x140000, offsets[i].y, offsets[i].z + 0x140000);
        self->backdrop[i]->cull = 0;
        application->getLayer(0)->addVisual(self->backdrop[i]);
        graphicsManager->loadModel(self->backdrop[i]->modelName, FALSE);
    }
}

// EVIDENCE: reads "config/tracks" table "tracks", entry "<env>_<tod>": eight colours and the sky's turn. Was
//   func_ov002_02120fa8.
extern "C" void trackSceneLoadConfig(TrackScene* self) {
    RaceSetup* cfg = raceSetup;
    const char* env = raceSetupGetEnvironmentShortName(cfg);
    const char* tod = raceSetupGetTimeOfDayName(raceSetup);
    char trackName[128];
    snprintf(trackName, sizeof(trackName), "%s_%s", env, tod);
    LuaScriptPtr script = ScriptLoader::getInstance()->load(NameId<ScriptNames>("config/tracks"));
    {
        LuaRef tracks = script->getGlobal("tracks");
        for (LuaRef key = tracks.first(); !key.isNilType(); key = tracks.next(key)) {
            LuaRef val = tracks.get(key);
            if (NameId<GeneralNames>(key.toString()) == NameId<GeneralNames>(trackName)) {
                self->fogColor.r = val.getNumber(0);
                self->fogColor.g = val.getNumber(1);
                self->fogColor.b = val.getNumber(2);
                self->material0Ambient.r = val.getNumber(3);
                self->material0Ambient.g = val.getNumber(4);
                self->material0Ambient.b = val.getNumber(5);
                self->material0Diffuse.r = val.getNumber(6);
                self->material0Diffuse.g = val.getNumber(7);
                self->material0Diffuse.b = val.getNumber(8);
                self->material0Specular.r = val.getNumber(9);
                self->material0Specular.g = val.getNumber(10);
                self->material0Specular.b = val.getNumber(11);
                self->groundColor.r = val.getNumber(12);
                self->groundColor.g = val.getNumber(13);
                self->groundColor.b = val.getNumber(14);
                self->material1Ambient.r = val.getNumber(15);
                self->material1Ambient.g = val.getNumber(16);
                self->material1Ambient.b = val.getNumber(17);
                self->material1Diffuse.r = val.getNumber(18);
                self->material1Diffuse.g = val.getNumber(19);
                self->material1Diffuse.b = val.getNumber(20);
                self->material1Specular.r = val.getNumber(21);
                self->material1Specular.g = val.getNumber(22);
                self->material1Specular.b = val.getNumber(23);
                self->skySpinSpeed = FX_Mul(val.getNumber(24), 0x29);
                self->skyAngle = val.getNumber(25);
            }
        }
    }
    if (cfg->mode == 1 || cfg->mode == 8) {
        self->balloonVariant = (u32)application->random.next() % 3;
    }
}

// EVIDENCE: keeps startModel, the start piece's model (getModel of raceTrack's startPiece; the editor passes its start piece's)
//   in startModel and gives it a VisualShader (13, 0, 0 when raceTrack->replayMode is 0). Was func_ov002_02120d64.
extern "C" void trackSceneSetStartModel(TrackScene* self, Visual3dView* startModel) {
    self->startModel = startModel;
    if (self->startModel != 0) {
        if (self->startModel->shader == 0) {
            delete self->startModel->context;
            self->startModel->context = 0;
            VisualShader* shader = new VisualShader();
            self->startModel->setShader(shader);
        }
        if (raceTrack->replayMode == 0) {
            self->startModel->shader->lampAlpha0 = 13;
            self->startModel->shader->lampAlpha1 = 0;
            self->startModel->shader->lampAlpha2 = 0;
        }
    }
}

// EVIDENCE: puts startMatrix (where Player::reset puts the car) on the ground below a (a ray down through the
//   collision world) looking along b; RaceState calls it with the respawn position and direction before resetting
//   the local player. Was func_ov002_02120bf4.
extern "C" void trackSceneSetStartPoint(TrackScene* self, VecFx32* startPos, VecFx32* startDir) {
    TrackSceneVec pos(*startPos);
    CollisionSegment seg;
    seg.start.x = startPos->x;
    seg.start.y = startPos->y;
    seg.start.z = startPos->z;
    seg.dir.x = 0;
    seg.dir.y = -0xfff;
    seg.dir.z = 0;
    seg.length = 0xa000;
    std::vector<CollisionHit> hits;
    if (CollisionWorldHolder<CollisionWorldBase>::s_instance->castSegment(&seg, &hits, 1, 0) && hits.size() != 0) {
        hits[0].point.y -= 0xb8;
        pos = hits[0].point;
    }
    TrackSceneVec dir;
    VecFx32 up;
    if (startDir->y != 0) {
        dir = *startDir;
        VecFx32* dp = (VecFx32*)&dir;
        dp->y *= -0xfff;
        up.x = 0;
        up.y = FX32_ONE;
        up.z = 0;
        mtxBasisFromDirection(&self->startMatrix, (const VecFx32*)&pos, dp, &up);
    } else {
        up.x = 0;
        up.y = FX32_ONE;
        up.z = 0;
        mtxBasisFromDirection(&self->startMatrix, (const VecFx32*)&pos, startDir, &up);
    }
}
