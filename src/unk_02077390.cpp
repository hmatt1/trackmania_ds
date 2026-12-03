// 0x02077390..0x020774f0 (.text), 0x020d3c68..0x020d3cb0 (.init), 0x020db620 (.ctor), 0x020e065c..0x020e06d0
// (.data), 0x020fc0e0..0x020fc118 (.bss): one translation unit, Thumb.
//
// elVisualParticle (src/unk_02077390.h), the layer elements of type 4: its constructor and destructors, and its pool
// data_020fc0ec (made by the static initializer, the pool's destructor registered for the end; the pool's
// destructor copy the link keeps is src/unk_020559dc.cpp's). The object's functions come in the reverse of their
// order here, then the virtual base thunks.
// REVISIT: suspected boundary. The five functions before it (0x02077364..0x02077390: four empty or return-0
// virtual functions of a base whose vtables are 0x020e1ca0.., and a function returning unk_18 that ITCM's
// func_01ffb7c0 calls) are left copied from the ROM; they may be this object's copies (if func_01ffb7c0, the
// particles' drawing, is in this file) or another object's.
#include <nitro.h>

#include "unk_02077390.h"

Unk_020fbef4 data_020fc0ec(0x40, "elVisualParticle");

elVisualParticle::elVisualParticle()
    : unk_1C(0), unk_20(0), unk_24(0), unk_28(FX32_ONE), unk_2C(FX32_ONE), unk_30(FX32_ONE), unk_34(0) {
    unk_04 = 4;
    unk_08 = 0xb4;
}

elVisualParticle::~elVisualParticle() {}
