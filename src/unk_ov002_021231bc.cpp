// Overlay 2, 0x021231bc..0x021236e0 (.text), 0x0212dc8c..0x0212dcb8 (.data), 0x0212e670..0x0212e674 (.bss):
// one translation unit, all Thumb code.
//
// Unk_ov002_0212e670 (particle manager singleton data_ov002_0212e670).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_020065f0.h"
#include "unk_0203df5c.h"
#include "unk_020578d4.h"

struct Unk_ov002_021236e0_Sim : virtual Unk_020065f0 {
    u8 unk_04[0x28];
};

struct Unk_ov002_021231bc_Visual : Unk_020578d4 {
    u8 unk_14[8];
    VecFx32 unk_1C;
};

struct Unk_ov002_0212e670_Elem {
    Unk_0203fb84_T<Unk_ov002_021236e0_Sim> unk_00;
    Unk_0203fb84_T<Unk_ov002_021231bc_Visual> unk_04;
};

struct Unk_ov002_0212e670 {
    std::vector<Unk_ov002_0212e670_Elem> unk_04;

    Unk_ov002_0212e670();
    virtual ~Unk_ov002_0212e670();
};

Unk_ov002_0212e670* data_ov002_0212e670;

extern "C" void func_ov002_021236e0(Unk_ov002_021236e0_Sim* sim, const VecFx32* camPos);

Unk_ov002_0212e670::Unk_ov002_0212e670() {
    unk_04.reserve(2);
}

Unk_ov002_0212e670::~Unk_ov002_0212e670() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    for (std::vector<Unk_ov002_0212e670_Elem>::iterator it = unk_04.begin(); it != unk_04.end(); ++it) {
        Unk_ov002_0212e670_Elem& e = *it;
        layer->func_02057a10(e.unk_04);
        e.unk_00 = 0;
        e.unk_04 = 0;
    }
    unk_04.clear();
}

extern "C" void func_ov002_021231bc(Unk_ov002_0212e670* self) {
    const VecFx32* camPos = (const VecFx32*)&data_020f35e0->func_0203dc64(0)->unk_28->unk_28.m[3];
    for (std::vector<Unk_ov002_0212e670_Elem>::iterator it = self->unk_04.begin(); it != self->unk_04.end(); ++it) {
        if (it->unk_00.ptr != 0) {
            func_ov002_021236e0(it->unk_00.ptr, camPos);
            it->unk_04->unk_1C = *camPos;
        }
    }
}
