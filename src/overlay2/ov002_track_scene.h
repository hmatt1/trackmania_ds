// TrackScene (trackScene, 0x104 bytes, in DTCM): the track's surroundings (sky, lights, fog, ground, backdrops). Its
// functions (trackScene*, C linkage) are in src/overlay2/ov002_track_scene.cpp, which says what it is.
// src/race/race_state.cpp keeps a view of its own (its startModel is that file's Visual3dRef shape).
#ifndef OV002_TRACK_SCENE_H
#define OV002_TRACK_SCENE_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <vector>

#include "ref_counted.h"
#include "name_table.h"
#include "graphics_manager.h"
#include "visual3d.h"
#include "fx_vec3.h"

struct Visual3dView;
struct VisualParticle;
struct CollisionShape;

// NOTE: the 12 values trackSceneLoad stores (0..11) match the 12 surface names below; not named, nothing reads them.
// REVISIT: the element type of unk_04 is not known. It is a 4-byte type other than long/unsigned long: the ROM has
// the overlay's own __vec_deleter copies for it (0x02122d74..0x021231bc), while unk_10's calls go to main's
// __vec_deleter<unsigned long> (msl_thread.o). An enum gives the copies their own names and the same code.
// Was Unk_027e0bb8_E04: ov002's symbols.txt kept the mangled names _ZNSt13__vec_deleterI16Unk_027e0bb8_E04SaIS0_EE*
// at fixed addresses; MWCC won't define template specializations through a typedef alias, so the enum carries the name
// SurfaceIndex directly.
enum SurfaceIndex { UNK_027E0BB8_E04_MAX = 0x7fffffff };

// No typedef: SurfaceIndex is the enum name directly.

// REVISIT: the name only. The ROM's array constructor/destructor pointers for backdrop are main's
// _ZN11Visual3dRefD1Ev (0x02005a3c, src/race/race_state.cpp) and a Thumb default constructor at 0x0210e4f4, so the four
// visuals' counted pointer is a class with the name src/race/race_state.cpp gives it; its body is RefPtr's.
// EVIDENCE: a counted pointer to a Visual3d, as src/race/race_state.cpp's. Was Unk_02005a3c.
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
//   (In src/graphics/ground_particles.cpp's view TrackScene was Unk_0209f470_027e0bb8.)
struct TrackScene {
    RefPtr<Visual3d> sky;  // EVIDENCE: the "Sky/%s/sky_%s" model (trackSceneLoad), turned and moved by trackSceneUpdateSky. Was unk_00.
    std::vector<SurfaceIndex> unk_04;  // NOTE: 12 entries set to 0..11 by trackSceneLoad (as surfaces); nothing reads it
    std::vector<u32> surfaces;  // EVIDENCE: 12 surface numbers (0..11, trackSceneLoad); trackSceneGetSurface reads them. Was unk_10.
    FxColor fogColor;  // EVIDENCE: the fog colour (trackSceneSetLights: graphicsManager setFog); config/tracks entry's numbers 0..2. Was unk_1C.
    FxColor material0Ambient;  // EVIDENCE: setMaterialColors(0, ...)'s ambient (GraphicsManager::materialAmbient[0]); numbers 3..5. Was unk_2C.
    FxColor material0Diffuse;  // EVIDENCE: setMaterialColors(0, ...)'s diffuse (materialDiffuse[0]); numbers 6..8; FineSmokeEmitter tints by it. Was unk_3C.
    FxColor material0Specular;  // EVIDENCE: setMaterialColors(0, ...)'s specular (materialSpecular[0]); numbers 9..11. Was unk_4C.
    FxColor groundColor;  // EVIDENCE: config/tracks entry's numbers 12..14; GroundParticles (src/graphics/ground_particles.cpp) takes it as the vertex colour of its ground quads. Was unk_5C.
    FxColor material1Ambient;  // EVIDENCE: setMaterialColors(1, ...)'s ambient (materialAmbient[1]); numbers 15..17. Was unk_6C.
    FxColor material1Diffuse;  // EVIDENCE: setMaterialColors(1, ...)'s diffuse (materialDiffuse[1]); numbers 18..20. Was unk_7C.
    FxColor material1Specular;  // EVIDENCE: setMaterialColors(1, ...)'s specular (materialSpecular[1]); numbers 21..23. Was unk_8C.
    RefPtr<Visual3dView> startModel;  // EVIDENCE: the start piece's model (trackSceneSetStartModel; RaceState::updateCountdown lights its VisualShader per countdown step). Was unk_9C.
    RefPtr<VisualParticle> groundParticles;  // EVIDENCE: the particle visual of "misc/<ground>/<ground>" (raceSetupGetGroundName). Was unk_A0.
    FxVec3 unk_A4;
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

#include "ov002_track_scene_decls.h"

#endif
