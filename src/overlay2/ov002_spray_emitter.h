// The spray emitter's C functions (src/overlay2/ov002_spray_emitter.cpp), visualParticleSetTexture among them. Light: the
// classes are only named here.
#ifndef OV002_SPRAY_EMITTER_H
#define OV002_SPRAY_EMITTER_H

#include <nitro/types.h>

struct SprayEmitter;
struct VisualParticle;
struct GraphicsNames;
template <class T>
struct NameId;

extern "C" {
void sprayEmitterReset(SprayEmitter* self);
void visualParticleSetTexture(VisualParticle* self, NameId<GraphicsNames> key);
}

#endif
