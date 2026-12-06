// dsParticleContext: what the ITCM particle drawing (func_01ffb7c0) makes for an elVisualParticle (its unk_0C), from
// the pool data_020fc124, which its file names "dsParticleContext" and makes room for 0x1c of. It holds the element's
// model (unk_0C, the 9th table's handle for the element's key unk_1C) and, from it, the texture the particles are
// drawn with: the model's widest bound texture (unk_08), its format and its size as GX_TEXSIZE values and in fx32.
#ifndef UNK_020774F0_H
#define UNK_020774F0_H

#include "unk_02046e5c.h"
#include "unk_020dd5b8.h"
#include "unk_02077390.h"

extern "C" Unk_020fbef4 data_020fc124;

struct dsParticleContext : Unk_020dd5b8 {
    typedef Unk_0204c114_T<Unk_020f56d4> Table;

    Unk_02054d08* unk_04;  // the model, while its textures are bound (func_020548b4)
    dsTexture* unk_08;  // the texture
    Table::Handle unk_0C;
    s32 unk_10;  // GXTexFmt
    s32 unk_14;  // GXTexSizeS
    s32 unk_18;  // GXTexSizeT
    Unk_020069b8_T<Unk_020f35f0> unk_1C;
    fx32 unk_20;  // width
    fx32 unk_24;  // height
    u8 unk_28;    // set once func_020775f8 has looked

    dsParticleContext(const Unk_020069b8_T<Unk_020f35f0>& k);
    virtual ~dsParticleContext();

    static void* operator new(size_t size) { return func_0207a784(&data_020fc124, size, size); }
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc124, p, size, size); }
};

extern "C" void func_020775f8(dsParticleContext* c);

#endif
