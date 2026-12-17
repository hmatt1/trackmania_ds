// Visual3d: the layer elements of type 1 (0x90 bytes, from the pool visual3dPool, which its file names
// "elVisual3d" and makes room for 0x136 of). src/unk_020559dc.cpp has its functions; the ITCM frame code draws it
// through unk_0C (a Visual3dContext it makes for unk_1C) and walks unk_14.
#ifndef UNK_020559DC_H
#define UNK_020559DC_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 visual3dPool;

// EVIDENCE: the class's pool is named "elVisual3d" (visual3dPool, src/unk_020559dc.cpp); the prefix dropped as
//   for Visual2dSprite. Was elVisual3d.
struct Visual3d : Unk_020578d4 {
    Unk_0203fb84_T<Unk_020578d4> unk_14;  // the next one (the frame code draws the chain)
    Unk_0203fb84_T<Unk_020578d4> unk_18;
    NameId<GraphicsNames> unk_1C;  // its model's handle
    MtxFx43 unk_20;
    fx32 unk_50;
    fx32 unk_54;
    fx32 unk_58;
    Unk_0203fb84_T<Unk_020578d4> unk_5C;
    s32 unk_60;
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    fx32 unk_70;
    fx32 unk_74;
    fx32 unk_78;
    fx32 unk_7C;
    fx32 unk_80;
    u8 unk_84 : 8;  // bit fields are allocated from bit 0 up
    u8 unk_85 : 8;
    u8 unk_86_0 : 1;
    u8 unk_86_1 : 1;
    u8 unk_86_2 : 1;
    u8 unk_86_3 : 1;
    u8 unk_86_4 : 1;
    u8 unk_86_5 : 1;
    u8 unk_86_6 : 1;

    Visual3d();
    virtual ~Visual3d();

    static void operator delete(void* p, size_t size) { func_0207a6e4(&visual3dPool, p, size, size); }
};

#endif
