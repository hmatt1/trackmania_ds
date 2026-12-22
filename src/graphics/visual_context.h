// X (vtable 0x020dd5b8): only a virtual destructor. What the layer elements' context points to (src/graphics/visual.h).
// REVISIT: src/graphics/graphics_manager.cpp includes this after its first classes, where it defined the class: included with the
// other headers, the vtable moves in that object's .data. Find which order of declarations the original had.
#ifndef UNK_020DD5B8_H
#define UNK_020DD5B8_H

// EVIDENCE: the base of what the graphics manager makes to draw a layer element (Visual::context): Visual3dContext,
//   ParticleContext, Visual2dTileMapContext(Affine), Visual2dSpriteContextFast derive from it; ~Visual and
//   deleteContexts delete through its virtual destructor. Was Unk_020dd5b8.
struct VisualContext {
    virtual ~VisualContext() {}
};

#endif
