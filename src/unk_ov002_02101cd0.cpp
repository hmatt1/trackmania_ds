// The track editor's screens (Unk_ov002_0212e240, data_ov002_0212e240): the pieces bar and its folders (read from a
// Lua layout), the help texts, the zoom slider and the touch screen's buttons.
// Its object has no -1 temporaries of src/unk_020069b8.h in .data.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdlib.h>
#include <vector>

#include "unk_0208a960.h"
#include "unk_02047bfc.h"
#include "unk_02042600.h"
#include "unk_020ffc58.h"
#include "unk_02046e5c.h"
#include "unk_020e54c0.h"
#include "unk_02060a0c.h"
#include "unk_020f35d0.h"
#include <string.h>
#include <stdio.h>

// ---- declarations of external functions / data ----

struct Unk_0210a098 {
    s32 unk_00;
};

struct Unk_0209d25c {
    u8 unk_000[0xa8];
    s32 unk_0A8;
    u8 unk_0AC[0xe7 - 0xac];
    u8 unk_0E7;
    u8 unk_0E8[0x104 - 0xe8];
    s32 unk_104;
    s32 unk_108;

    void func_0209a0a8(int dir);
    BOOL func_02099d98(int a);
    BOOL func_02099b7c();
    BOOL func_020999e0();
    void func_02099444();
    void func_020993c0();
    void func_02099398();
    void func_02099304();
    void func_020992bc();
    void func_02099054();
    void func_02098ff8();
    void func_02098f6c();
    void func_02098ee8(int arg);
    void func_02098e98(s32 next, BOOL a, BOOL b);
    void func_02098c94(fx32 a, int b);
    void func_02098b48(int mode);
    void func_02098ad8();
    void func_02098994(u32 id, BOOL keep);
};

extern const u32 Unk_0209d25c_keys[2][12];

void func_020baafc(Unk_02047bfc* e, const Unk_020069b8_T<Unk_020f3600>& h);

struct Unk_ov002_0212e598 {
    u8 unk_00[4];
    Unk_02093828 unk_04;
};

// The message box (src/unk_020ce8c4.cpp).
struct Unk_020ced38 {
    static void func_020ce91c(const char* name);
    static void func_020ce958(u8 v);
    static void func_020ce974(s32 a, u8 b);
};

// The sound effect names (src/unk_0203ddb0.cpp), made on first use; only the size and the two played here matter.
struct Unk_0203ddb0 {
    u8 unk_00[0x24];
    u8 unk_24[8];
    u8 unk_2C[0x68 - 0x2c];
    Unk_0203ddb0();
};

struct Unk_ov002_0212e674 {
    u8 unk_0000[0x2170];
    s32 unk_2170;
};

// A folder of the pieces bar (0x5c bytes, made by func_ov002_02102f28 from the Lua layout).
// REVISIT: read in an ARM block so that the copy of Unk_020069b8_T<Unk_020e54cc>'s default constructor that
// __cxa_vec_ctor gets for unk_28 is ARM and comes right after func_ov002_02102f28, as in the ROM (0x02103394).
#include <nitro/code32.h>
struct Unk_ov002_02101cd0_Folder {
    Unk_020069b8_T<Unk_020e54cc> unk_00;
    Unk_020069b8_T<Unk_020e54cc> unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A[10];
    s16 unk_14[10];
    Unk_020069b8_T<Unk_020e54cc> unk_28[10];
    u8 unk_50[10];

    Unk_ov002_02101cd0_Folder() : unk_00(0), unk_04(0), unk_08(0), unk_09(0) {
        memset(unk_14, -1, sizeof(unk_14));
        memset(unk_0A, 0, sizeof(unk_0A));
        memset(unk_50, 0xff, sizeof(unk_50));
    }
};
#include <nitro/codereset.h>

// The track piece catalog (src/unk_ov002_021267d4.cpp).
struct Unk_ov002_0212e678_Piece {
    u8 id;
    s32 shapeId;
    u8 unk_08;
    u8 unk_09;
    fx32 unk_0c;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    fx32 unk_1c;
    fx32 unk_20;
    fx32 unk_24;
    fx32 unk_28;
    fx32 unk_2c;
    u8 unk_30[4];
    char* name1;
    char* name2;
    fx32 unk_3c;
    fx32 unk_40;
    fx32 unk_44;
    fx32 unk_48;

    Unk_ov002_0212e678_Piece(u8 id_, s32 shapeId_, u8 u8_, u8 u9_, char* n1, char* n2)
        : id(id_), shapeId(shapeId_), unk_08(u8_), unk_09(u9_),
          unk_0c(0), unk_10(0), unk_14(0),
          unk_18(0), unk_1c(0), unk_20(0),
          unk_24(0), unk_28(0), unk_2c(-0xFFF),
          name1(n1), name2(n2),
          unk_3c(0), unk_40(0), unk_44(0x20000), unk_48(0x18000) {
        memset(unk_30, 0xFF, sizeof(unk_30));
    }
};

struct Unk_ov002_0212e678 {
    void func_ov002_02126e84(Unk_ov002_0212e678_Piece* piece);
};

extern "C" {
struct Unk_ov002_0212e240;
extern Unk_ov002_0212e240* data_ov002_0212e240;

extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_ov002_0212e678* data_ov002_0212e678;
extern Unk_0203ddb0* data_020f35dc;
extern Unk_020dd464* data_027e04a0;

void func_0208a388(char* dst, const char* src);
void func_02090c14(Unk_0208b3b8* g, u8 cell);
const char* func_02094bb4(Unk_020ffc58* m);
const char* func_02094c00(Unk_020ffc58* m);
u8 func_020bce30(Unk_020ffd2c* p, s32 a, u32 id);
// REVISIT: Unk_02090a08::func_02090060 returns Unk_0203fb84_T<Unk_0208e034> (whose release() caches ptr before refCount--),
// whereas src/unk_0208a960.h declares it returning Unk_Ptr<Unk_0208e034> (which reloads ptr from the stack in Thumb).
Unk_0203fb84_T<Unk_0208e034> _ZN12Unk_02090a0813func_02090060Em(Unk_02090a08* self, u32 id);

BOOL func_ov002_02124d00(Unk_ov002_0212e674* g);
Unk_0203fb84_T<Unk_02057d90> _ZN12Unk_020f35e013func_0203dc64El(Unk_020f35e0* self, s32 idx);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign, fx32 width);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_0208e034* func_02090d94(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
Unk_0208e034* func_02090f14(Unk_020ffc08* m, const Unk_020069b8_T<Unk_020f3610>& res, int cell, const Unk_Vec2& pos);
void func_ov002_021033a0(Unk_ov002_0212e240* p);
void _ZN12Unk_0209d25c13func_02098ee8Ei(Unk_0209d25c* self);
void func_ov002_02124954(Unk_ov002_0212e674* g);
void func_ov002_021247e8(Unk_ov002_0212e674* g);
s32 func_ov002_02125208(Unk_ov002_0212e674* g);
s32 func_ov002_021252d8(Unk_ov002_0212e674* g);

void func_ov002_02103f2c(Unk_ov002_0212e240* p);
void func_ov002_02103a00(Unk_ov002_0212e240* p);
void func_ov002_0210373c(Unk_ov002_0212e240* p, s32 mode);
Unk_ov002_02101cd0_Folder* func_ov002_02102f28(Unk_ov002_0212e240* p, Unk_02060598_Obj* doc, const char* name);
void func_ov002_02102d1c(Unk_ov002_0212e240* p, Unk_ov002_02101cd0_Folder* a, u8 b);
void func_ov002_02102c28(Unk_ov002_0212e240* p, const Unk_020069b8_T<Unk_020e54cc>& name);
void func_ov002_02101e68(Unk_ov002_0212e240* p, int a, int b);
void func_ov002_02101d0c(Unk_ov002_0212e240* p, u8 show);
void func_ov002_02101dfc(Unk_ov002_0212e240* p, s32 idx, u16 cell, const Unk_Vec2* pos);
}

// The x of the five piece buttons.
static const s32 data_ov002_0212b618[5] = {23, 56, 89, 122, 155};

// The help's icons by control scheme (unk_03C).
static const s32 data_ov002_0212b62c[2][4] = {{0, 1, 2, 3}, {4, 8, 2, 36}};

static const char* data_ov002_0212c9d8[3] = {
    "Editor/cell/StadiumBlocks",
    "Editor/cell/DesertBlocks",
    "Editor/cell/RallyBlocks",
};

static const char* data_ov002_0212c9c0[3] = {
    "Editor/cell/StadiumFolders",
    "Editor/cell/DesertFolders",
    "Editor/cell/RallyFolders",
};

static const char* data_ov002_0212c9cc[3] = {
    "Editor/cell/EditorStadium",
    "Editor/cell/EditorDesert",
    "Editor/cell/EditorRally",
};

// REVISIT: the environment (stadium/desert/rally) read in a one-pass loop: loaded before the object of the call
// it is an argument of, as in the ROM (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
// The original probably had an inline getter with a real test in it.
static inline s32 Unk_ov002_02101cd0_env() {
    s32 env;
    for (int i = 0; i < 1; i++) {
        env = data_020ffc58->unk_20;
    }
    return env;
}

// REVISIT: the help texts' positions; the ROM converts these from double at run time (_dfix) where others are folded
// to integers; a double local in an inline function keeps the conversion (a literal or a macro folds).
static inline fx32 Unk_ov002_02101cd0_FX(int v) {
    double d = (double)(v << 12) + 0.5;
    return (fx32)d;
}

// ---- the unit ----

struct Unk_ov002_0212e240 {
    Unk_0209d25c* unk_000;
    Unk_0203fb84_T<Unk_02057d90> unk_004;
    Unk_Ptr<Unk_02090a08> unk_008;
    Unk_Ptr<Unk_02090a08> unk_00C;
    Unk_0203fb84_T<Unk_02047bfc> unk_010;
    s32 unk_014;
    s32 unk_018;
    s32 unk_01C;
    s32 unk_020;
    s32 unk_024;
    s32 unk_028;
    Unk_Ptr<Unk_0208e034> unk_02C;
    u8 unk_030;
    u8 unk_031[3];
    s32 unk_034;
    fx32 unk_038;
    u8 unk_03C;
    u8 unk_03D;
    u8 unk_03E[2];
    Unk_0203fb84_T<Unk_02047bfc> unk_040;
    Unk_Ptr<Unk_0208e034> unk_044[7];
    Unk_0208fd8c* unk_060;
    Unk_Ptr<Unk_0208e034> unk_064;
    Unk_0208fd8c* unk_068[3];
    s32 unk_074;
    s32 unk_078;
    s32 unk_07C;
    Unk_Ptr<Unk_0208e034> unk_080;
    s32 unk_084;
    Unk_Ptr<Unk_0208e034> unk_088[5];
    Unk_0208fd8c* unk_09C;
    Unk_Ptr<Unk_0208e034> unk_0A0[4];
    Unk_Ptr<Unk_0208e034> unk_0B0[5];
    Unk_Ptr<Unk_0208e034> unk_0C4[5];
    Unk_Ptr<Unk_0208e034> unk_0D8;
    Unk_Ptr<Unk_0208e034> unk_0DC;
    Unk_Ptr<Unk_0208e034> unk_0E0;
    s32 unk_0E4;
    Unk_Ptr<Unk_0208e034> unk_0E8[6];
    Unk_Ptr<Unk_0208e034> unk_100;
    u8 unk_104;
    u8 unk_105;
    u8 unk_106[2];
    Unk_Ptr<Unk_0208e034> unk_108;
    Unk_Ptr<Unk_0208e034> unk_10C;
    u8 unk_110;
    u8 unk_111[3];
    s32 unk_114;
    Unk_0208fd8c* unk_118[5];
    s32 unk_12C;
    u8 unk_130;
    u8 unk_131[3];
    std::vector<Unk_ov002_02101cd0_Folder*> unk_134;
    Unk_ov002_02101cd0_Folder* unk_140;
    u32 unk_144;
    u8 unk_148;
    u8 unk_149;
    u8 unk_14A[2];
    s32 unk_14C;
    s32 unk_150;

    Unk_ov002_0212e240();
    ~Unk_ov002_0212e240();
};

Unk_ov002_0212e240* data_ov002_0212e240;

// REVISIT: func_ov002_02105bac's and func_ov002_02105a6c's bodies, which func_ov002_02105c3c has inline although it
// comes before them in the source (the compiler inlines only what is defined above); static inline helpers here.
static inline void Unk_ov002_02101cd0_blinkCounter(Unk_ov002_0212e240* p, s32 arg) {
    Unk_0208e034* n = p->unk_080.ptr;
    if (n->unk_88.size() == 0) {
        return;
    }
    Unk_0208b3b8& g = n->unk_88[0];
    if (func_ov002_02124d00(data_ov002_0212e674)) {
        p->unk_084 += arg;
        if (p->unk_084 < 30) {
            g.unk_0C.ptr->setUnk46(0);
            return;
        }
        if (p->unk_084 > 60) {
            p->unk_084 = 0;
        }
    } else {
        p->unk_084 = 0;
    }
    g.unk_0C.ptr->setUnk46(p->unk_114);
}

// Whether a touch at (x, y) is on the editor's panels (not on the track).
static inline BOOL Unk_ov002_02101cd0_onPanel(Unk_ov002_0212e240* p, s32 x, s32 y, BOOL a) {
    s32 limit = 230;
    if (a && !p->unk_000->unk_0E7) {
        BOOL keyHeld = data_020e54c0->vf2(Unk_0209d25c_keys[p->unk_03C][10]);
        if (p->unk_000->unk_108 != 0 || keyHeld) {
            limit = 195;
        }
    }
    return (y >= 160 || (y > 136 && x > 200) || (y < 32 && x < ((p->unk_105 || p->unk_104) ? 168 : 32)) || x > limit);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline void Unk_ov002_02101cd0_playSound24() {
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_24);
}

static inline void Unk_ov002_02101cd0_playSound2C() {
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_2C);
}

Unk_ov002_0212e240::Unk_ov002_0212e240()
    : unk_000(0),
      unk_004(0),
      unk_008(0),
      unk_00C(0),
      unk_010(0),
      unk_014(0),
      unk_018(0),
      unk_01C(0),
      unk_020(0),
      unk_024(0),
      unk_028(0),
      unk_030(0),
      unk_034(0),
      unk_038(FX32_ONE),
      unk_03C(0),
      unk_040(0),
      unk_064(0),
      unk_074(36),
      unk_078(600),
      unk_104(0),
      unk_105(1),
      unk_114(0),
      unk_12C(0),
      unk_130(0),
      unk_140(0),
      unk_144(0),
      unk_14C(-1) {
    for (int i = 0; i < 5; i++) {
        unk_118[i] = 0;
    }
    Unk_02042600* s = data_020f361c;
    unk_03C = ((Unk_020b00a4*)s->unk_04[s->unk_02 * 3].unk_00)->unk_0C == 0;
}

Unk_ov002_0212e240::~Unk_ov002_0212e240() {
    func_ov002_02103a00(this);
}

static inline BOOL Unk_ov002_02101cd0_busy(Unk_ov002_0212e240* p) {
    return p->unk_000->unk_104 != 0 || p->unk_12C != 0;
}
static inline BOOL Unk_ov002_02101cd0_busy2(Unk_ov002_0212e240* p) {
    return Unk_ov002_02101cd0_busy(p) || p->unk_000->unk_0E7 != 0;
}

// The editor's frame: the blinking counter, the slide-in of the pieces bar, the zoom slider, then the touch screen's
// buttons (by id: 0..4 the folder's pieces, 31/32 the folder's scrolling, 33/34, 27..30 the camera).
extern "C" BOOL func_ov002_02105c3c(Unk_ov002_0212e240* p, s32 dt) {
    Unk_ov002_02101cd0_blinkCounter(p, dt);
    if (p->unk_104 != 0 && !p->unk_0E8[0].ptr->isMoving()) {
        if (p->unk_105 != 0) {
            for (int i = 0; i < p->unk_0E4; i++) {
                p->unk_0E8[i].ptr->unk_53 = 1;
            }
        } else {
            p->unk_100.ptr->func_0208c4d8(1);
        }
        p->unk_104 = 0;
    }
    p->unk_07C -= dt;
    if (p->unk_105 != 0 && p->unk_07C <= 0) {
        p->unk_07C = 600;
        func_ov002_02101d0c(p, 0);
    }
    if (p->unk_074 != 21) {
        p->unk_078 -= dt;
        if (p->unk_078 <= 0) {
            func_ov002_02101e68(p, 21, 0);
        }
    }
    Unk_020e54c0* in = data_020e54c0;
    BOOL held = in->vf12();
    if (p->unk_030 != 0) {
        if (in->vf9()) {
            s32 x;
            s32 y = 0;
            in->vf10(0, &x, &y);
            fx32 v = p->unk_034 + (fx32)((double)(y << 12) + 0.5);
            fx32 maxY = FX_MulInline(p->unk_038, FX32_CONST(41)) + FX32_CONST(61);
            if (v < FX32_CONST(61)) {
                v = FX32_CONST(61);
            }
            if (v > maxY) {
                v = maxY;
            }
            p->unk_02C.ptr->func_0208c7bc(p->unk_02C.ptr->unk_20.x, v);
            fx32 val = FX32_CONST(40);
            val += FX_MulInline(FX_Div(v - FX32_CONST(61), FX32_CONST(41)), FX32_CONST(110));
            p->unk_000->func_02098c94(val, 1);
        } else {
            p->unk_030 = 0;
        }
        return 1;
    }
    if (p->unk_130 != 0) {
        if (in->vf9()) {
            Unk_0209d25c* e = p->unk_000;
            return !Unk_ov002_02101cd0_busy2(p);
        }
        p->unk_130 = 0;
    }
    if (in->vf2(Unk_0209d25c_keys[p->unk_03C][10])) {
        if (in->vf9()) {
            s32 x;
            s32 y = 0;
            in->vf10(0, &x, &y);
            if (Unk_ov002_02101cd0_onPanel(p, x, y, 0)) {
                return 1;
            }
        } else {
            p->unk_008.ptr->func_020901f8();
            return 0;
        }
    }
    if (in->vf9() && !held) {
        Unk_0209d25c* e = p->unk_000;
        s32 mode = e->unk_0A8;
        // REVISIT: written as a negated && chain: the || form merges mode == 2 || mode == 3 into a range test.
        if (!(mode != 0 && e->unk_104 == 0 && e->unk_108 == 0 && e->unk_0E7 == 0 && mode != 2 && mode != 3)) {
            return 0;
        }
    }
    s32 id = p->unk_008.ptr->func_020901f8();
    switch (id) {
    case 33:
        p->unk_000->func_02099b7c();
        p->unk_130 = 1;
        return 1;
    case 34:
        p->unk_000->func_020999e0();
        p->unk_130 = 1;
        return 1;
    case 27:
        p->unk_000->func_02099d98(1);
        p->unk_130 = 1;
        return 1;
    case 28:
        p->unk_000->func_02099d98(0);
        p->unk_130 = 1;
        return 1;
    case 29:
        p->unk_000->func_0209a0a8(0);
        p->unk_130 = 1;
        return 1;
    case 30:
        p->unk_000->func_0209a0a8(1);
        p->unk_130 = 1;
        return 1;
    }
    if (in->vf2(Unk_0209d25c_keys[p->unk_03C][10]) ||
        (in->vf9() && !held && (p->unk_000->unk_0A8 == 0 || p->unk_000->unk_104 != 0 || p->unk_000->unk_108 != 0))) {
        return 0;
    }
    if (id != -1) {
    p->unk_12C = 0;
    p->unk_130 = 1;
    switch (id) {
    case 14: {
        p->unk_030 = 1;
        s32 x;
        s32 y = 0;
        in->vf10(0, &x, &y);
        // REVISIT: a one-pass loop loads the slider's y before the conversion, as in the ROM.
        fx32 top;
        for (int i = 0; i < 1; i++) {
            top = p->unk_02C.ptr->unk_20.y;
        }
        p->unk_034 = top - (fx32)((double)(y << 12) + 0.5);
        func_ov002_02101d0c(p, 0);
        break;
    }
    case 10:
        func_ov002_02101d0c(p, 0);
        p->unk_000->func_02099398();
        break;
    case 11:
        func_ov002_02101d0c(p, 0);
        func_ov002_02124954(data_ov002_0212e674);
        p->unk_000->func_02099444();
        break;
    case 12:
        func_ov002_02101d0c(p, 0);
        func_ov002_021247e8(data_ov002_0212e674);
        p->unk_000->func_020993c0();
        break;
    case 15:
        func_ov002_02101d0c(p, 0);
        p->unk_000->func_02099304();
        break;
    case 9:
        func_ov002_02101d0c(p, 0);
        p->unk_000->func_02098b48(3);
        func_ov002_02101e68(p, id, 0);
        break;
    case 13:
        func_ov002_02101e68(p, id, 0);
        p->unk_000->func_02098e98(106, 0, 1);
        break;
    case 20:
        if (data_020ffc58->unk_10 == 7) {
            break;
        }
        func_ov002_02101e68(p, id, 0);
        p->unk_000->func_02098e98(109, 0, 1);
        break;
    case 16:
        if (data_020ffd2c->unk_04 != 0) {
            Unk_ov002_02101cd0_playSound2C();
            break;
        }
        p->unk_14C = -1;
        if (data_ov002_0212e598->unk_04.func_020936dc()) {
            p->unk_000->func_02098e98(113, 1, 1);
            break;
        }
        func_ov002_02101e68(p, id, 0);
        Unk_020ced38::func_020ce974(113, 1);
        Unk_020ced38::func_020ce91c("CustomDataSaveValidateMsg");
        Unk_020ced38::func_020ce958(1);
        p->unk_000->func_02098e98(151, 0, 1);
        break;
    case 17:
        if (data_020ffdc8->func_020d1ad8() == 0) {
            func_ov002_02101e68(p, id, 0);
            Unk_020ced38::func_020ce974(86, 1);
            Unk_020ced38::func_020ce91c("CustomDataNoTracksMsg");
            Unk_020ced38::func_020ce958(1);
            p->unk_000->func_02098e98(151, 0, 1);
            break;
        }
        // REVISIT: the ROM sets up no argument (r1 is whatever it holds) for this function, whose name says it takes an
        // int; called through its symbol with none.
        _ZN12Unk_0209d25c13func_02098ee8Ei(p->unk_000);
        break;
    case 7:
        func_ov002_02101d0c(p, 0);
        if (data_020ffc58->unk_10 == 7) {
            break;
        }
        p->unk_000->func_02098b48(0);
        func_ov002_02101e68(p, id, 0);
        break;
    case 8:
        func_ov002_02101d0c(p, 0);
        p->unk_000->func_02098b48(2);
        func_ov002_02101e68(p, id, 0);
        break;
    case 5:
        func_ov002_02101e68(p, 5, 0);
        p->unk_000->func_02098f6c();
        return 1;
    case 18:
        func_ov002_02101d0c(p, 0);
        if (data_020ffc58->unk_10 == 7) {
            p->unk_000->func_02099054();
            break;
        }
        p->unk_000->func_020992bc();
        func_ov002_02101e68(p, id, 0);
        break;
    case 19: {
        func_ov002_02101d0c(p, 0);
        s32 mode = data_020ffc58->unk_10;
        if (mode != 7) {
            p->unk_000->func_02098ad8();
        } else if (mode == 7) {
            p->unk_000->func_02099054();
        }
        break;
    }
    case 6:
        func_ov002_02101d0c(p, 0);
        func_ov002_02101e68(p, id, 0);
        p->unk_000->func_02098994(0, 0);
        if (p->unk_140->unk_04 != Unk_020069b8_T<Unk_020e54cc>((const char*)0)) {
            func_ov002_02102c28(p, p->unk_140->unk_04);
            Unk_ov002_02101cd0_playSound24();
        } else {
            Unk_ov002_02101cd0_playSound2C();
        }
        break;
    case 31: {
        Unk_ov002_02101cd0_Folder* f = p->unk_140;
        if (f->unk_09 == 0) {
            break;
        }
        f->unk_09--;
        func_ov002_02102d1c(p, p->unk_140, 1);
        break;
    }
    case 32: {
        Unk_ov002_02101cd0_Folder* f = p->unk_140;
        if (f->unk_08 - f->unk_09 <= 3) {
            break;
        }
        f->unk_09++;
        func_ov002_02102d1c(p, p->unk_140, 1);
        break;
    }
    case 35:
        func_ov002_02101d0c(p, p->unk_105 ? (u8)0 : (u8)1);
        p->unk_130 = 1;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4: {
        func_ov002_02101d0c(p, 0);
        s32 idx = id;
        Unk_ov002_02101cd0_Folder* f = p->unk_140;
        // REVISIT: the cast gives the ROM's signed compare (ble); func_ov002_02102d1c's same test is unsigned.
        if ((s32)f->unk_08 > 5) {
            idx = id + (f->unk_09 - 1);
        }
        u8 piece = f->unk_14[idx];
        if (piece == 255) {
            func_ov002_02102c28(p, f->unk_28[idx]);
            if (p->unk_140->unk_14[0] == 255) {
                func_ov002_02101e68(p, 6, 0);
            }
            break;
        }
        Unk_020ffc58* m = data_020ffc58;
        if (m->unk_10 == 7 && f->unk_50[idx] == 0) {
            p->unk_000->func_02098b48(3);
            p->unk_12C = 0;
            break;
        }
        func_ov002_02101e68(p, 0, 0);
        p->unk_0D8.ptr->func_0208c4d8(0);
        BOOL busy = func_ov002_02124d00(data_ov002_0212e674);
        Unk_020ffd2c* prog = data_020ffd2c;
        BOOL locked = 0;
        if (data_020ffc58->unk_10 != 7) {
            locked = func_020bce30(prog, m->unk_20, piece);
        }
        if (!(busy || locked) || prog->unk_00 != 0) {
            p->unk_12C = piece;
            p->unk_0D8.ptr->func_0208c7bc((fx32)((double)(data_ov002_0212b618[id] << 12) + 0.5), FX32_CONST(160));
            p->unk_0D8.ptr->func_0208c4d8(1);
            p->unk_000->func_02098b48(1);
        } else {
            p->unk_000->func_02098b48(3);
            p->unk_12C = 0;
            Unk_ov002_02101cd0_playSound2C();
        }
        break;
    }
    }
    return 1;
    }
    p->unk_12C = 0;
    if (p->unk_130 != 0 && in->vf9()) {
        return 1;
    }
    p->unk_130 = 0;
    return 0;
}


extern "C" void func_ov002_02105bac(Unk_ov002_0212e240* p, s32 arg) {
    Unk_ov002_02101cd0_blinkCounter(p, arg);
}

static inline fx32 Unk_ov002_02101cd0_lerp(fx32 a, fx32 b, fx32 t) {
    return a + FX_MulInline(t, b - a);
}

extern "C" void func_ov002_02105b08(Unk_ov002_0212e240* p, fx32 t) {
    if (t == p->unk_038) {
        return;
    }
    if (t == 0 || t > FX32_ONE) {
        p->unk_038 = FX32_ONE;
        return;
    }
    if (t < p->unk_038) {
        p->unk_038 = t;
        Unk_0208e034* n = p->unk_02C.ptr;
        fx32 y = n->unk_20.y;
        fx32 maxY = FX_MulInline(p->unk_038, FX32_CONST(41)) + FX32_CONST(61);
        if (y < FX32_CONST(61)) {
            y = FX32_CONST(61);
        }
        if (y > maxY) {
            y = maxY;
        }
        n->func_0208c7bc(n->unk_20.x, y);
        fx32 val = FX32_CONST(40);
        val += FX_MulInline(FX_Div(y - FX32_CONST(61), FX32_CONST(41)), FX32_CONST(110));
        p->unk_000->func_02098c94(val, 0);
    } else {
        p->unk_038 = t;
    }
}

extern "C" BOOL func_ov002_02105a6c(Unk_ov002_0212e240* p, s32 x, s32 y, BOOL a) {
    return Unk_ov002_02101cd0_onPanel(p, x, y, a);
}

// REVISIT: not inlined in the ROM (ARM copies called from func_ov002_02104000); auto_inline off keeps them out of
// line (as overlay 3's func_ov003_021159d8 / func_ov003_021159b8).
#include <nitro/code32.h>
#pragma auto_inline off
extern "C" void func_ov002_02105a4c(Unk_02047bfc* e, const Unk_02047bfc::H& h) {
    e->unk_38 = h;
    e->unk_6D_2 = 1;
}

extern "C" void func_ov002_02105a2c(Unk_02047bfc* e, const Unk_02047bfc::H& h) {
    e->unk_3C = h;
    e->unk_6D_3 = 1;
}
#pragma auto_inline reset
#include <nitro/codereset.h>

// The pieces bar's buttons' size (one pointer read for both stores).
static inline void Unk_ov002_02101cd0_size(Unk_0208e034* n, fx32 w, fx32 h) {
    n->unk_30.x = w;
    n->unk_30.y = h;
}

// REVISIT: the buttons' two sound names read through inline getters into references in the loops' bodies: mwcc
// hoists them out of the loops and spills them after the other locals, as in the ROM.
static inline const Unk_02060e30_Name& Unk_ov002_02101cd0_snd1(Unk_020ffc08* m) {
    return m->unk_24;
}

static inline const Unk_02060e30_Name& Unk_ov002_02101cd0_snd2(Unk_020ffc08* m) {
    return m->unk_2C;
}

// REVISIT: the resource manager read through an inline getter: its spill slot comes after the inline operator='s
// (docs/2026-11-30_mwcc_compiler_behaviour.md, "Stack slots: where a value goes", group 4).
static inline Unk_020dd5c8* Unk_ov002_02101cd0_res() {
    return data_020e54c4;
}

// Builds the editor's screens: the top and bottom backgrounds, the help texts, the pieces bar and its folders, the
// buttons of the touch screen and the camera buttons.
extern "C" void func_ov002_02104000(Unk_ov002_0212e240* p) {
    Unk_020ffc08* m = data_020ffc08;
    p->unk_004 = _ZN12Unk_020f35e013func_0203dc64El(data_020f35e0, 0);
    Unk_020dd5c8* g = Unk_ov002_02101cd0_res();
    BOOL puzzle = data_020ffc58->unk_10 == 7 ? TRUE : FALSE;
    g->vf72(Unk_020069b8_T<Unk_020f3610>("Editor/cell/EditorTop"), 1);
    p->unk_00C = new Unk_02090a08(_ZN12Unk_020f35e013func_0203dc64El(data_020f35e0, 0), 1);
    Unk_02047bfc::H bg("editor/screen/ContextSensitiveTopBG");
    if (p->unk_040.ptr != 0) {
        p->unk_040.ptr->unk_10 = 0;
        p->unk_004.ptr->func_02057a10(p->unk_040.ptr);
    }
    p->unk_040 = (Unk_02047bfc*)0;
    p->unk_040 = new (data_020fbf2c) Unk_02047bfc();
    p->unk_040.ptr->unk_34 = 6;
    func_ov002_02105a4c(p->unk_040.ptr, bg);
    func_ov002_02105a2c(p->unk_040.ptr, bg);
    func_020baafc(p->unk_040.ptr, Unk_02047bfc::H("editor/screen/help_all"));
    p->unk_040.ptr->func_02070a04(0, 1);
    p->unk_040.ptr->unk_10 = 1;
    p->unk_004.ptr->func_02057ba4(p->unk_040.ptr);
    p->unk_060 = func_02090fa4(m, "", FX32_CONST(4), FX32_CONST(23), 1, 0, 0, FX32_CONST(252));
    p->unk_00C.ptr->func_0209073c(Unk_Ptr<Unk_0208e034>(p->unk_060));
    p->unk_064 = func_02090e0c(m, 125, Unk_Vec2(0, 0));
    p->unk_00C.ptr->func_0209073c(p->unk_064);
    for (int i = 0; i < 3; i++) {
        p->unk_068[i] = func_02090fa4(m, "", FX32_CONST(100), FX32_CONST(30), 0, 0, 0, FX32_CONST(252));
        p->unk_00C.ptr->func_0209073c(Unk_Ptr<Unk_0208e034>(p->unk_068[i]));
    }
    for (int i = 0; i < 7; i++) {
        p->unk_044[i] = func_02090e0c(m, 125, Unk_Vec2(0, 0));
        p->unk_044[i].ptr->func_0208c4d8(0);
        p->unk_00C.ptr->func_0209073c(p->unk_044[i]);
    }
    p->unk_080 = func_02090e0c(m, 117, Unk_Vec2(FX32_CONST(115), FX32_CONST(173)));
    p->unk_00C.ptr->func_0209073c(p->unk_080);
    p->unk_09C = func_02090fa4(m, "0", FX32_CONST(40), FX32_CONST(183), 1, 0, 0, FX32_CONST(252));
    p->unk_00C.ptr->func_0209073c(Unk_Ptr<Unk_0208e034>(p->unk_09C));
    g->vf72(Unk_020069b8_T<Unk_020f3610>(data_ov002_0212c9cc[Unk_ov002_02101cd0_env()]), 0);
    p->unk_008 = new Unk_02090a08(_ZN12Unk_020f35e013func_0203dc64El(data_020f35e0, 0), 0);
    p->unk_0A0[0] = func_02090d94(m, 121, 27, 0, Unk_Vec2(FX32_CONST(206), 0));
    p->unk_0A0[1] = func_02090d94(m, 122, 28, 0, Unk_Vec2(FX32_CONST(206), FX32_CONST(33)));
    p->unk_0A0[2] = func_02090d94(m, 124, 30, 0, Unk_Vec2(FX32_CONST(202), FX32_CONST(72)));
    p->unk_0A0[3] = func_02090d94(m, 123, 29, 0, Unk_Vec2(FX32_CONST(202), FX32_CONST(104)));
    for (int i = 0; i < 4; i++) {
        p->unk_0A0[i].ptr->unk_4C = 2;
        p->unk_008.ptr->func_0209073c(p->unk_0A0[i]);
    }
    p->unk_0E0 = func_02090d94(m, 118, 31, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(data_ov002_0212b618[0]), FX32_CONST(160)));
    p->unk_0E0.ptr->unk_50 = 0;
    p->unk_0E0.ptr->unk_51 = 0;
    p->unk_0E0.ptr->func_0208c4d8(0);
    p->unk_008.ptr->func_0209073c(p->unk_0E0);
    p->unk_0DC = func_02090d94(m, 119, 32, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(data_ov002_0212b618[4]), FX32_CONST(160)));
    p->unk_0DC.ptr->unk_50 = 0;
    p->unk_0DC.ptr->unk_51 = 0;
    p->unk_0DC.ptr->func_0208c4d8(0);
    p->unk_008.ptr->func_0209073c(p->unk_0DC);
    s32 env = data_020ffc58->unk_20;
    const char* blocks = data_ov002_0212c9d8[env];
    const char* folders = data_ov002_0212c9c0[env];
    data_020e54c4->vf38(Unk_020069b8_T<Unk_020f3610>(blocks));
    data_020e54c4->vf38(Unk_020069b8_T<Unk_020f3610>(folders));
    for (int i = 0; i < 5; i++) {
        const Unk_02060e30_Name& s24 = Unk_ov002_02101cd0_snd1(m);
        const Unk_02060e30_Name& s2c = Unk_ov002_02101cd0_snd2(m);
        p->unk_0B0[i] = func_02090f14(m, Unk_020069b8_T<Unk_020f3610>(blocks), 0,
                                      Unk_Vec2(Unk_ov002_02101cd0_FX(data_ov002_0212b618[i]), FX32_CONST(160)));
        p->unk_0B0[i].ptr->unk_08 = i;
        p->unk_0B0[i].ptr->unk_70 = s24;
        p->unk_0B0[i].ptr->unk_74 = s2c;
        p->unk_0B0[i].ptr->unk_50 = 0;
        p->unk_0B0[i].ptr->unk_51 = 0;
        p->unk_0B0[i].ptr->func_0208c4d8(0);
        p->unk_0B0[i].ptr->unk_4C = 2;
        Unk_ov002_02101cd0_size(p->unk_0B0[i].ptr, FX32_CONST(32), FX32_CONST(32));
        p->unk_008.ptr->func_0209073c(p->unk_0B0[i]);
        p->unk_0C4[i] = func_02090f14(m, Unk_020069b8_T<Unk_020f3610>(folders), 0,
                                      Unk_Vec2(Unk_ov002_02101cd0_FX(data_ov002_0212b618[i]), FX32_CONST(160)));
        p->unk_0C4[i].ptr->unk_70 = s24;
        p->unk_0C4[i].ptr->unk_74 = s2c;
        p->unk_0C4[i].ptr->unk_08 = i;
        p->unk_0C4[i].ptr->unk_50 = 0;
        p->unk_0C4[i].ptr->unk_51 = 0;
        p->unk_0C4[i].ptr->func_0208c4d8(0);
        p->unk_0C4[i].ptr->unk_4C = 2;
        Unk_ov002_02101cd0_size(p->unk_0C4[i].ptr, FX32_CONST(32), FX32_CONST(32));
        p->unk_008.ptr->func_0209073c(p->unk_0C4[i]);
    }
    p->unk_0B0[0].ptr->unk_4C = -2;
    p->unk_0D8 = func_02090d94(m, 120, 0, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(data_ov002_0212b618[0]), FX32_CONST(160)));
    p->unk_0D8.ptr->unk_4C = -4;
    p->unk_0D8.ptr->unk_53 = 0;
    p->unk_0D8.ptr->func_0208c4d8(0);
    p->unk_008.ptr->func_0209073c(p->unk_0D8);
    func_ov002_021033a0(p);
    bg.func_020443bc("editor/screen/EditorBottomBG");
    p->unk_010 = new (data_020fbf2c) Unk_02047bfc();
    p->unk_010.ptr->unk_34 = 2;
    func_ov002_02105a4c(p->unk_010.ptr, bg);
    func_ov002_02105a2c(p->unk_010.ptr, bg);
    func_020baafc(p->unk_010.ptr, bg);
    p->unk_010.ptr->unk_10 = 1;
    p->unk_010.ptr->func_02070a04(0, 1);
    p->unk_004.ptr->func_02057ba4(p->unk_010.ptr);
    for (int i = 0; i < 5; i++) {
        p->unk_088[i] = func_02090e0c(m, 115, Unk_Vec2(Unk_ov002_02101cd0_FX(data_ov002_0212b618[i] + 4), FX32_CONST(162)));
        p->unk_088[i].ptr->unk_4C = -2;
        p->unk_008.ptr->func_0209073c(p->unk_088[i]);
    }
    Unk_Ptr<Unk_0208e034> n = func_02090d94(m, 100, 6, 0, Unk_Vec2(FX32_CONST(1), FX32_CONST(160)));
    p->unk_028 = n.ptr->unk_08;
    p->unk_008.ptr->func_0209073c(n);
    n = func_02090d94(m, 108, 11, 0, Unk_Vec2(FX32_CONST(211), FX32_CONST(137)));
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    p->unk_020 = n.ptr->unk_08;
    p->unk_008.ptr->func_0209073c(n);
    n = func_02090d94(m, 109, 12, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(137)));
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    p->unk_024 = n.ptr->unk_08;
    p->unk_008.ptr->func_0209073c(n);
    n = func_02090d94(m, 112, 9, 0, Unk_Vec2(FX32_CONST(188), FX32_CONST(161)));
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    n.ptr->unk_51 = 1;
    p->unk_01C = n.ptr->unk_08;
    p->unk_008.ptr->func_0209073c(n);
    n = func_02090d94(m, 113, 7, 0, Unk_Vec2(FX32_CONST(211), FX32_CONST(161)));
    n.ptr->unk_51 = 1;
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    p->unk_018 = n.ptr->unk_08;
    p->unk_008.ptr->func_0209073c(n);
    if (puzzle) {
        n.ptr->unk_51 = 0;
        n.ptr->unk_53 = 0;
        func_02090c14(&n.ptr->unk_88[0], 43);
    }
    n = func_02090d94(m, 114, 8, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(161)));
    n.ptr->unk_51 = 1;
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    p->unk_014 = n.ptr->unk_08;
    p->unk_008.ptr->func_0209073c(n);
    n = func_02090d94(m, 111, 19, 0, Unk_Vec2(FX32_CONST(232), 0));
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    p->unk_008.ptr->func_0209073c(n);
    n = func_02090d94(m, 110, 18, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(24)));
    n.ptr->unk_70 = m->unk_24;
    n.ptr->unk_74 = m->unk_2C;
    p->unk_008.ptr->func_0209073c(n);
    p->unk_02C = func_02090d94(m, 116, 14, 0, Unk_Vec2(FX32_CONST(234), FX32_CONST(80)));
    p->unk_008.ptr->func_0209073c(p->unk_02C);
    p->unk_07C = 600;
    p->unk_105 = 1;
    p->unk_100 = func_02090d94(m, 106, 35, 0, Unk_Vec2(0, 0));
    p->unk_100.ptr->unk_4C = 2;
    p->unk_100.ptr->unk_70 = m->unk_24;
    p->unk_100.ptr->unk_74 = m->unk_2C;
    p->unk_008.ptr->func_0209073c(p->unk_100);
    p->unk_0E4 = 0;
    s32 x = 0;
    if (!puzzle) {
        p->unk_0E8[p->unk_0E4++] = func_02090d94(m, 105, 20, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
        x += 24;
        p->unk_0E8[p->unk_0E4++] = func_02090d94(m, 102, 16, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
        x += 24;
        p->unk_0E8[p->unk_0E4++] = func_02090d94(m, 103, 17, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
        x += 24;
    }
    p->unk_0E8[p->unk_0E4++] = func_02090d94(m, 104, 13, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
    p->unk_0E8[p->unk_0E4++] = func_02090d94(m, 101, 5, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x + 24), 0));
    x += 48;
    p->unk_0E8[p->unk_0E4++] = func_02090d94(m, 107, 35, 0, Unk_Vec2(Unk_ov002_02101cd0_FX(x), 0));
    for (int i = 0; i < p->unk_0E4; i++) {
        const Unk_02060e30_Name& s24 = Unk_ov002_02101cd0_snd1(m);
        const Unk_02060e30_Name& s2c = Unk_ov002_02101cd0_snd2(m);
        p->unk_0E8[i].ptr->unk_70 = s24;
        p->unk_0E8[i].ptr->unk_74 = s2c;
        p->unk_008.ptr->func_0209073c(p->unk_0E8[i]);
    }
    p->unk_108 = func_02090d94(m, 121, 33, 0, Unk_Vec2(FX32_CONST(206), 0));
    p->unk_108.ptr->unk_4C = 2;
    p->unk_008.ptr->func_0209073c(p->unk_108);
    p->unk_10C = func_02090d94(m, 122, 34, 0, Unk_Vec2(FX32_CONST(206), FX32_CONST(33)));
    p->unk_10C.ptr->unk_4C = 2;
    p->unk_008.ptr->func_0209073c(p->unk_10C);
    if (puzzle) {
        for (int i = 0; i < 5; i++) {
            u8 stock = p->unk_140->unk_50[i];
            if (stock != 255) {
                char buf[3];
                snprintf(buf, 3, "%d", stock);
                p->unk_118[i] = func_02090fa4(m, buf, Unk_ov002_02101cd0_FX(data_ov002_0212b618[i] + 4), FX32_CONST(174), 1, 0,
                                              0, FX32_CONST(252));
                p->unk_118[i]->unk_4C = -2;
                p->unk_008.ptr->func_0209073c(Unk_Ptr<Unk_0208e034>(p->unk_118[i]));
            }
        }
    }
    func_ov002_02101d0c(p, 1);
    p->unk_108.ptr->func_0208c4d8(0);
    p->unk_10C.ptr->func_0208c4d8(0);
    p->unk_110 = 0;
    p->unk_03D = 0;
    for (int i = 0; i < 4; i++) {
        p->unk_0A0[i].ptr->func_0208c4d8(0);
    }
    func_ov002_02102c28(p, Unk_020069b8_T<Unk_020e54cc>("TopFolder"));
    if (puzzle) {
        func_ov002_02101e68(p, 24, 0);
    } else {
        func_ov002_02101e68(p, 21, 0);
    }
}

extern "C" void func_ov002_02103fdc(Unk_ov002_0212e240* p) {
    if (p->unk_040.ptr != 0) {
        p->unk_040.ptr->unk_10 = 0;
    }
    if (p->unk_00C.ptr != 0) {
        p->unk_00C.ptr->func_02090460(0);
    }
    func_ov002_02103f2c(p);
}

extern "C" void func_ov002_02103fbc(Unk_ov002_0212e240* p) {
    if (p->unk_040.ptr != 0) {
        p->unk_040.ptr->unk_10 = 0;
    }
    if (p->unk_00C.ptr != 0) {
        p->unk_00C.ptr->func_02090460(0);
    }
}

extern "C" void func_ov002_02103f2c(Unk_ov002_0212e240* p) {
    p->unk_008.ptr->func_02090460(0);
    data_027e04a0->func_01ff897c();
    if (p->unk_104 != 0) {
        for (int i = 0; i < p->unk_0E4; i++) {
            p->unk_0E8[i].ptr->func_0208c6d4();
        }
        if (p->unk_105 != 0) {
            for (int i = 0; i < p->unk_0E4 - 1; i++) {
                p->unk_0E8[i].ptr->unk_53 = 1;
            }
        }
        p->unk_104 = 0;
    }
    if (p->unk_010.ptr != 0) {
        p->unk_010.ptr->unk_10 = 0;
    }
}

extern "C" void func_ov002_02103e24(Unk_ov002_0212e240* p, BOOL reload) {
    if (reload) {
        data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>("Editor/cell/EditorTop"), 1);
        data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>(data_ov002_0212c9cc[Unk_ov002_02101cd0_env()]), 0);
    }
    if (p->unk_040.ptr != 0) {
        p->unk_040.ptr->unk_10 = 1;
    }
    if (p->unk_010.ptr != 0) {
        p->unk_010.ptr->unk_10 = 1;
    }
    if (p->unk_00C.ptr != 0) {
        p->unk_00C.ptr->func_02090460(1);
    }
    p->unk_008.ptr->func_02090460(1);
    p->unk_03D = 0;
    for (int i = 0; i < 4; i++) {
        p->unk_0A0[i].ptr->func_0208c4d8(0);
    }
    p->unk_108.ptr->func_0208c4d8(0);
    p->unk_10C.ptr->func_0208c4d8(0);
    p->unk_110 = 0;
    func_ov002_02101d0c(p, p->unk_105);
    func_ov002_02102c28(p, p->unk_140->unk_00);
    func_ov002_0210373c(p, p->unk_000->unk_0A8);
    func_ov002_02101e68(p, p->unk_074, 1);
}

extern "C" void func_ov002_02103a00(Unk_ov002_0212e240* p) {
    for (int i = 0; i < p->unk_134.size(); i++) {
        delete p->unk_134[i];
    }
    for (int i = 0; i < 5; i++) {
        p->unk_0C4[i].ptr->func_0208c4d8(0);
        p->unk_0C4[i] = 0;
        p->unk_0B0[i].ptr->func_0208c4d8(0);
        p->unk_0B0[i] = 0;
    }
    p->unk_0D8 = 0;
    p->unk_0E0 = 0;
    p->unk_0DC = 0;
    for (int i = 0; i < p->unk_0E4; i++) {
        p->unk_0E8[i] = 0;
    }
    p->unk_100 = 0;
    p->unk_064 = 0;
    for (int i = 0; i < 7; i++) {
        p->unk_044[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        p->unk_068[i] = 0;
    }
    p->unk_060 = 0;
    p->unk_134.clear();
    p->unk_140 = 0;
    if (p->unk_00C.ptr != 0) {
        p->unk_00C.ptr->func_0209059c();
    }
    p->unk_00C = 0;
    if (p->unk_010.ptr != 0) {
        p->unk_004.ptr->func_02057a10(p->unk_010.ptr);
    }
    p->unk_010 = 0;
    if (p->unk_008.ptr != 0) {
        p->unk_008.ptr->func_0209059c();
    }
    p->unk_008 = 0;
    if (p->unk_040.ptr != 0) {
        p->unk_004.ptr->func_02057a10(p->unk_040.ptr);
    }
    p->unk_040 = 0;
    p->unk_004 = 0;
}

extern "C" void func_ov002_021039a0(Unk_ov002_0212e240* p, u8 a) {
    p->unk_03D = a;
    for (int i = 0; i < 4; i++) {
        p->unk_0A0[i].ptr->func_0208c4d8(a);
    }
    if (a != 0) {
        p->unk_0D8.ptr->func_0208c4d8(0);
        p->unk_108.ptr->func_0208c4d8(0);
        p->unk_10C.ptr->func_0208c4d8(0);
        p->unk_110 = 0;
    }
}

extern "C" void func_ov002_0210373c(Unk_ov002_0212e240* p, s32 mode) {
    switch (mode) {
    case 2:
        p->unk_008.ptr->func_02090060(p->unk_014)->func_0208baf0();
        p->unk_008.ptr->func_02090060(p->unk_018)->func_0208bc50();
        p->unk_008.ptr->func_02090060(p->unk_01C)->func_0208bc50();
        break;
    case 0:
        p->unk_008.ptr->func_02090060(p->unk_014)->func_0208bc50();
        p->unk_008.ptr->func_02090060(p->unk_018)->func_0208baf0();
        p->unk_008.ptr->func_02090060(p->unk_01C)->func_0208bc50();
        break;
    case 1:
        p->unk_008.ptr->func_02090060(p->unk_014)->func_0208bc50();
        p->unk_008.ptr->func_02090060(p->unk_018)->func_0208bc50();
        p->unk_008.ptr->func_02090060(p->unk_01C)->func_0208bc50();
        break;
    case 3:
        p->unk_008.ptr->func_02090060(p->unk_014)->func_0208bc50();
        p->unk_008.ptr->func_02090060(p->unk_018)->func_0208bc50();
        p->unk_008.ptr->func_02090060(p->unk_01C)->func_0208baf0();
        break;
    }
}

extern "C" void func_ov002_021036ec(Unk_ov002_0212e240* p, u8 a) {
    Unk_0203fb84_T<Unk_0208e034> n = _ZN12Unk_02090a0813func_02090060Em(p->unk_008.ptr, p->unk_020);
    if (a != 0) {
        n.ptr->func_0208bc50();
        n.ptr->unk_53 = a;
    } else {
        n.ptr->func_0208bd00();
        n.ptr->unk_53 = a;
    }
}

extern "C" void func_ov002_0210369c(Unk_ov002_0212e240* p, u8 a) {
    Unk_0203fb84_T<Unk_0208e034> n = _ZN12Unk_02090a0813func_02090060Em(p->unk_008.ptr, p->unk_024);
    if (a != 0) {
        n.ptr->func_0208bc50();
        n.ptr->unk_53 = a;
    } else {
        n.ptr->func_0208bd00();
        n.ptr->unk_53 = a;
    }
}

extern "C" void func_ov002_021035dc(Unk_ov002_0212e240* p) {
    Unk_ov002_0212e674* g = data_ov002_0212e674;
    s32 cnt = g->unk_2170;
    char buf[4];
    snprintf(buf, 4, "%d", cnt);
    p->unk_09C->func_0208fbfc(buf);
    fx32 ratio = FX_Div((fx32)((double)(cnt << 12) + 0.5), FX32_CONST(126));
    fx32 v = FX_MulInline(ratio, FX32_CONST(10));
    if (v < 0) {
        v = 0;
    } else if (v >= FX32_CONST(10)) {
        v = FX32_CONST(10);
    }
    s32 bar = v >> 12;
    p->unk_114 = func_ov002_021252d8(g);
    s32 m1 = func_ov002_02125208(g);
    if (m1 > p->unk_114) {
        p->unk_114 = m1;
    }
    if (bar > p->unk_114) {
        p->unk_114 = bar;
    }
    p->unk_000->func_02098ff8();
}

extern "C" void func_ov002_02103554(Unk_ov002_0212e240* p, Unk_0210a098* piece) {
    if (data_020ffc58->unk_10 != 7 || piece == 0) {
        return;
    }
    bool found = false;
    for (int i = 0; i < p->unk_134.size(); i++) {
        Unk_ov002_02101cd0_Folder* f = (Unk_ov002_02101cd0_Folder*)p->unk_134[i];
        for (int j = 0; j < 10; j++) {
            // REVISIT: see func_ov002_021034cc.
            s32 id = f->unk_14[j];
            if (id == piece->unk_00) {
                f->unk_50[j]--;
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    func_ov002_02102d1c(p, p->unk_140, 1);
}

extern "C" void func_ov002_021034cc(Unk_ov002_0212e240* p, Unk_0210a098* piece) {
    if (data_020ffc58->unk_10 != 7 || piece == 0) {
        return;
    }
    bool found = false;
    for (int i = 0; i < p->unk_134.size(); i++) {
        Unk_ov002_02101cd0_Folder* f = p->unk_134[i];
        for (int j = 0; j < 10; j++) {
            // REVISIT: the id in a local gives the ROM's `cmp r2, r3` (written inline the operands swap).
            s32 id = f->unk_14[j];
            if (id == piece->unk_00) {
                f->unk_50[j]++;
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    func_ov002_02102d1c(p, p->unk_140, 1);
}

// REVISIT: called (not inlined) from func_ov002_02104000 in the ROM, its only caller; auto_inline off keeps it out of
// line.
#pragma auto_inline off
extern "C" void func_ov002_021033a0(Unk_ov002_0212e240* p) {
    char buf[200];
    Unk_020ffc58* m = data_020ffc58;
    if (m->unk_10 != 7) {
        snprintf(buf, 200, "screens/%s/TrackPieceLayout", func_02094c00(m));
    } else {
        snprintf(buf, 200, "puz/%s/%d-Layout", func_02094bb4(m), m->unk_2C);
    }
    Unk_02060598_Ptr doc = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310(buf));
    p->unk_140 = func_ov002_02102f28(p, doc.ptr, "TopFolder");
    p->unk_140->unk_04.func_020443bc(0);
    p->unk_134.push_back(p->unk_140);
}
#pragma auto_inline reset

extern "C" Unk_ov002_02101cd0_Folder* func_ov002_02102f28(Unk_ov002_0212e240* p, Unk_02060598_Obj* doc, const char* name) {
    Unk_ov002_02101cd0_Folder* folder;
    u8 count;
    s32 stock;
    s32 pieceId;
    u8 u8Val;
    u8 u9Val;
    const char* s2;
    char* n1;
    char* n2;
    s32 shapeId;
    Unk_ov002_0212e678* inst;
    const char* s1;
    const char* cell;
    Unk_02053a78 table = doc->getGlobal(name);
    if (table.isNil()) {
        return 0;
    }
    folder = new Unk_ov002_02101cd0_Folder();
    folder->unk_00 = Unk_020069b8_T<Unk_020e54cc>(name);
    count = 0;
    s32 slot = 0;
    for (Unk_02053a78 key = table.first(); key.type != 0; key = table.next(key)) {
        Unk_02053a78 entry = table.get(key);
        if (entry.isNil()) {
            if (slot == 0) {
                return 0;
            }
            return folder;
        }
        slot = entry.getNumber(0) >> 12;
        if (entry.getType(1) == 3) {
            const char* subName = entry.getString(1);
            cell = entry.getString(2);
            Unk_ov002_02101cd0_Folder* sub = func_ov002_02102f28(p, doc, subName);
            if (sub != 0) {
                count++;
                folder->unk_0A[slot] = strtod(cell, NULL);
                folder->unk_14[slot] = 255;
                folder->unk_28[slot] = Unk_020069b8_T<Unk_020e54cc>(subName);
                sub->unk_04 = Unk_020069b8_T<Unk_020e54cc>(name);
                p->unk_134.push_back(sub);
            }
        } else if (entry.getType(1) == 4) {
            Unk_02053a78 sub = entry.get(1);
            s32 idx = 0;
            stock = 0;
            // The original reads the stock (puzzle mode) from the entry, not from its piece table.
            if (data_020ffc58->unk_10 == 7) {
                stock = entry.getNumber(2) >> 12;
            }
            pieceId = (s32)strtod(sub.getString(0), NULL);
            if (slot >= 0) {
                count++;
                folder->unk_14[slot] = pieceId;
                folder->unk_50[slot] = stock;
            }
            idx += 2;
            shapeId = sub.getNumber(1) >> 12;
            u8Val = 1;
            if (sub.getType(idx) == 2) {
                u8Val = (u8)(sub.getNumber(idx++) >> 12);
            }
            u9Val = 1;
            if (sub.getType(idx) == 2) {
                u9Val = (u8)(sub.getNumber(idx++) >> 12);
            }
            s1 = sub.getString(idx);
            s2 = NULL;
            idx = (s32)(idx + 1);
            if (sub.inRange(idx)) {
                s2 = sub.getString(idx);
                // The original compares with the multi-character constant '/0' (0x2f30), not '\0'.
                if (s2[0] == '/0') {
                    s2 = NULL;
                }
            }
            u32 len1 = strlen(s1);
            n1 = new char[len1 + 1];
            strncpy(n1, s1, len1);
            n1[len1] = 0;
            n2 = NULL;
            if (s2 != NULL) {
                u32 len2 = strlen(s2);
                n2 = new char[len2 + 1];
                strncpy(n2, s2, len2);
                n2[len2] = 0;
            }
            inst = data_ov002_0212e678;
            inst->func_ov002_02126e84(new Unk_ov002_0212e678_Piece((u8)pieceId, shapeId, u8Val, u9Val, n1, n2));
        }
    }
    folder->unk_08 = count;
    return folder;
}

extern "C" void func_ov002_02102d1c(Unk_ov002_0212e240* p, Unk_ov002_02101cd0_Folder* folder, u8 show) {
    p->unk_0D8.ptr->func_0208c4d8(0);
    if (!show) {
        for (int i = 0; i < 5; i++) {
            p->unk_0C4[i].ptr->func_0208c4d8(0);
            p->unk_0B0[i].ptr->func_0208c4d8(0);
            p->unk_088[i].ptr->func_0208c4d8(0);
        }
        p->unk_0E0.ptr->func_0208c4d8(0);
        p->unk_0DC.ptr->func_0208c4d8(0);
        return;
    }
    // REVISIT: `locked` set to 0 and then to the call's result gives the ROM's `movs r0, #0` before the test (an
    // inline getter with the test in it is the likely original); the declaration order (offset before i) gives
    // the ROM's registers.
    BOOL locked;
    int offset = 0;
    int i = 0;
    int end = 5;
    if (folder->unk_08 > 5) {
        i = 1;
        end = 4;
        offset = folder->unk_09 - 1;
        p->unk_0E0.ptr->func_0208c4d8(1);
        p->unk_0DC.ptr->func_0208c4d8(1);
        if (data_020ffc58->unk_10 == 7) {
            p->unk_118[0]->func_0208c4d8(0);
            p->unk_118[4]->func_0208c4d8(0);
        }
    }
    Unk_020ffd2c* prog = data_020ffd2c;
    for (; i < end; i++) {
        int idx = i + offset;
        s16 piece = folder->unk_14[idx];
        if (piece != -1) {
            if (piece == 255) {
                func_02090c14(&p->unk_0C4[i].ptr->unk_88[0], folder->unk_0A[idx]);
                p->unk_0C4[i].ptr->func_0208c4d8(1);
            } else {
                func_02090c14(&p->unk_0B0[i].ptr->unk_88[0], (u8)piece);
                p->unk_0B0[i].ptr->func_0208c4d8(1);
                locked = 0;
                if (data_020ffc58->unk_10 != 7) {
                    locked = func_020bce30(prog, data_020ffc58->unk_20, (u8)folder->unk_14[idx]);
                }
                if (locked) {
                    p->unk_0B0[i].ptr->unk_70 = Unk_020069b8_T<Unk_020f360c>((const char*)0);
                } else {
                    p->unk_0B0[i].ptr->unk_70 = data_020ffc08->unk_24;
                }
            }
            locked = 0;
            if (data_020ffc58->unk_10 != 7) {
                locked = func_020bce30(data_020ffd2c, data_020ffc58->unk_20, (u8)folder->unk_14[idx]);
            }
            p->unk_088[i].ptr->func_0208c4d8(locked != 0);
            if (data_020ffc58->unk_10 == 7) {
                char buf[4];
                snprintf(buf, 4, "%d", folder->unk_50[idx]);
                p->unk_118[i]->func_0208fbfc(buf);
            }
        } else {
            p->unk_088[i].ptr->func_0208c4d8(0);
        }
    }
}

extern "C" void func_ov002_02102c28(Unk_ov002_0212e240* p, const Unk_020069b8_T<Unk_020e54cc>& name) {
    func_ov002_02102d1c(p, p->unk_140, 0);
    Unk_ov002_02101cd0_Folder* found = 0;
    for (int i = 0; i < p->unk_134.size(); i++) {
        Unk_ov002_02101cd0_Folder* f = (Unk_ov002_02101cd0_Folder*)p->unk_134[i];
        if (f->unk_00 == name) {
            found = f;
            break;
        }
    }
    p->unk_140 = found;
    {
        Unk_0203fb84_T<Unk_0208e034> n = _ZN12Unk_02090a0813func_02090060Em(p->unk_008.ptr, p->unk_028);
        if (p->unk_140->unk_04 == Unk_020069b8_T<Unk_020e54cc>((const char*)0)) {
            n.ptr->func_0208bd00();
            n.ptr->unk_53 = 0;
        } else if (n.ptr->unk_53 == 0) {
            n.ptr->unk_53 = 1;
            n.ptr->func_0208bc50();
        }
    }
    func_ov002_02102d1c(p, p->unk_140, 1);
    if (data_020ffc58->unk_10 != 7 && p->unk_140->unk_14[0] != 255) {
        func_ov002_02101e68(p, 0, 0);
    }
}

extern "C" void func_ov002_02102bf8(Unk_ov002_0212e240* p, char* name) {
    (void)p;
    Unk_02093828* s = &data_ov002_0212e598->unk_04;
    memset(s->unk_14, 0, 12);
    func_0208a388(s->unk_14, name);
}

// Shows the help for an item (by id) on the top screen: a title, up to three lines and the icons next to them.
extern "C" void func_ov002_02101e68(Unk_ov002_0212e240* p, int help, int force) {
    if (!force && help >= 0 && help <= 4 && p->unk_074 >= 0 && p->unk_074 <= 4) {
        return;
    }
    p->unk_078 = 600;
    p->unk_074 = help;
    for (int i = 0; i < 7; i++) {
        p->unk_044[i].ptr->func_0208c4d8(0);
    }
    for (int i = 0; i < 3; i++) {
        p->unk_068[i]->func_0208c4d8(0);
    }
    Unk_Vec2 title(FX32_CONST(210), 0);
    switch (p->unk_074) {
    case 21: {
        p->unk_060->func_0208fd64("HelpCameraTitle");
        func_ov002_02101dfc(p, -1, 18, &title);
        Unk_Vec2 a(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        func_ov002_02101dfc(p, 0, (u8)data_ov002_0212b62c[p->unk_03C][0], &a);
        p->unk_068[0]->unk_A0 = FX32_CONST(160);
        p->unk_068[0]->func_0208fd64("HelpCamera1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(51), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        Unk_Vec2 b(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 1, (u8)data_ov002_0212b62c[p->unk_03C][1], &b);
        Unk_Vec2 c(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(93));
        func_ov002_02101dfc(p, 2, 9, &c);
        Unk_Vec2 d(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 3, 2, &d);
        p->unk_068[1]->unk_A0 = FX32_CONST(130);
        p->unk_068[1]->func_0208fd64("HelpCamera2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(100), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        Unk_Vec2 e(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 4, (u8)data_ov002_0212b62c[p->unk_03C][1], &e);
        Unk_Vec2 f(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        func_ov002_02101dfc(p, 5, 9, &f);
        Unk_Vec2 g(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 6, (u8)data_ov002_0212b62c[p->unk_03C][3], &g);
        p->unk_068[2]->unk_A0 = FX32_CONST(130);
        p->unk_068[2]->func_0208fd64("HelpCamera3");
        p->unk_068[2]->func_0208c7bc(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        p->unk_068[2]->func_0208c4d8(1);
        break;
    }
    case 18:
        p->unk_060->func_0208fd64("HelpTestTitle");
        func_ov002_02101dfc(p, -1, 19, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpTest1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 22: {
        p->unk_060->func_0208fd64("HelpBlockPlacingTitle");
        func_ov002_02101dfc(p, -1, 23, &title);
        Unk_Vec2 a(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        func_ov002_02101dfc(p, 0, (u8)data_ov002_0212b62c[p->unk_03C][0], &a);
        p->unk_068[0]->unk_A0 = FX32_CONST(130);
        p->unk_068[0]->func_0208fd64("HelpBlockPlacing1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(51), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        Unk_Vec2 b(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 1, 2, &b);
        p->unk_068[1]->unk_A0 = FX32_CONST(130);
        p->unk_068[1]->func_0208fd64("HelpBlockPlacing2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        Unk_Vec2 c(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 4, (u8)data_ov002_0212b62c[p->unk_03C][1], &c);
        Unk_Vec2 d(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        func_ov002_02101dfc(p, 5, 9, &d);
        Unk_Vec2 e(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 6, (u8)data_ov002_0212b62c[p->unk_03C][0], &e);
        p->unk_068[2]->unk_A0 = FX32_CONST(130);
        p->unk_068[2]->func_0208fd64("HelpBlockPlacing3");
        p->unk_068[2]->func_0208c7bc(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        p->unk_068[2]->func_0208c4d8(1);
        break;
    }
    case 23: {
        p->unk_060->func_0208fd64("HelpPlacingVehicleTitle");
        func_ov002_02101dfc(p, -1, 19, &title);
        Unk_Vec2 a(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        func_ov002_02101dfc(p, 0, (u8)data_ov002_0212b62c[p->unk_03C][0], &a);
        p->unk_068[0]->unk_A0 = FX32_CONST(130);
        p->unk_068[0]->func_0208fd64("HelpPlacingVehicle1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(51), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        Unk_Vec2 b(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 1, 2, &b);
        p->unk_068[1]->unk_A0 = FX32_CONST(130);
        p->unk_068[1]->func_0208fd64("HelpPlacingVehicle2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        Unk_Vec2 c(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 4, (u8)data_ov002_0212b62c[p->unk_03C][1], &c);
        Unk_Vec2 d(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        func_ov002_02101dfc(p, 5, 9, &d);
        Unk_Vec2 e(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 6, (u8)data_ov002_0212b62c[p->unk_03C][0], &e);
        p->unk_068[2]->unk_A0 = FX32_CONST(130);
        p->unk_068[2]->func_0208fd64("HelpPlacingVehicle3");
        p->unk_068[2]->func_0208c7bc(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        p->unk_068[2]->func_0208c4d8(1);
        break;
    }
    case 20:
        p->unk_060->func_0208fd64("HelpObjectivesTitle");
        func_ov002_02101dfc(p, -1, 27, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpObjectives1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        p->unk_068[1]->unk_A0 = FX32_CONST(220);
        p->unk_068[1]->func_0208fd64("HelpObjectives2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(20), FX32_CONST(100));
        p->unk_068[1]->func_0208c4d8(1);
        break;
    case 19:
        p->unk_060->func_0208fd64("HelpValidateTitle");
        func_ov002_02101dfc(p, -1, 21, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpValidate1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 6: {
        p->unk_060->func_0208fd64("HelpBlockTitle");
        func_ov002_02101dfc(p, -1, 22, &title);
        Unk_Vec2 a(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        func_ov002_02101dfc(p, 0, 5, &a);
        p->unk_068[0]->unk_A0 = FX32_CONST(160);
        p->unk_068[0]->func_0208fd64("HelpBlock1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(51), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        Unk_Vec2 b(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 1, 6, &b);
        p->unk_068[1]->unk_A0 = FX32_CONST(130);
        p->unk_068[1]->func_0208fd64("HelpBlock2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        Unk_Vec2 c(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 4, 7, &c);
        p->unk_068[2]->unk_A0 = FX32_CONST(130);
        p->unk_068[2]->func_0208fd64("HelpBlock3");
        p->unk_068[2]->func_0208c7bc(FX32_CONST(51), Unk_ov002_02101cd0_FX(140));
        p->unk_068[2]->func_0208c4d8(1);
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        p->unk_060->func_0208fd64("HelpDragDropTitle");
        func_ov002_02101dfc(p, -1, 23, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpDragDrop1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 9:
        p->unk_060->func_0208fd64("HelpSelectTitle");
        func_ov002_02101dfc(p, -1, 26, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpSelect1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 25: {
        p->unk_060->func_0208fd64("HelpSelect2Title");
        func_ov002_02101dfc(p, -1, 26, &title);
        Unk_Vec2 a(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        func_ov002_02101dfc(p, 0, 17, &a);
        p->unk_068[0]->unk_A0 = FX32_CONST(130);
        p->unk_068[0]->func_0208fd64("HelpSelect2_1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(51), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        Unk_Vec2 b(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 1, 14, &b);
        Unk_Vec2 c(Unk_ov002_02101cd0_FX(52), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 2, 32, &c);
        p->unk_068[1]->unk_A0 = FX32_CONST(130);
        p->unk_068[1]->func_0208fd64("HelpSelect2_2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(95), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        Unk_Vec2 d(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 4, 16, &d);
        Unk_Vec2 e(Unk_ov002_02101cd0_FX(52), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 5, 15, &e);
        p->unk_068[2]->unk_A0 = FX32_CONST(130);
        p->unk_068[2]->func_0208fd64("HelpSelect2_3");
        p->unk_068[2]->func_0208c7bc(FX32_CONST(95), Unk_ov002_02101cd0_FX(140));
        p->unk_068[2]->func_0208c4d8(1);
        break;
    }
    case 26: {
        p->unk_060->func_0208fd64("HelpSelect3Title");
        func_ov002_02101dfc(p, -1, 26, &title);
        Unk_Vec2 a(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(46));
        func_ov002_02101dfc(p, 0, (u8)data_ov002_0212b62c[p->unk_03C][0], &a);
        p->unk_068[0]->unk_A0 = FX32_CONST(130);
        p->unk_068[0]->func_0208fd64("HelpSelect3_1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(51), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        Unk_Vec2 b(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(86));
        func_ov002_02101dfc(p, 1, 2, &b);
        p->unk_068[1]->unk_A0 = FX32_CONST(130);
        p->unk_068[1]->func_0208fd64("HelpSelect3_2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(51), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        Unk_Vec2 c(Unk_ov002_02101cd0_FX(10), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 4, (u8)data_ov002_0212b62c[p->unk_03C][1], &c);
        Unk_Vec2 d(Unk_ov002_02101cd0_FX(42), Unk_ov002_02101cd0_FX(133));
        func_ov002_02101dfc(p, 5, 9, &d);
        Unk_Vec2 e(Unk_ov002_02101cd0_FX(59), Unk_ov002_02101cd0_FX(126));
        func_ov002_02101dfc(p, 6, (u8)data_ov002_0212b62c[p->unk_03C][0], &e);
        p->unk_068[2]->unk_A0 = FX32_CONST(130);
        p->unk_068[2]->func_0208fd64("HelpSelect3_3");
        p->unk_068[2]->func_0208c7bc(FX32_CONST(100), Unk_ov002_02101cd0_FX(140));
        p->unk_068[2]->func_0208c4d8(1);
        break;
    }
    case 7:
        p->unk_060->func_0208fd64("HelpFreedrawTitle");
        func_ov002_02101dfc(p, -1, 28, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpFreedraw1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 13:
        p->unk_060->func_0208fd64("HelpClearAllTitle");
        func_ov002_02101dfc(p, -1, 30, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpClearAll1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 5:
        p->unk_060->func_0208fd64("HelpExitTitle");
        func_ov002_02101dfc(p, -1, 31, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpExit1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 17:
        p->unk_060->func_0208fd64("HelpLoadTitle");
        func_ov002_02101dfc(p, -1, 34, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpLoad1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 16:
        p->unk_060->func_0208fd64("HelpSaveTitle");
        func_ov002_02101dfc(p, -1, 33, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpSave1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        break;
    case 24:
        p->unk_060->func_0208fd64("HelpPuzzleTitle");
        func_ov002_02101dfc(p, -1, 35, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpPuzzle1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        p->unk_068[1]->unk_A0 = FX32_CONST(220);
        p->unk_068[1]->func_0208fd64("HelpPuzzle2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(20), Unk_ov002_02101cd0_FX(105));
        p->unk_068[1]->func_0208c4d8(1);
        break;
    case 8:
        p->unk_060->func_0208fd64("HelpDeleteTitle");
        func_ov002_02101dfc(p, -1, 29, &title);
        p->unk_068[0]->unk_A0 = FX32_CONST(220);
        p->unk_068[0]->func_0208fd64("HelpDelete1");
        p->unk_068[0]->func_0208c7bc(FX32_CONST(20), FX32_CONST(60));
        p->unk_068[0]->func_0208c4d8(1);
        p->unk_068[1]->unk_A0 = FX32_CONST(220);
        p->unk_068[1]->func_0208fd64("HelpDelete2");
        p->unk_068[1]->func_0208c7bc(FX32_CONST(20), Unk_ov002_02101cd0_FX(100));
        p->unk_068[1]->func_0208c4d8(1);
        break;
    }
}

extern "C" void func_ov002_02101dfc(Unk_ov002_0212e240* p, s32 idx, u16 cell, const Unk_Vec2* pos) {
    if (idx < 0) {
        Unk_0208b3b8& g = p->unk_064.ptr->unk_88[0];
        g.unk_0C.ptr->unk_10 = 1;
        g.unk_0C.ptr->setUnk2C(pos->x, pos->y);
        g.unk_0C.ptr->setUnk46(cell);
    } else {
        Unk_0208b3b8& g = p->unk_044[idx].ptr->unk_88[0];
        p->unk_044[idx].ptr->func_0208c4d8(1);
        g.unk_0C.ptr->setUnk2C(pos->x, pos->y);
        g.unk_0C.ptr->setUnk46(cell);
    }
}

extern "C" void func_ov002_02101d0c(Unk_ov002_0212e240* p, u8 show) {
    if (p->unk_104 != 0) {
        return;
    }
    if (show != 0) {
        for (int i = 0; i < p->unk_0E4; i++) {
            p->unk_0E8[i].ptr->func_0208c7ec((fx32)((double)((i * 24) << 12) + 0.5), 0, 20);
        }
        p->unk_07C = 600;
    } else {
        for (int i = 0; i < p->unk_0E4; i++) {
            p->unk_0E8[i].ptr->func_0208c7ec((fx32)((double)((i * 24 - p->unk_0E4 * 24) << 12) + 0.5), 0, 20);
            if (i != p->unk_0E4 - 1) {
                p->unk_0E8[i].ptr->unk_53 = 0;
            }
        }
    }
    p->unk_104 = 1;
    p->unk_105 = show;
}

extern "C" void func_ov002_02101cd0(Unk_ov002_0212e240* p, u8 a) {
    if (a != 0 && p->unk_03D != 0) {
        return;
    }
    p->unk_108.ptr->func_0208c4d8(a);
    p->unk_10C.ptr->func_0208c4d8(a);
    p->unk_110 = a;
}
