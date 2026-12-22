// The particle manager's global and C function (src/overlay2/ov002_particle_manager.cpp). Light: the class is only named
// here.
#ifndef OV002_PARTICLE_MANAGER_H
#define OV002_PARTICLE_MANAGER_H

struct ParticleManager;

extern "C" {
extern ParticleManager* particleManager;

void particleManagerUpdate(ParticleManager* self);
}

#endif
