// 0x020a6050..0x020a6218 (.text), 0x020e1f48..0x020e1f80 (.data): one translation unit, ARM.
//
// Trigger (src/unk_020a6154.h): its constructor, the three slots it implements and three setters of its fields
// that other files call. The functions come in the reverse of their order here, after the destructor's copies.
// Names are placeholders.
#include "unk_020a6154.h"

#include <nitro/code32.h>

Trigger::Trigger(const char* name, const MtxFx43* m) : unk_04(name) {
    MI_CpuCopyFast(m, &unk_10, sizeof(MtxFx43));
    MI_CpuCopyFast(m, &unk_40, sizeof(MtxFx43));
    playerMask = -1;
    unk_74 = 0;
    insideMask = 0;
    // REVISIT: the ROM reads the halfword and masks it (ldrh; and ~0xffff; orr 0xffff) where a plain store would
    // do; a field macro or a 16-bit field of a wider packed struct in the original? Written out, it matches.
    unk_7C = (unk_7C & ~0xffff) | 0xffff;
    enabled = 1;
    unk_7E_1 = 0;
    markerVisible = 0;
    unk_7E_3 = 0;
    unk_7E_4 = 0;
}

void Trigger::setPosition(const VecFx32* v) {
    unk_10.m[3][0] = v->x;
    unk_10.m[3][1] = v->y;
    unk_10.m[3][2] = v->z;
}

void Trigger::setMatrix(const MtxFx43* m) {
    MI_CpuCopyFast(m, &unk_10, sizeof(MtxFx43));
}

void Trigger::func_020a6104(u8 b) {
    unk_7E_3 = b;
}

void Trigger::setMarkerVisible(u8 b) {
    markerVisible = b;
}

void Trigger::reset() {
    MI_CpuCopyFast(&unk_40, &unk_10, sizeof(MtxFx43));
    enabled = 1;
    unk_7E_1 = 0;
    markerVisible = 0;
}

void Trigger::func_020a60a0(u16 v) {
    unk_7C = v;
}
