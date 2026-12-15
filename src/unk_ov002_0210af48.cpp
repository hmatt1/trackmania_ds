// Overlay 2, 0x0210af48..0x0210b578 (.text), 0x0212d044..0x0212d084 (.data): one translation unit, all ARM code.
//
// Unk_ov002_0210af58: the car's spray particle emitter (src/unk_ov002_0210bdfc.cpp's Unk_0210d6a4::unk_34[2], 12
// particles, "particles/spray"). The car never constructs one, so the linker dead-stripped its constructor and other
// methods, leaving only func_ov002_0210af48 (elVisualParticle's texture setter, called by other units),
// func_ov002_0210af58 (the 12-particle reset), the std::vector<Unk_02077374_P> template copies (0x0210af88..0x0210b578,
// called by src/unk_ov002_0210b578.cpp), and the string pool ("Memory allocation failure", "particles/spray",
// "vector length error").
// The functions come in the reverse of their order here.
#include <nitro.h>
#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

extern "C" Unk_020fbef4 data_020fc0ec;

// A particle (0x22 bytes), matching src/unk_02077390.h's Unk_02077374_P with its default constructor.
struct Unk_02077374_P {
    s16 x, y, z;
    s16 u0, v0, u1, v1;
    s16 size;
    s16 angle;
    GXRgb color;
    u8 visible;
    u8 trail;
    s16 px, py, pz;
    u8 stretched;
    s16 stretch;
    u8 alpha;
    u8 polyid;

    Unk_02077374_P()
        : size(FX32_ONE), angle(0), color(0x7fff), visible(0), trail(0), stretched(0), alpha(31), polyid(0) {}
};

struct Unk_02077374_Sys : virtual Unk_020065f0 {
    std::vector<Unk_02077374_P> unk_04;
    u32 unk_10;
    Unk_02077374_Sys() : unk_10(0) {}
    virtual void vf0(u32 frame) = 0;
    virtual BOOL vf1() { return FALSE; }
    virtual BOOL vf2() { return FALSE; }
    virtual void vf3(VecFx32* right, VecFx32* up) {}
    virtual BOOL vf4() { return FALSE; }
};

struct elVisualParticle : Unk_020578d4 {
    Unk_020069b8_T<Unk_020f35f0> unk_14;
    Unk_0203fb84_T<Unk_02077374_Sys> unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    fx32 unk_28;
    fx32 unk_2C;
    fx32 unk_30;
    u8 unk_34;

    elVisualParticle();
    virtual ~elVisualParticle();
};

// ---- the unit ----

struct Unk_ov002_0210af58 : Unk_02077374_Sys {
    u8 unk_14[0x17c - 0x14];
    u32 unk_17C;

    Unk_ov002_0210af58();
    virtual void vf0(u32 frame) {}
};

extern "C" {
void func_ov002_0210af48(elVisualParticle* p, Unk_020069b8_T<Unk_020f35f0> key);
void func_ov002_0210af58(Unk_ov002_0210af58* self);
}

// REVISIT: dead-stripped in the ROM (Unk_ov002_0210af58 is never constructed), kept here so the TU emits the
// std::vector<Unk_02077374_P> template copies (0x0210af88..0x0210b578) and "particles/spray" in the string pool
// (0x0212d060).
static const char* s_sprayTex = "particles/spray";

Unk_ov002_0210af58::Unk_ov002_0210af58() : unk_17C(0) {
    (void)s_sprayTex;
    unk_04.resize(12);
}

void func_ov002_0210af58(Unk_ov002_0210af58* self) {
    for (u32 i = 0; i < 12; i++) {
        self->unk_04[i].visible = 0;
    }
    self->unk_17C = 0;
}

void func_ov002_0210af48(elVisualParticle* p, Unk_020069b8_T<Unk_020f35f0> key) {
    p->unk_14 = key;
}
