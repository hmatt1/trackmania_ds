// Overlay 2, 0x02111d04..0x021125a8 (.text), 0x0212b738..0x0212b754 (.rodata), 0x0212d3ac..0x0212d3f0 (.data):
// one translation unit, all ARM code.
//
// Unk_ov002_02112538 (0x3b4 bytes), the player another console drives in a network race, derived from
// Unk_ov002_02110e00: func_ov002_02111d54 unpacks received states into a ring of 16, func_ov002_02111f44 moves the
// player once a frame, vf9 turns the car's wheels by unk_D0, vf8 resets the ring, vf2 reads the wheels' places,
// vf13 does nothing, func_ov002_02111d04 puts the player at its start place.
// See docs/2026-12-10_object_ov002_02111d04_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

// The vehicles' settings (src/unk_020a863c.cpp); only func_020a8700 is called here.
struct Unk_020ffca8 {
    void func_020a8700(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear, s32* a, s32* b);
};

extern "C" {
extern Unk_020ffca8* data_020ffca8;

MtxFx43* func_ov002_021108fc(Unk_ov002_02110e00* p);
void func_ov002_0210cbcc(Unk_ov002_02110e00_Car* car, BOOL on);
void func_ov002_0210cb80(Unk_ov002_02110e00_Car* car, BOOL on);
#ifndef NONMATCHING
void _ZN18Unk_ov002_02110e0019func_ov002_02110bd8EPK7MtxFx43();
#endif
}

// ---- the unit ----

// A state received: the position, two direction vectors and the flags (Unk_020f3618_14 unpacked).
struct Unk_ov002_02112538_State {
    fx32 unk_00;  // position
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;  // the second row of the transform
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;  // the third row
    fx32 unk_1C;
    fx32 unk_20;
    u32 unk_24;  // the flags (bits 0..7 a counter)
    u8 unk_28;   // set: received, not used yet
    u8 unk_29;   // set: the directions are new

    Unk_ov002_02112538_State() : unk_28(0), unk_29(0) {}
};

struct Unk_ov002_02112538 : Unk_ov002_02110e00 {
    Unk_020738a0_Vec unk_B4;  // the front wheels' place
    Unk_020738a0_Vec unk_C0;  // the rear wheels'
    s32 unk_CC;  // the wheels' angle (0 to 2 pi)
    s32 unk_D0;  // its step per frame
    s32 unk_D4;  // the ring's slot for this frame
    s32 unk_D8;  // the last counter received
    s32 unk_DC;  // frames to wait
    s32 unk_E0;
    u8 unk_E4;   // set: waiting
    Unk_ov002_02112538_State unk_E8[16];
    Unk_020738a0_Vec unk_3A8;  // how far the shown position is from the car's (eased towards the states)

    Unk_ov002_02112538(s32 a);
    virtual ~Unk_ov002_02112538();
    virtual void vf2();
    virtual void vf8();
    virtual void vf9(int a);
    virtual void vf13();
};

// REVISIT: members (main calls them by these names, src/unk_0203ff90.cpp, with its view of the player).
extern "C" {
void func_ov002_02111d04(Unk_ov002_02112538* p);
void func_ov002_02111d54(Unk_ov002_02112538* p, const Unk_020f3618_14* s);
void func_ov002_02111f44(Unk_ov002_02112538* p, u32 n);
}

#ifndef NONMATCHING
extern "C" const fx32 data_ov002_0212b738[7] = {
    FX32_CONST(1.0 / 1), FX32_CONST(1.0 / 2), FX32_CONST(1.0 / 3), FX32_CONST(1.0 / 4),
    FX32_CONST(1.0 / 5), FX32_CONST(1.0 / 6), FX32_CONST(1.0 / 7),
};
#pragma defer_codegen off
#endif

// Sign-extends the 16-bit value in v.
#define UNK_OV002_02112538_SEXT16(v)     if ((v) & 0x8000) {                      (v) |= 0xffff0000;               }

void func_ov002_02111d04(Unk_ov002_02112538* p) {
    MtxFx43 m;
    MTX_Identity43(&m);
    m.m[3][0] = -0x7cffff + p->unk_50 * 0x4000;
    m.m[3][1] = -0x27fff;
    m.m[3][2] = -0x7cffff;
    p->func_ov002_02110bd8(&m);
}

void Unk_ov002_02112538::vf13() {}

void func_ov002_02111d54(Unk_ov002_02112538* p, const Unk_020f3618_14* s) {
    u32 seq = s->unk_18 & 0xff;
    if (p->unk_DC == p->unk_E0) {
        p->unk_D8 = seq - 1;
    }
    s32 d;
    if ((p->unk_D8 & 0x80) && !(seq & 0x80)) {
        d = (seq | 0x100) - (p->unk_D8 & 0xff);
    } else {
        d = seq - (p->unk_D8 & 0xff);
    }
    if (d < 0) {
        return;
    }
    if (p->unk_DC != 0) {
        p->unk_DC -= d;
    }
    if (p->unk_DC < 0) {
        p->unk_DC = 0;
    }
    Unk_ov002_02112538_State* e = &p->unk_E8[(p->unk_D4 + d) % 16];
    e->unk_00 = s->unk_00;
    e->unk_04 = s->unk_04;
    e->unk_08 = s->unk_08;
    e->unk_0C = s->unk_0C.unk_00 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_0C);
    e->unk_10 = (s->unk_0C.unk_00 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_10);
    e->unk_14 = s->unk_0C.unk_04 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_14);
    e->unk_18 = (s->unk_0C.unk_04 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_18);
    e->unk_1C = s->unk_0C.unk_08 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_1C);
    e->unk_20 = (s->unk_0C.unk_08 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_20);
    e->unk_28 = 1;
    e->unk_29 = 1;
    e->unk_24 = s->unk_18;
    u32 f = s->unk_18;
    u16 h = s->unk_1C;
    u32 a = h | ((f & 0x20000) >> 1);
    p->unk_AD = (f & 0x10000) != 0;
    p->vf10(a << 5);
}

// REVISIT: asm stand-in (src/asm/unk_ov002_02111d04/func_ov002_02111f44.inc). The C++ draft is 14 rows off in
// 0x3bc..0x404 of the second branch's easing (MWCC schedules px before py in r3/r2 instead of py before px in r3/ip).
// Compile with -DNONMATCHING to test C++ changes.
#ifdef NONMATCHING
void func_ov002_02111f44(Unk_ov002_02112538* p, u32 n) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        if (p->unk_E8[(p->unk_D4 + i) % 16].unk_28) {
            break;
        }
    }
    if (i < 1) {
        p->unk_DC = p->unk_E0;
    }
    if (p->unk_DC) {
        p->unk_E4 = 1;
    } else {
        p->unk_E4 = 0;
    }
    Unk_ov002_02112538_State* e = &p->unk_E8[p->unk_D4];
    if (e->unk_28) {
        MtxFx43 m;
        if (!e->unk_29) {
            MI_CpuCopyFast(func_ov002_021108fc(p), &m, sizeof(MtxFx43));
        } else {
            m.m[1][0] = e->unk_0C;
            m.m[1][1] = e->unk_10;
            m.m[1][2] = e->unk_14;
            m.m[2][0] = e->unk_18;
            m.m[2][1] = e->unk_1C;
            m.m[2][2] = e->unk_20;
            m.m[0][0] = (m.m[1][1] * m.m[2][2] - m.m[1][2] * m.m[2][1] + 0x800) >> FX32_SHIFT;
            m.m[0][1] = (m.m[1][2] * m.m[2][0] - m.m[1][0] * m.m[2][2] + 0x800) >> FX32_SHIFT;
            m.m[0][2] = (m.m[1][0] * m.m[2][1] - m.m[1][1] * m.m[2][0] + 0x800) >> FX32_SHIFT;
        }
        m.m[3][0] = e->unk_00;
        m.m[3][1] = e->unk_04;
        m.m[3][2] = e->unk_08;
        Unk_ov002_02110e00_Car* car = p->unk_4C;
        const VecFx32& c = *(const VecFx32*)car->unk_088.m[3];
        fx32 cx = c.x;
        fx32 cy = c.y;
        fx32 cz = c.z;
        Unk_020738a0_Vec d;
        d.x = m.m[3][0] - cx;
        d.y = m.m[3][1] - cy;
        d.z = m.m[3][2] - cz;
        if (VEC_Mag(&d) > 0x8000) {
            cx = m.m[3][0];
            cy = m.m[3][1];
            cz = m.m[3][2];
            d.x = 0;
            d.y = 0;
            d.z = 0;
            p->unk_3A8 = Unk_020738a0_Vec(0, 0, 0);
        }
        fx32 ox = p->unk_3A8.x;
        fx32 oy = p->unk_3A8.y;
        fx32 oz = p->unk_3A8.z;
        fx32 px = cx + (ox + (((d.x - ox) * 0x8cd) >> FX32_SHIFT));
        fx32 py = cy + (oy + (((d.y - oy) * 0x8cd) >> FX32_SHIFT));
        fx32 pz = cz + (oz + (((d.z - oz) * 0x8cd) >> FX32_SHIFT));
        m.m[3][0] = px;
        m.m[3][1] = py;
        m.m[3][2] = pz;
        p->unk_3A8.x = px - cx;
        p->unk_3A8.y = py - cy;
        p->unk_3A8.z = pz - cz;
        p->func_ov002_02110bd8(&m);
        if (e->unk_29) {
            func_ov002_0210cbcc(car, ((e->unk_24 >> 27) & 1) != 0);
            func_ov002_0210cb80(car, ((e->unk_24 >> 28) & 1) != 0);
            p->unk_D0 = ((e->unk_24 >> 8) & 0x7f) << 4;
            if (p->unk_D0 & 0x400) {
                p->unk_D0 |= 0xfffff800;
            }
        }
        e->unk_28 = 0;
        e->unk_29 = 0;
    } else if (!p->unk_E4) {
        fx32 k[7] = {FX32_CONST(1.0 / 1), FX32_CONST(1.0 / 2), FX32_CONST(1.0 / 3), FX32_CONST(1.0 / 4),
                     FX32_CONST(1.0 / 5), FX32_CONST(1.0 / 6), FX32_CONST(1.0 / 7)};
        BOOL done = FALSE;
        for (s32 j = 1; j < 7 && !done; j++) {
            Unk_ov002_02112538_State* f = &p->unk_E8[(p->unk_D4 + j) % 16];
            if (f->unk_28) {
                Unk_ov002_02110e00_Car* car = p->unk_4C;
                MtxFx43 m;
                MI_CpuCopyFast(func_ov002_021108fc(p), &m, sizeof(MtxFx43));
                fx32 t = k[j - ((f->unk_24 & 0x800000) != 0)];
                fx32 y = m.m[3][1] + ((t * (f->unk_04 - m.m[3][1])) >> FX32_SHIFT);
                fx32 z = m.m[3][2] + ((t * (f->unk_08 - m.m[3][2])) >> FX32_SHIFT);
                fx32 x = m.m[3][0] + ((t * (f->unk_00 - m.m[3][0])) >> FX32_SHIFT);
                m.m[3][0] = x;
                m.m[3][1] = y;
                m.m[3][2] = z;
                const VecFx32& c = *(const VecFx32*)car->unk_088.m[3];
                fx32 cx = c.x;
                fx32 cy = c.y;
                fx32 cz = c.z;
                fx32 ox = p->unk_3A8.x;
                fx32 oy = p->unk_3A8.y;
                fx32 oz = p->unk_3A8.z;
                ox += (((x - cx) - ox) * 0x8cd) >> FX32_SHIFT;
                oy += (((y - cy) - oy) * 0x8cd) >> FX32_SHIFT;
                oz += (((z - cz) - oz) * 0x8cd) >> FX32_SHIFT;
                fx32 px = cx + ox;
                fx32 py = cy + oy;
                fx32 pz = cz + oz;
                m.m[3][0] = px;
                m.m[3][1] = py;
                m.m[3][2] = pz;
                p->unk_3A8.x = px - cx;
                p->unk_3A8.y = py - cy;
                p->unk_3A8.z = pz - cz;
                p->func_ov002_02110bd8(&m);
                done = TRUE;
            }
        }
    }
    if (!p->unk_E4) {
        p->unk_D8++;
        p->unk_D4++;
        if (p->unk_D4 >= 16) {
            p->unk_D4 = 0;
        }
    }
}
#else
asm void func_ov002_02111f44(Unk_ov002_02112538* p, u32 n) {
#include "asm/unk_ov002_02111d04/func_ov002_02111f44.inc"
}
#endif

#ifndef NONMATCHING
#pragma defer_codegen reset
#endif

Unk_ov002_02112538::Unk_ov002_02112538(s32 a)
    : Unk_ov002_02110e00(a), unk_CC(0), unk_D0(0), unk_D4(0), unk_D8(0), unk_DC(2), unk_E0(2), unk_E4(1) {
    unk_3A8.x = 0;
    unk_3A8.y = 0;
    unk_3A8.z = 0;
}

Unk_ov002_02112538::~Unk_ov002_02112538() {}

void Unk_ov002_02112538::vf2() {
    Unk_ov002_02110e00::vf2();
    s32 a = 0;
    s32 b = 0;
    data_020ffca8->func_020a8700(unk_04, &unk_B4, &unk_C0, &a, &b);
}

void Unk_ov002_02112538::vf8() {
    Unk_ov002_02110e00::vf8();
    unk_D8 = 0;
    unk_E4 = 1;
    unk_E0 = data_020ffc5c->unk_00 ? 11 : 2;
    unk_DC = 0;
    unk_D4 = 0;
    unk_CC = 0;
    unk_D0 = 0;
    unk_3A8.x = 0;
    unk_3A8.y = 0;
    unk_3A8.z = 0;
    for (s32 i = 0; i < 16; i++) {
        unk_E8[i].unk_28 = 0;
    }
}

void Unk_ov002_02112538::vf9(int a) {
    Unk_ov002_02110e00::vf9(a);
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (car->unk_084 != 0) {
        return;
    }
    func_ov002_021108fc(this);
    unk_CC += unk_D0;
    while (unk_CC > 0x6488) {
        unk_CC -= 0x6488;
    }
    car->unk_2B4 = unk_CC;
}
