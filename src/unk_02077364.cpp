// 0x02077364..0x02077374 (.text): Thumb. The copies of Unk_02077374_Sys's four inline virtual functions (vf3, vf2,
// vf1, vf4), which the vtables of the particle systems (0x020e1ca0.., 0x020e4eb4, 0x020e52e8, overlay 2) point to.
//
// REVISIT: a stand-in object. The ROM has these copies between the allocation object (src/unk_020771d0.cpp) and
// elVisualParticle's (src/unk_02077390.cpp), with no vtable and no destructor of the class next to them: the
// class's vtable, its destructor copies (ARM) and the destructor of its std::vector are in the object at
// 0x0209f470. So the four are inline (defined out of line, the compiler puts the vtable and the destructors in the
// same object), and the object they are in made no vtable of the class or of a class derived from it (every such
// vtable comes with the VTT, the construction vtables and so the destructors' copies, which as the first in link
// order would be the ones the link keeps: src/unk_020cf094.cpp's destructor calls the vector's by name). What
// that object was is not known. The function below only calls the four without inlining them (dont_inline has to
// be on where they are defined, so the header is read under it); the copies come out in the reverse of the order
// of their first use. Nothing refers to the function, so the link drops it.
#include <nitro.h>

#pragma dont_inline on
#include "unk_02077390.h"

BOOL func_02077364_standin(Unk_02077374_Sys* s) {
    BOOL r = FALSE;
    r += s->Unk_02077374_Sys::vf4();
    r += s->Unk_02077374_Sys::vf1();
    r += s->Unk_02077374_Sys::vf2();
    s->Unk_02077374_Sys::vf3(0, 0);
    return r;
}
