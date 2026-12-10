// Overlay 3, 0x0210de84..0x0210e5d0 (.text), 0x02124984..0x021249f8 (.data): one translation unit, Thumb code but
// the copies of the inline vf7 and vf8 (ARM).
//
// Unk_ov003_0210e594, a screen (derived from Unk_02042750) that shows a car's model on the top screen: the base of
// the vehicle select (Unk_ov003_0210f504, the next object). vf3 sets up the graphics and the lights and takes the
// first layer (data_020f35e0's unk_04), vf5 puts them back; func_0210df58 asks for a car ("cars/<name>/<b>/lod<a>"),
// loaded at once the first time and else after a fade out (vf4 loads it when the fade is over, then fades in);
// func_0210dfc0 loads it into an elVisual3d on the layer. The object starts with the copies of vf7 and vf8, then the
// Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210de84_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro.h>
#include <stdio.h>
#include <string>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_02042750.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
void func_0203dae4(Unk_020f35d0* p);
// REVISIT: the sound fades of src/unk_0203d16c.cpp (its Unk_020f35d0_Impl; fade is &p->unk_20 there).
void func_0203d93c(Unk_020f35d0* p, void* fade, fx32 seconds);
}

// REVISIT: as in src/unk_020cf7e8.cpp, where this ARM inline function's copy (0x020cff7c) is; whose it was in the
// original is not known.
struct Unk_020d0734 {
    static void func_020cff7c(elVisual3d* v, Unk_020069b8_T<Unk_020f35f0> key);
};

// ---- the unit ----

// As in src/unk_020cf7e8.cpp (the locals of inline functions go after the caller's on the stack).
static inline void Unk_ov003_0210e594_setClear(Unk_020dd5c8* g, fx32 r, fx32 gg, fx32 b, fx32 a) {
    Unk_020dd464_7B8 c(r, gg, b, a);
    g->vf9(&c);
}

static inline void Unk_ov003_0210e594_setLight(Unk_020dd5c8* g, int i, const VecFx32* dir) {
    Unk_020dd464_7B8 color;
    g->vf10(i, dir, &color);
}

struct Unk_ov003_0210e594 : Unk_02042750 {
    u32 unk_10;                            // the graphics manager's vf3 before vf3, given back by vf5
    Unk_0203fb84_T<elVisual3d> unk_14;     // the car's model
    Unk_0203fb84_T<Unk_02057d90> unk_18;   // the layer it is on
    std::string unk_1C;                    // its path
    Unk_020069b8 unk_28;                   // the car's name
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 unk_38[4];
    u8 unk_3C;
    u8 unk_3D;  // a car is asked for: loaded by vf4 when the fade is over
    u8 unk_3E;  // the next car is the first (loaded at once)
    u8 unk_3F;  // vf3 has called the graphics manager's vf40 (func_0210dfc0 does not)

    Unk_ov003_0210e594(u32 index);
    virtual ~Unk_ov003_0210e594();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf7();
    virtual void vf8();

    void func_0210de8c(BOOL fade);
    void func_0210df58(const Unk_020069b8& name, s32 a, s32 b);
    void func_0210dfc0(Unk_020069b8& name, s32 a, s32 b);
};

Unk_ov003_0210e594::Unk_ov003_0210e594(u32 index) : Unk_02042750(index, 1) {
    unk_3F = 0;
}

Unk_ov003_0210e594::~Unk_ov003_0210e594() {}

void Unk_ov003_0210e594::vf3(int arg) {
    Unk_020dd5c8* g = data_020e54c4;
    unk_10 = g->vf3();
    g->vf4(1);
    g->vf2(1);
    g->vf78(1);
    Unk_ov003_0210e594_setClear(g, 0x1000, 0x1000, 0x1000, 0x1000);
    Unk_020dd464_7B8 a(0x148, 0x148, 0x148, 0x1000);
    Unk_020dd464_7B8 b(0x852, 0x852, 0x852, 0x1000);
    Unk_020dd464_7B8 c;
    g->vf48(0, 3, a, b, c);
    unk_18 = data_020f35e0->func_0203dc64(0);
    unk_2C = 0;
    unk_28.func_020443bc("");
    unk_30 = 2;
    unk_34 = 0;
    unk_3C = 0;
    unk_3D = 0;
    unk_3E = 1;
    VecFx32 dir;
    dir.x = 0;
    dir.y = -0x17ff;
    dir.z = -0xfff;
    if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
        dir.x = 0;
        dir.y = 0;
        dir.z = FX32_ONE;
    } else {
        VEC_Normalize(&dir, &dir);
    }
    Unk_ov003_0210e594_setLight(g, 0, &dir);
    func_02091a58(data_020ffc44, 0x3f, 0x3f, 0x7b);
    unk_3F = 1;
}

void Unk_ov003_0210e594::vf5(int arg) {
    if (unk_18 != 0) {
        unk_18->func_02057a10(unk_14);
        Unk_02057d90* l = unk_18;
        l->unk_14 = 0;
        l->unk_18 = 0;
        l->unk_1C = 255;
        l->unk_20 = 191;
        fx32 aspect = FX_Div(0x100000, 0xc0000);
        unk_18->unk_28->unk_04 = aspect;
    }
    unk_14 = 0;
    unk_18 = 0;
    std::string none;
    unk_1C.swap(none);
    Unk_020dd5c8* g = data_020e54c4;
    g->vf47(15, 0);
    g->vf53();
    g->vf40();
    g->vf4(0);
    Unk_020dd464_7B8 clear(0, 0, 0, 0);
    g->vf9(&clear);
    g->vf2(unk_10);
}

void Unk_ov003_0210e594::func_0210dfc0(Unk_020069b8& name, s32 a, s32 b) {
    Unk_020dd5c8* g = data_020e54c4;
    if (unk_14 != 0) {
        unk_18->func_02057a10(unk_14);
    }
    g->vf53();
    if (!unk_3F) {
        g->vf40();
    }
    unk_3F = 0;
    char path[256];
    snprintf(path, 0x100, "cars/%s/%d/lod%d", name.func_020444e4(), b, a);
    unk_1C = path;
    if (g->vf31(Unk_020069b8_T<Unk_020f35f0>(path))) {
        unk_14 = new (data_020f56f4) elVisual3d();
        Unk_020d0734::func_020cff7c(unk_14, Unk_020069b8_T<Unk_020f35f0>(path));
        unk_14->unk_08 = 14;
        unk_18->func_02057ba4(unk_14);
        unk_18->func_020578f0();
        g->vf33(Unk_020069b8_T<Unk_020f35f0>(path), FALSE);
    } else {
        unk_14 = 0;
    }
}

void Unk_ov003_0210e594::func_0210df58(const Unk_020069b8& name, s32 a, s32 b) {
    unk_28 = name;
    unk_2C = a;
    unk_34 = b;
    if (!unk_3E) {
        func_02091954(data_020ffc44, 0x1000, 0, 1, 1, 0xf6, 0xf6);
        unk_3D = 1;
    } else {
        func_0210dfc0(unk_28, unk_2C, unk_34);
        vf7();
    }
    unk_3E = 0;
}

void Unk_ov003_0210e594::vf4(int arg) {
    func_0203dae4(data_020f35d0);
    if (unk_3D) {
        if (!data_020ffc44->unk_1D) {
            data_020e54c4->vf40();
            func_0210dfc0(unk_28, unk_2C, unk_34);
            vf7();
            unk_3D = 0;
            func_02091a58(data_020ffc44, 1, 1, 0xf6);
        }
    } else if (unk_3C && !data_020ffc44->unk_1D) {
        vf8();
    }
}

void Unk_ov003_0210e594::func_0210de8c(BOOL fade) {
    unk_3C = 1;
    unk_3D = 0;
    func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
    if (fade) {
        Unk_020f35d0* p = data_020f35d0;
        func_0203d93c(p, p->unk_20, 0x1ec);
        p->unk_2C[0] = 1;
    }
}

#include <nitro/code32.h>
inline void Unk_ov003_0210e594::vf7() {}
inline void Unk_ov003_0210e594::vf8() {}
#include <nitro/codereset.h>
