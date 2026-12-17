// Overlay 3, 0x0211d3f4..0x0211e1fc (.text), 0x021218e8..0x02121900 (.rodata), 0x021268a4..0x021269f8 (.data): one
// translation unit, Thumb code but the copies of the inline destructor (ARM).
//
// ShopSkinListScreen (src/unk_ov003_0211e1b0.h), the shop's skin lists' class, on the shop lists' base
// ShopListScreen: the twin of the main module's ShopBlockListScreen (src/unk_020cf7e8.cpp) with a car's skin in place of
// a block. vf3 sets the backgrounds, the lights and the camera and lists the three cars (raceSetup's names); vf22
// asks for the skin of item i (i + 6) of the car unk_E8, loaded at once the first time and else after a fade out
// (func_0211d634 loads it when the fade is over); func_0211d940 loads it ("cars/<name>/<skin>/lod<lod>shop") into an
// elVisual3d on the layer, with the textures of lod 1 and of the wheels; func_0211d634 turns the camera around it every
// frame (vf4) and lights it, as the vehicle select's func_0210e5d0 (src/unk_ov003_0210e5d0.cpp).
// The object starts with the copies of the inline destructor (D1, D0; the inline vf10/vf11 between them are dropped
// by the link for the derived lists' copies), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211d3f4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro.h>
#include <stdio.h>
#include <string>
#include <vector>

#include "unk_0208a960.h"
#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020935ac.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include "unk_ov003_0211e1b0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it; as src/unk_020cf7e8.cpp has it).
struct Unk_027e0bfc_Bg {
    u8 unk_00[0x08];
    s32 unk_08;
    u8 unk_0C[0x18 - 0x0C];
};

struct Unk_027e0bfc {
    u8 unk_00[0x04];
    Unk_027e0bfc_Bg unk_04;
    Unk_027e0bfc_Bg unk_1C;
    u8 unk_34[0x38 - 0x34];
};

extern "C" {
extern Unk_027e0bfc* data_027e0bfc;

const char* raceSetupGetEnvironmentName(RaceSetup* p, s32 n);
void func_0203dae4(Unk_020f35d0* p);
void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);

// data_027e0bfc's functions (overlay 3, ARM)
void func_ov003_02115570(Unk_027e0bfc* o);
void func_ov003_021159f8(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg);
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_020069b8_T<Unk_020f3600>& key, int n);
}

// REVISIT: as in src/unk_020cf7e8.cpp, where this ARM inline function's copy (0x020cff7c) is; whose it was in the
// original is not known.
struct ShopBlockListScreen {
    static void func_020cff7c(elVisual3d* v, Unk_020069b8_T<Unk_020f35f0> key);
};

// ---- the unit ----

extern "C" {
const char* data_ov003_021268a8 = "FrontEnd/Screen/BlankTopBG_1Bit";
const char* data_ov003_021268a4 = "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit";
}

// The camera for each car: the height it looks at and its distance.
struct Unk_ov003_0211e1b0_Cam {
    fx32 y;
    fx32 dist;
};

static const Unk_ov003_0211e1b0_Cam data_ov003_021218e8[3] = {
    {0x1733, 0x5000},
    {0x2800, 0x6ccd},
    {0x2000, 0x6000},
};

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_020cf7e8.cpp.
static inline int Unk_ov003_0211e1b0_idx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// REVISIT: as src/unk_020cf7e8.cpp's helpers (their locals come after the caller's on the stack).
static inline void Unk_ov003_0211e1b0_setClear(Unk_020dd5c8* g, fx32 r, fx32 gg, fx32 b, fx32 a) {
    Unk_020dd464_7B8 c(r, gg, b, a);
    g->vf9(&c);
}

static inline void Unk_ov003_0211e1b0_setDir(VecFx32* v, fx32 x, fx32 y, fx32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        v->x = 0;
        v->y = 0;
        v->z = FX32_ONE;
    } else {
        VEC_Normalize(v, v);
    }
}

static inline void Unk_ov003_0211e1b0_setLight(Unk_020dd5c8* g, int i, const VecFx32* dir) {
    Unk_020dd464_7B8 color;
    g->vf10(i, dir, &color);
}

static inline void Unk_ov003_0211e1b0_setLightC(Unk_020dd5c8* g, int i, const VecFx32* dir, fx32 r, fx32 gg, fx32 b,
                                                fx32 a) {
    Unk_020dd464_7B8 c(r, gg, b, a);
    g->vf10(i, dir, &c);
}

static inline void Unk_ov003_0211e1b0_lookAt(Unk_020538ec* cam, const VecFx32* eye, const ShopSkinListScreen* self) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, data_ov003_021218e8[self->unk_E8].y, 0);
    func_01ff9748(&cam->unk_28, eye, &at, &up);
}

ShopSkinListScreen::ShopSkinListScreen(u32 index) : ShopListScreen(index) {}

void ShopSkinListScreen::update(int arg) {
    func_0203dae4(data_020f35d0);
    func_ov003_02115570(data_027e0bfc);
    switch (leaving) {
    case 0:
        updateScreen(arg);
        break;
    case 1:
        func_020d0714().ptr->func_020901f8();
        func_020d06f4().ptr->func_020901f8();
        if (data_020ffc44->unk_1D != 0) {
            break;
        }
        if (func_020d0714().ptr->unk_08.ptr->func_0208c558()) {
            break;
        }
        if (func_020d06f4().ptr->unk_08.ptr->func_0208c558()) {
            break;
        }
        if (data_027e0bfc->unk_04.unk_08 > 0 || data_027e0bfc->unk_1C.unk_08 > 0) {
            break;
        }
        switch (nextHow) {
        case 0:
            stateMachine->setNextState(nextScreen);
            break;
        case 1:
            func_020935ac(1, nextScreen, 1);
            break;
        case 2:
            func_020935ac(0, nextScreen, 1);
            break;
        }
        break;
    }
    if (unk_20 != 0) {
        cycleTopBackground();
    }
    func_0211d634();
}

void ShopSkinListScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    ShopListScreen::makeMenus(a, b);
    unk_7C.unk_0C = 2;
}

void ShopSkinListScreen::enter(int arg) {
    FrontEndMenuScreen::enter(arg);
    func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_1C);
    func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_1C, Unk_020069b8_T<Unk_020f3600>(data_ov003_021268a4), 6);
    switch (arg) {
    case 121:
    case 122:
        return;
    }
    Unk_020dd5c8* g = data_020e54c4;
    unk_F0 = g->vf3();
    g->vf2(1);
    g->vf78(1);
    Unk_ov003_0211e1b0_setClear(g, 0x1000, 0x1000, 0x1000, 0);
    func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_04);
    func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_04, Unk_020069b8_T<Unk_020f3600>(data_ov003_021268a8), 3);
    Unk_020dd464_7B8 a(0x148, 0x148, 0x148, 0x1000);
    Unk_020dd464_7B8 b(0x852, 0x852, 0x852, 0x1000);
    Unk_020dd464_7B8 c;
    g->vf48(0, 3, a, b, c);
    VecFx32 dir;
    Unk_ov003_0211e1b0_setDir(&dir, 0, -0x17ff, -0xfff);
    Unk_ov003_0211e1b0_setLight(g, 0, &dir);
    unk_F8 = data_020f35e0->func_0203dc64(0);
    unk_114.func_020443bc("");
    unk_118 = 0;
    unk_11C = 2;
    unk_120 = 0;
    unk_121 = 1;
    unk_124 = 0x37000;
    unk_128 = 0;
    unk_12C = 0;
    unk_130 = 0;
    unk_108.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0)));
    unk_108.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1)));
    unk_108.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 2)));
    onSelectionChanged(selected);
}

void ShopSkinListScreen::leave(int arg) {
    switch (arg) {
    case 121:
    case 122:
        break;
    default: {
        std::string none;
        unk_FC.swap(none);
        std::vector<Unk_020069b8> names;
        unk_108.swap(names);
        if (unk_F8 != 0) {
            unk_F8->func_02057a10(unk_F4);
            Unk_02057d90* l = unk_F8;
            l->unk_14 = 0;
            l->unk_18 = 0;
            l->unk_1C = 255;
            l->unk_20 = 191;
            fx32 aspect = FX_Div(0x100000, 0xc0000);
            unk_F8->unk_28->unk_04 = aspect;
        }
        unk_F8 = 0;
        unk_F4 = 0;
        Unk_020dd5c8* g = data_020e54c4;
        g->vf47(15, 0);
        g->vf53();
        g->vf40();
        Unk_020dd464_7B8 clear(0, 0, 0, 0);
        g->vf9(&clear);
        g->vf2(unk_F0);
        break;
    }
    }
    ShopListScreen::leave(arg);
}

void ShopSkinListScreen::func_0211d940(Unk_020069b8& name, s32 lod, s32 skin) {
    Unk_020dd5c8* g = data_020e54c4;
    if (unk_F4 != 0) {
        unk_F8->func_02057a10(unk_F4);
    }
    g->vf53();
    g->vf40();
    char path[128];
    char lod1[128];
    char wheel[128];
    snprintf(path, 0x80, "cars/%s/%d/lod%dshop", name.func_020444e4(), skin, lod);
    snprintf(lod1, 0x80, "cars/%s/%d/lod%d", name.func_020444e4(), skin, 1);
    snprintf(wheel, 0x80, "cars/%s/lwheel", name.func_020444e4());
    unk_FC = path;
    if (g->vf31(Unk_020069b8_T<Unk_020f35f0>(path))) {
        unk_F4 = new (data_020f56f4) elVisual3d();
        ShopBlockListScreen::func_020cff7c(unk_F4, Unk_020069b8_T<Unk_020f35f0>(path));
        unk_F4->unk_08 = 14;
        unk_F8->func_02057ba4(unk_F4);
        unk_F8->func_020578f0();
        g->vf52(Unk_020069b8_T<Unk_020f35f0>(lod1), 1);
        g->vf52(Unk_020069b8_T<Unk_020f35f0>(wheel), 1);
        g->vf33(Unk_020069b8_T<Unk_020f35f0>(path), FALSE);
    } else {
        unk_F4 = 0;
    }
}

void ShopSkinListScreen::func_0211d634() {
    if (unk_120 && !data_020ffc44->unk_1D) {
        unk_120 = 0;
        func_0211d940(unk_114, unk_118, unk_EC);
        unk_11C = unk_E8;
        func_0211d634();
        func_02091a58(data_020ffc44, 1, 1, 0xf6);
    }
    Unk_020538ec* cam = data_020f35e0->func_0203dc64(0)->unk_28;
    VecFx32 eye;
    eye.x = data_ov003_021218e8[unk_E8].dist;
    eye.y = 0;
    eye.z = 0;
    MtxFx43 m;
    fx32 a = unk_128;
    MTX_RotY43(&m, FX_SinIdx(Unk_ov003_0211e1b0_idx(a)), FX_CosIdx(Unk_ov003_0211e1b0_idx(a)));
    MTX_MultVec43(&eye, &m, &eye);
    // REVISIT: a copy of the vector onto itself is in the ROM here, as in the vehicle select.
    eye = eye;
    eye.y = unk_12C + 0x1333;
    cam->func_0205383c(unk_124);
    Unk_ov003_0211e1b0_lookAt(cam, &eye, this);
    unk_130 = 0;
    unk_128 += 41;
    if (unk_130 < 0x800) {
        unk_130 = 0x800;
    }
    if (unk_128 >= 0x6488) {
        unk_128 -= 0x6488;
    }
    if (unk_128 < 0) {
        unk_128 += 0x6488;
    }
    fx32 h = unk_12C;
    unk_12C = h + FX_MulInline(unk_130 - h, 0xf33);
    Unk_020dd5c8* g = data_020e54c4;
    VecFx32 f;
    Unk_ov003_0211e1b0_setDir(&f, cam->unk_28._20, 0, cam->unk_28._22);
    VecFx32 d0;
    Unk_ov003_0211e1b0_setDir(&d0, f.x, -0x1665, f.z);
    Unk_ov003_0211e1b0_setLightC(g, 0, &d0, 0xfd7, 0xfae, 0xfae, 0x1000);
    VecFx32 s;
    Unk_ov003_0211e1b0_setDir(&s, cam->unk_28._20, 0, cam->unk_28._22);
    VecFx32 d1;
    Unk_ov003_0211e1b0_setDir(&d1, s.z, -0x2ccc, s.x);
    Unk_ov003_0211e1b0_setLightC(g, 1, &d1, 0x59a, 0x59a, 0x59a, 0x59a);
}

// Asks for the skin of item i of the car unk_E8 (as the car viewer's func_0210df58).
static inline void Unk_ov003_0211e1b0_ask(ShopSkinListScreen* self, const Unk_020069b8& name, s32 lod, s32 skin) {
    self->unk_114 = name;
    self->unk_118 = lod;
    self->unk_EC = skin;
    if (!self->unk_121) {
        func_02091954(data_020ffc44, 0x1000, 0, 1, 1, 0xf6, 0xf6);
        self->unk_120 = 1;
    } else {
        self->func_0211d940(self->unk_114, self->unk_118, self->unk_EC);
    }
    self->unk_121 = 0;
}

void ShopSkinListScreen::onSelectionChanged(int i) {
    unk_EC = i + 6;
    Unk_ov003_0211e1b0_ask(this, unk_108[unk_E8], unk_118, unk_EC);
}
