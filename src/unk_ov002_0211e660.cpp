// Overlay 2, 0x0211e660..0x0211e7ac (.text), 0x0212d900..0x0212d92c (.data): one translation unit, all ARM code.
//
// Unk_ov002_0211e76c ("SoundSource" handler): reads "Sample" and "MinDistance" properties, computes max distance from
// VEC_Mag(r0), and registers a 3D world sound with data_020f35d4.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_vec.h>

#include "unk_020069b8.h"
#include "unk_02053a78.h"

#include <nitro/code32.h>

struct Unk_020f35d4 {
    virtual ~Unk_020f35d4() {}
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6(const Unk_020069b8_T<Unk_020f360c>& sample, const VecFx32* pos, s32 minDist, s32 maxDist,
                     BOOL loop) = 0;
};

extern Unk_020f35d4* data_020f35d4;

struct Unk_020e03b8_V {
    u8 unk_04;
    Unk_020e03b8_V() : unk_04(1) {}
    virtual ~Unk_020e03b8_V() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     Unk_02053a78* t) = 0;
};

struct Unk_ov002_0211e76c : Unk_020e03b8_V {
    Unk_020069b8_T<Unk_020f360c> unk_08;

    Unk_ov002_0211e76c();
    virtual ~Unk_ov002_0211e76c() {}
    virtual BOOL vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     Unk_02053a78* t);
};

Unk_ov002_0211e76c::Unk_ov002_0211e76c() : unk_08("NONE") {}

BOOL Unk_ov002_0211e76c::vf2(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1,
                             const VecFx32* r2, Unk_02053a78* t) {
    Unk_020069b8_T<Unk_020f360c> sample(t->getString("Sample"));
    if (sample.id != unk_08.id) {
        fx32 minDist = t->getNumber("MinDistance");
        s32 maxDist = VEC_Mag(r0) >> 12;
        data_020f35d4->vf6(sample, pos, minDist >> 12, maxDist, TRUE);
    }
    return FALSE;
}
