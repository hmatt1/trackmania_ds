// 0x020cf7e8..0x020d0ac0 (.text), 0x020e4ef4..0x020e50b0 (.data): one translation unit, ARM code then Thumb code.
//
// Unk_020d0734, the screen with "ShopMenuTitle" (vf27, an inline function of its base): derived from overlay 3's
// Unk_ov003_02118444 (src/unk_ov003_0211fbb0.h); overlay 3's 0x021189b4, 0x021187ec and 0x02118624 derive from it
// (src/unk_02042a10.cpp). It shows a model of the item at index unk_EC of record unk_E8 (vf22): its file is
// "Tracks/<func_02094b80(unk_E8)>/<unk_FC[unk_EC]>", where unk_FC maps numbers to names read from the script
// "screens/<...>/TrackPieceLayout" (the "TopFolder" table and the tables it names, func_020cf998). func_020cfb40
// turns the model (unk_F4, in the layer unk_F8) every frame. vf3 sets the backgrounds, the lights and the camera.
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0, then its bases' vf27, vf21, vf23),
// then its Thumb functions in the reverse of their order here (with the copies of the inline ARM functions after
// their first user), then the map's code.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <map>

#define UNK_OV003_0211FBB0_GETTERS
#include "unk_0208a960.h"
#include "unk_020065f0.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"
#include "unk_020935ac.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it): two parts the overlay's functions take (the
// top and the bottom screen's backgrounds?), whose unk_08 the screen waits for.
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

// What func_020bce94 returns (four numbers in thousandths of a unit).
struct Unk_020bce94_Rec {
    u8 unk_00[0x0C];
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
};

// REVISIT: a stand-in, as Unk_02097188_NcgrKey in src/unk_02095904.cpp: the ROM builds the backgrounds' keys
// through the key's base-object constructor (C2, 0x020439ac).
struct Unk_020cf7e8_BgKey : Unk_020069b8_T<Unk_020f3600> {
    Unk_020cf7e8_BgKey(const char* str) : Unk_020069b8_T<Unk_020f3600>(str) {}
};

extern "C" {
extern Unk_027e0bfc* data_027e0bfc;

const char* func_02094b80(s32 n);
Unk_020bce94_Rec* func_020bce94(Unk_020ffd2c* s, s32 a, s32 b);
void func_0203dae4(Unk_020f35d0* p);
void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);

// data_027e0bfc's functions (overlay 3, ARM)
void func_ov003_02115570(Unk_027e0bfc* o);
void func_ov003_021159f8(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg);
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_020069b8_T<Unk_020f3600>& key, int n);
}


// ---- the unit ----

struct Unk_020d0734 : Unk_ov003_02118444 {
    s32 unk_E8;
    s32 unk_EC;
    u32 unk_F0;
    Unk_0203fb84_T<elVisual3d> unk_F4;
    Unk_0203fb84_T<Unk_02057d90> unk_F8;
    std::map<int, std::string> unk_FC;
    u8 unk_108;
    u8 unk_109;
    VecFx32 unk_10C;
    fx32 unk_118;
    fx32 unk_11C;
    fx32 unk_120;
    fx32 unk_124;
    fx32 unk_128;
    fx32 unk_12C;
    fx32 unk_130;
    fx32 unk_134;

    Unk_020d0734(u32 index);
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_020d0734() {}
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return 0; }
    virtual const char* vf11() { return 0; }
    virtual void vf22(int i);

    void func_020cf998(Unk_02060598_Obj* obj, const char* name);
    void func_020cfb40();
    void func_020cfce8(int id);
    // REVISIT: an inline ARM function (its copy 0x020cff7c follows its first user) setting the model's key; whose
    // it was in the original is not known. The key by value keeps the compiler from inlining it, as in the ROM.
    static void func_020cff7c(elVisual3d* v, Unk_020069b8_T<Unk_020f35f0> key) { v->unk_1C = key; }
};

#include <nitro/codereset.h>

extern "C" {
const char* data_020e4ef4 = "FrontEnd/Screen/BlankTopBG_1Bit";
const char* data_020e4ef8 = "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit";
}

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_0205383c.cpp (a bool, so
// that the sine's and the cosine's copies each test the sign).
static inline int Unk_radToIdx(fx32 rad) {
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

// REVISIT: stand-ins for what vf3 does through inline functions (their locals come after vf3's own on the stack):
// the clear colour, a light (its direction normalized, (0, 0, 1) when zero, as src/unk_020567e0.cpp's vector does)
// and the camera's matrix.
static inline void Unk_setClear(Unk_020dd5c8* g, fx32 r, fx32 gg, fx32 b, fx32 a) {
    Unk_020dd464_7B8 c(r, gg, b, a);
    g->vf9(&c);
}

static inline void Unk_setDir(VecFx32* v, fx32 x, fx32 y, fx32 z) {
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

static inline void Unk_setLight(Unk_020dd5c8* g, int i, const VecFx32* dir) {
    Unk_020dd464_7B8 color;
    g->vf10(i, dir, &color);
}

static inline void Unk_lookAt(Unk_020538ec* cam, const VecFx32* eye) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, 0x1333, 0);
    func_01ff9748(&cam->unk_28, eye, &at, &up);
}

// REVISIT: a stand-in. vf3 has this function's code in it (its locals after vf3's own on the stack); defined after
// func_020cfce8, it puts its strings before func_020cfce8's in the pool, as in the ROM (the compiler takes the
// literals in the reverse of the functions' order). Not inline: an inline function's literals are not in the pool.
// The copy the compiler also makes of it is not called, and the link drops it.
static void Unk_020cf7e8_layout(Unk_020d0734* self, const char* name);

Unk_020d0734::Unk_020d0734(u32 index) : Unk_ov003_02118444(index) {}

void Unk_020d0734::vf4(int arg) {
    func_0203dae4(data_020f35d0);
    func_ov003_02115570(data_027e0bfc);
    switch (unk_14) {
    case 0:
        vf7(arg);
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
        switch (unk_18) {
        case 0:
            data_020f3634->func_020429e8(unk_1C);
            break;
        case 1:
            func_020935ac(1, unk_1C, 1);
            break;
        case 2:
            func_020935ac(0, unk_1C, 1);
            break;
        }
        break;
    }
    if (unk_20 != 0) {
        vf14();
    }
    func_020cfb40();
}

void Unk_020d0734::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_02118444::vf8(a, b);
    unk_88 = 2;
}

void Unk_020d0734::vf3(int arg) {
    Unk_ov003_0211113c::vf3(arg);
    func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_1C);
    func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_1C, Unk_020cf7e8_BgKey(data_020e4ef8), 6);
    switch (arg) {
    case 121:
    case 122:
        return;
    }
    Unk_020dd5c8* g = data_020e54c4;
    unk_F0 = g->vf3();
    g->vf2(1);
    g->vf78(1);
    Unk_setClear(g, 0x1000, 0x1000, 0x1000, 0);
    func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_04);
    func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_04, Unk_020cf7e8_BgKey(data_020e4ef4), 3);
    Unk_020dd464_7B8 a(0x47b, 0x47b, 0x47b, 0x1000);
    Unk_020dd464_7B8 b(0x852, 0x852, 0x852, 0x1000);
    Unk_020dd464_7B8 c;
    g->vf48(1, 12, a, b, c);
    VecFx32 dir;
    Unk_setDir(&dir, 0, -0x17ff, -0xfff);
    Unk_setLight(g, 2, &dir);
    unk_F8 = data_020f35e0->func_0203dc64(0);
    unk_F4 = 0;
    unk_108 = 0;
    unk_109 = 1;
    unk_118 = 0x1000;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    unk_128 = 0x37000;
    unk_12C = 0;
    unk_130 = 0;
    unk_134 = 0;
    VecFx32 eye;
    eye.x = 0x519a;
    eye.y = 0x2b33;
    eye.z = 0;
    Unk_020538ec* cam = data_020f35e0->func_0203dc64(0)->unk_28;
    cam->func_0205383c(unk_128);
    Unk_lookAt(cam, &eye);
    const char* name = func_02094b80(unk_E8);
    Unk_020cf7e8_layout(this, name);
    char batch[128];
    snprintf(batch, 128, "Tracks/%s/textureBatch", name);
    g->vf33(Unk_020069b8_T<Unk_020f35f0>(batch), FALSE);
    g->vf52(Unk_020069b8_T<Unk_020f35f0>(batch), 1);
    vf22(unk_5C);
}

void Unk_020d0734::vf5(int arg) {
    switch (arg) {
    case 121:
    case 122:
        break;
    default: {
        unk_FC.clear();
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
    Unk_ov003_02118444::vf5(arg);
}

void Unk_020d0734::func_020cfce8(int id) {
    Unk_020dd5c8* g = data_020e54c4;
    if (unk_F4 != 0) {
        unk_F8->func_02057a10(unk_F4);
    }
    g->vf40();
    const char* name = func_02094b80(unk_E8);
    Unk_020bce94_Rec* r = func_020bce94(data_020ffd2c, unk_E8, unk_5C);
    unk_118 = (int)((double)(r->unk_0C << 12) + 0.5) / 1000;
    unk_11C = (int)((double)(r->unk_10 << 12) + 0.5) / 1000;
    unk_120 = (int)((double)(r->unk_18 << 12) + 0.5) / 1000;
    unk_124 = (int)((double)(r->unk_14 << 12) + 0.5) / 1000;
    char path[256];
    snprintf(path, 0x100, "Tracks/%s/%s", name, unk_FC[id].c_str());
    if (g->vf31(Unk_020069b8_T<Unk_020f35f0>(path))) {
        unk_F4 = new (data_020f56f4) elVisual3d();
        func_020cff7c(unk_F4, Unk_020069b8_T<Unk_020f35f0>(path));
        unk_F4->unk_08 = 14;
        fx32 s = unk_118;
        VEC_Set((VecFx32*)&unk_F4->unk_50, s, s, s);
        unk_F8->func_02057ba4(unk_F4);
        unk_F8->func_020578f0();
        g->vf33(Unk_020069b8_T<Unk_020f35f0>(path), FALSE);
        g->vf54(Unk_020069b8_T<Unk_020f35f0>(path), &unk_10C);
    } else {
        unk_F4 = 0;
    }
}

static void Unk_020cf7e8_layout(Unk_020d0734* self, const char* name) {
    if (self->unk_FC.size() == 0) {
        char path[200];
        snprintf(path, 200, "screens/%s/TrackPieceLayout", name);
        Unk_02060598_Ptr obj = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(path));
        self->func_020cf998(obj.ptr, "TopFolder");
    }
}

void Unk_020d0734::func_020cfb40() {
    if (unk_108 != 0 && data_020ffc44->unk_1D == 0) {
        func_020cfce8(unk_EC);
        unk_108 = 0;
        func_02091a58(data_020ffc44, 1, 1, 246);
    }
    MtxFx43 m;
    fx32 a = unk_12C;
    MTX_RotY43(&m, FX_SinIdx(Unk_radToIdx(a)), FX_CosIdx(Unk_radToIdx(a)));
    fx32 z = unk_11C;
    fx32 x = unk_120;
    VecFx32 v;
    v.x = x;
    v.y = 0;
    v.z = z;
    MTX_MultVec33(&v, (MtxFx33*)&m, &v);
    elVisual3d* p = unk_F4;
    if (p != 0) {
        fx32 b = unk_12C;
        MtxFx43* pm = &p->unk_20;
        MTX_RotY43(pm, FX_SinIdx(Unk_radToIdx(b)), FX_CosIdx(Unk_radToIdx(b)));
        unk_F4->unk_20._30 += v.x;
        unk_F4->unk_20._32 += v.z;
        unk_F4->unk_20._31 += unk_124;
    }
    unk_12C += 41;
}

void Unk_020d0734::vf22(int i) {
    unk_EC = unk_64[i].unk_14 >> 3;
    int id = unk_EC;
    unk_EC = id;
    if (unk_109 == 0) {
        func_02091954(data_020ffc44, 0x1000, 0, 1, 1, 246, 246);
        unk_108 = 1;
    } else {
        func_020cfce8(id);
    }
    unk_109 = 0;
}

void Unk_020d0734::func_020cf998(Unk_02060598_Obj* obj, const char* name) {
    Unk_02053a78 table = obj->getGlobal(name);
    if (table.isNil()) {
        return;
    }
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 v = table.get(key);
        if (v.isNil()) {
            return;
        }
        v.getNumber(0);
        if (v.getType(1) == 3) {
            func_020cf998(obj, v.getString(1));
        } else if (v.getType(1) == 4) {
            Unk_02053a78 t = v.get(1);
            int id = (int)strtod(t.getString(0), NULL);
            const char* def = t.getString(4);
            const char* s = NULL;
            if (t.inRange(5)) {
                s = t.getString(5);
                if (s[0] == 0) {
                    s = NULL;
                }
            }
            if (s != NULL) {
                unk_FC[id] = s;
            } else {
                unk_FC[id] = def;
            }
        }
    }
}
