// 0x02097eb0..0x02098040 (.text), 0x020e1afc..0x020e1b30 (.data): one translation unit, ARM.
//
// The functions of Unk_020e1afc (src/unk_02097eb0.h), a camera. They come in the reverse of their order here, after
// the inline destructor and vf3, which the vtable brings in. Names are placeholders except where the code shows what
// a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/mi/memory.h>

#include "unk_02097eb0.h"

extern fx32 data_020f3638;

#include <nitro/code32.h>

void Unk_020e1afc::vf4(fx32 speed) {
    unk_10 = speed;
    unk_08 = 1;
}

MtxFx43* Unk_020e1afc::vf8() {
    return &unk_38;
}

fx32 Unk_020e1afc::vf9() {
    return unk_0C;
}

fx32 Unk_020e1afc::func_02098018() {
    return unk_2C;
}

void Unk_020e1afc::vf5(BOOL on) {
    unk_08 = on;
    unk_10 = 0;
    if (on) {
        unk_0C = FX32_ONE;
    } else {
        unk_0C = 0;
    }
}

void Unk_020e1afc::vf6() {
}

void Unk_020e1afc::vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    if (unk_10 != 0) {
        unk_0C += FX_Mul(data_020f3638, unk_10);
        if (unk_0C <= 0) {
            unk_0C = 0;
            unk_10 = 0;
            unk_08 = 0;
        } else if (unk_0C >= FX32_ONE) {
            unk_0C = FX32_ONE;
            unk_10 = 0;
        }
    }
    if (unk_34 > 0) {
        unk_2C += unk_30;
        unk_34--;
    }
}

u8 Unk_020e1afc::vf2() {
    return unk_08;
}

void Unk_020e1afc::vf10(const Unk_020e1afc* other) {
    MI_CpuCopyFast(&other->unk_38, &unk_38, sizeof(MtxFx43));
    unk_14 = other->unk_14;
    unk_20 = other->unk_20;
    unk_24 = other->unk_24;
    unk_28 = other->unk_28;
    unk_2C = other->unk_2C;
}


#include <nitro/codereset.h>
