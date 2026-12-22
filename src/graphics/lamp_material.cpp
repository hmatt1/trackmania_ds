// 0x02088b78..0x02088bc4 (.text), 0x01ffea64..0x01ffeb1c (ITCM), 0x020d3ef8..0x020d3f40 (.init), 0x020db63c (.ctor),
// 0x020e0f80..0x020e0fa8 (.data), 0x020ff968..0x020ff9a0 (.bss), DTCM .bss 0x027e0b40..0x027e0ba4 (drawingShader,
// cameraInModelSpace, data_027e0b74): one translation unit, Thumb, its ITCM code ARM.
//
// LampMaterial, one of Visual3dContext's light objects (src/graphics/visual3d_context.cpp makes them with a kind 0..2 and a
// colour): vf2 sets a material's polygon ID (49 - kind) and alpha (the byte at kind + 4 of drawingShader) and both
// material colours to the colour, vf3 sends a shape's display list when that byte is not 0. And the pool
// "elVisualShader" (16 blocks), made by the static initializer; nothing here takes blocks from it (VisualShader does).
#include <nitro.h>

#include "visual.h"

// REVISIT: the name as a global array, not a string literal: the ROM has it before the vtable, as the size sort
// of the object's data puts a 15-byte item, where the string pool would come after it.
// EVIDENCE: "elVisualShader", the name visualShaderPool is made with. Was data_020e0f80.
char visualShaderPoolName[] = "elVisualShader";
// EVIDENCE: the pool "elVisualShader"; VisualShader's new and delete use it (overlay 2), the graphics manager
//   takes and gives back one 76-byte block at start. Was data_020ff974.
ObjectPool visualShaderPool(0x10, visualShaderPoolName);

// The parts of NitroSystem's G3D types these functions use.
// EVIDENCE: a view of NitroSystem's NNSG3dMatAnmResult (flag, prmMatColor0/1, prmPolygonAttr). Was Unk_02088ba8_MatAnmResult.
struct MatAnmResultView {
    u32 flag;
    u32 prmMatColor0;
    u32 prmMatColor1;
    u32 prmPolygonAttr;
};
struct NNSG3dRS_ {
    u8 unk_00[0xb0];
    MatAnmResultView* pMatAnmResult;
};
// EVIDENCE: a view of NitroSystem's NNSG3dResShpData (ofsDL, sizeDL). Was Unk_02088ba8_Shp.
struct ResShpView {
    u8 unk_00[8];
    u32 ofsDL;
    u32 sizeDL;
};

// What drawingShader points to (src/graphics/visual3d_context.cpp sets it while a model is drawn): a byte per light kind at +4.
// EVIDENCE: a partial view of overlay 2's VisualShader (src/overlay2/ov002_track_scene_manager_data.cpp): the Visual3d's shader the 3D
//   context sets while it draws the model (drawVisual3dContext, src/graphics/visual3d_context.cpp). Was Unk_027e0b40.
struct VisualShader {
    u8 unk_00[4];
    s8 lampAlpha[3];  // See src/overlay2/ov002_track_scene_manager_data.cpp (VisualShader lampAlpha0..2). Was unk_04.
};

extern "C" {
void NNS_G3dGeSendDL(const void* pDL, u32 size);
}

// The 3D context's draw state in DTCM (src/graphics/visual3d_context.cpp's ITCM draw code sets all three): the model source being
// drawn (its bytes at +4 are read here) and two MtxFx43 it builds.
// REVISIT: owner picked, not shown: the link order allows any object from src/core/build_name.cpp to
// src/collision/challenge_finish_box_part.cpp (or an overlay object linked there; not src/graphics/visual3d_context.cpp, whose DTCM words are at
// 0x027e0890); this is the only one of them that refers to any of the three, and sizes 4, 0x30, 0x30 fit one
// object's size-sorted .bss (they could as well be split). Each choice links to the same bytes, so only the
// original's source or map would decide.
#include <nitro/dtcm_begin.h>
extern "C" {
// EVIDENCE: drawVisual3dContext (src/graphics/visual3d_context.cpp) sets it to the drawn Visual3d's shader before the model is
//   drawn (as drawingContext); LampMaterial reads its lamp alphas. Was data_027e0b40.
VisualShader* drawingShader;
// EVIDENCE: drawVisual3dContext: the current camera's matrix times the inverse of the Visual3d's matrix. Was
//   data_027e0b44.
MtxFx43 cameraInModelSpace;
// NOTE: drawVisual3dContext (when the context's unk_75 is set) makes it a look-at from -(1, 1, 1)/sqrt(3) towards the
//   origin (up +Y) times the inverse of the Visual3d's matrix; what reads it is not shown, so the placeholder is kept.
MtxFx43 data_027e0b74;
}
#include <nitro/dtcm_end.h>

// The lights' base (vtable 0x020e02e8, src/graphics/visual3d_context.cpp).
// EVIDENCE: see src/graphics/visual3d_context.cpp (Visual3dContext's per-material handler). Was Unk_020e02e8.
struct MaterialHandler {
    virtual ~MaterialHandler() {}
    virtual void applyMaterial(NNSG3dRS_* rs) = 0;
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs) = 0;
};

// EVIDENCE: see src/graphics/visual3d_context.cpp (made for the lamp materials). Was Unk_02088ba8.
struct LampMaterial : MaterialHandler {
    int lampKind;  // EVIDENCE: the constructor's kind (0..2): the lamp byte applyMaterial and drawShape read, the polygon ID 49 - kind. Was unk_04.
    u32 matColor;  // EVIDENCE: the constructor's colour in both halves: prmMatColor0/1 (applyMaterial). Was unk_08.
    LampMaterial(int kind, u16 color);
    virtual ~LampMaterial();
    virtual void applyMaterial(NNSG3dRS_* rs);
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs);
};

LampMaterial::LampMaterial(int kind, u16 color) : lampKind(kind), matColor(color | (color << 16)) {}

LampMaterial::~LampMaterial() {}

#include <nitro/itcm_begin.h>
#include <nitro/code32.h>

void LampMaterial::applyMaterial(NNSG3dRS_* rs) {
    MatAnmResultView* matResult = rs->pMatAnmResult;
    s8 alpha = drawingShader->lampAlpha[lampKind];
    matResult->prmPolygonAttr &= 0xc0e0ffff;
    matResult->prmPolygonAttr |= ((49 - lampKind) << 24) & 0x3f000000;
    matResult->prmPolygonAttr |= (alpha << 16) & 0x1f0000;
    matResult->prmMatColor0 = matColor;
    matResult->prmMatColor1 = matColor;
}

void LampMaterial::drawShape(u32 idx, const void* shp, NNSG3dRS_* rs) {
    if (drawingShader->lampAlpha[lampKind] != 0) {
        const ResShpView* shape = (const ResShpView*)shp;
        NNS_G3dGeSendDL((const u8*)shape + shape->ofsDL, shape->sizeDL);
    }
}

#include <nitro/codereset.h>
#include <nitro/itcm_end.h>
