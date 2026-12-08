// 0x020a6050..0x020a6218 (.text), 0x020e1f48..0x020e1f80 (.data): one translation unit, ARM.
//
// Unk_020a6154 (src/unk_020a6154.h): its constructor, the three slots it implements and three setters of its fields
// that other files call. The functions come in the reverse of their order here, after the destructor's copies.
// Names are placeholders.
#include "unk_020a6154.h"

#include <nitro/code32.h>

Unk_020a6154::Unk_020a6154(const char* name, const MtxFx43* m) : unk_04(name) {
    MI_CpuCopyFast(m, &unk_10, sizeof(MtxFx43));
    MI_CpuCopyFast(m, &unk_40, sizeof(MtxFx43));
    unk_70 = -1;
    unk_74 = 0;
    unk_78 = 0;
    // REVISIT: the ROM reads the halfword and masks it (ldrh; and ~0xffff; orr 0xffff) where a plain store would
    // do; a field macro or a 16-bit field of a wider packed struct in the original? Written out, it matches.
    unk_7C = (unk_7C & ~0xffff) | 0xffff;
    unk_7E_0 = 1;
    unk_7E_1 = 0;
    unk_7E_2 = 0;
    unk_7E_3 = 0;
    unk_7E_4 = 0;
}

void Unk_020a6154::vf2(const VecFx32* v) {
    unk_10.m[3][0] = v->x;
    unk_10.m[3][1] = v->y;
    unk_10.m[3][2] = v->z;
}

void Unk_020a6154::vf3(const MtxFx43* m) {
    MI_CpuCopyFast(m, &unk_10, sizeof(MtxFx43));
}

void Unk_020a6154::func_020a6104(u8 b) {
    unk_7E_3 = b;
}

void Unk_020a6154::func_020a60ec(u8 b) {
    unk_7E_2 = b;
}

void Unk_020a6154::vf8() {
    MI_CpuCopyFast(&unk_40, &unk_10, sizeof(MtxFx43));
    unk_7E_0 = 1;
    unk_7E_1 = 0;
    unk_7E_2 = 0;
}

void Unk_020a6154::func_020a60a0(u16 v) {
    unk_7C = v;
}
