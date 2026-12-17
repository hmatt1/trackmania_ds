// Visual3d: the layer elements of type 1 (0x90 bytes, from the pool visual3dPool, which its file names
// "elVisual3d" and makes room for 0x136 of). src/unk_020559dc.cpp has its functions; the ITCM frame code draws it
// through context (a Visual3dContext it makes for unk_1C) and walks unk_14.
#ifndef UNK_020559DC_H
#define UNK_020559DC_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

extern "C" ObjectPool visual3dPool;

// EVIDENCE: the class's pool is named "elVisual3d" (visual3dPool, src/unk_020559dc.cpp); the prefix dropped as
//   for Visual2dSprite. Was elVisual3d.
// NOTE: the fields stay placeholders (F3): the vendor's sbc_tm.c reads this object through its own view
//   (TMVisual3d: unk_5C, unk_86_0, unk_86_6), whose names src/vendor keeps; renaming them here would split the two.
struct Visual3d : Visual {
    RefPtr<Visual> unk_14;  // the next one (the frame code draws the chain)
    RefPtr<Visual> unk_18;  // NOTE: Visual3dContext reads it as the lamp bytes (+4), the "matt" palette model (+0x1c), variant (+0x20) and palette VRAM (+0x24)
    NameId<GraphicsNames> unk_1C;  // its model's handle
    MtxFx43 unk_20;  // NOTE: drawShadowVolume copies it to NNS_G3dGlb's base rotation and translation (the model matrix)
    fx32 unk_50;  // NOTE: unk_50..unk_58: NNS_G3dGlb's base scale (drawShadowVolume)
    fx32 unk_54;
    fx32 unk_58;
    RefPtr<Visual> unk_5C;  // NOTE: its Visual3dAnimSet (visual3dGetAnimSet returns it to drawVisual3dContext)
    s32 unk_60;  // NOTE: the frame of the model's own animations when unk_86_0 (drawVisual3dContext)
    s32 unk_64;  // NOTE: unk_64..unk_6C: a colour for the materials' diffuse when unk_86_2 (drawVisual3dContext)
    s32 unk_68;
    s32 unk_6C;
    fx32 unk_70;
    fx32 unk_74;  // NOTE: unk_74..unk_7C: a colour for the materials' ambient when unk_86_3
    fx32 unk_78;
    fx32 unk_7C;
    fx32 unk_80;
    u8 unk_84 : 8;  // bit fields are allocated from bit 0 up
    u8 unk_85 : 8;  // NOTE: the materials' polygon alpha when unk_86_4
    u8 unk_86_0 : 1;
    u8 unk_86_1 : 1;  // NOTE: drawn as a shadow volume (drawShadowVolume)
    u8 unk_86_2 : 1;
    u8 unk_86_3 : 1;
    u8 unk_86_4 : 1;
    u8 unk_86_5 : 1;  // NOTE: the frame code passes !unk_86_5 of a chain's first element to drawVisual3dContext
    u8 unk_86_6 : 1;

    Visual3d();
    virtual ~Visual3d();

    static void operator delete(void* p, size_t size) { poolFree(&visual3dPool, p, size, size); }
};

#endif
