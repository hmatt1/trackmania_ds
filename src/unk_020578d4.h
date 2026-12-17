// Visual: the base of the layer elements (a layer's objects, func_02057a0c/func_02057a08; the ITCM frame code
// draws them by unk_04), and the pool the elements are made in. The base's own functions (its constructor 0x020578d4,
// its destructors 0x02057850..0x020578d4) are another object's; the elements' files only call them.
#ifndef UNK_020578D4_H
#define UNK_020578D4_H

#include <nitro/types.h>
#include <vector>

#include "unk_020065f0.h"

struct Unk_020dd5b8;  // src/unk_020dd5b8.h

// A pool of blocks of one size (func_0207a784 takes a block, func_0207a6e4 gives one back): unk_00 the number of
// blocks, unk_04 its name (the pooled class's: "elVisual3d", ...). Each one is a global its class's file defines.
struct Unk_020fbef4 {
    u32 unk_00;
    const char* unk_04;
    std::vector<void*> unk_08;
    std::vector<void*> unk_14;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;

    Unk_020fbef4(u32 n, const char* name) : unk_00(n), unk_04(name), unk_20(0), unk_24(0), unk_28(0) {}
};

extern "C" void* func_0207a784(Unk_020fbef4* pool, u32 size, u32 b);
extern "C" void func_0207a6e4(Unk_020fbef4* pool, void* p, u32 size, u32 b);

// The elements' base (vtable 0x020de1f4; the counted virtual base at +0x14). unk_04 is the element's type (1
// Visual3d, 2 Visual2dSprite, 3 Visual2dMap, 4 VisualParticle), unk_10 whether it is drawn, unk_0C what the
// graphics manager made for it (its context; deleted with the element).
// EVIDENCE: the common base of the classes whose pools are named "elVisual3d", "elVisual2dSprite", "elVisual2dMap"
//   and "elVisualParticle" (the pools' names are their classes' names; "elVisualShader" is a fifth pool), as
//   Visual3d is "elVisual3d" without the prefix. Was Unk_020578d4.
// NOTE: the fields stay placeholders: unk_04/unk_0C/unk_10 are read through 700-odd uses in many files (the rename
//   tool's compiler check refuses them).
struct Visual : virtual Unk_020065f0 {
    u32 unk_04;
    u8 unk_08;
    Unk_020dd5b8* unk_0C;
    u8 unk_10;

    Visual();
    virtual ~Visual();
};

#endif
