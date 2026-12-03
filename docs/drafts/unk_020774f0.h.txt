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

// A particle (0x22 bytes) of the particle system an elVisualParticle points to.
struct Unk_02077374_P {
    s16 x, y, z;
    s16 u0, v0, u1, v1;  // texture coordinates, in texels / 0x1000 of the texture
    s16 size;
    s16 angle;  // fx32 radians
    GXRgb color;
    u8 visible;
    u8 trail;  // drawn from (px, py, pz) to the position
    s16 px, py, pz;
    u8 stretched;
    s16 stretch;
    u8 alpha;
    u8 polyid;
};

// The particle system (elVisualParticle::unk_18, a counted object).
struct Unk_02077374_Sys : virtual Unk_020065f0 {
    Unk_02077374_P* unk_04;
    u32 unk_08;
    virtual void vf0(u32 frame) = 0;
    virtual BOOL vf1() = 0;
    virtual BOOL vf2() = 0;
    virtual void vf3(VecFx32* right, VecFx32* up) = 0;
    virtual BOOL vf4() = 0;
};

// elVisualParticle's unk_18 (another object's copy, 0x02077374).
extern "C" Unk_0203fb84_T<Unk_02077374_Sys> func_02077374(elVisualParticle* e);

#endif
