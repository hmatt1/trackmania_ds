// Overlay 2, 0x021231bc..0x021236e0 (.text), 0x0212dc8c..0x0212dcb8 (.data), 0x0212e670..0x0212e674 (.bss):
// one translation unit, all Thumb code.
//
// ParticleManager (its singleton particleManager).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "ref_counted.h"
#include "application.h"
#include "visual.h"
#include "visual_particle.h"

// ParticleSystem (src/graphics/visual_particle.h) in place of a view; ParticleSystem was Unk_ov002_021236e0_Sim (a view) here.

// EVIDENCE: ParticleEntry::visual: the layer element drawing a particle system, moved to the camera. Was Unk_ov002_021231bc_Visual.
struct ParticleVisual : Visual {
    u8 unk_14[8];
    VecFx32 camPos;  // EVIDENCE: camera position the particle is drawn at (set from camPos in the draw loop). Was unk_1C.
};

// EVIDENCE: ParticleManager's list element: a simulation and the layer element drawing it (particleManagerUpdate
//   steps the one and moves the other; the destructor removes the element from the layer). Was
//   Unk_ov002_0212e670_Elem.
struct ParticleEntry {
    RefPtr<ParticleSystem> sim;  // EVIDENCE: passed to particleSimUpdate each frame. Was unk_00.
    RefPtr<ParticleVisual> visual;  // EVIDENCE: the layer element, moved to the camera; removeVisual'd at the end. Was unk_04.
};

// EVIDENCE: the race's (src/core/in_game_mode.cpp news and deletes particleManager with the other race singletons) list
//   of pairs of a particle simulation (a ParticleSystem-shaped object: particles at 4, their physics at 0x14) and
//   the layer element drawing it; particleManagerUpdate runs each one every frame. NOTE: nothing in the linked code
//   adds a pair (0x02123238.., not decompiled, may). Was Unk_ov002_0212e670.
//   Workbench sessions 20261123-000950, 20261210-141258/141300: made by InGameMode::enter (f2533, f5039);
//   particleManagerUpdate ran from updateRace every race frame (3444) and never called a simulation's update: the
//   list stayed empty in the recordings.
struct ParticleManager {
    std::vector<ParticleEntry> entries;  // EVIDENCE: the pairs (reserve(2)); each frame particleManagerUpdate walks them. Was unk_04.

    ParticleManager();
    virtual ~ParticleManager();
};

// EVIDENCE: the ParticleManager, created by the race's load (src/core/in_game_mode.cpp). Was data_ov002_0212e670.
ParticleManager* particleManager;

extern "C" void particleSimUpdate(ParticleSystem* sim, const VecFx32* camPos);

ParticleManager::ParticleManager() {
    entries.reserve(2);
}

ParticleManager::~ParticleManager() {
    RefPtr<Layer> layer = application->getLayer(0);
    for (std::vector<ParticleEntry>::iterator it = entries.begin(); it != entries.end(); ++it) {
        ParticleEntry& entry = *it;
        layer->removeVisual(entry.visual);
        entry.sim = 0;
        entry.visual = 0;
    }
    entries.clear();
}

// EVIDENCE: the frame code (src/race/update_race.cpp) calls it on particleManager: each simulation gets
//   particleSimUpdate with the camera's position and its element is moved there. Was func_ov002_021231bc.
extern "C" void particleManagerUpdate(ParticleManager* self) {
    const VecFx32* camPos = (const VecFx32*)&application->getLayer(0)->camera->matrix.m[3];
    for (std::vector<ParticleEntry>::iterator it = self->entries.begin(); it != self->entries.end(); ++it) {
        if (it->sim.ptr != 0) {
            particleSimUpdate(it->sim.ptr, camPos);
            it->visual->camPos = *camPos;
        }
    }
}
