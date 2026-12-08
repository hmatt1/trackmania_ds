// 0x020a6acc..0x020a6b5c (.text): one translation unit, ARM, no data.
//
// Unk_020a6b1c (src/unk_020a6b1c.h). gaTrigger's file calls each of these once and none is inlined there, so they
// are another file's. The functions come in the reverse of their order here. Names are placeholders.
#include "unk_020a6b1c.h"

#include <nitro/code32.h>

Unk_020a6b1c::Unk_020a6b1c(Unk_020a6154* base, const char* name, const MtxFx43* m) : unk_00(base) {
    unk_08 = 0;
    unk_0C = 0x41000;
    unk_10 = FX32_ONE;
    unk_00->func_020a6104(1);
}

void Unk_020a6b1c::func_020a6b04(const Unk_020069b8_T<Unk_020f35fc>& id) {
    unk_08 = 0;
    unk_04 = id;
}

void Unk_020a6b1c::func_020a6af0(fx32 a, fx32 b) {
    unk_08 = 8;
    unk_0C = a;
    unk_10 = b;
}

void Unk_020a6b1c::func_020a6ae8(s32 kind) {
    unk_08 = kind;
}

void Unk_020a6b1c::func_020a6ae4(int i) {}

void Unk_020a6b1c::func_020a6ae0(int i) {}

void Unk_020a6b1c::func_020a6adc(int i) {}

void Unk_020a6b1c::func_020a6ad8() {}

void Unk_020a6b1c::func_020a6ad4(const MtxFx43* m) {}

void Unk_020a6b1c::func_020a6ad0(const VecFx32* v) {}

void Unk_020a6b1c::func_020a6acc(const MtxFx43* m) {}
