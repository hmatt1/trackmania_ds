// Overlay 2, 0x0210b578..0x0210bdfc (.text), 0x0212d084..0x0212d138 (.data), 0x0212c278..0x0212c2b4 (.init),
// 0x0212c720..0x0212c724 (.ctor), 0x0212e500..0x0212e518 (.bss): one translation unit, all ARM code.
//
// FineSmokeEmitter (0x6c bytes): a car wheel's fine smoke particle emitter (src/unk_ov002_0210bdfc.cpp's
// PlayerCar::fineSmokes[4]). It inherits ParticleSystem (with virtual base RefCounted at +0x64) and manages 4
// particles ("particles/finesmoke").
// The functions come in the reverse of their order here.
#include <nitro.h>
#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020578d4.h"
#include "unk_0205d1ac.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

extern "C" ObjectPool particlePool;

struct TrackScene {
    u8 unk_00[0x3c];
    // See src/unk_ov002_02120bf4.cpp (TrackScene::material0Diffuse), read as r, g, b. Was unk_3C, then diffuseR (r).
    //   Was unk_40, then diffuseG (g). Was unk_44, then diffuseB (b).
    FxColor material0Diffuse;
};

extern "C" TrackScene* trackScene;

// A particle (0x22 bytes), matching src/unk_02077390.h's Particle with its default constructor.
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

    static void* operator new(size_t size) { return poolAlloc(&particlePool, size, size); }
    static void operator delete(void* p, size_t size) { poolFree(&particlePool, p, size, size); }
};

extern "C" void visualParticleSetTexture(VisualParticle* self, NameId<GraphicsNames> key);

// ---- the unit ----

// EVIDENCE: the vector type of FineSmokeEmitter's functions. Was Unk_ov002_0210b578_Vec.
struct FineSmokeVec {
    fx32 x;
    fx32 y;
    fx32 z;
    FineSmokeVec() {}
    FineSmokeVec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
    FineSmokeVec(const FineSmokeVec& other) : x(other.x), y(other.y), z(other.z) {}
    FineSmokeVec& operator=(const FineSmokeVec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
typedef FineSmokeVec Vec;

// EVIDENCE: "particles/finesmoke": FineSmokeEmitter loads its model and sets its particles' texture by it. Was
//   data_ov002_0212d084.
static const char* fineSmokeName = "particles/finesmoke";
// EVIDENCE: fineSmokeEmitterSpawn's random range (low end) for a new particle's position. Was data_ov002_0212e50c.
static Vec fineSmokeSpawnMin(-0x199, 0, -0x199);
// EVIDENCE: fineSmokeEmitterSpawn's random range (high end) for a new particle's position. Was data_ov002_0212e500.
static Vec fineSmokeSpawnMax(0x19a, 0x19a, 0x19a);

// EVIDENCE: one of FineSmokeEmitter's 4 particles (pos, age). Was Unk_ov002_0210ba58_Item.
struct FineSmokeParticle {
    Vec pos;
    u8 age;
    FineSmokeParticle() : age(0) {}
};

// EVIDENCE: 4 particles textured "particles/finesmoke" (its constructor loads it, fineSmokeEmitterCreateVisual
//   sets it), each growing and fading as it drifts; PlayerCar makes one per wheel (fineSmokes). Was
//   Unk_ov002_0210ba58.
struct FineSmokeEmitter : ParticleSystem {
    FineSmokeParticle unk_14[4];
    SmallRandom random;  // EVIDENCE: the random generator (nextInRange) for the particles' places near the wheel and their colour tints. Was unk_54.
    s32 nextParticle;  // EVIDENCE: the particle fineSmokeEmitterSpawn shows next (0..3, then the next one). Was unk_58.
    s32 spawnCounter;  // EVIDENCE: counts fineSmokeEmitterSpawn's calls; a particle is shown at the 10th, then 0. Was unk_5C.
    u32 liveMask;  // EVIDENCE: a bit per particle shown (fineSmokeEmitterSpawn sets, fineSmokeEmitterUpdate clears when it fades); isHidden when 0. Was unk_60.

    FineSmokeEmitter();
    virtual ~FineSmokeEmitter();
    virtual void update(u32 frame);
    virtual BOOL isHidden();
};

extern "C" {
VisualParticle* fineSmokeEmitterCreateVisual(FineSmokeEmitter* self);
void fineSmokeEmitterSpawn(FineSmokeEmitter* self);
void fineSmokeEmitterReset(FineSmokeEmitter* self);
void fineSmokeEmitterUpdate(FineSmokeEmitter* self, Vec vel, BOOL on);
}

static inline GXRgb makeColor(fx32 r, fx32 g, fx32 b) {
    return (r / 132) | ((g / 132) << 5) | ((b / 132) << 10);
}

FineSmokeEmitter::FineSmokeEmitter() : nextParticle(0), spawnCounter(0), liveMask(0) {
    TrackScene* env = trackScene;
    fx32 r = env->material0Diffuse.r;
    fx32 g = env->material0Diffuse.g;
    fx32 b = env->material0Diffuse.b;
    fx32 d = 0;
    if (r >= g && r >= b) {
        d = FX32_ONE - r;
    } else if (g >= r && g >= b) {
        d = FX32_ONE - g;
    } else if (b >= r && b >= g) {
        d = FX32_ONE - b;
    }
    r += d;
    g += d;
    b += d;

    particles.resize(4);
    for (u32 i = 0; i < 4; i++) {
        Particle& particle = particles[i];
        unk_14[i].age = 0;
        particle.visible = 0;
        particle.u0 = particle.v0 = 0;
        particle.u1 = particle.v1 = FX32_ONE;
        fx32 cb = (fx32)(((fx64)b * random.nextInRange(0xee1, 0xfd7) + 0x800) >> 12);
        fx32 cg = (fx32)(((fx64)g * random.nextInRange(0xee1, 0xfd7) + 0x800) >> 12);
        fx32 cr = (fx32)(((fx64)r * random.nextInRange(0xee1, 0xfd7) + 0x800) >> 12);
        particle.color = GX_RGB(cr / 132, cg / 132, cb / 132);
        particle.angle = 0;
        particle.polyid = i + 10;
    }

    graphicsManager->loadModel(NameId<GraphicsNames>(fineSmokeName), FALSE);
}

FineSmokeEmitter::~FineSmokeEmitter() {}

void FineSmokeEmitter::update(u32 frame) {}

// EVIDENCE: spawns (fineSmokeEmitterSpawn) when on, then moves the live particles against vel, grows them and
//   fades them, hiding them at size 0x3800 or alpha 1. Was func_ov002_0210b7e4.
void fineSmokeEmitterUpdate(FineSmokeEmitter* self, Vec vel, BOOL on) {
    if (on) {
        fineSmokeEmitterSpawn(self);
    }
    if (self->liveMask == 0) {
        return;
    }
    vel.x = FX_Mul(vel.x, 0x66);
    vel.y = FX_Mul(vel.y, 0x66);
    vel.z = FX_Mul(vel.z, 0x66);
    for (u32 i = 0; i < 4; i++) {
        FineSmokeParticle& item = self->unk_14[i];
        Particle& particle = self->particles[i];
        if (!particle.visible) {
            continue;
        }
        if (particle.size > 0x3800 || particle.alpha < 2) {
            particle.visible = 0;
            self->liveMask &= ~(1 << i);
        } else {
            if (item.age % 3 == 0) {
                particle.alpha--;
            }
            item.pos.x -= vel.x;
            item.pos.y -= vel.y;
            item.pos.z -= vel.z;
            particle.x = item.pos.x;
            particle.y = item.pos.y;
            particle.z = item.pos.z;
            particle.size += 197;
        }
        item.age++;
    }
}

// EVIDENCE: hides the 4 particles and clears the live mask liveMask. Was func_ov002_0210b7b4.
void fineSmokeEmitterReset(FineSmokeEmitter* self) {
    for (u32 i = 0; i < 4; i++) {
        self->particles[i].visible = 0;
    }
    self->liveMask = 0;
}

// EVIDENCE: every 10th call shows the next of the 4 particles at a random place near the wheel (size 205,
//   alpha 21). Was func_ov002_0210b680.
void fineSmokeEmitterSpawn(FineSmokeEmitter* self) {
    self->spawnCounter++;
    if (self->spawnCounter < 10) {
        return;
    }
    s32 idx = self->nextParticle;
    FineSmokeParticle& item = self->unk_14[idx];
    Particle& particle = self->particles[idx];
    item.pos = Vec(self->random.nextInRange(fineSmokeSpawnMin.x, fineSmokeSpawnMax.x),
                   self->random.nextInRange(fineSmokeSpawnMin.y, fineSmokeSpawnMax.y),
                   self->random.nextInRange(fineSmokeSpawnMin.z, fineSmokeSpawnMax.z));
    item.pos.y -= 0x266;
    item.age = item.pos.x & 15;
    particle.x = item.pos.x;
    particle.y = item.pos.y;
    particle.z = item.pos.z;
    particle.size = 205;
    particle.visible = 1;
    particle.alpha = 21;
    self->liveMask |= 1 << self->nextParticle;
    self->nextParticle = (self->nextParticle + 1) % 4;
    self->spawnCounter = 0;
}

// EVIDENCE: a new VisualParticle with this emitter as its system and "particles/finesmoke" as its texture
//   (PlayerCar's fineSmokeVisuals). Was func_ov002_0210b58c.
VisualParticle* fineSmokeEmitterCreateVisual(FineSmokeEmitter* self) {
    VisualParticle* visual = new VisualParticle();
    visual->system = self;
    visualParticleSetTexture(visual, NameId<GraphicsNames>(fineSmokeName));
    Vec* s = (Vec*)&visual->scaleX;
    s->x = FX32_ONE;
    s->y = FX32_ONE;
    s->z = FX32_ONE;
    visual->visible = 1;
    return visual;
}

BOOL FineSmokeEmitter::isHidden() {
    return liveMask == 0;
}
