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
struct Unk_020f57b8 { typedef Unk_020f35f0 Tag; };
#include "unk_0205e334.h"
#include "unk_02060a0c.h"
#include "unk_02077390.h"
#include "unk_020ffc58.h"

extern "C" {
extern Unk_020fbef4 data_020ff974;
extern const char* raceSetupGetEnvironmentShortName(RaceSetup* p);
extern const char* raceSetupGetTimeOfDayName(RaceSetup* p);
extern const char* raceSetupGetGroundName(RaceSetup* p);
extern void func_02057654(MtxFx43* dst, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);
extern void func_ov002_0210af48(elVisualParticle* p, Unk_020069b8_T<Unk_020f35f0> key);
}

static inline void setParticleSys(elVisualParticle* e, Unk_02077374_Sys* p) {
    e->unk_18 = p;
}
struct ShopBlockListScreen {
    static void func_020cff7c(elVisual3d* v, Unk_020069b8_T<Unk_020f35f0> key);
};

struct Unk_0209f5b8 : Unk_02077374_Sys {
    Unk_020dd464_7B8 unk_14;
    Unk_0209f5b8(const char* name);
    virtual ~Unk_0209f5b8();
    virtual void vf0(u32 frame);
};

struct TrackPieceCatalog {
    void loadLayout(const char* envName);
    void loadPieceData(const char* envName);
};
extern "C" TrackPieceCatalog* trackPieceCatalog;

struct RaceTrack {
    u8 unk_00[0x24a4];
    u32 unk_24A4;
};
extern "C" RaceTrack* raceTrack;

// 0x4c-byte object allocated from data_020ff974 (inlined ctor in func_ov002_02120d64).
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
    s32 unk_1C;
    u8 unk_20;
    u32 unk_24;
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

    Unk_027e0bb8_9C_18()
        : unk_08(0),
          unk_0C(FX32_ONE),
          unk_10(FX32_ONE),
          unk_14(FX32_ONE),
          unk_18(FX32_ONE),
          unk_1C(-1),
          unk_20(0),
          unk_24(0),
          unk_2C(-1),
          unk_30(-1),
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

struct Unk_027e0bb8_9C_0C {
    virtual ~Unk_027e0bb8_9C_0C();
};

struct Unk_027e0bb8_9C : virtual Unk_020065f0 {
    u8 unk_04[0x08];
    Unk_027e0bb8_9C_0C* unk_0C;
    u8 unk_10[0x08];
    Unk_0203fb84_T<Unk_027e0bb8_9C_18> unk_18;
    void setUnk18(Unk_027e0bb8_9C_18* p) { unk_18 = p; }
};

struct Unk_027e0bb8_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_027e0bb8_Vec() {}
    Unk_027e0bb8_Vec(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    Unk_027e0bb8_Vec(const Unk_027e0bb8_Vec& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_027e0bb8_Vec(const VecFx32& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_027e0bb8_Vec& operator=(const Unk_027e0bb8_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Unk_027e0bb8_Vec& operator=(const Unk_0205d438_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Unk_027e0bb8_Vec& operator=(const VecFx32& o) {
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

// REVISIT: the element type of unk_04 is not known. It is a 4-byte type other than long/unsigned long: the ROM has
// the overlay's own __vec_deleter copies for it (0x02122d74..0x021231bc), while unk_10's calls go to main's
// __vec_deleter<unsigned long> (msl_thread.o). An enum gives the copies their own names and the same code.
enum Unk_027e0bb8_E04 { UNK_027E0BB8_E04_MAX = 0x7fffffff };

// REVISIT: the name only. The ROM's array constructor/destructor pointers for backdrop are main's
// _ZN12Unk_02005a3cD1Ev (0x02005a3c, src/unk_020052cc.cpp) and a Thumb default constructor at 0x0210e4f4, so the four
// visuals' counted pointer is a class with the name unk_020052cc.cpp gives it; its body is Unk_0203fb84_T's.
struct Unk_02005a3c {
    elVisual3d* ptr;

    void release() {
        if (ptr != 0) {
            Unk_020065f0& p = *ptr;
            p.refCount--;
            if (p.refCount == 0) {
                delete &p;
            }
        }
    }
    Unk_02005a3c() : ptr(0) {}
    ~Unk_02005a3c() { release(); }
    Unk_02005a3c& operator=(elVisual3d* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_020065f0& b = *ptr;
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
    elVisual3d* operator->() const { return ptr; }
    operator elVisual3d*() const { return ptr; }
};

// EVIDENCE: builds and runs the track's surroundings: its lighting from "config/tracks" (tracks["<env>_<tod>"]),
//   the sky "Sky/%s/sky_%s", the ground's particles "misc/%s/%s", the ground plane, the "Tracks/%s/textureBatch",
//   the piece catalog of the environment and four backdrop models (StadiumSide/StadiumScreen, dunes, hills).
//   Unk_02092da0::vf0 makes it and calls trackSceneLoad. Was Unk_027e0bb8.
struct TrackScene {
    Unk_0203fb84_T<elVisual3d> sky;  // EVIDENCE: the "Sky/%s/sky_%s" model (trackSceneLoad), turned and moved by trackSceneUpdateSky. Was unk_00.
    std::vector<Unk_027e0bb8_E04> unk_04;
    std::vector<u32> unk_10;
    Unk_020dd464_7B8 unk_1C;
    Unk_020dd464_7B8 unk_2C;
    Unk_020dd464_7B8 unk_3C;
    Unk_020dd464_7B8 unk_4C;
    Unk_020dd464_7B8 unk_5C;
    Unk_020dd464_7B8 unk_6C;
    Unk_020dd464_7B8 unk_7C;
    Unk_020dd464_7B8 unk_8C;
    Unk_0203fb84_T<Unk_027e0bb8_9C> unk_9C;
    Unk_0203fb84_T<elVisualParticle> groundParticles;  // EVIDENCE: the particle visual of "misc/<ground>/<ground>" (raceSetupGetGroundName). Was unk_A0.
    Unk_027e0bb8_Vec unk_A4;
    Unk_02005a3c backdrop[4];  // EVIDENCE: the four models trackSceneCreate*Backdrop place around the track. Was unk_B0.
    Unk_0203fb84_T<Unk_020de838> groundCollision;  // EVIDENCE: the collision world's plane of normal (0, 1, 0) (vf4), added (vf13) and removed (vf14). Was unk_C0.
    MtxFx43 unk_C4;
    fx32 skyAngle;  // EVIDENCE: the sky's Y turn; trackSceneUpdateSky adds skySpinSpeed and wraps at 0x6488 (2 pi). Was unk_F4.
    fx32 skySpinSpeed;  // EVIDENCE: config/tracks entry's 25th number * 0x29, added to skyAngle each frame. Was unk_F8.
    u32 unk_FC;  // NOTE: random 0..2 in modes 1 and 8; picks "balloon"/"balloonF"/"balloonFB" piece models
    Unk_020069b8_T<Unk_020e54cc> unk_100;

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

// REVISIT: the visual's matrix through an inline accessor; `&v->unk_20` written at the call swaps the matrix
// pointer's register with the sign test's / cosine's (4 rows in each of the four users).
static inline MtxFx43* mtxOf(elVisual3d* v) {
    return &v->unk_20;
}


// EVIDENCE: see the class. Was Unk_027e0bb8::Unk_027e0bb8.
TrackScene::TrackScene()
    : unk_1C(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      unk_2C(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      unk_3C(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      unk_4C(0xe14, 0xd9a, 0xfd7, FX32_ONE),
      groundParticles(0),
      unk_A4(0, FX32_ONE, 0),
      skyAngle(0),
      skySpinSpeed(1),
      unk_FC(0) {
    MTX_Identity43(&unk_C4);
    trackSceneLoadConfig(this);
}

TrackScene::~TrackScene() {
}

extern "C" s32 func_ov002_02122b50(TrackScene* self, u32 idx) {
    u32 sz = self->unk_10.size();
    if (sz == 0) {
        return 0;
    }
    if (idx >= sz) {
        return self->unk_10[-1];
    }
    s32 val = (s32)self->unk_10[idx];
    if (val < 0) {
        val = (s32)self->unk_10[-1];
        if (val < 0) {
            val = (s32)self->unk_10[0];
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
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    Unk_020dd5c8* gfx = data_020e54c4;

    char buf[128];
    snprintf(buf, sizeof(buf), "Sky/%s/sky_%s", raceSetupGetEnvironmentShortName(cfg), raceSetupGetTimeOfDayName(cfg));
    self->sky = new (data_020f56f4) elVisual3d();
    ShopBlockListScreen::func_020cff7c(self->sky, Unk_020069b8_T<Unk_020f35f0>(buf));
    self->sky->unk_08 = 11;
    *(Unk_027e0bb8_Vec*)&self->sky->unk_50 = Unk_027e0bb8_Vec(0x1b85, 0x1800, 0x1b85);
    layer->func_02057ba4(self->sky);
    gfx->vf33(Unk_020069b8_T<Unk_020f35f0>(buf), FALSE);
    gfx->vf52(Unk_020069b8_T<Unk_020f35f0>(buf), 0);

    self->unk_04.resize(12);
    self->unk_10.resize(12);
    for (u32 i = 0; i < 12; i++) {
        self->unk_10[i] = i;
        self->unk_04[i] = (Unk_027e0bb8_E04)i;
    }

    snprintf(buf, sizeof(buf), "misc/%s/%s", raceSetupGetGroundName(cfg), raceSetupGetGroundName(cfg));
    Unk_0203fb84_T<Unk_02077374_Sys> sim(new Unk_0209f5b8(buf));
    self->groundParticles = new elVisualParticle();
    setParticleSys(self->groundParticles, sim);
    func_ov002_0210af48(self->groundParticles, Unk_020069b8_T<Unk_020f35f0>(buf));
    *(Unk_027e0bb8_Vec*)&self->groundParticles->unk_28 = Unk_027e0bb8_Vec(FX32_ONE, FX32_ONE, FX32_ONE);
    self->groundParticles->unk_10 = 1;
    self->groundParticles->unk_08 = 4;
    self->groundParticles->unk_34 = 1;
    gfx->vf33(self->groundParticles->unk_14, FALSE);
    gfx->vf52(self->groundParticles->unk_14, 0);
    data_020f35e0->func_0203dc64(0)->func_02057ba4(self->groundParticles);
    data_020f35e0->func_0203dc64(0)->func_020578f0();

    trackSceneSetLights(self);

    Unk_027e0bb8_Vec normal(0, FX32_ONE, 0);
    if (cfg->environment == 0) {
        self->groundCollision = Unk_020dec44_T<Unk_020debe8>::s_instance->vf4((const VecFx32*)&normal, 0, -1, 1);
    } else if (cfg->environment == 1) {
        self->groundCollision = Unk_020dec44_T<Unk_020debe8>::s_instance->vf4((const VecFx32*)&normal, 0, -1, 3);
    } else {
        self->groundCollision = Unk_020dec44_T<Unk_020debe8>::s_instance->vf4((const VecFx32*)&normal, 0, -1, 1);
    }
    Unk_020dec44_T<Unk_020debe8>::s_instance->vf13(self->groundCollision);

    snprintf(buf, sizeof(buf), "Tracks/%s/textureBatch", raceSetupGetEnvironmentShortName(cfg));
    gfx->vf33(Unk_020069b8_T<Unk_020f35f0>(buf), FALSE);
    gfx->vf52(Unk_020069b8_T<Unk_020f35f0>(buf), 1);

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

    Unk_020538ec* cam = data_020f35e0->func_0203dc64(0)->unk_28;
    cam->unk_0C = 0x578000;
    cam->unk_08 = FX32_ONE;
}

// EVIDENCE: sets the four lights' directions and the colours read from config/tracks (gfx vf10/vf48/vf49). Was
//   func_ov002_0212233c.
extern "C" void trackSceneSetLights(TrackScene* self) {
    Unk_020dd5c8* gfx = data_020e54c4;

    Unk_027e0bb8_Vec dir0(-0xfff, -0x13ff, 0);
    dir0.normalize();
    gfx->vf10(0, (const VecFx32*)&dir0, &Unk_020dd464_7B8());
    gfx->vf10(1, (const VecFx32*)&dir0, &Unk_020dd464_7B8());

    Unk_027e0bb8_Vec dir1(0x800, -0x1a65, 0x800);
    dir1.normalize();
    gfx->vf10(2, (const VecFx32*)&dir1, &Unk_020dd464_7B8());
    gfx->vf10(3, (const VecFx32*)&dir1, &Unk_020dd464_7B8());

    gfx->vf48(0, 3, self->unk_2C, self->unk_3C, self->unk_4C);
    gfx->vf48(1, 12, self->unk_6C, self->unk_7C, self->unk_8C);
    gfx->vf49(1, self->unk_1C, 1, 0x60);
}

extern "C" void func_ov002_02122338(TrackScene*) {
}

// EVIDENCE: removes what trackSceneLoad added (sky, particles, ground plane, backdrop). Was func_ov002_021220d8.
extern "C" void trackSceneUnload(TrackScene* self) {
    std::vector<Unk_027e0bb8_E04> empty0;
    self->unk_04.swap(empty0);
    std::vector<u32> empty1;
    self->unk_10.swap(empty1);

    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    layer->func_02057a10(self->sky);
    self->sky = 0;

    if (self->groundParticles != 0) {
        data_020f35e0->func_0203dc64(0)->func_02057a10(self->groundParticles);
        self->groundParticles = 0;
    }

    if (self->groundCollision != 0) {
        Unk_020dec44_T<Unk_020debe8>::s_instance->vf14(self->groundCollision);
    }
    self->groundCollision = 0;

    for (int i = 0; i < 4; i++) {
        if (self->backdrop[i] != 0) {
            data_020f35e0->func_0203dc64(0)->func_02057a10(self->backdrop[i]);
        }
        self->backdrop[i] = 0;
    }
}


#include <nitro/code32.h>

// EVIDENCE: per frame (src/unk_01fffa74.cpp, RaceTrack): moves the sky with the camera and turns two lights to
//   the camera's direction. Was func_ov002_02121ee4.
extern "C" void trackSceneUpdate(TrackScene* self) {
    Unk_020dd5c8* gfx = data_020e54c4;
    Unk_020538ec* cam = data_020f35e0->func_0203dc64(0)->unk_28;
    trackSceneUpdateSky(self, (const VecFx32*)&cam->unk_28.m[3]);

    Unk_027e0bb8_Vec dir(cam->unk_28._20, 0, cam->unk_28._22);
    dir.normalize();

    Unk_027e0bb8_Vec l1(dir.x, -0x2665, dir.z);
    l1.normalize();
    gfx->vf10(1, (const VecFx32*)&l1, &Unk_020dd464_7B8(0x385, 0x385, 0x385, 0x385));

    Unk_027e0bb8_Vec l2(dir.x, -0x665, dir.z);
    l2.normalize();
    gfx->vf10(2, (const VecFx32*)&l2, &Unk_020dd464_7B8(0x68f, 0x68f, 0x68f, 0x68f));
}

// EVIDENCE: turns the sky by skySpinSpeed and puts it at pos (at height 0). Was func_ov002_02121d94.
extern "C" void trackSceneUpdateSky(TrackScene* self, const VecFx32* pos) {
    self->skyAngle += self->skySpinSpeed;
    if (self->skyAngle >= 0x6488) {
        self->skyAngle = 0;
    }
    rotY43(self->skyAngle, mtxOf(self->sky));
    *(Unk_027e0bb8_Vec*)&self->sky->unk_20._30 = *pos;
    self->sky->unk_20._31 = 0;
}

// EVIDENCE: places "tracks/sta/StadiumSide" and "tracks/sta/StadiumScreen" around the track (environment 0). Was
//   func_ov002_02121a80.
extern "C" void trackSceneCreateStadiumBackdrop(TrackScene* self) {
    const char* names[2] = { "tracks/sta/StadiumSide", "tracks/sta/StadiumScreen" };
    Unk_027e0bb8_Vec offsets[4] = {
        Unk_027e0bb8_Vec( 0x1e0000, 0, 0),
        Unk_027e0bb8_Vec(-0x1fffff, 0, 0),
        Unk_027e0bb8_Vec(0, 0, -0x1d7fff),
        Unk_027e0bb8_Vec(0, 0,  0x1d8000)
    };
    for (int i = 0; i < 4; i++) {
        self->backdrop[i] = new (data_020f56f4) elVisual3d();
        ShopBlockListScreen::func_020cff7c(self->backdrop[i], Unk_020069b8_T<Unk_020f35f0>(names[i >> 1]));
        self->backdrop[i]->unk_08 = 21;
        if (i == 1 || i == 3) {
            rotY43(0x3244, mtxOf(self->backdrop[i]));
        }
        *(Unk_027e0bb8_Vec*)&self->backdrop[i]->unk_20._30 = Unk_027e0bb8_Vec(offsets[i].x + 0x140000, offsets[i].y, offsets[i].z + 0x140000);
        self->backdrop[i]->unk_86_5 = 0;
        data_020f35e0->func_0203dc64(0)->func_02057ba4(self->backdrop[i]);
        data_020e54c4->vf33(self->backdrop[i]->unk_1C, FALSE);
    }
}

// EVIDENCE: places "misc/desertsand/lg_dune" and "sm_dune" around the track (environment 1). Was
//   func_ov002_02121774.
extern "C" void trackSceneCreateDesertBackdrop(TrackScene* self) {
    const char* names[2] = { "misc/desertsand/lg_dune", "misc/desertsand/sm_dune" };
    Unk_027e0bb8_Vec offsets[4] = {
        Unk_027e0bb8_Vec( 0x271000, 0, 0),
        Unk_027e0bb8_Vec(-0x270fff, 0, 0),
        Unk_027e0bb8_Vec(0, 0, -0x270fff),
        Unk_027e0bb8_Vec(0, 0,  0x271000)
    };
    for (int i = 0; i < 4; i++) {
        self->backdrop[i] = new (data_020f56f4) elVisual3d();
        ShopBlockListScreen::func_020cff7c(self->backdrop[i], Unk_020069b8_T<Unk_020f35f0>(names[i >> 1]));
        self->backdrop[i]->unk_08 = 21;
        if (i == 1 || i == 3) {
            rotY43(0x3244, mtxOf(self->backdrop[i]));
        }
        *(Unk_027e0bb8_Vec*)&self->backdrop[i]->unk_20._30 = Unk_027e0bb8_Vec(offsets[i].x + 0x140000, offsets[i].y, offsets[i].z + 0x140000);
        self->backdrop[i]->unk_86_5 = 0;
        data_020f35e0->func_0203dc64(0)->func_02057ba4(self->backdrop[i]);
        data_020e54c4->vf33(self->backdrop[i]->unk_1C, FALSE);
    }
}

// EVIDENCE: places "misc/rallygrass/bighill" and "smallhill" around the track (environment 2). Was
//   func_ov002_0212145c.
extern "C" void trackSceneCreateRallyBackdrop(TrackScene* self) {
    const char* names[2] = { "misc/rallygrass/bighill", "misc/rallygrass/smallhill" };
    Unk_027e0bb8_Vec offsets[4] = {
        Unk_027e0bb8_Vec( 0x24e000, 0, 0),
        Unk_027e0bb8_Vec(-0x24dfff, 0, 0),
        Unk_027e0bb8_Vec(0, 0, -0x243fff),
        Unk_027e0bb8_Vec(0, 0,  0x244000)
    };
    for (int i = 0; i < 4; i++) {
        self->backdrop[i] = new (data_020f56f4) elVisual3d();
        ShopBlockListScreen::func_020cff7c(self->backdrop[i], Unk_020069b8_T<Unk_020f35f0>(names[i >> 1]));
        self->backdrop[i]->unk_08 = 21;
        if (i == 1 || i == 3) {
            rotY43(0x3244, mtxOf(self->backdrop[i]));
        }
        *(Unk_027e0bb8_Vec*)&self->backdrop[i]->unk_20._30 = Unk_027e0bb8_Vec(offsets[i].x + 0x140000, offsets[i].y, offsets[i].z + 0x140000);
        self->backdrop[i]->unk_86_5 = 0;
        data_020f35e0->func_0203dc64(0)->func_02057ba4(self->backdrop[i]);
        data_020e54c4->vf33(self->backdrop[i]->unk_1C, FALSE);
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
    LuaScriptPtr script = ScriptLoader::getInstance()->load(Unk_020069b8_T<Unk_020f3608>("config/tracks"));
    {
        LuaRef tracks = script->getGlobal("tracks");
        for (LuaRef key = tracks.first(); !key.isNilType(); key = tracks.next(key)) {
            LuaRef val = tracks.get(key);
            if (Unk_020069b8_T<Unk_020e54cc>(key.toString()) == Unk_020069b8_T<Unk_020e54cc>(trackName)) {
                self->unk_1C.unk_00 = val.getNumber(0);
                self->unk_1C.unk_04 = val.getNumber(1);
                self->unk_1C.unk_08 = val.getNumber(2);
                self->unk_2C.unk_00 = val.getNumber(3);
                self->unk_2C.unk_04 = val.getNumber(4);
                self->unk_2C.unk_08 = val.getNumber(5);
                self->unk_3C.unk_00 = val.getNumber(6);
                self->unk_3C.unk_04 = val.getNumber(7);
                self->unk_3C.unk_08 = val.getNumber(8);
                self->unk_4C.unk_00 = val.getNumber(9);
                self->unk_4C.unk_04 = val.getNumber(10);
                self->unk_4C.unk_08 = val.getNumber(11);
                self->unk_5C.unk_00 = val.getNumber(12);
                self->unk_5C.unk_04 = val.getNumber(13);
                self->unk_5C.unk_08 = val.getNumber(14);
                self->unk_6C.unk_00 = val.getNumber(15);
                self->unk_6C.unk_04 = val.getNumber(16);
                self->unk_6C.unk_08 = val.getNumber(17);
                self->unk_7C.unk_00 = val.getNumber(18);
                self->unk_7C.unk_04 = val.getNumber(19);
                self->unk_7C.unk_08 = val.getNumber(20);
                self->unk_8C.unk_00 = val.getNumber(21);
                self->unk_8C.unk_04 = val.getNumber(22);
                self->unk_8C.unk_08 = val.getNumber(23);
                self->skySpinSpeed = FX_Mul(val.getNumber(24), 0x29);
                self->skyAngle = val.getNumber(25);
            }
        }
    }
    if (cfg->mode == 1 || cfg->mode == 8) {
        self->unk_FC = (u32)data_020f35e0->unk_20.func_0205d2ac() % 3;
    }
}

extern "C" void func_ov002_02120d64(TrackScene* self, Unk_027e0bb8_9C* q) {
    self->unk_9C = q;
    if (self->unk_9C != 0) {
        if (self->unk_9C->unk_18 == 0) {
            delete self->unk_9C->unk_0C;
            self->unk_9C->unk_0C = 0;
            Unk_027e0bb8_9C_18* p = new Unk_027e0bb8_9C_18();
            self->unk_9C->setUnk18(p);
        }
        if (raceTrack->unk_24A4 == 0) {
            self->unk_9C->unk_18->unk_04 = 13;
            self->unk_9C->unk_18->unk_05 = 0;
            self->unk_9C->unk_18->unk_06 = 0;
        }
    }
}

// NOTE: puts unk_C4 at the ground below a (a ray down through the collision world) looking along b; called with
//   the respawn position/direction (src/unk_020052cc.cpp).
extern "C" void func_ov002_02120bf4(TrackScene* self, VecFx32* a, VecFx32* b) {
    Unk_027e0bb8_Vec pos(*a);
    Unk_0205d438_Seg seg;
    seg.unk_00.x = a->x;
    seg.unk_00.y = a->y;
    seg.unk_00.z = a->z;
    seg.unk_0C.x = 0;
    seg.unk_0C.y = -0xfff;
    seg.unk_0C.z = 0;
    seg.unk_18 = 0xa000;
    std::vector<Unk_0205d438_Hit> hits;
    if (Unk_020dec44_T<Unk_020debe8>::s_instance->vf8(&seg, &hits, 1, 0) && hits.size() != 0) {
        hits[0].unk_08.y -= 0xb8;
        pos = hits[0].unk_08;
    }
    Unk_027e0bb8_Vec dir;
    VecFx32 up;
    if (b->y != 0) {
        dir = *b;
        VecFx32* dp = (VecFx32*)&dir;
        dp->y *= -0xfff;
        up.x = 0;
        up.y = FX32_ONE;
        up.z = 0;
        func_02057654(&self->unk_C4, (const VecFx32*)&pos, dp, &up);
    } else {
        up.x = 0;
        up.y = FX32_ONE;
        up.z = 0;
        func_02057654(&self->unk_C4, (const VecFx32*)&pos, b, &up);
    }
}
