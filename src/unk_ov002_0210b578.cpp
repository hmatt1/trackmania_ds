// Overlay 2, 0x0210b578..0x0210bdfc (.text), 0x0212d084..0x0212d138 (.data), 0x0212c278..0x0212c2b4 (.init),
// 0x0212c720..0x0212c724 (.ctor), 0x0212e500..0x0212e518 (.bss): one translation unit, all ARM code.
//
// Unk_ov002_0210ba58 (0x6c bytes): a car wheel's fine smoke particle emitter (src/unk_ov002_0210bdfc.cpp's
// Unk_0210d6a4::unk_3C[4]). It inherits Unk_02077374_Sys (with virtual base Unk_020065f0 at +0x64) and manages 4
// particles ("particles/finesmoke").
// The functions come in the reverse of their order here.
#include <nitro.h>
#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020578d4.h"
#include "unk_0205d1ac.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

extern "C" Unk_020fbef4 data_020fc0ec;

struct Unk_027e0bb8 {
    u8 unk_00[0x3c];
    fx32 unk_3C;
    fx32 unk_40;
    fx32 unk_44;
};

extern "C" Unk_027e0bb8* data_027e0bb8;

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

    static void* operator new(size_t size) { return func_0207a784(&data_020fc0ec, size, size); }
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc0ec, p, size, size); }
};

extern "C" void func_ov002_0210af48(elVisualParticle* p, Unk_020069b8_T<Unk_020f35f0> key);

// ---- the unit ----

struct Unk_ov002_0210b578_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_ov002_0210b578_Vec() {}
    Unk_ov002_0210b578_Vec(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    Unk_ov002_0210b578_Vec(const Unk_ov002_0210b578_Vec& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_ov002_0210b578_Vec& operator=(const Unk_ov002_0210b578_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
typedef Unk_ov002_0210b578_Vec Vec;

static const char* data_ov002_0212d084 = "particles/finesmoke";
static Vec data_ov002_0212e50c(-0x199, 0, -0x199);
static Vec data_ov002_0212e500(0x19a, 0x19a, 0x19a);

struct Unk_ov002_0210ba58_Item {
    Vec pos;
    u8 age;
    Unk_ov002_0210ba58_Item() : age(0) {}
};

struct Unk_ov002_0210ba58 : Unk_02077374_Sys {
    Unk_ov002_0210ba58_Item unk_14[4];
    Unk_0205d338 unk_54;
    s32 unk_58;
    s32 unk_5C;
    u32 unk_60;

    Unk_ov002_0210ba58();
    virtual ~Unk_ov002_0210ba58();
    virtual void vf0(u32 frame);
    virtual BOOL vf4();
};

extern "C" {
elVisualParticle* func_ov002_0210b58c(Unk_ov002_0210ba58* self);
void func_ov002_0210b680(Unk_ov002_0210ba58* self);
void func_ov002_0210b7b4(Unk_ov002_0210ba58* self);
void func_ov002_0210b7e4(Unk_ov002_0210ba58* self, Vec vel, BOOL on);
}

static inline GXRgb makeColor(fx32 r, fx32 g, fx32 b) {
    return (r / 132) | ((g / 132) << 5) | ((b / 132) << 10);
}

Unk_ov002_0210ba58::Unk_ov002_0210ba58() : unk_58(0), unk_5C(0), unk_60(0) {
    Unk_027e0bb8* env = data_027e0bb8;
    fx32 r = env->unk_3C;
    fx32 g = env->unk_40;
    fx32 b = env->unk_44;
    fx32 d = 0;
    if (r >= g && r >= b) {
        d = FX32_ONE - r;
    } else if (g >= r && g >= b) {
        d = FX32_ONE - g;
    } else if (b >= r && b >= g) {
        d = FX32_ONE - b;
    }
    r += d;
    g += d;
    b += d;

    unk_04.resize(4);
    for (u32 i = 0; i < 4; i++) {
        Unk_02077374_P& p = unk_04[i];
        unk_14[i].age = 0;
        p.visible = 0;
        p.u0 = p.v0 = 0;
        p.u1 = p.v1 = FX32_ONE;
        fx32 cb = (fx32)(((fx64)b * unk_54.func_0205d2dc(0xee1, 0xfd7) + 0x800) >> 12);
        fx32 cg = (fx32)(((fx64)g * unk_54.func_0205d2dc(0xee1, 0xfd7) + 0x800) >> 12);
        fx32 cr = (fx32)(((fx64)r * unk_54.func_0205d2dc(0xee1, 0xfd7) + 0x800) >> 12);
        p.color = GX_RGB(cr / 132, cg / 132, cb / 132);
        p.angle = 0;
        p.polyid = i + 10;
    }

    data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>(data_ov002_0212d084), FALSE);
}

Unk_ov002_0210ba58::~Unk_ov002_0210ba58() {}

void Unk_ov002_0210ba58::vf0(u32 frame) {}

void func_ov002_0210b7e4(Unk_ov002_0210ba58* self, Vec vel, BOOL on) {
    if (on) {
        func_ov002_0210b680(self);
    }
    if (self->unk_60 == 0) {
        return;
    }
    vel.x = FX_Mul(vel.x, 0x66);
    vel.y = FX_Mul(vel.y, 0x66);
    vel.z = FX_Mul(vel.z, 0x66);
    for (u32 i = 0; i < 4; i++) {
        Unk_ov002_0210ba58_Item& item = self->unk_14[i];
        Unk_02077374_P& p = self->unk_04[i];
        if (!p.visible) {
            continue;
        }
        if (p.size > 0x3800 || p.alpha < 2) {
            p.visible = 0;
            self->unk_60 &= ~(1 << i);
        } else {
            if (item.age % 3 == 0) {
                p.alpha--;
            }
            item.pos.x -= vel.x;
            item.pos.y -= vel.y;
            item.pos.z -= vel.z;
            p.x = item.pos.x;
            p.y = item.pos.y;
            p.z = item.pos.z;
            p.size += 197;
        }
        item.age++;
    }
}

void func_ov002_0210b7b4(Unk_ov002_0210ba58* self) {
    for (u32 i = 0; i < 4; i++) {
        self->unk_04[i].visible = 0;
    }
    self->unk_60 = 0;
}

void func_ov002_0210b680(Unk_ov002_0210ba58* self) {
    self->unk_5C++;
    if (self->unk_5C < 10) {
        return;
    }
    s32 idx = self->unk_58;
    Unk_ov002_0210ba58_Item& item = self->unk_14[idx];
    Unk_02077374_P& p = self->unk_04[idx];
    item.pos = Vec(self->unk_54.func_0205d2dc(data_ov002_0212e50c.x, data_ov002_0212e500.x),
                   self->unk_54.func_0205d2dc(data_ov002_0212e50c.y, data_ov002_0212e500.y),
                   self->unk_54.func_0205d2dc(data_ov002_0212e50c.z, data_ov002_0212e500.z));
    item.pos.y -= 0x266;
    item.age = item.pos.x & 15;
    p.x = item.pos.x;
    p.y = item.pos.y;
    p.z = item.pos.z;
    p.size = 205;
    p.visible = 1;
    p.alpha = 21;
    self->unk_60 |= 1 << self->unk_58;
    self->unk_58 = (self->unk_58 + 1) % 4;
    self->unk_5C = 0;
}

elVisualParticle* func_ov002_0210b58c(Unk_ov002_0210ba58* self) {
    elVisualParticle* v = new elVisualParticle();
    v->unk_18 = self;
    func_ov002_0210af48(v, Unk_020069b8_T<Unk_020f35f0>(data_ov002_0212d084));
    Vec* s = (Vec*)&v->unk_28;
    s->x = FX32_ONE;
    s->y = FX32_ONE;
    s->z = FX32_ONE;
    v->unk_10 = 1;
    return v;
}

BOOL Unk_ov002_0210ba58::vf4() {
    return unk_60 == 0;
}
