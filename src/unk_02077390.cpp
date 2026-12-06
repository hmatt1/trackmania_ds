// 0x02077390..0x020774f0 (.text), 0x020d3c68..0x020d3cb0 (.init), 0x020db620 (.ctor), 0x020e065c..0x020e06d0
// (.data), 0x020fc0e0..0x020fc118 (.bss): one translation unit, Thumb.
//
// elVisualParticle (src/unk_02077390.h), the layer elements of type 4: its constructor and destructors, and its pool
// data_020fc0ec (made by the static initializer, the pool's destructor registered for the end; the pool's
// destructor copy the link keeps is src/unk_020559dc.cpp's). The object's functions come in the reverse of their
// order here, then the virtual base thunks.
// Its first function in the ROM is func_02077374 (0x02077374), which returns a copy of unk_18 and which ITCM's
// func_01ffb7c0 calls. The four small functions before that are src/unk_02077364.cpp's.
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
