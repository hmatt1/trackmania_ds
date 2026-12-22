// The fine smoke emitter's C functions other units call (src/overlay2/ov002_fine_smoke_emitter.cpp). Light: the classes
// are only named here.
#ifndef OV002_FINE_SMOKE_EMITTER_H
#define OV002_FINE_SMOKE_EMITTER_H

#include <nitro/types.h>

struct FineSmokeEmitter;
struct VisualParticle;
struct FxVec3;

extern "C" {
void fineSmokeEmitterUpdate(FineSmokeEmitter* self, FxVec3 vel, BOOL on);
void fineSmokeEmitterReset(FineSmokeEmitter* self);
VisualParticle* fineSmokeEmitterCreateVisual(FineSmokeEmitter* self);
}

#endif
