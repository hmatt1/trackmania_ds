// 0x02077364..0x020774f0 (.text), 0x020d3c68..0x020d3cb0 (.init), 0x020db620 (.ctor), 0x020e065c..0x020e06d0
// (.data), 0x020fc0e0..0x020fc118 (.bss): one translation unit, Thumb.
//
// elVisualParticle (src/unk_02077390.h), the layer elements of type 4: its constructor and destructors, and its pool
// data_020fc0ec (made by the static initializer, the pool's destructor registered for the end; the pool's
// destructor copy the link keeps is src/unk_020559dc.cpp's). The object's functions come in the reverse of their
// order here, then the virtual base thunks.
// Its first function in the ROM is func_02077374 (0x02077374), which returns a copy of unk_18 and which ITCM's
// func_01ffb7c0 calls. Before it (0x02077364..0x02077374) are the link's copies of Unk_02077374_Sys's four inline
// virtual functions (vf3, vf2, vf1, vf4), which the particle systems' vtables point to: see func_02077364_standin.
#include <nitro.h>

#include "unk_02077390.h"

Unk_020fbef4 data_020fc0ec(0x40, "elVisualParticle");

elVisualParticle::elVisualParticle()
    : unk_1C(0), unk_20(0), unk_24(0), unk_28(FX32_ONE), unk_2C(FX32_ONE), unk_30(FX32_ONE), unk_34(0) {
    unk_04 = 4;
    unk_08 = 0xb4;
}

elVisualParticle::~elVisualParticle() {}

Unk_0203fb84_T<Unk_02077374_Sys> func_02077374(elVisualParticle* e) {
    return e->unk_18;
}

// REVISIT: a stand-in for a function the link dropped. mwcc emits a copy of an inline virtual function for a
// virtual call through a pointer to the class that defines it, right after the calling function, and the copies of
// several in the reverse of the order of their first use; the ROM's (Thumb, vf3, vf2, vf1, vf4, with no vtable or
// destructor of the class next to them) are those of a function defined last here that calls vf4, vf1, vf2 and vf3
// in that order, the order in which func_01ffb7c0 (src/unk_020774f0.cpp, the ITCM drawing) first calls them.
// Nothing refers to it, so the link drops it and keeps the copies (the first in link order). What the function was
// (an earlier drawing or update of the element, or something else in this file) is not known; that it was in this
// object and not in one of its own before it is only the simpler reading.
void func_02077364_standin(elVisualParticle* e) {
    Unk_02077374_Sys* s = e->unk_18.ptr;
    if (!s->vf4() && s->vf1()) {
        if (!s->vf2()) {
            s->vf3(0, 0);
        }
    }
}
