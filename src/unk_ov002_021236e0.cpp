// Overlay 2, 0x021236e0..0x021239c8 (.text): one translation unit, all ARM code.
//
// Particle simulation update (called from ParticleManager::particleManagerUpdate).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>

#include "unk_020065f0.h"

#include <nitro/code32.h>

extern "C" {
extern fx32 data_020f3638;
}

struct Unk_ov002_021236e0_Vec {
    fx32 x;
    fx32 y;
    fx32 z;

    Unk_ov002_021236e0_Vec() {}
    Unk_ov002_021236e0_Vec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}

    Unk_ov002_021236e0_Vec operator*(fx32 s) const {
        return Unk_ov002_021236e0_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }

    Unk_ov002_021236e0_Vec operator-(const Unk_ov002_021236e0_Vec& o) const {
        return Unk_ov002_021236e0_Vec(x - o.x, y - o.y, z - o.z);
    }

    Unk_ov002_021236e0_Vec& operator+=(const Unk_ov002_021236e0_Vec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Unk_ov002_021236e0_Vis {
    s16 x;
    s16 y;
    s16 z;
    u8 unk_06[10];
    s16 angle;
    u8 unk_12[2];
    u8 active;
    u8 unk_15[11];
    u8 alpha;
    u8 unk_21;
};

struct Unk_ov002_021236e0_Phys {
    Unk_ov002_021236e0_Vec pos;
    Unk_ov002_021236e0_Vec vel;
    Unk_ov002_021236e0_Vec acc;
    s16 angVel;
    u8 unk_26[2];
    u8 flags;
    u8 unk_29[3];
    s32 age;
};

struct Unk_ov002_021236e0_Sim : virtual Unk_020065f0 {
    Unk_ov002_021236e0_Vis* unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    Unk_ov002_021236e0_Phys* unk_14;
    u32 unk_18;
    u32 unk_1C;
    fx32 unk_20;
    fx32 unk_24;
    fx32 unk_28;
};

// EVIDENCE: one step of the particles' physics (gravity, velocity, position, spin) and their place relative
//   to the camera (its position divided by unk_20/24/28), shown within 7.5 of it; the ones that have fallen fade.
//   Was func_ov002_021236e0.
extern "C" void particleSimUpdate(Unk_ov002_021236e0_Sim* sim, const VecFx32* camPos) {
    fx32 cx = camPos->x;
    fx32 cy = camPos->y;
    fx32 cz = camPos->z;

    Unk_ov002_021236e0_Vec origin;
    origin.x = (sim->unk_20 != 0) ? FX_Div(cx, sim->unk_20) : 0;
    origin.y = (sim->unk_24 != 0) ? FX_Div(cy, sim->unk_24) : 0;
    origin.z = (sim->unk_28 != 0) ? FX_Div(cz, sim->unk_28) : 0;

    for (u32 i = 0; i < sim->unk_08; i++) {
        Unk_ov002_021236e0_Phys& phys = sim->unk_14[i];
        Unk_ov002_021236e0_Vis& vis = sim->unk_04[i];
        fx32 prevY = phys.pos.y;
        if (vis.active != 0 && (phys.flags & 1)) {
            phys.acc.y += -4095;
            phys.vel += phys.acc * data_020f3638;
            phys.pos += phys.vel * data_020f3638;
            if (prevY > phys.pos.y) {
                phys.flags |= 2;
            }
            vis.angle += phys.angVel;
        }
        phys.acc.x = 0;
        phys.acc.y = 0;
        phys.acc.z = 0;

        Unk_ov002_021236e0_Vec d = phys.pos - origin;
        vis.active = (vis.alpha > 1 && d.x <= 0x7800 && d.x >= -0x77ff && d.y <= 0x7800 && d.y >= -0x77ff &&
                      d.z <= 0x7800 && d.z >= -0x77ff);
        if (vis.active != 0) {
            vis.x = (s16)d.x;
            vis.y = (s16)d.y;
            vis.z = (s16)d.z;
            if ((phys.flags & 2) && vis.alpha >= 2) {
                if (phys.age % 4 == 0) {
                    vis.alpha--;
                }
            }
            phys.age++;
        }
    }
}
