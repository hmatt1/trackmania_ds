// Overlay 2, 0x02106a20..0x0210a260 (.text), 0x0212b64c..0x0212b688 (.rodata), 0x0212ceb4..0x0212d008 (.data),
// 0x0212e244..0x0212e4e8 (.bss), 0x0212bd6c..0x0212c22c (.init), 0x0212c718..0x0212c71c (.ctor): one translation
// unit, all ARM code.
//
// Linked (2026-12-14). REVISIT: func_ov002_0210859c and func_ov002_02109394 are asm-block stand-ins
// (src/asm/unk_ov002_02106a20/; their C drafts under NONMATCHING are off by register allocation only), and the
// unused s_pad_* arrays steer the .bss order of the s_off_* arrays (see their note).
//
// Unk_0210a098: a track piece on the editor/race grid (0xc0 bytes). Functions are defined in reverse ROM order.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
UNK_0204C114_TABLE(Unk_020f57b8, Unk_020f35f0)
#include "unk_0204c114_impl.h"
#include "unk_020559dc.h"
#include "unk_0205e334.h"
#include "unk_020e54c0.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

struct Unk_0210a098;

struct Unk_ov002_0212e678_Entry {
    u8 unk_00[0x0c];
    VecFx32 unk_0C;
    VecFx32 unk_18;
    VecFx32 unk_24;
    u8 unk_30[4];
    const char* unk_34;
    const char* unk_38;
};

struct Unk_ov002_0212e678_Shape {
    void* vtbl;
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0B;
};

struct Unk_ov002_0212e678 {
    Unk_ov002_0212e678_Entry* func_ov002_02126ee4(s32 id);
    u32 func_ov002_02126efc(s32 id);
    Unk_ov002_0212e678_Shape* func_ov002_02126f2c(s32 shapeId);
    bool func_ov002_02126e44(s32 id);
};

struct Unk_ov002_0212e674;
struct Unk_ov002_0212e598;

struct Unk_027e0bb8 {
    u8 unk_00[0xfc];
    s32 unk_FC;
};

struct Unk_0209d25c_e598Elem {
    Unk_0203fb84_T<elVisual3d> func_0209d150();
};

extern "C" void _ZN12Unk_020d073413func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E(
    elVisual3d* v, const Unk_020069b8_T<Unk_020f35f0>& key);
#define setModel _ZN12Unk_020d073413func_020cff7cEP10elVisual3d14Unk_020069b8_TI12Unk_020f35f0E

extern "C" {
extern Unk_ov002_0212e678* data_ov002_0212e678;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_027e0bb8* data_027e0bb8;

const char* func_02094c00(Unk_020ffc58* p);
int stricmp(const char* a, const char* b);
void func_02057654(MtxFx43* m, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);
Unk_0210a098* func_ov002_02125414(Unk_ov002_0212e674* self, VecFx32* pos);
Unk_0210a098* func_ov002_02114f44(Unk_ov002_0212e598* self, VecFx32* pos);
}

static inline fx16 Unk_0210a098_cosRad(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    s32 r = FX_ModS32(rad, 0x6488);
    if (neg) {
        r = 0x6488 - r;
    }
    return FX_CosIdx(r * 0xffff / 0x6488);
}

static inline fx16 Unk_0210a098_sinRad(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    s32 r = FX_ModS32(rad, 0x6488);
    if (neg) {
        r = 0x6488 - r;
    }
    return FX_SinIdx(r * 0xffff / 0x6488);
}

static inline void Unk_0210a098_rotAxisX(MtxFx43* m, fx32 rad) {
    VecFx32 axis;
    axis.y = 0;
    axis.x = -4095;
    axis.z = 0;
    fx16 s = Unk_0210a098_sinRad(rad);
    fx16 c = Unk_0210a098_cosRad(rad);
    MTX_RotAxis43(m, &axis, s, c);
}

static inline void Unk_0210a098_rotY(MtxFx43* m, fx32 rad) {
    fx16 c = Unk_0210a098_cosRad(rad);
    fx16 s = Unk_0210a098_sinRad(rad);
    MTX_RotY43(m, s, c);
}

struct Unk_0210a098_Vec3 {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_0210a098_Vec3() {}
    Unk_0210a098_Vec3(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    Unk_0210a098_Vec3(const VecFx32& v) : x(v.x), y(v.y), z(v.z) {}
    Unk_0210a098_Vec3(const Unk_0210a098_Vec3& v) : x(v.x), y(v.y), z(v.z) {}
    Unk_0210a098_Vec3 operator+(const Unk_0210a098_Vec3& o) const {
        return Unk_0210a098_Vec3(x + o.x, y + o.y, z + o.z);
    }
    Unk_0210a098_Vec3& operator+=(const VecFx32& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

// ---- static data ----

extern "C" u8 data_ov002_0212e244;
u8 data_ov002_0212e244;

static const u8 s_unk_0212b64c[4] = { 1, 2, 4, 8 };
static const u8 s_unk_0212b650[4] = { 25, 30, 50, 60 };
static const fx32 s_unk_0212b654[4] = { 0x0000, 0x1922, 0x3244, 0x4b66 };
static const fx32 s_unk_0212b664[4] = { 0x3244, 0x4b66, 0x0000, 0x1922 };
static const u8 s_unk_0212b674[3][6] = {
    { 0x23, 0x24, 0x94, 0xaa, 0xab, 0xac },
    { 0x20, 0x21, 0x56, 0x62, 0x64, 0x00 },
    { 0x5a, 0x5b, 0x5c, 0x42, 0x40, 0x00 },
};

// 14 arrays of 4 Vec3s initialized by __sinit_ov002_0212bd6c in source order.
static Unk_0210a098_Vec3 s_off_00[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-131071, 0, 0),
    Unk_0210a098_Vec3(0, 0, 131072),
    Unk_0210a098_Vec3(0, 0, 0),
};
static Unk_0210a098_Vec3 s_off_01[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 0),
    Unk_0210a098_Vec3(0, 0, 262144),
    Unk_0210a098_Vec3(0, 0, 0),
};
static Unk_0210a098_Vec3 s_off_02[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-655359, 0, 0),
    Unk_0210a098_Vec3(0, 0, 655360),
    Unk_0210a098_Vec3(0, 0, 0),
};
static Unk_0210a098_Vec3 s_off_03[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-131071, 0, 0),
    Unk_0210a098_Vec3(0, 0, 131072),
};
// REVISIT: the unused s_pad_* arrays (the link drops them) only steer mwcc's size sort so that the 14 s_off_*
// arrays get the ROM's .bss order (0x0212e248..0x0212e4e8); found with the heapsort simulator of
// docs/2026-11-30_mwcc_compiler_behaviour.md ("The .bss order is the size sort's heapsort").
static u8 s_pad_00[38];
static Unk_0210a098_Vec3 s_off_04[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-131071, 0, 0),
    Unk_0210a098_Vec3(-131071, 0, 131072),
    Unk_0210a098_Vec3(0, 0, 131072),
};
static Unk_0210a098_Vec3 s_off_05[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 0),
    Unk_0210a098_Vec3(-131071, 0, 262144),
    Unk_0210a098_Vec3(0, 0, 131072),
};
static u8 s_pad_01[48];
static Unk_0210a098_Vec3 s_off_06[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 262144),
    Unk_0210a098_Vec3(0, 0, 262144),
};
static u8 s_pad_02[81];
static Unk_0210a098_Vec3 s_off_07[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-131072, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 131072),
    Unk_0210a098_Vec3(0, 0, 262144),
};
static u8 s_pad_03[22];
static Unk_0210a098_Vec3 s_off_08[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 0),
    Unk_0210a098_Vec3(0, 0, 262144),
};
static u8 s_pad_04[48];
static u8 s_pad_05[101];
static Unk_0210a098_Vec3 s_off_09[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-131071, 0, 0),
    Unk_0210a098_Vec3(-393215, 0, 131072),
    Unk_0210a098_Vec3(0, 0, 393216),
};
static u8 s_pad_06[85];
static u8 s_pad_07[4];
static Unk_0210a098_Vec3 s_off_10[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-262143, 0, 0),
    Unk_0210a098_Vec3(-393215, 0, 262144),
    Unk_0210a098_Vec3(0, 0, 393216),
};
static Unk_0210a098_Vec3 s_off_11[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-393215, 0, 0),
    Unk_0210a098_Vec3(-393215, 0, 393216),
    Unk_0210a098_Vec3(0, 0, 393216),
};
static u8 s_pad_08[48];
static Unk_0210a098_Vec3 s_off_12[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-524287, 0, 0),
    Unk_0210a098_Vec3(-524287, 0, 524288),
    Unk_0210a098_Vec3(0, 0, 524288),
};
static u8 s_pad_09[42];
static Unk_0210a098_Vec3 s_off_13[4] = {
    Unk_0210a098_Vec3(0, 0, 0),
    Unk_0210a098_Vec3(-393215, 0, 0),
    Unk_0210a098_Vec3(-786431, 0, 393216),
    Unk_0210a098_Vec3(0, 0, 786432),
};
static u8 s_pad_10[4];
static u8 s_pad_11[10];
static u8 s_pad_12[16];
static u8 s_pad_13[17];
static u8 s_pad_14[75];
static u8 s_pad_15[23];

// ---- the class ----

struct Unk_0210a098 {
    s32 unk_00;
    u32 unk_04;
    std::string unk_08;
    std::string unk_14;
    Unk_020069b8_T<Unk_020f35f0> unk_20;
    u8 unk_24;
    u8 unk_25;
    Unk_0210a098_Vec3 unk_28;
    VecFx32 unk_34;
    Unk_0210a098_Vec3 unk_40;
    Unk_0210a098_Vec3 unk_4C;
    fx32 unk_58;
    u8 unk_5C;
    s32 unk_60;
    MtxFx43 unk_64;
    Unk_0203fb84_T<elVisual3d> unk_94;
    Unk_0203fb84_T<elVisual3d> unk_98;
    u8 unk_9C;
    u8 unk_9D;
    u8 unk_9E;
    u8 unk_9F;
    u8 unk_A0;
    u8 unk_A1;
    u8 unk_A2;
    Unk_0206e6c4* unk_A4;
    Unk_0203fb84_T<elVisual3d> unk_A8;
    Unk_0203fb84_T<elVisual3d> unk_AC;
    Unk_0210a098* unk_B0[4];

    const Unk_0210a098_Vec3& getUnk28() const { return unk_28; }

    Unk_0210a098(u32 id, VecFx32* pos, int c);
    Unk_0210a098(const Unk_0210a098& o);
    ~Unk_0210a098();
};

extern "C" {
BOOL func_ov002_02106a20(Unk_0210a098* e);
BOOL func_ov002_02106bc0(Unk_0210a098* e);
void func_ov002_02106d48(Unk_0210a098* e);
void func_ov002_02107978(Unk_0210a098* e);
void func_ov002_02107bb4(Unk_0210a098* e, VecFx32* v, BOOL a);
void func_ov002_02107ca4(Unk_0210a098* e);
void func_ov002_0210859c(Unk_0210a098* e, const Unk_020069b8_T<Unk_020f35f0>& key);
void func_ov002_02108b6c(Unk_0210a098* e, int a);
void func_ov002_02108c78(Unk_0210a098* e);
void func_ov002_021096e8(Unk_0210a098* e, VecFx32* pos);
}

// ---- functions in reverse ROM order ----

Unk_0210a098::Unk_0210a098(u32 id, VecFx32* pos, int c)
    : unk_00(id),
      unk_04(data_ov002_0212e678->func_ov002_02126efc(id)),
      unk_24(0),
      unk_25(0xff),
      unk_28(*pos),
      unk_58(0),
      unk_5C(1),
      unk_60(0),
      unk_9C(c),
      unk_9D(0),
      unk_9E(0),
      unk_9F(0),
      unk_A0(0),
      unk_A2(0),
      unk_A4(0),
      unk_A8(0),
      unk_AC(0) {
    for (u8 i = 0; i < 4; i++) {
        unk_B0[i] = 0;
    }
    func_ov002_021096e8(this, pos);
    func_ov002_02106d48(this);
}

Unk_0210a098::Unk_0210a098(const Unk_0210a098& o)
    : unk_00(o.unk_00),
      unk_04(o.unk_04),
      unk_24(0),
      unk_25(0xff),
      unk_28(o.getUnk28()),
      unk_58(o.unk_58),
      unk_5C(o.unk_5C),
      unk_9C(o.unk_9C),
      unk_9D(0),
      unk_9E(o.unk_9E),
      unk_9F(0),
      unk_A0(0),
      unk_A2(0),
      unk_A4(0),
      unk_A8(0),
      unk_AC(0) {
    for (u8 i = 0; i < 4; i++) {
        unk_B0[i] = 0;
    }
    func_ov002_021096e8(this, (VecFx32*)&unk_28);
    func_ov002_02106d48(this);
}

Unk_0210a098::~Unk_0210a098() {
    func_ov002_02108b6c(this, 0);
    for (u8 i = 0; i < 4; i++) {
        if (unk_B0[i] != 0) {
            delete unk_B0[i];
            unk_B0[i] = 0;
        }
    }
    Unk_02057d90* layer = data_020f35e0->func_0203dc64(1);
    if (unk_98.ptr != 0) {
        layer->func_02057a10(unk_98.ptr);
    }
    unk_98 = 0;
    layer->func_02057a10(unk_94.ptr);
    unk_94 = 0;
    if (unk_A8.ptr != 0) {
        layer->func_02057a10(unk_A8.ptr);
        unk_A8 = 0;
    }
    if (unk_AC.ptr != 0) {
        layer->func_02057a10(unk_AC.ptr);
        unk_AC = 0;
    }
}

extern "C" void func_ov002_021096e8(Unk_0210a098* e, VecFx32* pos) {
    VecFx32 oldPos;
    oldPos.x = e->unk_28.x;
    oldPos.y = e->unk_28.y;
    oldPos.z = e->unk_28.z;
    e->unk_28.x = pos->x;
    e->unk_28.y = pos->y;
    e->unk_28.z = pos->z;
    e->unk_34.x = FX_Div(e->unk_28.x, FX32_CONST(32)) >> 12;
    e->unk_34.y = FX_Div(e->unk_28.y, FX32_CONST(8)) >> 12;
    e->unk_34.z = FX_Div(e->unk_28.z, FX32_CONST(32)) >> 12;

    bool raised = true;
    e->unk_08 = "Tracks/";
    e->unk_08 += func_02094c00(data_020ffc58);
    e->unk_08 += "/";
    if (e->unk_00 == -1) {
        e->unk_08 += std::string("TestArrow");
        e->unk_A0 = 0;
        if (e->unk_94.ptr == 0) {
            func_ov002_0210859c(e, Unk_020069b8_T<Unk_020f35f0>(e->unk_08.c_str()));
        }
        func_ov002_02107ca4(e);
        return;
    }
    Unk_ov002_0212e678_Entry* entry = data_ov002_0212e678->func_ov002_02126ee4(e->unk_00);
    if (e->unk_28.y <= FX32_CONST(1) || entry->unk_38 == 0) {
        if (entry->unk_34 != 0) {
            e->unk_08 += std::string(entry->unk_34);
        } else {
            e->unk_08 += std::string(entry->unk_38);
        }
        raised = false;
    } else {
        Unk_027e0bb8* g = data_027e0bb8;
        if (stricmp(entry->unk_38, "balloon") == 0) {
            s32 v = g->unk_FC;
            if (v == 1) {
                e->unk_08 += "balloonF";
            } else if (v == 2) {
                e->unk_08 += "balloonFB";
            } else {
                e->unk_08 += "balloon";
            }
        } else if (stricmp(entry->unk_38, "zeppelin") == 0) {
            s32 v = g->unk_FC;
            if (v == 1) {
                e->unk_08 += "zeppelinF";
            } else if (v == 2) {
                e->unk_08 += "zeppelinFB";
            } else {
                e->unk_08 += "zeppelin";
            }
        } else {
            e->unk_08 += std::string(entry->unk_38);
        }
    }

    if (e->unk_9E != raised || e->unk_14.empty()) {
        e->unk_14 = e->unk_08 + "_low";
        e->unk_A0 = data_020e54c4->vf31(Unk_020069b8_T<Unk_020f35f0>(e->unk_14.c_str()));
        if (!e->unk_A0) {
            e->unk_14.clear();
        }
    }
    if (e->unk_94.ptr == 0 || raised != e->unk_9E) {
        func_ov002_0210859c(e, Unk_020069b8_T<Unk_020f35f0>(e->unk_08.c_str()));
    }
    e->unk_9E = raised;
    func_ov002_02107ca4(e);
    if (data_ov002_0212e678->func_ov002_02126e44(e->unk_00)) {
        for (int i = 0; i < 4; i++) {
            if (e->unk_B0[i] != 0) {
                e->unk_B0[i]->unk_28.x = e->unk_28.x;
                e->unk_B0[i]->unk_28.z = e->unk_28.z;
                func_ov002_02107ca4(e->unk_B0[i]);
            }
        }
        func_ov002_02107bb4(e, &oldPos, FALSE);
    }
}

#ifndef NONMATCHING
// What the stand-ins call by their symbol names.
extern "C" {
void _ZN12Unk_020f35e013func_0203dc64El();
void _ZN12Unk_02057d9013func_02057a10EP12Unk_020578d4();
void _ZN10elVisual3dC1Ev();
void _ZN12Unk_02057d9013func_02057ba4EP12Unk_020578d4();
void _ZN14Unk_020069b8_TI12Unk_020f35f0EC1EPKc();
void _ZN14Unk_020069b8_TI12Unk_020f35f0E7releaseEv();
}
#endif


// REVISIT: stand-in (src/asm/unk_ov002_02106a20/func_ov002_02109394.inc, the ROM's instructions in an asm block). The C draft
// under NONMATCHING is 8 rows off, register allocation only (m and neg/cos swap r6/r7).
#ifdef NONMATCHING
extern "C" void func_ov002_02109394(Unk_0210a098* e, int dir) {
    e->unk_9C = (dir != 0 ? --e->unk_9C : ++e->unk_9C) & 3;
    fx32 angle = s_unk_0212b654[e->unk_9C];
    MtxFx43* m = &e->unk_94.ptr->unk_20;
    MTX_RotY43(m, Unk_0210a098_sinRad(angle), Unk_0210a098_cosRad(angle));
    if (e->unk_98.ptr != 0) {
        MI_CpuCopyFast(&e->unk_94.ptr->unk_20, &e->unk_98.ptr->unk_20, sizeof(MtxFx43));
    }
    if (e->unk_A8.ptr != 0) {
        angle = s_unk_0212b654[e->unk_9C];
        m = &e->unk_A8.ptr->unk_20;
        Unk_0210a098_rotY(m, angle);
    }
    if (e->unk_AC.ptr != 0) {
        angle = s_unk_0212b654[e->unk_9C];
        m = &e->unk_AC.ptr->unk_20;
        Unk_0210a098_rotY(m, angle);
    }
    for (int i = 0; i < 4; i++) {
        if (e->unk_B0[i] != 0) {
            func_ov002_02109394(e->unk_B0[i], dir);
        }
    }
    func_ov002_02107ca4(e);
}
#else
extern "C" void func_ov002_02109394(Unk_0210a098* e, int dir) {
    asm {
#include "asm/unk_ov002_02106a20/func_ov002_02109394.inc"
    }
}
#endif

extern "C" void func_ov002_021090bc(Unk_0210a098* e, u8 rot, VecFx32* pos) {
    e->unk_9C = rot;
    e->unk_28.x = pos->x;
    e->unk_28.y = pos->y;
    e->unk_28.z = pos->z;
    e->unk_34.x = FX_Div(e->unk_28.x, FX32_CONST(32)) >> 12;
    e->unk_34.y = FX_Div(e->unk_28.y, FX32_CONST(8)) >> 12;
    e->unk_34.z = FX_Div(e->unk_28.z, FX32_CONST(32)) >> 12;
    MtxFx43 mtx;
    Unk_0210a098_rotY(&mtx, s_unk_0212b654[e->unk_9C]);
    mtx._30 = pos->x;
    mtx._31 = pos->y;
    mtx._32 = pos->z;
    MI_CpuCopyFast(&mtx, &e->unk_94.ptr->unk_20, sizeof(MtxFx43));
    func_ov002_02107ca4(e);
    if (e->unk_98.ptr != 0) {
        MI_CpuCopyFast(&e->unk_94.ptr->unk_20, &e->unk_98.ptr->unk_20, sizeof(MtxFx43));
    }
    if (e->unk_A8.ptr != 0) {
        MI_CpuCopyFast(&mtx, &e->unk_A8.ptr->unk_20, sizeof(MtxFx43));
    }
    if (e->unk_AC.ptr != 0) {
        MI_CpuCopyFast(&mtx, &e->unk_AC.ptr->unk_20, sizeof(MtxFx43));
    }
    for (int i = 0; i < 4; i++) {
        if (e->unk_B0[i] != 0) {
            fx32 y = ((Unk_0209d25c_e598Elem*)e->unk_B0[i])->func_0209d150()->unk_20._31;
            mtx._31 = y;
            MI_CpuCopyFast(&mtx, &((Unk_0209d25c_e598Elem*)e->unk_B0[i])->func_0209d150()->unk_20, sizeof(MtxFx43));
        }
    }
}

extern "C" void func_ov002_02108c78(Unk_0210a098* e) {
    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(e->unk_04);
    s32 sx = shape->sx - 1;
    s32 sz = shape->sz - 1;
    if (sx & 1) {
        sx--;
    }
    if (sz & 1) {
        sz--;
    }
    const VecFx32& t = *(const VecFx32*)&e->unk_94.ptr->unk_20._30;
    e->unk_4C.x = t.x;
    e->unk_4C.y = t.y;
    e->unk_4C.z = t.z;
    e->unk_40.y = 0;
    if (e->unk_9C == 0) {
        e->unk_40.x = -FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        e->unk_40.z = FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    } else if (e->unk_9C == 1) {
        e->unk_40.x = FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        e->unk_40.z = FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    } else if (e->unk_9C == 2) {
        e->unk_40.x = FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        e->unk_40.z = -FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    } else if (e->unk_9C == 3) {
        e->unk_40.x = -FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        e->unk_40.z = -FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    }
    e->unk_4C.x += e->unk_40.x;
    e->unk_4C.y += e->unk_40.y;
    e->unk_4C.z += e->unk_40.z;
    e->unk_4C.x = FX_Div(e->unk_4C.x, FX32_CONST(32));
    e->unk_4C.y = FX_Div(e->unk_4C.y, FX32_CONST(8));
    e->unk_4C.z = FX_Div(e->unk_4C.z, FX32_CONST(32));
    e->unk_58 = (shape->sx > shape->sz)
        ? (fx32)((double)(shape->sx << 12) + 0.5)
        : (fx32)((double)(shape->sz << 12) + 0.5);
    Unk_020ffc58* s = data_020ffc58;
    if ((e->unk_00 == 106 || e->unk_00 == 101) && s->unk_20 == 1 && s->unk_28 == 0 && s->unk_2C == 1) {
        e->unk_58 = FX32_CONST(10);
    }
}

extern "C" void func_ov002_02108b6c(Unk_0210a098* e, int a) {
    if (a == e->unk_9D) {
        return;
    }
    Unk_020debe8* phys = Unk_020debe8::s_instance;
    e->unk_9D = a;
    if (e->unk_9D) {
        if (e->unk_A4 == 0) {
            e->unk_A4 = (Unk_0206e6c4*)phys->vf5(Unk_020069b8_T<Unk_020f35f0>(e->unk_20), (u32)-1);
            e->unk_A4->func_0206dd68((u32)&e->unk_94.ptr->unk_20, (u32)&e->unk_64);
        }
        phys->vf13(e->unk_A4);
    } else {
        phys->vf14(e->unk_A4);
        e->unk_A4 = 0;
    }
    if (e->unk_B0[0] != 0) {
        for (int i = 0; i < 4; i++) {
            if (e->unk_B0[i] != 0) {
                func_ov002_02108b6c(e->unk_B0[i], a);
            }
        }
    }
}

extern "C" void func_ov002_02108b28(Unk_0210a098* e) {
    func_ov002_0210859c(e, Unk_020069b8_T<Unk_020f35f0>(e->unk_08.c_str()));
}

// REVISIT: stand-in (src/asm/unk_ov002_02106a20/func_ov002_0210859c.inc, the ROM's instructions in an asm block). The C draft
// under NONMATCHING is 32 rows off, register allocation only (r4..r7 rotated: the ROM has gfx/layer/list/flag, the draft layer/list/flag/gfx).
#ifdef NONMATCHING
extern "C" void func_ov002_0210859c(Unk_0210a098* e, const Unk_020069b8_T<Unk_020f35f0>& key) {
    Unk_02057d90* layer = data_020f35e0->func_0203dc64(1);
    if (e->unk_94.ptr != 0) {
        layer->func_02057a10(e->unk_94.ptr);
        e->unk_94 = 0;
    }
    if (e->unk_98.ptr != 0) {
        layer->func_02057a10(e->unk_98.ptr);
        e->unk_98 = 0;
    }
    s32 env = data_020ffc58->unk_20;
    Unk_020dd5c8* gfx = data_020e54c4;
    e->unk_5C = 1;
    for (int i = 0; i < 6; i++) {
        if (e->unk_00 == s_unk_0212b674[env][i]) {
            e->unk_5C = 0;
        }
    }
    u8 flag = e->unk_5C;
    e->unk_94 = new (data_020f56f4) elVisual3d();
    setModel(e->unk_94.ptr, key);
    e->unk_94.ptr->unk_08 = s_unk_0212b650[0];
    e->unk_94.ptr->unk_10 = 0;
    e->unk_94.ptr->unk_86_5 = flag;
    Unk_0210a098_rotY(&e->unk_94.ptr->unk_20, s_unk_0212b654[e->unk_9C]);
    func_ov002_02107ca4(e);
    layer->func_02057ba4(e->unk_94.ptr);
    gfx->vf33(key, FALSE);
    gfx->vf80(e->unk_94.ptr);
    if (e->unk_A0) {
        e->unk_98 = new (data_020f56f4) elVisual3d();
        setModel(e->unk_98.ptr, Unk_020069b8_T<Unk_020f35f0>(e->unk_14.c_str()));
        e->unk_98.ptr->unk_08 = s_unk_0212b650[1];
        MI_CpuCopyFast(&e->unk_94.ptr->unk_20, &e->unk_98.ptr->unk_20, sizeof(MtxFx43));
        e->unk_98.ptr->unk_10 = 1;
        e->unk_98.ptr->unk_86_5 = flag;
        layer->func_02057ba4(e->unk_98.ptr);
        gfx->vf33(Unk_020069b8_T<Unk_020f35f0>(e->unk_14.c_str()), FALSE);
        gfx->vf80(e->unk_98.ptr);
    } else {
        e->unk_94.ptr->unk_10 = 1;
    }
}
#else
extern "C" void func_ov002_0210859c(Unk_0210a098* e, const Unk_020069b8_T<Unk_020f35f0>& key) {
    u32 frame[4];
    asm {
#include "asm/unk_ov002_02106a20/func_ov002_0210859c.inc"
    }
}
#endif

extern "C" void func_ov002_02108438(Unk_0210a098* e, int a) {
    if (e->unk_00 == -1) {
        return;
    }
    func_ov002_02108b6c(e, 0);
    e->unk_24 = a;
    char buf[128];
    snprintf(buf, 127, "%s%d_dup", e->unk_08.c_str(), a);
    Unk_02050174_T<Unk_0204c114_T<Unk_020f57b8> >::getInstance()->func_0204c114(
        Unk_020069b8_T<Unk_020f35f0>(buf), false);
    e->unk_20.func_020443bc(buf);
    if (e->unk_B0[0] != 0) {
        for (int i = 0; i < 4; i++) {
            if (e->unk_B0[i] != 0) {
                func_ov002_02108438(e->unk_B0[i], a);
            }
        }
    }
}

extern "C" void func_ov002_02108380(Unk_0210a098* e, int a, u8 b) {
    u8 v = s_unk_0212b650[a];
    e->unk_94.ptr->unk_08 = v;
    if (e->unk_98.ptr != 0) {
        e->unk_98.ptr->unk_08 = v + b;
    }
    e->unk_60 = a;
    if (!e->unk_A0 && a == 1) {
        e->unk_94.ptr->unk_10 = 1;
        return;
    }
    if (a == 1 || a == 2) {
        e->unk_94.ptr->unk_10 = 0;
        if (e->unk_98.ptr != 0) {
            e->unk_98.ptr->unk_10 = 1;
        }
    } else if (a == 0) {
        e->unk_94.ptr->unk_10 = 1;
        if (e->unk_98.ptr != 0) {
            e->unk_98.ptr->unk_10 = 0;
        }
    } else {
        e->unk_94.ptr->unk_10 = 0;
        if (e->unk_98.ptr != 0) {
            e->unk_98.ptr->unk_10 = 0;
        }
    }
}

extern "C" void func_ov002_02108330(Unk_0210a098* e, bool a) {
    elVisual3d* p = e->unk_98.ptr;
    if (p == 0) {
        return;
    }
    p->unk_86_2 = 0;
    p->unk_86_3 = 0;
    p->unk_86_4 = a;
    e->unk_98.ptr->unk_85 = a ? 30 : 31;
}

extern "C" void func_ov002_02107ca4(Unk_0210a098* e) {
    Unk_ov002_0212e678_Shape* shape = data_ov002_0212e678->func_ov002_02126f2c(e->unk_04);
    if (shape->sx == 1 && shape->sz == 1) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28;
    } else if (shape->sx == 1 && shape->sz == 2) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_00[e->unk_9C];
    } else if (shape->sx == 1 && shape->sz == 3) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_01[e->unk_9C];
    } else if (shape->sx == 1 && shape->sz == 6) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_02[e->unk_9C];
    } else if (shape->sx == 2 && shape->sz == 1) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_03[e->unk_9C];
    } else if (shape->sx == 2 && shape->sz == 2) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_04[e->unk_9C];
    } else if (shape->sx == 2 && shape->sz == 3) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_05[e->unk_9C];
    } else if (shape->sx == 3 && shape->sz == 1) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_08[e->unk_9C];
    } else if (shape->sx == 3 && shape->sz == 2) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_07[e->unk_9C];
    } else if (shape->sx == 3 && shape->sz == 3) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_06[e->unk_9C];
    } else if (shape->sx == 4 && shape->sz == 2) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_09[e->unk_9C];
    } else if (shape->sx == 4 && shape->sz == 3) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_10[e->unk_9C];
    } else if (shape->sx == 4 && shape->sz == 4) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_11[e->unk_9C];
    } else if (shape->sx == 5 && shape->sz == 5) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_12[e->unk_9C];
    } else if (shape->sx == 7 && shape->sz == 4) {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28 + s_off_13[e->unk_9C];
    } else {
        *(Unk_0210a098_Vec3*)&e->unk_94.ptr->unk_20._30 = e->unk_28;
    }
    if (e->unk_00 != -1) {
        func_ov002_02106d48(e);
    }
    if (e->unk_98.ptr != 0) {
        MI_CpuCopyFast(&e->unk_94.ptr->unk_20, &e->unk_98.ptr->unk_20, sizeof(MtxFx43));
    }
    MI_CpuCopyFast(&e->unk_94.ptr->unk_20, &e->unk_64, sizeof(MtxFx43));
    MTX_Inverse43(&e->unk_64, &e->unk_64);
    func_ov002_02108c78(e);
}

extern "C" void func_ov002_02107bb4(Unk_0210a098* e, VecFx32* v, BOOL a) {
    if (!e->unk_9E) {
        for (u8 i = 0; i < 4; i++) {
            if (e->unk_B0[i] != 0) {
                delete e->unk_B0[i];
                e->unk_B0[i] = 0;
            }
        }
        return;
    }
    if (e->unk_B0[0] == 0) {
        func_ov002_02107978(e);
        return;
    }
    if (!a && v->y == e->unk_28.y) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (e->unk_B0[i] != 0) {
            delete e->unk_B0[i];
            e->unk_B0[i] = 0;
        }
    }
    func_ov002_02107978(e);
}

extern "C" void func_ov002_02107978(Unk_0210a098* e) {
    Unk_ov002_0212e678_Entry* entry = data_ov002_0212e678->func_ov002_02126ee4(e->unk_00);
    s32 base = 0;
    u8 h = e->unk_34.y;
    if (h > 15 || h == 0) {
        return;
    }
    if (e->unk_00 == 45 && data_020ffc58->unk_20 == 2) {
        VecFx32 pos;
        pos.x = e->unk_28.x;
        pos.y = e->unk_28.y;
        pos.z = e->unk_28.z;
        for (int y = h; y >= 0; y--) {
            pos.y = (fx32)((double)(y * 0x8000) + 0.5);
            Unk_0210a098* found;
            s32 mode = data_020ffc58->unk_10;
            // REVISIT: split bool avoids mwcc folding mode == 7 || mode == 6 into sub #6; cmp #1.
            bool isEd = (mode == 7 || mode == 6);
            if (isEd) {
                found = func_ov002_02125414(data_ov002_0212e674, &pos);
            } else {
                found = func_ov002_02114f44(data_ov002_0212e598, &pos);
            }
            if (found != 0 && found->unk_00 == 57) {
                if (y == 1) {
                    return;
                }
                if (found->unk_28.y + 0x8000 >= e->unk_28.y) {
                    return;
                }
                s32 diff = h - y;
                if (diff == 1) {
                    return;
                }
                h = diff - 1;
                base = y + 1;
                if (y == 1) {
                    base--;
                    h++;
                }
                break;
            }
        }
    }
    u8 idx = 0;
    for (u8 i = 0; i < 4; i++) {
        if (h & 1) {
            VecFx32 pos;
            pos.x = e->unk_28.x;
            pos.y = e->unk_28.y;
            pos.z = e->unk_28.z;
            pos.y = (fx32)((double)(base * 0x8000) + 0.5) + 0x59a;
            e->unk_B0[idx] = new Unk_0210a098(entry->unk_30[i], &pos, e->unk_9C);
            idx++;
            base += s_unk_0212b64c[i];
        }
        h >>= 1;
    }
}

static inline BOOL Unk_0210a098_isFinish(Unk_0210a098* e) {
    if (e == 0) {
        return FALSE;
    }
    s32 id = e->unk_00;
    if (id == 7) {
        return TRUE;
    }
    if (data_020ffc58->unk_20 == 2 && (id == 32 || id == 43 || id == 59)) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL Unk_0210a098_isStart(Unk_0210a098* e) {
    if (e == 0) {
        return FALSE;
    }
    s32 id = e->unk_00;
    if (id == 4) {
        return TRUE;
    }
    if (data_020ffc58->unk_20 == 2 && (id == 31 || id == 42 || id == 58)) {
        return TRUE;
    }
    return FALSE;
}

// REVISIT: single-field scalarized wrappers put cfg above parameter e and let AC's rotY matrix pointer take r6,
// forcing cfg into r7 (matching ROM r4=entry, r5=e, r6=temp, r7=cfg).
struct Unk_0210a098_CfgBox {
    Unk_020ffc58* p;
};

struct Unk_0210a098_MtxBox {
    MtxFx43* p;
};

static inline void Unk_0210a098_rotAxis(MtxFx43* m, const Unk_0210a098_Vec3& axis, fx32 rad) {
    fx16 s = Unk_0210a098_sinRad(rad);
    fx16 c = Unk_0210a098_cosRad(rad);
    MTX_RotAxis43(m, (const VecFx32*)&axis, s, c);
}

extern "C" void func_ov002_02106d48(Unk_0210a098* e) {
    if (!func_ov002_02106a20(e) && !Unk_0210a098_isFinish(e) && !Unk_0210a098_isStart(e) && !func_ov002_02106bc0(e)) {
        return;
    }
    if (data_ov002_0212e244) {
        // REVISIT: cfg wrapped in Unk_0210a098_CfgBox and declared before entry so mwcc colours entry=r4, e=r5, cfg=r7.
        Unk_0210a098_CfgBox cfg;
        Unk_ov002_0212e678_Entry* entry;
        MtxFx43 mtx;
        entry = data_ov002_0212e678->func_ov002_02126ee4(e->unk_00);
        cfg.p = data_020ffc58;

        if (e->unk_A8.ptr == 0) {
            std::string name("Tracks/");
            name += func_02094c00(cfg.p);
            const char* suffix;
            if (Unk_0210a098_isStart(e)) {
                suffix = "/ArrowStart";
            } else if (Unk_0210a098_isFinish(e)) {
                suffix = "/ArrowFinish";
            } else if (func_ov002_02106bc0(e)) {
                suffix = "/ArrowMultilap";
            } else if (func_ov002_02106a20(e)) {
                suffix = "/ArrowCheckpoint";
            } else {
                suffix = 0;
            }
            name += suffix;
            e->unk_A8 = new (data_020f56f4) elVisual3d();
            setModel(e->unk_A8.ptr, Unk_020069b8_T<Unk_020f35f0>(name.c_str()));
            e->unk_A8.ptr->unk_08 = 20;
            data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>(name.c_str()), FALSE);
            data_020f35e0->func_0203dc64(1)->func_02057ba4(e->unk_A8.ptr);
        }

        Unk_0210a098_rotY(&mtx, s_unk_0212b664[e->unk_9C]);
        VecFx32 dir;
        VecFx32 off;
        dir.x = entry->unk_24.x;
        dir.y = entry->unk_24.y;
        dir.z = entry->unk_24.z;
        MTX_MultVec33(&dir, (MtxFx33*)&mtx, &dir);
        func_02057654(&e->unk_A8.ptr->unk_20, (VecFx32*)&e->unk_28, &dir, (VecFx32*)&Unk_0210a098_Vec3(0, FX32_CONST(1), 0));

        if (e->unk_9E) {
            off.x = entry->unk_18.x;
            off.y = entry->unk_18.y;
            off.z = entry->unk_18.z;
        } else {
            off.x = entry->unk_0C.x;
            off.y = entry->unk_0C.y;
            off.z = entry->unk_0C.z;
        }
        MTX_MultVec33(&off, (MtxFx33*)&e->unk_94.ptr->unk_20, &off);
        *(Unk_0210a098_Vec3*)&e->unk_A8.ptr->unk_20._30 += off;

        if (e->unk_00 == 129 && cfg.p->unk_20 == 0) {
            MTX_Identity43(&e->unk_A8.ptr->unk_20);
            Unk_0210a098_rotAxis(&e->unk_A8.ptr->unk_20, Unk_0210a098_Vec3(-4095, 0, 0), 0x1922);
            *(Unk_0210a098_Vec3*)&e->unk_A8.ptr->unk_20._30 = e->unk_28;
            e->unk_A8.ptr->unk_20._32 += FX32_CONST(8);
        }
        e->unk_A8.ptr->unk_10 = 1;

        if (e->unk_AC.ptr == 0) {
            std::string name("Tracks/");
            name += func_02094c00(cfg.p);
            const char* suffix;
            if (Unk_0210a098_isStart(e)) {
                suffix = "/ArchStart";
            } else if (Unk_0210a098_isFinish(e)) {
                suffix = "/ArchFinish";
            } else if (func_ov002_02106bc0(e)) {
                suffix = "/ArchMultilap";
            } else if (func_ov002_02106a20(e)) {
                suffix = "/ArchCheckpoint";
            } else {
                suffix = 0;
            }
            name += suffix;
            e->unk_AC = new (data_020f56f4) elVisual3d();
            setModel(e->unk_AC.ptr, Unk_020069b8_T<Unk_020f35f0>(name.c_str()));
            e->unk_AC.ptr->unk_08 = 20;
            data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>(name.c_str()), FALSE);
            data_020f35e0->func_0203dc64(1)->func_02057ba4(e->unk_AC.ptr);
        }

        // REVISIT: local angle + Unk_0210a098_MtxBox match ROM's r6=m, r7=cfg, r8=neg/cos, r9=rad, sl=neg2.
        fx32 angle = s_unk_0212b654[e->unk_9C];
        Unk_0210a098_MtxBox mb;
        mb.p = &e->unk_AC.ptr->unk_20;
        Unk_0210a098_rotY(mb.p, angle);
        *(Unk_0210a098_Vec3*)&e->unk_AC.ptr->unk_20._30 = e->unk_28;
        if (e->unk_9E) {
            off.x = entry->unk_18.x;
            off.y = entry->unk_18.y;
            off.z = entry->unk_18.z;
        } else {
            off.x = entry->unk_0C.x;
            off.y = entry->unk_0C.y;
            off.z = entry->unk_0C.z;
        }
        MTX_MultVec33(&off, (MtxFx33*)&e->unk_94.ptr->unk_20, &off);
        *(Unk_0210a098_Vec3*)&e->unk_AC.ptr->unk_20._30 += off;

        if (e->unk_00 == 129 && cfg.p->unk_20 == 0) {
            MTX_Identity43(&e->unk_AC.ptr->unk_20);
            Unk_0210a098_rotAxis(&e->unk_AC.ptr->unk_20, Unk_0210a098_Vec3(-4095, 0, 0), 0x1922);
            *(Unk_0210a098_Vec3*)&e->unk_AC.ptr->unk_20._30 = e->unk_28;
            e->unk_AC.ptr->unk_20._32 += FX32_CONST(8);
        }
        e->unk_AC.ptr->unk_10 = 1;
    } else {
        if (e->unk_A8.ptr != 0) {
            e->unk_A8.ptr->unk_10 = 0;
        }
        if (e->unk_AC.ptr != 0) {
            e->unk_AC.ptr->unk_10 = 0;
        }
    }
}

extern "C" void func_ov002_02106cec(Unk_0210a098* e, s32* x, s32* y, s32* z) {
    *x = FX_Div(e->unk_28.x, FX32_CONST(32)) >> 12;
    *y = FX_Div(e->unk_28.y, FX32_CONST(8)) >> 12;
    *z = FX_Div(e->unk_28.z, FX32_CONST(32)) >> 12;
}

extern "C" BOOL func_ov002_02106c90(Unk_0210a098* e) {
    if (e == 0) {
        return FALSE;
    }
    s32 id = e->unk_00;
    if (id == 4) {
        return TRUE;
    }
    if (data_020ffc58->unk_20 == 2 && (id == 31 || id == 42 || id == 58)) {
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL func_ov002_02106c34(Unk_0210a098* e) {
    if (e == 0) {
        return FALSE;
    }
    s32 id = e->unk_00;
    if (id == 7) {
        return TRUE;
    }
    if (data_020ffc58->unk_20 == 2 && (id == 32 || id == 43 || id == 59)) {
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL func_ov002_02106bc0(Unk_0210a098* e) {
    if (e == 0) {
        return FALSE;
    }
    s32 id = e->unk_00;
    s32 env = data_020ffc58->unk_20;
    if (env == 2) {
        if (id == 18 || id == 60) {
            return TRUE;
        }
    } else if (env == 1) {
        if (id == 16) {
            return TRUE;
        }
    } else if (env == 0) {
        if (id == 23) {
            return TRUE;
        }
    }
    return FALSE;
}

extern "C" BOOL func_ov002_02106a20(Unk_0210a098* e) {
    if (e == 0) {
        return FALSE;
    }
    s32 id = e->unk_00;
    s32 env = data_020ffc58->unk_20;
    if (env == 0) {
        switch (id) {
        case 24:
        case 25:
        case 55:
        case 56:
        case 102:
        case 103:
        case 111:
        case 112:
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
        case 128:
        case 129:
            return TRUE;
        }
    } else if (env == 2) {
        switch (id) {
        case 19:
        case 24:
        case 33:
        case 44:
        case 61:
            return TRUE;
        }
    } else if (env == 1) {
        switch (id) {
        case 17:
        case 24:
        case 51:
        case 107:
            return TRUE;
        }
    }
    return FALSE;
}

// REVISIT: dead-stripped table to force mwcc's @stringBase0 literal order to match ROM (.data 0x0212ceb4..0x0212d008).
static const char* const s_str_order[] = {
    "/ArchStart", "/ArchFinish", "/ArchMultilap", "/ArchCheckpoint",
    "/ArrowStart", "/ArrowFinish", "/ArrowMultilap", "/ArrowCheckpoint",
};

static u8 s_pad_16[9];
static u8 s_pad_17[114];
static u8 s_pad_18[56];