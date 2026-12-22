// Visual3d: the layer elements of type 1 (0x90 bytes, from the pool visual3dPool, which its file names
// "elVisual3d" and makes room for 0x136 of). src/graphics/visual3d.cpp has its functions; the ITCM frame code draws it
// through context (a Visual3dContext it makes for modelName) and walks next.
#ifndef UNK_020559DC_H
#define UNK_020559DC_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "ref_counted.h"
#include "name_table.h"
#include "visual.h"

extern "C" ObjectPool visual3dPool;

// EVIDENCE: the class's pool is named "elVisual3d" (visual3dPool, src/graphics/visual3d.cpp); the prefix dropped as
//   for Visual2dSprite. Was elVisual3d.
// The game's sbc_tm.c (src/vendor/nns_g3d/src) reads matrix, scaleX..Z (as one VecFx32 scale) and swapCulling
//   through its own view, TMVisual3d, with the same names.
//   Its partial views, replaced by it (V3): Was Unk_ov002_0212e598_94.
struct Visual3d : Visual {
    RefPtr<Visual> next;  // EVIDENCE: getNext returns it; drawFrame draws the chain from a type-1 element on, stopping when one is culled (src/graphics/graphics_manager.cpp). Was unk_14.
    // EVIDENCE: its VisualShader (lamp alphas +4, "matt" paint model +0x1c, palette variant +0x20, palette VRAM +0x24,
    //   loadModelSlot / drawVisual3dContext); PlayerCar and trackSceneSetStartModel give it one. Was unk_18.
    RefPtr<Visual> shader;
    NameId<GraphicsNames> modelName;  // EVIDENCE: the ModelTable id drawFrame makes the Visual3dContext for (and remakes it when it changes). Was unk_1C.
    MtxFx43 matrix;  // EVIDENCE: drawRenderObj / drawShadowVolume copy it to NNS_G3dGlb.prmBaseRot (+ prmBaseTrans): the model matrix. Was unk_20.
    fx32 scaleX;  // EVIDENCE: scaleX..Z: NNS_G3dGlb.prmBaseScale (drawRenderObj, drawShadowVolume); FX32_ONE by default. Was unk_50.
    fx32 scaleY;  // EVIDENCE: see scaleX. Was unk_54.
    fx32 scaleZ;  // EVIDENCE: see scaleX. Was unk_58.
    RefPtr<Visual> animSet;  // EVIDENCE: its Visual3dAnimSet (visual3dGetAnimSet returns it to drawVisual3dContext). Was unk_5C.
    s32 animFrame;  // EVIDENCE: the frame given to the model's own animation objects when useAnimFrame (else they step one a frame; drawVisual3dContext). Was unk_60.
    // EVIDENCE: ambientR..B: drawVisual3dContext puts GX_RGB(r/132, g/132, b/132) into the materials' diffAmb bits
    //   16..30 (GX_PACK_DIFFAMB_PARAM's ambient) when useAmbient. Was unk_64.
    s32 ambientR;
    s32 ambientG;  // EVIDENCE: see ambientR. Was unk_68.
    s32 ambientB;  // EVIDENCE: see ambientR. Was unk_6C.
    fx32 ambientAlpha;  // NOTE: FX32_ONE from the constructor; nothing in src reads it (an alpha after ambientR..B?). Was unk_70.
    // EVIDENCE: diffuseR..B: drawVisual3dContext puts GX_RGB(r/132, g/132, b/132) into the materials' diffAmb bits
    //   0..14 (GX_PACK_DIFFAMB_PARAM's diffuse) when useDiffuse. Was unk_74.
    fx32 diffuseR;
    fx32 diffuseG;  // EVIDENCE: see diffuseR. Was unk_78.
    fx32 diffuseB;  // EVIDENCE: see diffuseR. Was unk_7C.
    fx32 diffuseAlpha;  // NOTE: FX32_ONE from the constructor; nothing in src reads it (an alpha after diffuseR..B?). Was unk_80.
    u8 unk_84 : 8;  // bit fields are allocated from bit 0 up. NOTE: 0 from the constructor; nothing in src reads it
    u8 alpha : 8;  // EVIDENCE: put into the materials' polyAttr alpha (bits 16..20) when useAlpha (drawVisual3dContext); 0x1f by default. Was unk_85.
    u8 useAnimFrame : 1;  // EVIDENCE: the model's own animations are set to animFrame instead of stepping (drawVisual3dContext). Was unk_86_0.
    u8 shadowVolume : 1;  // EVIDENCE: drawn by drawShadowVolume (shadow polygons); PlayerCar's "shadow" model sets it. Was unk_86_1.
    u8 useAmbient : 1;  // EVIDENCE: gates ambientR..B (drawVisual3dContext). Was unk_86_2.
    u8 useDiffuse : 1;  // EVIDENCE: gates diffuseR..B (drawVisual3dContext). Was unk_86_3.
    u8 useAlpha : 1;  // EVIDENCE: gates alpha (drawVisual3dContext). Was unk_86_4.
    // EVIDENCE: drawFrame passes !cull of a chain's first element to drawVisual3dContext, and drawRenderObj tests the
    //   model's bounding sphere against the camera only when that is 0; 1 by default, 0 for car wheels, the shadow and
    //   the backdrops. Was unk_86_5.
    u8 cull : 1;
    u8 swapCulling : 1;  // EVIDENCE: drawRenderObj copies it to data_027e08a4, which makes sbc_tm.c's MAT swap the front/back cull bits. Was unk_86_6.

    Visual3d();
    virtual ~Visual3d();
    // EVIDENCE: returns next, the next element drawFrame draws (src/graphics/graphics_manager.cpp). Was func_0204d558,
    //   then Visual3dChainView::getNext (a view).
    RefPtr<Visual> getNext();

    static void operator delete(void* p, size_t size) { poolFree(&visual3dPool, p, size, size); }
};

#endif
