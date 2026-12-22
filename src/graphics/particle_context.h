// ParticleContext: what the ITCM particle drawing (drawVisualParticles) makes for a VisualParticle (its context), from
// the pool particleContextPool, which its file names "dsParticleContext" and makes room for 0x1c of. It holds the element's
// model (modelHandle, the 9th table's handle for the element's key modelName) and, from it, the texture the particles
// are drawn with: the model's widest bound texture (texture), its format and its size as GX_TEXSIZE values and in fx32.
#ifndef UNK_020774F0_H
#define UNK_020774F0_H

#include "graphics_manager.h"
#include "visual_context.h"
#include "visual_particle.h"

extern "C" ObjectPool particleContextPool;

// EVIDENCE: the class's pool is named "dsParticleContext" (particleContextPool, src/graphics/particle_context.cpp); the prefix
//   dropped as for Visual2dSprite. Was dsParticleContext.
struct ParticleContext : VisualContext {
    typedef ResourceTable<ModelTable> Table;

    Model* model;  // EVIDENCE: the model, while its textures are bound (modelAcquireTextures). Was unk_04.
    Texture* texture;  // EVIDENCE: the texture particleContextBindTexture binds. Was unk_08.
    Table::Handle modelHandle;  // EVIDENCE: the model table's handle for modelName (the constructor). Was unk_0C.
    s32 texFormat;  // EVIDENCE: GXTexFmt (G3_TexImageParam). Was unk_10.
    s32 texSizeS;  // EVIDENCE: GXTexSizeS. Was unk_14.
    s32 texSizeT;  // EVIDENCE: GXTexSizeT. Was unk_18.
    NameId<GraphicsNames> modelName;  // EVIDENCE: the element's textureName it was made for (a new one is made when they differ). Was unk_1C.
    fx32 width;  // EVIDENCE: the texture's width in fx32, scales the particles' u. Was unk_20.
    fx32 height;  // EVIDENCE: its height, scales v. Was unk_24.
    u8 textureFound;  // EVIDENCE: set once particleContextFindTexture has looked. Was unk_28.

    ParticleContext(const NameId<GraphicsNames>& modelName_);
    virtual ~ParticleContext();

    static void* operator new(size_t size) { return poolAlloc(&particleContextPool, size, size); }
    static void operator delete(void* p, size_t size) { poolFree(&particleContextPool, p, size, size); }
};

extern "C" void particleContextFindTexture(ParticleContext* self);

#endif
