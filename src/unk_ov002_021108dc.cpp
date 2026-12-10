// Overlay 2, 0x021108dc..0x02110e78 (.text), 0x0212d2c8..0x0212d30c (.data): one translation unit, all ARM code.
//
// Unk_ov002_02110e00 (src/unk_ov002_02110e00.h), the base class of the players: the vehicle's name, the car the
// player drives (unk_4C, made by data_027e0ba8 in vf2), its transform and how far it moved. Its vtable is the
// .data; vf6 is the main module's. The functions come in the reverse of their order here. See
// docs/2026-12-10_object_ov002_021108dc_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The game's vector (each file that uses it has its own copy, as src/unk_020ffca8_car.h asks).
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

static inline Unk_020738a0_Vec operator-(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b) {
    return Unk_020738a0_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// A matrix's translation row as the game's vector.
// REVISIT: the matrices are MtxFx43 here; the game's own matrix class (rows of vectors) is not known.
// (A macro: an inline function returning the reference changes the code.)
static inline Unk_020738a0_Vec operator*(const Unk_020738a0_Vec& a, fx32 k) {
    Unk_020738a0_Vec r;
    r.x = FX_Mul(a.x, k);
    r.y = FX_Mul(a.y, k);
    r.z = FX_Mul(a.z, k);
    return r;
}
#define POS(mtx) (*(const Unk_020738a0_Vec*)(mtx).m[3])

#include "unk_020ffca8_car.h"

// The vehicles' settings (src/unk_020a863c.cpp); only func_020a87f4 is called here.
struct Unk_020ffca8 {
    const Unk_020ffca8_Car* func_020a87f4(const Unk_020069b8& name);
};

// The cars (src/unk_020aa35c.cpp).
struct Unk_027e0ba8 {
    // REVISIT: its parameters are ints in src/unk_020aa35c.cpp; they are the player, its name and unk_08.
    Unk_ov002_02110e00_Car* func_020aa4fc(int a, int b, int c);
};

// data_027e0bb8 (an overlay 2 object in DTCM); only the matrix is read here.
struct Unk_027e0bb8 {
    u8 unk_00[0xc4];
    MtxFx43 unk_C4;
};

// The race object data_ov002_0212e598; only unk_24AC is read here.
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x24ac];
    s32 unk_24AC;
};

struct Unk_ov002_0212e518;

extern "C" {
extern Unk_027e0ba8* data_027e0ba8;
extern Unk_027e0bb8* data_027e0bb8;
extern Unk_020ffca8* data_020ffca8;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_0212e518* data_ov002_0212e518;
extern s32 data_020dd38c;
extern fx32 data_020f3638;

void func_0208a388(char* dst, const char* src);
void func_ov002_0210c270(Unk_ov002_02110e00_Car* car, int a);
void func_ov002_021100e0(Unk_ov002_0212e518* p, s32 a, VecFx32* pos);
}

// ---- the unit ----

Unk_ov002_02110e00::Unk_ov002_02110e00(s32 a) {
    unk_08 = 0;
    unk_4C = 0;
    unk_50 = a;
    unk_54 = 0;
    unk_58 = 0;
    unk_5C = 0;
    unk_94.x = 0;
    unk_94.y = 0;
    unk_94.z = 0;
    unk_A0 = 0;
    unk_A4 = 0;
    unk_A8 = 0;
    unk_AC = 1;
    unk_AD = 0;
    unk_B0 = 0;
    unk_0C[0] = 0;
    MTX_Identity43(&unk_64);
}

Unk_ov002_02110e00::~Unk_ov002_02110e00() {
    vf3();
}

void Unk_ov002_02110e00::func_ov002_02110d44(const Unk_020069b8& name, s32 b) {
    unk_04 = name;
    unk_08 = b;
}

void Unk_ov002_02110e00::func_ov002_02110d34(const char* name) {
    func_0208a388(unk_0C, name);
}

void Unk_ov002_02110e00::vf2() {
    unk_4C = data_027e0ba8->func_020aa4fc((int)this, (int)&unk_04, unk_08);
    const Unk_020ffca8_Car* c = data_020ffca8->func_020a87f4(unk_04);
    s32 top = c->numGears - 1;
    unk_B0 = c->gearSpeed[top];
    MI_CpuCopyFast(&data_027e0bb8->unk_C4, &unk_64, sizeof(MtxFx43));
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (car) {
        car->unk_2D0 = POS(unk_64) - POS(car->unk_088);
        MI_CpuCopyFast(&unk_64, &car->unk_088, sizeof(MtxFx43));
    }
    func_ov002_021100e0(data_ov002_0212e518, unk_50, (VecFx32*)unk_64.m[3]);
}

void Unk_ov002_02110e00::vf3() {
    unk_4C = 0;
}

void Unk_ov002_02110e00::vf4(int a) {
    unk_AC = a;
    func_ov002_0210c270(unk_4C, a);
}

// Puts the car at m.
void Unk_ov002_02110e00::func_ov002_02110bd8(const MtxFx43* m) {
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (car) {
        car->unk_2D0 = POS(*m) - POS(car->unk_088);
        MI_CpuCopyFast(m, &car->unk_088, sizeof(MtxFx43));
    }
}

void Unk_ov002_02110e00::vf12() {
    MI_CpuCopyFast(&data_027e0bb8->unk_C4, &unk_64, sizeof(MtxFx43));
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (car) {
        car->unk_2D0 = POS(unk_64) - POS(car->unk_088);
        MI_CpuCopyFast(&unk_64, &car->unk_088, sizeof(MtxFx43));
    }
    unk_94.x = 0;
    unk_94.y = 0;
    unk_94.z = 0;
    unk_A0 = 0;
    func_ov002_021100e0(data_ov002_0212e518, unk_50, (VecFx32*)unk_64.m[3]);
}

void Unk_ov002_02110e00::vf8() {
    unk_54 = 0;
    unk_58 = 0;
    unk_A8 = 0;
    unk_94.x = 0;
    unk_94.y = 0;
    unk_94.z = 0;
    unk_A0 = 0;
    unk_A4 = 0;
    unk_AC = 1;
    MTX_Identity43(&unk_64);
    MI_CpuCopyFast(&data_027e0bb8->unk_C4, &unk_64, sizeof(MtxFx43));
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (car) {
        car->unk_2D0 = POS(unk_64) - POS(car->unk_088);
        MI_CpuCopyFast(&unk_64, &car->unk_088, sizeof(MtxFx43));
    }
    func_ov002_021100e0(data_ov002_0212e518, unk_50, (VecFx32*)unk_64.m[3]);
}

void Unk_ov002_02110e00::vf9(int a) {
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (!car) {
        return;
    }
    if (!unk_AC) {
        return;
    }
    MtxFx43* m = &car->unk_088;
    unk_94 = (POS(*m) - POS(unk_64)) * data_020dd38c;
    unk_A0 = VEC_Mag(&unk_94);
    MI_CpuCopyFast(m, &unk_64, sizeof(MtxFx43));
    unk_5C += FX_Mul(unk_A0, data_020f3638);
}

void Unk_ov002_02110e00::vf13() {
    if (unk_A8 != 0) {
        return;
    }
    Unk_0212e5c0* hud = data_ov002_0212e5c0;
    if (unk_54 == data_ov002_0212e598->unk_24AC) {
        unk_A8 = hud->unk_150;
        unk_A8 &= ~0x1f;
    }
}

// REVISIT: C linkage for the main module's files, which call it by this name (src/unk_0203ff90.cpp,
// src/unk_01fffa74.cpp, src/unk_0209e1e4.cpp); it is probably a member function.
extern "C" MtxFx43* func_ov002_021108fc(Unk_ov002_02110e00* p) {
    return &p->unk_4C->unk_088;
}

void Unk_ov002_02110e00::vf14() {
}

s32 Unk_ov002_02110e00::vf11() {
    return 0;
}

void Unk_ov002_02110e00::vf10(u32 a) {
    unk_A8 = a & ~0x1f;
}

void Unk_ov002_02110e00::vf7() {
}

void Unk_ov002_02110e00::vf5() {
}
