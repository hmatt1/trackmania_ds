// The tables' objects of PvsTable (tag GraphicsNames): PvsData, loaded by its loader (0x020598f8) from
// "graphics/<name>.pvs", an XML file of sets of model names, each with a volume (a matrix, six planes made from it)
// and the models visible and streamed from inside it. src/unk_02058474.cpp has the functions.
// Included by src/unk_02046e5c.h, after src/unk_02054d08.h.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#ifndef UNK_020598F8_H
#define UNK_020598F8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/mi/memory.h>
#include <string>
#include <vector>

struct XmlAttribute;

#include "unk_0206fe2c.h"

// A point (buildPlanes makes the volume's corners with these operators).
// EVIDENCE: the VecFx32 buildPlanes adds and subtracts for the view volume's corners. Was Unk_020598f8_Vec.
// REVISIT: guessed: a vector class whose constructor takes the components (evaluated z, y, x) and operators that
// build one give buildPlanes's order of operations; the original's vector type is not known.
struct PvsVector : VecFx32 {
    PvsVector() {}
    PvsVector(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

inline PvsVector operator+(const VecFx32& a, const VecFx32& b) {
    return PvsVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline PvsVector operator-(const VecFx32& a, const VecFx32& b) {
    return PvsVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

// A matrix copied with MI_CpuCopyFast (load makes it the identity).
// EVIDENCE: the view volume's matrix (rows Lateral, Up, Dir, Translate from <viewVolume>). Was Unk_020598f8_Mtx.
struct PvsMatrix {
    MtxFx43 mtx;  // Was unk_00.

    PvsMatrix() {}
    PvsMatrix(const PvsMatrix& other) { MI_CpuCopyFast(&other.mtx, &mtx, sizeof(MtxFx43)); }
};

// A set (0xa8 bytes): the models visible from inside it and those streamed, its volume's planes and its matrix
// (rows: Lateral, Up, Dir, Translate).
// EVIDENCE: what load makes of each <viewVolume> element (Translate/Up/Dir/Lateral, VisibleSet, Streaming).
//   Was Unk_020598f8_Set.
struct PvsViewVolume {
    std::vector<bool> visible;   // EVIDENCE: a bit per model, set for each <VisibleSet name=..>. Was unk_00.
    std::vector<bool> streamed;  // EVIDENCE: a bit per model, set for each <Streaming name=..>. Was unk_0C.
    PvsPlane planes[6];          // EVIDENCE: buildPlanes' six faces; updateVisibility tests the camera against them. Was unk_18.
    PvsMatrix matrix;            // Was unk_78.

    // REVISIT: declared only so that load inlines it (the implicit one is made after load and stays a call).
    ~PvsViewVolume() {}
};

// EVIDENCE: load reads "graphics/<name>.pvs" (XML root <pvs>: sets of model names, view volumes, VisibleSet,
//   Streaming); PvsTable's object. Was Unk_020598f8.
struct PvsData : FileResource<GraphicsNames> {
    std::vector<PvsViewVolume> viewVolumes;          // EVIDENCE: one per <viewVolume>. Was unk_14.
    std::vector<NameId<GraphicsNames> > modelNames;  // EVIDENCE: <Set name=..> under <sets>, with the file's directory; the graphics manager gets each from ModelTable. Was unk_20.
    std::vector<bool> visible;      // EVIDENCE: updateVisibility's result (a bit per model); the ITCM model drawing reads it. Was unk_2C.
    std::vector<bool> lastVisible;  // EVIDENCE: the previous result, kept when the camera is in no volume. Was unk_38.
    std::vector<bool> unk_44;
    std::vector<bool> unk_50;
    std::string textureBatch;  // EVIDENCE: <TextureBatch name=..> with the file's directory. Was unk_5C.
    u32 unk_68;
    u8 hasTextureBatch;        // EVIDENCE: set when <TextureBatch> was read; the graphics manager loads it then. Was unk_6C.

    PvsData();
    virtual ~PvsData();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();

    // EVIDENCE: (ARM, from the ITCM model drawing) sets visible to the union of the visible sets of the volumes the
    //   camera (graphicsManagerObject's camera matrix row 3) is inside. Was func_02058484.
    void updateVisibility();

    void readVector(VecFx32* out, const std::vector<XmlAttribute>& attrs);  // EVIDENCE: atof of the "x", "y", "z" attributes into fx32. Was func_020593fc.
    void buildPlanes(const MtxFx43* matrix, PvsViewVolume* volume);  // EVIDENCE: the volume's six planes (planeFromPoints of three corners each). Was func_02059520.
};

#endif
