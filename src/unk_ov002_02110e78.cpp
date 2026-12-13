// Overlay 2, 0x02110e78..0x02111758 (.text), 0x0212d30c..0x0212d368 (.data): one translation unit, all ARM code.
//
// Unk_ov002_0211171c, a player that drives a recorded ghost (Unk_0209f3d8, src/unk_0209f3d8.h), derived from the
// players' base class (src/unk_ov002_02110e00.h). vf2 loads the recording "ghosts/<track>/<...>/<n>/<name>.bin"
// unless unk_D0 is -1, 3 or 4 (-1: the last race's recording, data_020ffc60->unk_14, taken by vf8); vf9 puts the car
// and its four wheels where the recording says. The functions come in the reverse of their order here. See
// docs/2026-12-10_object_ov002_02110e78_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <stdio.h>

#include "unk_ov002_02110e00.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {};

// The vehicles' settings (src/unk_020a863c.cpp); only func_020a8700 is called here.
struct Unk_020ffca8 {
    void func_020a8700(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear, s32* a, s32* b);
};

// The recordings (src/unk_0209d598.cpp); only what this file uses.
struct Unk_020ffc60 {
    u8 unk_00[0x14];
    Unk_Ptr<Unk_0209f3d8> unk_14;  // the last race's
    Unk_Ptr<Unk_0209f3d8> func_0209d858();
};

// The car's wheels (src/unk_020a58ac.h has the class as Unk_020a58ac_304).
// REVISIT: the player's car is Unk_ov002_02110e00_Car (a view) in the base class's header; cast to this here.
struct Unk_020a58ac_304 {
    u8 unk_000[0x84];
    s32 unk_084;
    u8 unk_088[0x2b4 - 0x88];
    s32 unk_2B4;
    fx32 unk_2B8;
    void func_0210bfb8(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v);
    void func_0210c00c(int i, const MtxFx43* m);
};

extern "C" {
extern Unk_020ffca8* data_020ffca8;
extern Unk_020ffc60* data_020ffc60;

const char* func_02094c00(Unk_020ffc58* p);
const char* func_02094bb4(Unk_020ffc58* p);
const char* func_02094b90(Unk_020ffc58* p, s32 n);
void func_ov002_0210c270(Unk_ov002_02110e00_Car* car, int a);
}

static inline const MtxFx43* Unk_0209f3d8_getMtx(Unk_0209f3d8* r) { return &r->unk_4C; }
static inline fx32 Unk_0209f3d8_getRx(Unk_0209f3d8* r) { return r->unk_84; }
static inline fx32 Unk_0209f3d8_getRy(Unk_0209f3d8* r) { return r->unk_7C; }
static inline u32 Unk_0209f3d8_getW(Unk_0209f3d8* r) { return r->unk_88; }

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as src/unk_020a58ac.cpp has it.
static inline int radToIdx(fx32 rad) {
    BOOL neg = rad < 0 ? TRUE : FALSE;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// A matrix's translation row as a vector.
#define TRANS(mtx) (*(VecFx32*)(mtx).m[3])
#define CAR(p) ((Unk_020a58ac_304*)(p))

// ---- the unit ----

struct Unk_ov002_0211171c : Unk_ov002_02110e00 {
    u8 unk_B4;
    u8 unk_B5;  // set: the car is not moved (vf8 sets it, vf5 clears it)
    Unk_020738a0_Vec unk_B8;  // the front wheels' place
    Unk_020738a0_Vec unk_C4;  // the rear wheels'
    s32 unk_D0;  // which recording (-1: the last race's)
    Unk_Ptr<Unk_0209f3d8> unk_D4;
    s32 unk_D8;

    Unk_ov002_0211171c(s32 a);
    virtual ~Unk_ov002_0211171c();
    virtual void vf2();
    virtual void vf4(u8 a);
    virtual void vf5();
    virtual void vf8();
    virtual void vf9(int a);
    virtual void vf14();
    // (Read through this, unk_D0 is loaded again after the calls before it, as in the ROM.)
    s32 getD0() const { return unk_D0; }
};

Unk_ov002_0211171c::Unk_ov002_0211171c(s32 a)
    : Unk_ov002_02110e00(a), unk_B4(0), unk_B5(0), unk_D0(-1), unk_D8(0) {
}

Unk_ov002_0211171c::~Unk_ov002_0211171c() {
}

void Unk_ov002_0211171c::vf2() {
    Unk_ov002_02110e00::vf2();
    if (unk_D0 != -1 && unk_D0 != 4 && unk_D0 != 3) {
        Unk_020ffc58* s = data_020ffc58;
        s32 n = s->unk_2C;
        char path[0x60];
        snprintf(path, sizeof(path), "ghosts/%s/%s/%d/%s.bin", func_02094c00(s), func_02094bb4(s), n,
                 func_02094b90(s, getD0()));
        unk_D4 = data_020ffc60->func_0209d858();
        unk_D4.ptr->func_0209e254(path);
        unk_D4.ptr->func_0209f148(1, 0, 0);
    }
    s32 a = 0;
    s32 b = 0;
    data_020ffca8->func_020a8700(unk_04, &unk_B8, &unk_C4, &a, &b);
}

void Unk_ov002_0211171c::vf4(u8 a) {
    Unk_ov002_02110e00::vf4(a);
    func_ov002_0210c270(unk_4C, a);
}

void Unk_ov002_0211171c::vf9(int a) {
    if (unk_B5) {
        return;
    }
    if (unk_D4.ptr) {
        unk_D4.ptr->func_0209f10c();
        const MtxFx43* m = Unk_0209f3d8_getMtx(unk_D4.ptr);
        func_ov002_02110bd8(m);
        CAR(unk_4C)->unk_2B8 = unk_D4.ptr->unk_80;
        if (CAR(unk_4C)->unk_084 == 0) {
            MtxFx43 tilt;
            MtxFx43 steer;
            MtxFx43 t;
            MtxFx43 b0;
            MtxFx43 a0;
            MtxFx43 c0;
            MtxFx43 b1;
            MtxFx43 a1;
            MtxFx43 c1;
            MtxFx43 b2;
            MtxFx43 b3;
            fx32 rx = Unk_0209f3d8_getRx(unk_D4.ptr);
            MTX_RotX43(&tilt, FX_SinIdx(radToIdx(rx)), FX_CosIdx(radToIdx(rx)));
            MI_CpuCopyFast(m, &t, sizeof(MtxFx43));
            fx32 ry = FX_Mul(Unk_0209f3d8_getRy(unk_D4.ptr), FX32_HALF);
            MTX_RotY43(&steer, FX_SinIdx(radToIdx(ry)), FX_CosIdx(radToIdx(ry)));
            u32 w = Unk_0209f3d8_getW(unk_D4.ptr);

            TRANS(t) = unk_B8;
            t.m[3][1] += (w & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &a0, sizeof(MtxFx43));
            MTX_Concat43(&a0, &steer, &a0);
            MI_CpuCopyFast(&a0, &b0, sizeof(MtxFx43));
            MTX_Concat43(&b0, &t, &b0);
            CAR(unk_4C)->func_0210bfb8(0, &b0, 1, 0, 0);
            MI_CpuCopyFast(&steer, &c0, sizeof(MtxFx43));
            MTX_Concat43(&c0, &t, &c0);
            CAR(unk_4C)->func_0210c00c(0, &c0);

            TRANS(t) = unk_B8;
            t.m[3][0] = -t.m[3][0];
            t.m[3][1] += ((w >> 8) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &a1, sizeof(MtxFx43));
            MTX_Concat43(&a1, &steer, &a1);
            MI_CpuCopyFast(&a1, &b1, sizeof(MtxFx43));
            MTX_Concat43(&b1, &t, &b1);
            CAR(unk_4C)->func_0210bfb8(1, &b1, 1, 0, 0);
            MI_CpuCopyFast(&steer, &c1, sizeof(MtxFx43));
            MTX_Concat43(&c1, &t, &c1);
            CAR(unk_4C)->func_0210c00c(1, &c1);

            TRANS(t) = unk_C4;
            t.m[3][1] += ((w >> 16) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &b2, sizeof(MtxFx43));
            MTX_Concat43(&b2, &t, &b2);
            CAR(unk_4C)->func_0210bfb8(2, &b2, 1, 0, 0);
            CAR(unk_4C)->func_0210c00c(2, &t);

            TRANS(t) = unk_C4;
            t.m[3][0] = -t.m[3][0];
            t.m[3][1] += ((w >> 24) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &b3, sizeof(MtxFx43));
            MTX_Concat43(&b3, &t, &b3);
            CAR(unk_4C)->func_0210bfb8(3, &b3, 1, 0, 0);
            CAR(unk_4C)->func_0210c00c(3, &t);
        }
    }
    Unk_ov002_02110e00::vf9(a);
    CAR(unk_4C)->unk_2B4 = 0;
}

void Unk_ov002_0211171c::vf14() {
    vf4(0);
}

void Unk_ov002_0211171c::vf8() {
    Unk_ov002_02110e00::vf8();
    if (unk_D0 == -1) {
        unk_D4 = data_020ffc60->unk_14.ptr;
        if (unk_D4.ptr) {
            unk_D4.ptr->func_0209f148(1, 0, 0);
        }
    } else if (unk_D4.ptr) {
        unk_D4.ptr->func_0209f2e4();
        unk_D4.ptr->func_0209f148(1, 0, 0);
    }
    unk_B5 = 1;
}

void Unk_ov002_0211171c::vf5() {
    unk_B5 = 0;
}
