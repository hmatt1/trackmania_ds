// 0x020cf094..0x020cf7e8 (.text), 0x020e4e98..0x020e4ef4 (.data): one translation unit, all ARM code.
//
// Unk_020cf6a8, a particle system (Unk_02077374_Sys, src/unk_02077390.h) that draws one quad: overlay 2 creates it
// (0x0210e326, with a text and a polygon id) and calls func_020cf49c with a position (0x0210cac8). The quad's size
// and alpha follow the distance from the camera of layer 0 to that position; the texture is "network/font". The
// functions come in the reverse of their order here, then the virtual base thunks.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02077390.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_0208a960.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the system settings object (src/unk_0207a998.cpp has the class); only the slot used here is declared.
struct Unk_020f3630 {
    virtual void vf0();
    virtual void vf1();
    virtual u32 vf2() = 0;
    virtual void vf3(u32 language) = 0;
    virtual u16* vf4() = 0;
    virtual u8* vf5() = 0;
    virtual void vf6(u32* year, u32* month, u32* day) = 0;
    virtual void vf7(u32* hour, u32* minute, u32* second) = 0;
    virtual void vf8(u8* s) = 0;  // the nickname as 8-bit characters
};
extern Unk_020f3630* data_020f3630;

// ---- the unit ----

struct Unk_020cf6a8 : Unk_02077374_Sys {
    u8 unk_14[12];
    fx32 unk_20;
    u8 unk_24;  // the polygon id
    u8 unk_25;  // the alpha, 0 to 31
    u8 unk_26;  // the text's length

    Unk_020cf6a8(const u8* text, u8 id);
    virtual ~Unk_020cf6a8();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual void vf3(VecFx32* right, VecFx32* up);
    virtual BOOL vf4();

    void func_020cf49c(VecFx32* pos);
};

Unk_020cf6a8::Unk_020cf6a8(const u8* text, u8 id) {
    unk_24 = id;
    unk_25 = 0;
    unk_26 = func_0208a390((const char*)text);
    for (u8 i = 0; i < unk_26; i++) {
        unk_14[i] = *text++;
    }
    unk_14[unk_26] = 0;
    data_020f3630->vf8(unk_14);
    graphicsManager->loadModel(NameId<GraphicsNames>("network/font"), 0);
}

Unk_020cf6a8::~Unk_020cf6a8() {}

void Unk_020cf6a8::func_020cf49c(VecFx32* pos) {
    fx32 d = VEC_Distance((VecFx32*)&data_020f35e0->func_0203dc64(0)->camera->matrix.m[3], pos);
    if (unk_25 != 0 && (d > 0x37000 || d < 0x4b33)) {
        unk_25--;
    } else {
        unk_25++;
    }
    if (unk_25 > 0x1f) {
        unk_25 = 0x1f;
    }
    if (d > 0x37000) {
        d = 0x37000;
    }
    unk_20 = d - 0x4b33;
    unk_20 = FX_MUL(unk_20, 0x28f);
    unk_20 += 0xff8;
    unk_20 >>= 1;
}

void Unk_020cf6a8::vf0(u32 frame) {}

// REVISIT: FX_MUL through an inline function: written as nested FX_MUL macros the second multiply comes out with
// its operands the other way round (smull lo, hi, w, t; the ROM has t, w and a new register for the low word).
inline fx32 Unk_020cf6a8_mul(fx32 a, fx32 b) {
    return FX_MUL(a, b);
}

void Unk_020cf6a8::vf3(VecFx32* right, VecFx32* up) {
    if (unk_25 == 0) {
        return;
    }
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, unk_24, unk_25, 0);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(0x7fff);
    fx32 s = unk_20;
    fx32 w = FX_MUL((fx32)(unk_26 / 2 * FX32_ONE + 0.5), FX_MUL(s, 0x1800));
    fx32 rx = Unk_020cf6a8_mul(Unk_020cf6a8_mul(right->x, 0x400), w);
    fx32 ry = Unk_020cf6a8_mul(Unk_020cf6a8_mul(right->y, 0x400), w);
    fx32 rz = Unk_020cf6a8_mul(Unk_020cf6a8_mul(right->z, 0x400), w);
    fx32 h = FX_MUL(s, 0x119a);
    fx32 ux = Unk_020cf6a8_mul(Unk_020cf6a8_mul(up->x, 0x400), h);
    fx32 uy = Unk_020cf6a8_mul(Unk_020cf6a8_mul(up->y, 0x400), h);
    fx32 uz = Unk_020cf6a8_mul(Unk_020cf6a8_mul(up->z, 0x400), h);
    G3_TexCoord(64 * FX32_ONE, 0);
    fx32 ax = (ux >> 1) - (rx >> 2);
    fx32 ay = (uy >> 1) - (ry >> 2);
    fx32 az = (uz >> 1) - (rz >> 2);
    fx32 bx = ax + rx;
    fx32 by = ay + ry;
    fx32 bz = az + rz;
    fx32 dx = ax - ux;
    fx32 dy = ay - uy;
    fx32 dz = az - uz;
    fx32 cx = bx - ux;
    fx32 cy = by - uy;
    fx32 cz = bz - uz;
    G3_Vtx(ax, ay + 0xc00, az);
    G3_TexCoord(0, 0);
    G3_Vtx(bx, by + 0xc00, bz);
    G3_TexCoord(0, 32 * FX32_ONE);
    G3_Vtx(cx, cy + 0xc00, cz);
    G3_TexCoord(64 * FX32_ONE, 32 * FX32_ONE);
    G3_Vtx(dx, dy + 0xc00, dz);
    G3_End();
}

BOOL Unk_020cf6a8::vf1() {
    return TRUE;
}

BOOL Unk_020cf6a8::vf4() {
    return unk_25 == 0;
}
