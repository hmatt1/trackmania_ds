// Overlay 2, 0x021231bc..0x021236e0 (.text), 0x0212dc8c..0x0212dcb8 (.data), 0x0212e670..0x0212e674 (.bss):
// one translation unit, all Thumb code.
//
// ParticleManager (its singleton particleManager).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_020065f0.h"
#include "unk_0203df5c.h"
#include "unk_020578d4.h"

struct Unk_ov002_021236e0_Sim : virtual Unk_020065f0 {
    u8 unk_04[0x28];
};

struct Unk_ov002_021231bc_Visual : Unk_020578d4 {
    u8 unk_14[8];
    VecFx32 unk_1C;
};

struct Unk_ov002_0212e670_Elem {
    Unk_0203fb84_T<Unk_ov002_021236e0_Sim> unk_00;
    Unk_0203fb84_T<Unk_ov002_021231bc_Visual> unk_04;
};

// EVIDENCE: the race's (src/unk_02091efc.cpp news and deletes particleManager with the other race singletons) list
//   of pairs of a particle simulation (a ParticleSystem-shaped object: particles at 4, their physics at 0x14) and
//   the layer element drawing it; particleManagerUpdate runs each one every frame. NOTE: nothing in the linked code
//   adds a pair (0x02123238.., not decompiled, may). Was Unk_ov002_0212e670.
struct ParticleManager {
    std::vector<Unk_ov002_0212e670_Elem> unk_04;

    ParticleManager();
    virtual ~ParticleManager();
};

// EVIDENCE: the ParticleManager, created by the race's load (src/unk_02091efc.cpp). Was data_ov002_0212e670.
ParticleManager* particleManager;

extern "C" void particleSimUpdate(Unk_ov002_021236e0_Sim* sim, const VecFx32* camPos);

ParticleManager::ParticleManager() {
    unk_04.reserve(2);
}

ParticleManager::~ParticleManager() {
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    for (std::vector<Unk_ov002_0212e670_Elem>::iterator it = unk_04.begin(); it != unk_04.end(); ++it) {
        Unk_ov002_0212e670_Elem& e = *it;
        layer->func_02057a10(e.unk_04);
        e.unk_00 = 0;
        e.unk_04 = 0;
    }
    unk_04.clear();
}

// EVIDENCE: the frame code (src/unk_01fffa74.cpp) calls it on particleManager: each simulation gets
//   particleSimUpdate with the camera's position and its element is moved there. Was func_ov002_021231bc.
extern "C" void particleManagerUpdate(ParticleManager* self) {
    const VecFx32* camPos = (const VecFx32*)&data_020f35e0->func_0203dc64(0)->camera->matrix.m[3];
    for (std::vector<Unk_ov002_0212e670_Elem>::iterator it = self->unk_04.begin(); it != self->unk_04.end(); ++it) {
        if (it->unk_00.ptr != 0) {
            particleSimUpdate(it->unk_00.ptr, camPos);
            it->unk_04->unk_1C = *camPos;
        }
    }
}
