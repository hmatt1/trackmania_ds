// 0x0208a1b4..0x0208a21c (.text), 0x01ffeb1c..0x01ffeb58 (ITCM), 0x020e1044..0x020e105c (.data): one translation
// unit, ARM.
//
// PaletteMaterial, Visual3dContext's light object for a "matt" material (src/graphics/visual3d_context.cpp makes it with a
// value): vf2 sets the material's palette parameter to half the value, vf3 sends a shape's display list and
// sets bit 6 of the render state's flag.
#include <nitro.h>

#include <nitro/code32.h>

// The parts of NitroSystem's G3D types these functions use.
// EVIDENCE: a view of NitroSystem's NNSG3dMatAnmResult (flag .. prmTexPltt). Was Unk_0208a1fc_MatAnmResult.
struct MatAnmResultView {
    u32 flag;
    u32 prmMatColor0;
    u32 prmMatColor1;
    u32 prmPolygonAttr;
    u32 prmTexImage;
    u32 prmTexPltt;
};
struct NNSG3dRS_ {
    u8 unk_00[8];
    u32 flag;
    u8 unk_0C[0xa4];
    MatAnmResultView* pMatAnmResult;
};
// EVIDENCE: a view of NitroSystem's NNSG3dResShpData (ofsDL, sizeDL). Was Unk_0208a1fc_Shp.
struct ResShpView {
    u8 unk_00[8];
    u32 ofsDL;
    u32 sizeDL;
};

extern "C" void NNS_G3dGeSendDL(const void* pDL, u32 size);

// The lights' base (vtable 0x020e02e8, src/graphics/visual3d_context.cpp).
// EVIDENCE: see src/graphics/visual3d_context.cpp (Visual3dContext's per-material handler). Was Unk_020e02e8.
struct MaterialHandler {
    virtual ~MaterialHandler() {}
    virtual void applyMaterial(NNSG3dRS_* rs) = 0;
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs) = 0;
};

// EVIDENCE: see src/graphics/visual3d_context.cpp (made for the "matt" material). Was Unk_0208a1fc.
struct PaletteMaterial : MaterialHandler {
    u32 paletteVram;  // EVIDENCE: the constructor's VRAM palette address (Visual3dContext::paletteVram); applyMaterial sets prmTexPltt to it >> 1. Was unk_04.
    PaletteMaterial(u32 paletteVram_);
    virtual ~PaletteMaterial();
    virtual void applyMaterial(NNSG3dRS_* rs);
    virtual void drawShape(u32 idx, const void* shp, NNSG3dRS_* rs);
};

PaletteMaterial::PaletteMaterial(u32 paletteVram_) : paletteVram(paletteVram_) {}

PaletteMaterial::~PaletteMaterial() {}

#include <nitro/itcm_begin.h>

void PaletteMaterial::applyMaterial(NNSG3dRS_* rs) { rs->pMatAnmResult->prmTexPltt = paletteVram >> 1; }

void PaletteMaterial::drawShape(u32 idx, const void* shp, NNSG3dRS_* rs) {
    const ResShpView* shape = (const ResShpView*)shp;
    NNS_G3dGeSendDL((const u8*)shape + shape->ofsDL, shape->sizeDL);
    rs->flag |= 0x40;
}

#include <nitro/itcm_end.h>
