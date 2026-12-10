// 0x0209f8cc..0x020a0350 (.text), 0x020e1dd0..0x020e1e68 (.data): one translation unit, all ARM code.
//
// Unk_020a0210, a particle system (Unk_02077374_Sys, src/unk_02077390.h) that draws a text, one quad for each
// character, centred on a position and facing the camera. It is the twin of Unk_020cf6a8 (src/unk_020cf094.cpp),
// which draws the same kind of text as one quad: the same members, constructor and func_020a0004 (the alpha and
// the size from the distance between the camera of view 0 and a position), and only vf3 differs. The texture is
// "network/font", 16 by 16 characters of 16 texels. As the first object in link order with a class whose virtual
// base is at 40, it has the link's copy of the construction vtable _ZTV16Unk_02077374_Sys__12Unk_020065f0_at_40.
// The functions come in the reverse of their order here, then the virtual base thunks.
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

struct Unk_020a0210 : Unk_02077374_Sys {
    u8 unk_14[12];
    fx32 unk_20;
    u8 unk_24;  // the polygon id
    u8 unk_25;  // the alpha, 0 to 31
    u8 unk_26;  // the text's length

    Unk_020a0210(const u8* text, u8 id);
    virtual ~Unk_020a0210();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual void vf3(VecFx32* right, VecFx32* up);
    virtual BOOL vf4();

    void func_020a0004(VecFx32* pos);
};

Unk_020a0210::Unk_020a0210(const u8* text, u8 id) {
    unk_24 = id;
    unk_25 = 0;
    unk_26 = func_0208a390((const char*)text);
    for (u8 i = 0; i < unk_26; i++) {
        unk_14[i] = *text++;
    }
    unk_14[unk_26] = 0;
    data_020f3630->vf8(unk_14);
    data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>("network/font"), 0);
}

Unk_020a0210::~Unk_020a0210() {}

void Unk_020a0210::func_020a0004(VecFx32* pos) {
    fx32 d = VEC_Distance((VecFx32*)&data_020f35e0->func_0203dc64(0)->unk_28->unk_28.m[3], pos);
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

void Unk_020a0210::vf0(u32 frame) {}

// REVISIT: FX_MUL through an inline function: written as nested FX_MUL macros the second multiply comes out with
// its operands the other way round (smull lo, hi, w, t; the ROM has t, w and a new register for the low word).
inline fx32 Unk_020a0210_mul(fx32 a, fx32 b) {
    return FX_MUL(a, b);
}

void Unk_020a0210::vf3(VecFx32* right, VecFx32* up) {
    if (unk_25 == 0) {
        return;
    }
    // REVISIT: the locals are declared first and in this order because the order decides the registers and the
    // stack slots: i before everything (r3, where it is also the high word of the 64-bit 0x8cd), the steps before
    // the corners, and p and s0 before the corners (sp+0 and sp+4).
    int i;
    fx32 s;
    fx32 rx, ry, rz;
    fx32 ux, uy, uz;
    fx32 gx, gy, gz;
    u8* p;
    fx32 s0;
    fx32 ax, ay, az;
    fx32 bx, by, bz;
    fx32 cx, cy, cz;
    fx32 dx, dy, dz;
    int n;
    fx32 hx, hy, hz;
    int c;
    fx32 t0;
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, unk_24, unk_25, 0);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(0x7fff);
    s = unk_20;
    rx = Unk_020a0210_mul(Unk_020a0210_mul(right->x, 0x400), s);
    ry = Unk_020a0210_mul(Unk_020a0210_mul(right->y, 0x400), s);
    rz = Unk_020a0210_mul(Unk_020a0210_mul(right->z, 0x400), s);
    ux = Unk_020a0210_mul(Unk_020a0210_mul(up->x, 0x400), s);
    uy = Unk_020a0210_mul(Unk_020a0210_mul(up->y, 0x400), s);
    uz = Unk_020a0210_mul(Unk_020a0210_mul(up->z, 0x400), s);
    ax = (ux >> 1) - (rx >> 1);
    ay = (uy >> 1) - (ry >> 1);
    az = (uz >> 1) - (rz >> 1);
    bx = ax + rx;
    by = ay + ry;
    bz = az + rz;
    cx = bx - ux;
    cy = by - uy;
    cz = bz - uz;
    dx = ax - ux;
    dy = ay - uy;
    dz = az - uz;
    ay += 0xc00;
    by += 0xc00;
    cy += 0xc00;
    dy += 0xc00;
    // The step from one character to the next. REVISIT: 0x8cd is unsigned: the ROM multiplies 64 by 64 bits
    // (umull and two mla) where a signed constant gives smull.
    gx = FX_MUL(rx, 0x8cdu);
    gy = FX_MUL(ry, 0x8cdu);
    gz = FX_MUL(rz, 0x8cdu);
    n = unk_26 / 2;
    for (i = 0; i < n; i++) {
        ax += gx;
        ay += gy;
        az += gz;
        bx += gx;
        by += gy;
        bz += gz;
        cx += gx;
        cy += gy;
        cz += gz;
        dx += gx;
        dy += gy;
        dz += gz;
    }
    // Half a step more: the text is centred on the position.
    hz = FX_MUL(gz, 0x800);
    hy = FX_MUL(gy, 0x800);
    hx = FX_MUL(gx, 0x800);
    ax += hx;
    ay += hy;
    az += hz;
    bx += hx;
    by += hy;
    bz += hz;
    cx += hx;
    cy += hy;
    cz += hz;
    dx += hx;
    dy += hy;
    dz += hz;
    for (p = unk_14; *p != 0; p++) {
        c = *p;
        s0 = (fx32)(0.5 + (s8)(c % 16) * FX32_ONE) << 4;
        t0 = (fx32)(0.5 + (s8)(c >> 4) * FX32_ONE) << 4;
        G3_TexCoord(s0 + 16 * FX32_ONE, t0);
        G3_Vtx(ax, ay, az);
        G3_TexCoord(s0, t0);
        G3_Vtx(bx, by, bz);
        G3_TexCoord(s0, t0 + 16 * FX32_ONE);
        G3_Vtx(cx, cy, cz);
        G3_TexCoord(s0 + 16 * FX32_ONE, t0 + 16 * FX32_ONE);
        G3_Vtx(dx, dy, dz);
        ax -= gx;
        ay -= gy;
        az -= gz;
        bx -= gx;
        by -= gy;
        bz -= gz;
        cx -= gx;
        cy -= gy;
        cz -= gz;
        dx -= gx;
        dy -= gy;
        dz -= gz;
    }
    G3_End();
}

BOOL Unk_020a0210::vf1() {
    return TRUE;
}

BOOL Unk_020a0210::vf4() {
    return unk_25 == 0;
}
