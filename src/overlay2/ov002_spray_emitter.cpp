// Overlay 2, 0x0210af48..0x0210b578 (.text), 0x0212d044..0x0212d084 (.data): one translation unit, all ARM code.
//
// SprayEmitter: the car's spray particle emitter (src/overlay2/ov002_player_car.cpp's PlayerCar::sprays[2], 12
// particles, "particles/spray"). The car never constructs one, so the linker dead-stripped its constructor and other
// methods, leaving only visualParticleSetTexture (VisualParticle's texture setter, called by other units),
// sprayEmitterReset (the 12-particle reset), the std::vector<Particle> template copies (0x0210af88..0x0210b578,
// called by src/overlay2/ov002_fine_smoke_emitter.cpp), and the string pool ("Memory allocation failure", "particles/spray",
// "vector length error").
// The functions come in the reverse of their order here.
#include <nitro.h>
#include <vector>

#include "ref_counted.h"
#include "name_table.h"
#include "visual.h"
#include "ov002_spray_emitter.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// REVISIT: kept local (not src/graphics/visual_particle.h): this file has its own partial VisualParticle and Particle.
extern "C" ObjectPool particlePool;

// A particle (0x22 bytes), matching src/graphics/visual_particle.h's Particle with its default constructor.
struct Particle {
    s16 x, y, z;
    s16 u0, v0, u1, v1;
    s16 size;
    s16 angle;
    GXRgb color;
    u8 visible;
    u8 trail;
    s16 px, py, pz;
    u8 stretched;
    s16 stretch;
    u8 alpha;
    u8 polyid;

    Particle()
        : size(FX32_ONE), angle(0), color(0x7fff), visible(0), trail(0), stretched(0), alpha(31), polyid(0) {}
};

struct ParticleSystem : virtual RefCounted {
    std::vector<Particle> particles;
    u32 unk_10;
    ParticleSystem() : unk_10(0) {}
    virtual void update(u32 frame) = 0;
    virtual BOOL hasCustomDraw() { return FALSE; }
    virtual BOOL setupOwnMatrix() { return FALSE; }
    virtual void draw(VecFx32* right, VecFx32* up) {}
    virtual BOOL isHidden() { return FALSE; }
};

struct VisualParticle : Visual {
    NameId<GraphicsNames> textureName;
    RefPtr<ParticleSystem> system;
    s32 posX;
    s32 posY;
    s32 posZ;
    fx32 scaleX;
    fx32 scaleY;
    fx32 scaleZ;
    u8 drawImmediately;

    VisualParticle();
    virtual ~VisualParticle();
};

// ---- the unit ----

// EVIDENCE: 12 particles textured "particles/spray" (the string its constructor's object keeps); PlayerCar's sprays
//   and playerCarResetParticles reset them with the fine smoke. Was Unk_ov002_0210af58.
struct SprayEmitter : ParticleSystem {
    u8 unk_14[0x17c - 0x14];
    u32 unk_17C;

    SprayEmitter();
    virtual void update(u32 frame) {}
};

// REVISIT: dead-stripped in the ROM (SprayEmitter is never constructed), kept here so the TU emits the
// std::vector<Particle> template copies (0x0210af88..0x0210b578) and "particles/spray" in the string pool
// (0x0212d060).
static const char* s_sprayTex = "particles/spray";

SprayEmitter::SprayEmitter() : unk_17C(0) {
    (void)s_sprayTex;
    particles.resize(12);
}

// EVIDENCE: hides its 12 particles and clears unk_17C (playerCarResetParticles, playerCarSetLod). Was
//   func_ov002_0210af58.
void sprayEmitterReset(SprayEmitter* self) {
    for (u32 i = 0; i < 12; i++) {
        self->particles[i].visible = 0;
    }
    self->unk_17C = 0;
}

// EVIDENCE: sets the element's textureName (callers pass "particles/finesmoke", "network/font", "hud/backing",
//   "HUD/Backing"). Was func_ov002_0210af48.
void visualParticleSetTexture(VisualParticle* self, NameId<GraphicsNames> key) {
    self->textureName = key;
}
