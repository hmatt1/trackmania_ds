// 0x02077364..0x02077374 (.text): Thumb. The copies of Unk_02077374_Sys's four inline virtual functions (vf3, vf2,
// vf1, vf4), which the vtables of the particle systems (0x020e1ca0.., 0x020e4eb4, 0x020e52e8, overlay 2) point to.
//
// REVISIT: a stand-in object. The ROM has these copies between the allocation object (src/unk_020771d0.cpp) and
// elVisualParticle's (src/unk_02077390.cpp), with no vtable and no destructor of the class next to them. A vtable
// made in elVisualParticle's file puts the copies after its constructor, not before its first function, so they are
// taken to be what the link kept of an object of their own: one that made the vtable of some class derived from
// Unk_02077374_Sys and whose other functions nothing refers to. What that object was is not known; the class and
// function below only make such a vtable. When the object at 0x0209f470 (the class's destructors) is decompiled,
// this file needs another look: the class's destructor will then be declared, and the copies of it this file makes
// now (dropped by the link) go away.
#include <nitro.h>

#include "unk_02077390.h"

struct Unk_02077364_Standin : Unk_02077374_Sys {
    virtual void vf0(u32 frame) {}
};

Unk_02077374_Sys* func_02077364_standin() {
    return new Unk_02077364_Standin;
}
