// VisualParticle: the layer elements of type 4 (0x40 bytes, from the pool particlePool, which its file names
// "elVisualParticle" and makes room for 0x40 of). src/graphics/visual_particle.cpp has its functions; the ITCM frame code
// hands the ones with drawImmediately set to drawVisualParticles at once and the others after the sprites
// (src/graphics/graphics_manager.cpp, VisualParticleView).
#ifndef UNK_02077390_H
#define UNK_02077390_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/gx/gxcommon.h>

#include "ref_counted.h"
#include "name_table.h"
#include "visual.h"

extern "C" ObjectPool particlePool;

// A particle (0x22 bytes) of the particle system a VisualParticle points to.
// EVIDENCE: one camera-facing textured quad of drawVisualParticles (position, texture corners, size, angle, color,
//   alpha, polygon id); ParticleSystem::particles holds them and the emitters fill them ("particles/spray", 12;
//   "particles/finesmoke", 4). Was Unk_02077374_P.
struct Particle {
    s16 x, y, z;
    s16 u0, v0, u1, v1;  // texture coordinates, in texels / 0x1000 of the texture
    s16 size;
    s16 angle;  // fx32 radians
    GXRgb color;
    u8 visible;
    u8 trail;  // drawn from (px, py, pz) to the position
    s16 px, py, pz;
    u8 stretched;
    s16 stretch;
    u8 alpha;
    u8 polyid;
};

// The particle system (VisualParticle::system, a counted object): vtables 0x020e1cdc, 0x020e1d18 (slots 0..4,
// then the destructors 0x0209f4b4 and 0x0209f470).
// update is pure and the other four are inline: their copies (0x02077364: draw, setupOwnMatrix, hasCustomDraw,
// isHidden, Thumb) are at the start of
// src/graphics/visual_particle.cpp's object (from virtual calls in a function the link dropped), and the class's own vtable
// (0x020e1d0c) is not next to them but in src/graphics/ground_particles.cpp,
// the first object in link order with a class derived from it, with the destructor's copies (0x0209f4b4,
// 0x0209f470, ARM) and the vector's destructor (0x0209f6a0).
// The destructor is implicit: the classes derived from it have its code inline
// (src/hud/player_name_backing.cpp). There is no interface class under it: a derived class's constructor stores no vtable
// between the virtual base's and the construction vtable's.
// EVIDENCE: what a VisualParticle (pool "elVisualParticle") draws: drawVisualParticles draws its particles as
//   quads, or calls its draw; the car's "particles/spray" and "particles/finesmoke" emitters (SprayEmitter,
//   FineSmokeEmitter) derive from it, as do the HUD backing, the network name tag and the editor's grid overlay.
//   Was Unk_02077374_Sys.
struct ParticleSystem : virtual RefCounted {
    std::vector<Particle> particles;  // EVIDENCE: drawVisualParticles draws each visible one as a quad. Was unk_04.
    u32 unk_10;
    ParticleSystem() : unk_10(0) {}
    // EVIDENCE (the five slots): drawVisualParticles, for each element every frame: skips the system while isHidden
    //   (FineSmokeEmitter: no live particle; PlayerNameText: alpha 0), calls update(frame), draws the particles, then,
    //   when hasCustomDraw, translates and scales by the element unless setupOwnMatrix (HudBacking sets an
    //   orthographic projection there and returns TRUE) and calls draw(right, up) with the camera's right and up
    //   vectors. Were vf0 (update), vf1 (hasCustomDraw), vf2 (setupOwnMatrix), vf3 (draw), vf4 (isHidden).
    virtual void update(u32 frame) = 0;
    virtual BOOL hasCustomDraw() { return FALSE; }  // 0x0207736c
    virtual BOOL setupOwnMatrix() { return FALSE; }  // 0x02077368
    virtual void draw(VecFx32* right, VecFx32* up) {}  // 0x02077364
    virtual BOOL isHidden() { return FALSE; }  // 0x02077370
};

// EVIDENCE: the class's pool is named "elVisualParticle" (particlePool, src/graphics/visual_particle.cpp); the prefix dropped
//   as for Visual2dSprite. Was elVisualParticle.
struct VisualParticle : Visual {
    NameId<GraphicsNames> textureName;  // EVIDENCE: the model whose texture the particles use (ParticleContext's key; visualParticleSetTexture). Was unk_14.
    RefPtr<ParticleSystem> system;  // EVIDENCE: the system drawVisualParticles draws (visualParticleGetSystem returns it). Was unk_18.
    s32 posX;  // EVIDENCE: the G3_Translate x (negated when mirrored) before the particles are drawn. Was unk_1C.
    s32 posY;  // EVIDENCE: as posX, y. Was unk_20.
    s32 posZ;  // EVIDENCE: as posX, z. Was unk_24.
    fx32 scaleX;  // EVIDENCE: the G3_Scale x after the translation; 1.0 by default. Was unk_28.
    fx32 scaleY;  // EVIDENCE: as scaleX, y. Was unk_2C.
    fx32 scaleZ;  // EVIDENCE: as scaleX, z. Was unk_30.
    u8 drawImmediately;  // EVIDENCE: set: the frame code draws it at its place in the layer; clear: with the others after the sprites (src/graphics/graphics_manager.cpp). Was unk_34.

    VisualParticle();
    virtual ~VisualParticle();

    static void* operator new(size_t size) { return poolAlloc(&particlePool, size, size); }
    static void operator delete(void* p, size_t size) { poolFree(&particlePool, p, size, size); }
};

// Returns a copy of e->system (src/graphics/visual_particle.cpp); the ITCM particle drawing calls it.
// EVIDENCE: returns the element's system. Was func_02077374.
extern "C" RefPtr<ParticleSystem> visualParticleGetSystem(VisualParticle* self);

#endif
