// Overlay 2, 0x021236e0..0x021239c8 (.text): one translation unit, all ARM code.
//
// Particle simulation update (called from ParticleManager::particleManagerUpdate).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>

#include "unk_020065f0.h"

#include <nitro/code32.h>

extern "C" {
extern fx32 frameTime;
}

// EVIDENCE: the vector type of the particle simulation update. Was Unk_ov002_021236e0_Vec.
struct ParticleVec {
    fx32 x;
    fx32 y;
    fx32 z;

    ParticleVec() {}
    ParticleVec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}

    ParticleVec operator*(fx32 s) const {
        return ParticleVec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }

    ParticleVec operator-(const ParticleVec& o) const {
        return ParticleVec(x - o.x, y - o.y, z - o.z);
    }

    ParticleVec& operator+=(const ParticleVec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

// EVIDENCE: a view of Particle (src/unk_02077390.h; polyid at 0x21). Was Unk_ov002_021236e0_Vis.
struct ParticleView {
    s16 x;
    s16 y;
    s16 z;
    u8 unk_06[10];
    s16 angle;
    u8 unk_12[2];
    u8 active;
    u8 unk_15[11];
    u8 alpha;
    u8 polyid;  // See src/unk_02077390.h (Particle). Was unk_21.
};

// EVIDENCE: one particle's physics (pos, vel, acc, angVel, age), physics[i] with particles[i]. Was Unk_ov002_021236e0_Phys.
struct ParticlePhysics {
    ParticleVec pos;
    ParticleVec vel;
    ParticleVec acc;
    s16 angVel;
    u8 unk_26[2];
    u8 flags;
    u8 unk_29[3];
    s32 age;
};

// EVIDENCE: a view of a ParticleSystem (particles, their count, physics). Was Unk_ov002_021236e0_Sim.
struct ParticleSystemView : virtual RefCounted {
    ParticleView* particles;  // EVIDENCE: ParticleSystem::particles' data (src/unk_02077390.h; Vis is its Particle): the loop places and fades them. Was unk_04.
    u32 particleCount;  // EVIDENCE: that vector's size, the loop's count. Was unk_08.
    u32 unk_0C;
    u32 unk_10;
    ParticlePhysics* physics;  // EVIDENCE: a second vector's data, one per particle (physics[i] with particles[i]): position, velocity, acceleration, spin, age. Was unk_14.
    u32 unk_18;
    u32 unk_1C;
    fx32 cameraDivX;  // EVIDENCE: particleSimUpdate divides the camera's x by it (0: 0) for the origin the particles are placed from. Was unk_20.
    fx32 cameraDivY;  // EVIDENCE: as cameraDivX for y. Was unk_24.
    fx32 cameraDivZ;  // EVIDENCE: as cameraDivX for z. Was unk_28.
};

// EVIDENCE: one step of the particles' physics (gravity, velocity, position, spin) and their place relative
//   to the camera (its position divided by cameraDivX/Y/Z), shown within 7.5 of it; the ones that have fallen fade.
//   Was func_ov002_021236e0.
extern "C" void particleSimUpdate(ParticleSystemView* sim, const VecFx32* camPos) {
    fx32 cx = camPos->x;
    fx32 cy = camPos->y;
    fx32 cz = camPos->z;

    ParticleVec origin;
    origin.x = (sim->cameraDivX != 0) ? FX_Div(cx, sim->cameraDivX) : 0;
    origin.y = (sim->cameraDivY != 0) ? FX_Div(cy, sim->cameraDivY) : 0;
    origin.z = (sim->cameraDivZ != 0) ? FX_Div(cz, sim->cameraDivZ) : 0;

    for (u32 i = 0; i < sim->particleCount; i++) {
        ParticlePhysics& phys = sim->physics[i];
        ParticleView& vis = sim->particles[i];
        fx32 prevY = phys.pos.y;
        if (vis.active != 0 && (phys.flags & 1)) {
            phys.acc.y += -4095;
            phys.vel += phys.acc * frameTime;
            phys.pos += phys.vel * frameTime;
            if (prevY > phys.pos.y) {
                phys.flags |= 2;
            }
            vis.angle += phys.angVel;
        }
        phys.acc.x = 0;
        phys.acc.y = 0;
        phys.acc.z = 0;

        ParticleVec rel = phys.pos - origin;
        vis.active = (vis.alpha > 1 && rel.x <= 0x7800 && rel.x >= -0x77ff && rel.y <= 0x7800 && rel.y >= -0x77ff &&
                      rel.z <= 0x7800 && rel.z >= -0x77ff);
        if (vis.active != 0) {
            vis.x = (s16)rel.x;
            vis.y = (s16)rel.y;
            vis.z = (s16)rel.z;
            if ((phys.flags & 2) && vis.alpha >= 2) {
                if (phys.age % 4 == 0) {
                    vis.alpha--;
                }
            }
            phys.age++;
        }
    }
}
