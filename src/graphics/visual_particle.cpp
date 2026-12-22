// 0x02077364..0x020774f0 (.text), 0x020d3c68..0x020d3cb0 (.init), 0x020db620 (.ctor), 0x020e065c..0x020e06d0
// (.data), 0x020fc0e0..0x020fc118 (.bss): one translation unit, Thumb.
//
// VisualParticle (src/graphics/visual_particle.h), the layer elements of type 4: its constructor and destructors, and its pool
// particlePool (made by the static initializer, the pool's destructor registered for the end; the pool's
// destructor copy the link keeps is src/graphics/visual3d.cpp's). The object's functions come in the reverse of their
// order here, then the virtual base thunks.
// Its first function in the ROM is visualParticleGetSystem (0x02077374), which returns a copy of system and which ITCM's
// drawVisualParticles calls. Before it (0x02077364..0x02077374) are the link's copies of ParticleSystem's four inline
// virtual functions (draw, setupOwnMatrix, hasCustomDraw, isHidden), which the particle systems' vtables point to:
// see draw_standin.
#include <nitro.h>

#include "visual_particle.h"

// EVIDENCE: the pool of VisualParticle, named "elVisualParticle" here. Was data_020fc0ec.
ObjectPool particlePool(0x40, "elVisualParticle");

VisualParticle::VisualParticle()
    : posX(0), posY(0), posZ(0), scaleX(FX32_ONE), scaleY(FX32_ONE), scaleZ(FX32_ONE), drawImmediately(0) {
    visualType = 4;
    drawOrder = 0xb4;
}

VisualParticle::~VisualParticle() {}

RefPtr<ParticleSystem> visualParticleGetSystem(VisualParticle* self) {
    return self->system;
}

// REVISIT: a stand-in for a function the link dropped. mwcc emits a copy of an inline virtual function for a
// virtual call through a pointer to the class that defines it, right after the calling function, and the copies of
// several in the reverse of the order of their first use; the ROM's (Thumb, draw, setupOwnMatrix, hasCustomDraw, isHidden, with no vtable or
// destructor of the class next to them) are those of a function defined last here that calls isHidden, hasCustomDraw, setupOwnMatrix and draw
// in that order, the order in which drawVisualParticles (src/graphics/particle_context.cpp, the ITCM drawing) first calls them.
// Nothing refers to it, so the link drops it and keeps the copies (the first in link order). What the function was
// (an earlier drawing or update of the element, or something else in this file) is not known; that it was in this
// object and not in one of its own before it is only the simpler reading.
// Was func_02077364_standin: ParticleSystem::draw stand-in — calls isHidden/hasCustomDraw/setupOwnMatrix/draw.
void draw_standin(VisualParticle* e) {
    ParticleSystem* s = e->system.ptr;
    if (!s->isHidden() && s->hasCustomDraw()) {
        if (!s->setupOwnMatrix()) {
            s->draw(0, 0);
        }
    }
}
