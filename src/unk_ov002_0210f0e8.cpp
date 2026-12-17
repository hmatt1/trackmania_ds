// Overlay 2, 0x0210f0e8..0x0210f770 (.text), 0x0212d254..0x0212d264 (.data): one translation unit, all ARM code.
//
// Unk_ov002_0210f624 (vtable 0x0212d254): the base of the box trigger's marker (src/unk_020a7228.cpp derives
// Unk_020a72a4 from it; src/unk_ov002_0211e7ac.cpp holds one). Its constructor makes a model (unk_04, an elVisual3d with
// the id it is given), places it with a matrix (func_0210f128: the rows normalized) and puts it in the first layer; the
// destructor takes it out. func_0210f228 shows it as the trigger's (unk_08) flag bit 2 says. The functions come in
// the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <nitro/fx/fx_vec.h>

// The object has no -1 temporaries of func_02044db4 (src/unk_020069b8.h).
#define UNK_020069B8_NO_FUNC_02044DB4

#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020559dc.h"
#include "unk_020a6154.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// ShopBlockListScreen::func_020cff7c (src/unk_020d0734.h has it inline, the key by value; the ROM calls the main module's
// copy). REVISIT: the constructor hands it its own id parameter without a copy (the address its caller passed), which
// the by-value declaration cannot give; declared by its mangled name with the key by reference (as
// src/unk_ov003_02115570.cpp declares 0x0203dc64).
extern "C" void _ZN19ShopBlockListScreen13func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E(
    elVisual3d* v, const Unk_020069b8_T<Unk_020f35f0>& key);

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_ov002_0210f624 {
    Unk_0203fb84_T<elVisual3d> unk_04;
    Unk_020a6154* unk_08;

    // REVISIT: c is the matrix func_0210f128 places the model with; int keeps the name the main module's
    // src/unk_020a7228.cpp calls.
    Unk_ov002_0210f624(Unk_020a6154* a, int b, int c, Unk_020069b8_T<Unk_020f35f0> id);
    virtual ~Unk_ov002_0210f624();
    void func_0210f128(const MtxFx43* m);
    u8 func_0210f228();
};

extern "C" {
void func_ov002_0210f0e8(Unk_ov002_0210f624* p, const MtxFx43* m);
void func_ov002_0210f104(Unk_ov002_0210f624* p, const VecFx32* v);
}

static inline void Unk_ov002_0210f624_normalize(VecFx32* v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        v->x = 0;
        v->y = 0;
        v->z = FX32_ONE;
    } else {
        VEC_Normalize(v, v);
    }
}

Unk_ov002_0210f624::Unk_ov002_0210f624(Unk_020a6154* a, int b, int c, Unk_020069b8_T<Unk_020f35f0> id) {
    unk_08 = a;
    unk_04 = new (data_020f56f4) elVisual3d();
    _ZN19ShopBlockListScreen13func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E(unk_04, id);
    func_0210f128((const MtxFx43*)c);
    data_020f35e0->func_0203dc64(0)->func_02057ba4(unk_04);
}

Unk_ov002_0210f624::~Unk_ov002_0210f624() {
    data_020f35e0->func_0203dc64(0)->func_02057a10(unk_04);
    unk_04 = (elVisual3d*)0;
}

// REVISIT: returning the flag gives the ROM's registers (the value in r0); src/unk_020a7228.cpp declares it void.
u8 Unk_ov002_0210f624::func_0210f228() {
    u8 shown = unk_08->unk_7E_2;
    unk_04->unk_10 = shown;
    return shown;
}

// REVISIT: the constructor is its one caller here and the ROM keeps the call; the pragma stands for whatever kept it
// from being inlined (as in src/unk_0203ff90.cpp).
#pragma auto_inline off
void Unk_ov002_0210f624::func_0210f128(const MtxFx43* m) {
    MI_CpuCopyFast(m, &unk_04->unk_20, sizeof(MtxFx43));
    VecFx32* rows = (VecFx32*)&unk_04->unk_20;
    Unk_ov002_0210f624_normalize(&rows[0]);
    Unk_ov002_0210f624_normalize(&rows[1]);
    Unk_ov002_0210f624_normalize(&rows[2]);
}
#pragma auto_inline reset

void func_ov002_0210f104(Unk_ov002_0210f624* p, const VecFx32* v) {
    VecFx32* t = (VecFx32*)p->unk_04->unk_20.m[3];
    t->x = v->x;
    t->y = v->y;
    t->z = v->z;
}

void func_ov002_0210f0e8(Unk_ov002_0210f624* p, const MtxFx43* m) {
    MI_CpuCopyFast(m, &p->unk_04->unk_20, sizeof(MtxFx43));
}
