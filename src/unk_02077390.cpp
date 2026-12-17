// 0x02077364..0x020774f0 (.text), 0x020d3c68..0x020d3cb0 (.init), 0x020db620 (.ctor), 0x020e065c..0x020e06d0
// (.data), 0x020fc0e0..0x020fc118 (.bss): one translation unit, Thumb.
//
// elVisualParticle (src/unk_02077390.h), the layer elements of type 4: its constructor and destructors, and its pool
// particlePool (made by the static initializer, the pool's destructor registered for the end; the pool's
// destructor copy the link keeps is src/unk_020559dc.cpp's). The object's functions come in the reverse of their
// order here, then the virtual base thunks.
// Its first function in the ROM is visualParticleGetSystem (0x02077374), which returns a copy of system and which ITCM's
// drawVisualParticles calls. Before it (0x02077364..0x02077374) are the link's copies of ParticleSystem's four inline
// virtual functions (draw, setupOwnMatrix, hasCustomDraw, isHidden), which the particle systems' vtables point to:
// see func_02077364_standin.
#include <nitro.h>

#include "unk_02077390.h"

// EVIDENCE: the pool of elVisualParticle, named "elVisualParticle" here. Was data_020fc0ec.
Unk_020fbef4 particlePool(0x40, "elVisualParticle");

elVisualParticle::elVisualParticle()
    : posX(0), posY(0), posZ(0), scaleX(FX32_ONE), scaleY(FX32_ONE), scaleZ(FX32_ONE), drawImmediately(0) {
    unk_04 = 4;
    unk_08 = 0xb4;
}

elVisualParticle::~elVisualParticle() {}

Unk_0203fb84_T<ParticleSystem> visualParticleGetSystem(elVisualParticle* e) {
    return e->system;
}

// REVISIT: a stand-in for a function the link dropped. mwcc emits a copy of an inline virtual function for a
// virtual call through a pointer to the class that defines it, right after the calling function, and the copies of
// several in the reverse of the order of their first use; the ROM's (Thumb, draw, setupOwnMatrix, hasCustomDraw, isHidden, with no vtable or
// destructor of the class next to them) are those of a function defined last here that calls isHidden, hasCustomDraw, setupOwnMatrix and draw
// in that order, the order in which drawVisualParticles (src/unk_020774f0.cpp, the ITCM drawing) first calls them.
// Nothing refers to it, so the link drops it and keeps the copies (the first in link order). What the function was
// (an earlier drawing or update of the element, or something else in this file) is not known; that it was in this
// object and not in one of its own before it is only the simpler reading.
void func_02077364_standin(elVisualParticle* e) {
    ParticleSystem* s = e->system.ptr;
    if (!s->isHidden() && s->hasCustomDraw()) {
        if (!s->setupOwnMatrix()) {
            s->draw(0, 0);
        }
    }
}
