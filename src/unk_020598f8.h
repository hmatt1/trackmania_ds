// The tables' objects of PvsTable (tag GraphicsNames): PvsData, loaded by its loader (0x020598f8) from
// "graphics/<name>.pvs", an XML file of sets of model names, each with a volume (a matrix, six planes made from it)
// and the models visible (unk_00) and streamed (unk_0C) from inside it. src/unk_02058474.cpp has the functions.
// Included by src/unk_02046e5c.h, after src/unk_02054d08.h.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#ifndef UNK_020598F8_H
#define UNK_020598F8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/mi/memory.h>
#include <string>
#include <vector>

struct Unk_020de370_Attr;

#include "unk_0206fe2c.h"

// A point (func_02059520 makes the volume's corners with these operators).
// REVISIT: guessed: a vector class whose constructor takes the components (evaluated z, y, x) and operators that
// build one give func_02059520's order of operations; the original's vector type is not known.
struct Unk_020598f8_Vec : VecFx32 {
    Unk_020598f8_Vec() {}
    Unk_020598f8_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

inline Unk_020598f8_Vec operator+(const VecFx32& a, const VecFx32& b) {
    return Unk_020598f8_Vec(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Unk_020598f8_Vec operator-(const VecFx32& a, const VecFx32& b) {
    return Unk_020598f8_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// A matrix copied with MI_CpuCopyFast (load makes it the identity).
struct Unk_020598f8_Mtx {
    MtxFx43 unk_00;

    Unk_020598f8_Mtx() {}
    Unk_020598f8_Mtx(const Unk_020598f8_Mtx& o) { MI_CpuCopyFast(&o.unk_00, &unk_00, sizeof(MtxFx43)); }
};

// A set (0xa8 bytes): the models visible from inside it (unk_00) and those streamed (unk_0C), its volume's planes
// and its matrix (rows: Lateral, Up, Dir, Translate).
struct Unk_020598f8_Set {
    std::vector<bool> unk_00;
    std::vector<bool> unk_0C;
    Unk_020598f8_Plane unk_18[6];
    Unk_020598f8_Mtx unk_78;

    // REVISIT: declared only so that load inlines it (the implicit one is made after load and stays a call).
    ~Unk_020598f8_Set() {}
};

// EVIDENCE: load reads "graphics/<name>.pvs" (XML root <pvs>: sets of model names, view volumes, VisibleSet,
//   Streaming); PvsTable's object. Was Unk_020598f8.
struct PvsData : FileResource<GraphicsNames> {
    std::vector<Unk_020598f8_Set> unk_14;
    std::vector<NameId<GraphicsNames> > unk_20;
    std::vector<bool> unk_2C;
    std::vector<bool> unk_38;
    std::vector<bool> unk_44;
    std::vector<bool> unk_50;
    std::string unk_5C;
    u32 unk_68;
    u8 unk_6C;

    PvsData();
    virtual ~PvsData();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL load(const char* name);
    virtual void vf10();

    void func_02058484();

    void func_020593fc(VecFx32* v, const std::vector<Unk_020de370_Attr>& attrs);
    void func_02059520(const MtxFx43* m, Unk_020598f8_Set* s);
};

#endif
