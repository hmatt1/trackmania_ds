// Overlay 2, 0x021239c8..0x02123a88 (.text), 0x0212dcb8..0x0212dcd0 (.data): one translation unit, all ARM code.
//
// Unk_ov002_021239c8 ("FixedCamera" handler): reads optional "FOV" property (default 65.0) and registers a fixed
// camera with data_027e0bac (func_ov002_0211dc10).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020069b8.h"
#include "unk_02053a78.h"

#include <nitro/code32.h>

struct Unk_020e03b8_V {
    u8 unk_04;
    Unk_020e03b8_V() : unk_04(1) {}
    virtual ~Unk_020e03b8_V() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     Unk_02053a78* t) = 0;
};

struct Unk_ov002_021239c8 : Unk_020e03b8_V {
    virtual ~Unk_ov002_021239c8() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     Unk_02053a78* t);
};

extern "C" {
extern void* data_027e0bac;
void func_ov002_0211dc10(void* p, const Unk_020069b8_T<Unk_020f35fc>& name, const VecFx32* pos, fx32 fov);
}

BOOL Unk_ov002_021239c8::vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1,
                             const VecFx32* r2, Unk_02053a78* t) {
    fx32 fov = FX32_CONST(65.0);
    if (t->has("FOV")) {
        fov = t->getNumber("FOV");
    }
    func_ov002_0211dc10(data_027e0bac, Unk_020069b8_T<Unk_020f35fc>(name), pos, fov);
    return FALSE;
}
