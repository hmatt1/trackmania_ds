// 0x0209e1e4..0x0209f470 (.text), 0x020e1c74..0x020e1c84 (.data, the vtable): one translation unit, all ARM code.
//
// Unk_0209f3d8 (src/unk_0209f3d8.h): a recording of the local player's car matrix. func_0209e9b8 writes a frame
// (a flag byte, then only what changed: rows 1 and 2 as 16-bit differences, the position as 16-bit differences or
// whole, two values of the car and a word made of four of its values), func_0209e470 reads one back.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what
// a thing is.
#include <nitro.h>

#include <vector>

#include "unk_0209f3d8.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_027e0bb4.h"
#include "unk_020a58ac.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// REVISIT: src/unk_0209d598.cpp has the class; only what this file uses is declared.
struct Unk_0209f3d8;
struct Unk_020ffc60 {
    u8* func_0209d598(Unk_0209f3d8* p);
};
extern Unk_020ffc60* data_020ffc60;
extern u32 data_020e1c40;

// REVISIT: src/unk_020052cc.cpp has more of the class; there is no header for it.
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x2498];
    u8 unk_2498;
    u8 unk_2499[0x24ac - 0x2499];
    u32 unk_24AC;
};
extern Unk_ov002_0212e598* data_ov002_0212e598;

// REVISIT: a view of the player's unk_4C (overlay 2's object, src/unk_020a58ac.h's Unk_020a58ac_304).
struct Unk_0209e1e4_Car {
    u8 unk_000[0x244];
    s32 unk_244[4];
    u8 unk_254[0x290 - 0x254];
    s32 unk_290;
    u8 unk_294[0x2b8 - 0x294];
    s32 unk_2B8;
};

extern "C" Unk_020a58ac_Mtx* func_ov002_021108fc(Unk_027e0bb4_Elem* p);

typedef Unk_020738a0_Vec V;

static inline V operator-(const V& a, const V& b) {
    return V(a.x - b.x, a.y - b.y, a.z - b.z);
}

// REVISIT: the two matrices are MtxFx43 in the header (src/unk_020a58ac.h, which has the rows' class, is too big to
// include there); the rows are read as the game's vector where its functions are used.
#define ROW(mtx, i) (*(V*)(mtx).m[i])

// ---- the unit ----

Unk_0209f3d8::Unk_0209f3d8()
    : unk_08(0), unk_0C(0), unk_10(0), unk_14(0), unk_15(0), unk_16(0), unk_17(0), unk_18(0), unk_7C(0), unk_80(0),
      unk_84(0), unk_88(0), unk_8C(0), unk_90(0), unk_94(0), unk_98(0), unk_9C(0), unk_A0(0), unk_B0(0),
      unk_B4(data_020e1c40), unk_B8(1) {}

Unk_0209f3d8::~Unk_0209f3d8() {
    if (!unk_8C) {
        delete[] unk_90;
    }
}

void Unk_0209f3d8::func_0209f2e4() {
    unk_0C = 0;
    unk_08 = unk_0C;
    unk_10 = 0;
    unk_14 = 0;
    unk_16 = 0;
    if (!unk_17) {
        unk_98 = unk_94;
    }
    unk_94 = 0;
    MTX_Identity43(&unk_1C);
    MTX_Identity43(&unk_4C);
    unk_7C = 0;
    unk_80 = 0;
    unk_84 = 0;
    unk_88 = 0;
}

void Unk_0209f3d8::func_0209f2c8() {
    unk_14 = 1;
    if (!unk_17) {
        unk_B0 = 0;
    }
}

void Unk_0209f3d8::func_0209f2bc() {
    unk_14 = 0;
}

void Unk_0209f3d8::func_0209f148(s32 mode, u8* buf, u32 size) {
    unk_10 = mode;
    unk_0C = 0;
    unk_08 = unk_0C;
    unk_7C = 0;
    unk_80 = 0;
    unk_94 = 0;
    MTX_Identity43(&unk_1C);
    unk_16 = 0;
    if (unk_10 == 1) {
        unk_14 = 1;
        MTX_Identity43(&unk_4C);
        return;
    }
    if (buf == 0) {
        unk_90 = data_020ffc60->func_0209d598(this);
        unk_B4 = data_020e1c40;
    } else {
        unk_90 = buf;
        unk_B4 = size;
    }
    unk_8C = 1;
    unk_A0 = data_ov002_0212e598->unk_24AC;
    unk_9C = data_ov002_0212e598->unk_2498;
    unk_A4.clear();
    unk_A4.resize(unk_9C * unk_A0);
}

void Unk_0209f3d8::func_0209f10c() {
    if (!unk_14) {
        return;
    }
    if (unk_10 == 0) {
        func_0209e9b8();
    } else {
        func_0209e470();
    }
    unk_08++;
}

// REVISIT: an inline function, not a macro: with a macro the second test of d2.x reuses the first one's register,
// and the ROM loads it again.
static inline s32 Unk_abs(s32 x) {
    return x < 0 ? -x : x;
}

// REVISIT: no local for the pointer: with one, three registers of the block are permuted.
#define CAR ((Unk_0209e1e4_Car*)e->unk_4C)

void Unk_0209f3d8::func_0209e9b8() {
    Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
    if (unk_90 == 0) {
        return;
    }
    if (unk_94 + 0x30 >= unk_B4) {
        return;
    }
    Unk_020a58ac_Mtx* t = func_ov002_021108fc(e);
    Unk_020a58ac_Mtx* m = (Unk_020a58ac_Mtx*)&unk_1C;
    u32 flags = 0;
    V d0 = t->row1 - m->row1;
    if (VEC_Mag(&d0) > 0xf) {
        flags |= 1;
    }
    V d1 = t->row2 - m->row2;
    if (VEC_Mag(&d1) > 0xf) {
        flags |= 2;
    }
    V d2 = t->row3 - m->row3;
    BOOL moved = FALSE;
    if (VEC_Mag(&d2) > 0xf) {
        moved = TRUE;
    }
    s32 a = 0;
    s32 b = 0;
    if (unk_B8) {
        a = CAR->unk_290 >> 6;
        if (unk_7C != a) {
            flags |= 0x40;
        }
        b = CAR->unk_2B8 >> 3;
        if (b < -0x7f) {
            b = -0x7f;
        }
        if (b > 0x7f) {
            b = 0x7f;
        }
        if (unk_80 != b) {
            flags |= 4;
        }
        u32 w = 0;
        for (int i = 0; i < 4; i++) {
            s32 v = CAR->unk_244[i] >> 1;
            if (v > 0xff) {
                v = 0xff;
            }
            w |= v << (i * 8);
        }
        if (w != unk_88) {
            unk_88 = w;
            flags |= 0x80;
        }
    }
    u8* head = &unk_90[unk_94];
    unk_94++;
    if (flags & 1) {
        unk_90[unk_94] = d0.x;
        unk_90[unk_94 + 1] = (d0.x & 0xffff) >> 8;
        unk_90[unk_94 + 2] = d0.y;
        unk_90[unk_94 + 3] = (d0.y & 0xffff) >> 8;
        unk_90[unk_94 + 4] = d0.z;
        unk_90[unk_94 + 5] = (d0.z & 0xffff) >> 8;
        unk_94 += 6;
        unk_1C.m[1][0] += d0.x;
        unk_1C.m[1][1] += d0.y;
        unk_1C.m[1][2] += d0.z;
    }
    if (flags & 2) {
        unk_90[unk_94] = d1.x;
        unk_90[unk_94 + 1] = (d1.x & 0xffff) >> 8;
        unk_90[unk_94 + 2] = d1.y;
        unk_90[unk_94 + 3] = (d1.y & 0xffff) >> 8;
        unk_90[unk_94 + 4] = d1.z;
        unk_90[unk_94 + 5] = (d1.z & 0xffff) >> 8;
        unk_94 += 6;
        unk_1C.m[2][0] += d1.x;
        unk_1C.m[2][1] += d1.y;
        unk_1C.m[2][2] += d1.z;
    }
    if (moved) {
        if (Unk_abs(d2.x) < 0x7fff && Unk_abs(d2.y) == 0 && Unk_abs(d2.z) < 0x7fff) {
            flags |= 8;
            unk_90[unk_94] = d2.x;
            unk_90[unk_94 + 1] = d2.x >> 8;
            unk_90[unk_94 + 2] = d2.z;
            unk_90[unk_94 + 3] = d2.z >> 8;
            unk_94 += 4;
            unk_1C.m[3][0] += d2.x;
            unk_1C.m[3][2] += d2.z;
        } else if (Unk_abs(d2.x) < 0x7fff && Unk_abs(d2.y) < 0x7fff && Unk_abs(d2.z) < 0x7fff) {
            flags |= 0x10;
            unk_90[unk_94] = d2.x;
            unk_90[unk_94 + 1] = d2.x >> 8;
            unk_90[unk_94 + 2] = d2.y;
            unk_90[unk_94 + 3] = d2.y >> 8;
            unk_90[unk_94 + 4] = d2.z;
            unk_90[unk_94 + 5] = d2.z >> 8;
            unk_94 += 6;
            unk_1C.m[3][0] += d2.x;
            unk_1C.m[3][1] += d2.y;
            unk_1C.m[3][2] += d2.z;
        } else {
            flags |= 0x20;
            unk_90[unk_94] = t->row3.x;
            unk_90[unk_94 + 1] = t->row3.x >> 8;
            unk_90[unk_94 + 2] = t->row3.x >> 16;
            unk_90[unk_94 + 3] = t->row3.x >> 24;
            unk_90[unk_94 + 4] = t->row3.y;
            unk_90[unk_94 + 5] = t->row3.y >> 8;
            unk_90[unk_94 + 6] = t->row3.y >> 16;
            unk_90[unk_94 + 7] = t->row3.y >> 24;
            unk_90[unk_94 + 8] = t->row3.z;
            unk_90[unk_94 + 9] = t->row3.z >> 8;
            unk_90[unk_94 + 10] = t->row3.z >> 16;
            unk_90[unk_94 + 11] = t->row3.z >> 24;
            unk_94 += 12;
            unk_1C.m[3][0] = t->row3.x;
            unk_1C.m[3][1] = t->row3.y;
            unk_1C.m[3][2] = t->row3.z;
        }
    }
    if (flags & 0x40) {
        unk_90[unk_94] = a;
        unk_94++;
        unk_7C = a;
    }
    if (flags & 4) {
        unk_90[unk_94] = b;
        unk_94++;
        unk_80 = b;
    }
    if (flags & 0x80) {
        unk_90[unk_94] = unk_88;
        unk_90[unk_94 + 1] = unk_88 >> 8;
        unk_90[unk_94 + 2] = unk_88 >> 16;
        unk_90[unk_94 + 3] = unk_88 >> 24;
        unk_94 += 4;
    }
    *head = flags;
}

// NitroSDK's VEC_CrossProduct as an inline function (the SDK's is a call; the game's vector class's cross loads in
// another order).
static inline void Unk_0209e1e4_cross(const VecFx32* a, const VecFx32* b, VecFx32* axb) {
    fx32 x, y, z;
    x = (fx32)(((fx64)a->y * b->z - (fx64)a->z * b->y + (1 << (FX64_SHIFT - 1))) >> FX32_SHIFT);
    y = (fx32)(((fx64)a->z * b->x - (fx64)a->x * b->z + (1 << (FX64_SHIFT - 1))) >> FX32_SHIFT);
    z = (fx32)(((fx64)a->x * b->y - (fx64)a->y * b->x + (1 << (FX64_SHIFT - 1))) >> FX32_SHIFT);
    axb->x = x;
    axb->y = y;
    axb->z = z;
}

void Unk_0209f3d8::func_0209e470() {
    if (unk_94 >= unk_98) {
        unk_16 = 1;
        return;
    }
    u32 flags = unk_90[unk_94];
    unk_94++;
    if (flags & 1) {
        const u8* p = unk_90 + unk_94;
        s32 x = p[0] | (p[1] << 8);
        s32 y = p[2] | (p[3] << 8);
        s32 z = p[4] | (p[5] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (y & 0x8000) {
            y |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        unk_94 += 6;
        unk_1C.m[1][0] += x;
        unk_1C.m[1][1] += y;
        unk_1C.m[1][2] += z;
    }
    if (flags & 2) {
        const u8* p = unk_90 + unk_94;
        s32 x = p[0] | (p[1] << 8);
        s32 y = p[2] | (p[3] << 8);
        s32 z = p[4] | (p[5] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (y & 0x8000) {
            y |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        unk_94 += 6;
        unk_1C.m[2][0] += x;
        unk_1C.m[2][1] += y;
        unk_1C.m[2][2] += z;
    }
    if (flags & 8) {
        const u8* p = unk_90 + unk_94;
        s32 x = p[0] | (p[1] << 8);
        s32 z = p[2] | (p[3] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        unk_94 += 4;
        unk_1C.m[3][0] += x;
        unk_1C.m[3][2] += z;
    } else if (flags & 0x10) {
        const u8* p = unk_90 + unk_94;
        s32 x = p[0] | (p[1] << 8);
        s32 y = p[2] | (p[3] << 8);
        s32 z = p[4] | (p[5] << 8);
        if (x & 0x8000) {
            x |= 0xffff0000;
        }
        if (y & 0x8000) {
            y |= 0xffff0000;
        }
        if (z & 0x8000) {
            z |= 0xffff0000;
        }
        unk_94 += 6;
        unk_1C.m[3][0] += x;
        unk_1C.m[3][1] += y;
        unk_1C.m[3][2] += z;
    } else if (flags & 0x20) {
        const u8* p = unk_90 + unk_94;
        s32 x = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
        s32 y = p[4] | (p[5] << 8) | (p[6] << 16) | (p[7] << 24);
        s32 z = p[8] | (p[9] << 8) | (p[10] << 16) | (p[11] << 24);
        unk_94 += 12;
        unk_1C.m[3][0] = x;
        unk_1C.m[3][1] = y;
        unk_1C.m[3][2] = z;
    }
    if (flags & 0x38) {
        unk_84 -= 0x800;
        if (unk_84 < 0) {
            unk_84 += 0x6488;
        }
    }
    if (flags & 0x40) {
        u8 v = unk_90[unk_94];
        unk_94++;
        unk_7C = v << 6;
        if (v & 0x80) {
            unk_7C |= 0xffffc000;
        }
    }
    if (flags & 4) {
        u8 v = unk_90[unk_94];
        unk_94++;
        unk_80 = v << 3;
        if (v & 0x80) {
            unk_80 |= 0xfffff800;
        }
    }
    if (flags & 0x80) {
        const u8* p = unk_90 + unk_94;
        unk_88 = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
        unk_94 += 4;
    }
    MI_CpuCopyFast(&unk_1C, &unk_4C, sizeof(MtxFx43));
    ROW(unk_4C, 1).normalize();
    ROW(unk_4C, 2).normalize();
    Unk_0209e1e4_cross((VecFx32*)unk_4C.m[1], (VecFx32*)unk_4C.m[2], (VecFx32*)unk_4C.m[0]);
    ROW(unk_4C, 0).normalize();
}

void Unk_0209f3d8::func_0209e46c() {}

void Unk_0209f3d8::func_0209e254(const char* path) {
    Unk_020dd150* f = data_020f5720->vf0(path, 1);
    if (f != 0 && f->vf2()) {
        f->unk_08 = 0;
        s32 version = 0;
        u32 size = 0;
        f->vf3(&version, 4);
        if (version == 4) {
            f->vf3(&unk_B0, 4);
            f->vf3(&size, 4);
            f->vf3(&unk_A0, 4);
            f->vf3(&unk_9C, 4);
            if (unk_A0 != 0 && unk_9C != 0) {
                unk_A4.clear();
                unk_A4.resize(unk_A0 * unk_9C);
                f->vf3(&unk_A4[0], unk_A4.size() * 4);
            }
            delete[] unk_90;
            unk_90 = new u8[size];
            f->vf3(unk_90, size);
            unk_94 = 0;
            unk_98 = size;
            unk_17 = 1;
        }
        f->vf5();
    }
    delete f;
}

u32 Unk_0209f3d8::func_0209e220(u32 a, u32 b) {
    if (a == unk_9C - 1 && b != 0) {
        b--;
    }
    u32 i = b * unk_9C + a;
    if (i < unk_A4.size()) {
        return unk_A4[i];
    }
    return 0;
}

void Unk_0209f3d8::func_0209e1e4(u32 a, u32 b, u32 v) {
    if (a == unk_9C - 1 && b != 0) {
        b--;
    }
    u32 i = b * unk_9C + a;
    if (i < unk_A4.size()) {
        unk_A4[i] = v;
    }
}
