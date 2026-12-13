// Overlay 2, 0x02124314..0x0212437c (.text), 0x0212dd28..0x0212dd60 (.data): one translation unit, all ARM code.
//
// Unk_ov002_02124314: concrete Unk_020e1afc camera subclass (vtable 0x0212dd28), constructed inlined at 0x0211e10c.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02097eb0.h"

#include <nitro/code32.h>

struct Unk_ov002_02124314 : Unk_020e1afc {
    virtual ~Unk_ov002_02124314() {}
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

void Unk_ov002_02124314::vf6() {
    Unk_020e1afc::vf6();
}

void Unk_ov002_02124314::vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    Unk_020e1afc::vf7(target, vel, flag);
}

int Unk_ov002_02124314::vf11() {
    return 0;
}
