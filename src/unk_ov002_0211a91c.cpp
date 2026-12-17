// Overlay 2, 0x0211a91c..0x0211d9b0 (.text), 0x0212d5f4..0x0212d8b4 (.data), 0x0212c4fc..0x0212c550 (.init),
// 0x0212c72c..0x0212c730 (.ctor), 0x0212e5c0..0x0212e5dc (.bss): one translation unit, Thumb code then ARM code
// (0x0211a91c..0x0211bb78, after nitro/code32.h at the end of the file, so the __sinit is ARM too).
//
// Unk_0212e5c0 (data_ov002_0212e5c0, 0x710 bytes, made by src/unk_02091efc.cpp): the race's HUD. Its parts are the
// main program's (the lap and position sprites unk_004/unk_02C, the texts unk_03C, the counters unk_068/unk_0C0, the
// "Retries" texts unk_264, the hot seat panel unk_298, the network texts unk_4EC); vf0 sets them up for the game
// mode (data_020ffc58->unk_10) with the bottom screen's background, the player's name texts (0x0211bd68) and the
// two text layers unk_6F4/unk_6F8; vf1 takes them down. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_02047bfc.h"
#include "unk_02070894.h"
#include "unk_02077390.h"
#include "unk_0208a344.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020b7f00.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct Unk_ov002_0210f04c {
    u8 unk_00[0x28];
    s32 unk_28;
    u8 unk_2C[0x54 - 0x2c];

    Unk_ov002_0210f04c();
    ~Unk_ov002_0210f04c();
    void func_0210e8e0(s32 v);
    void func_0210e918(int v);
    void func_0210e9ac(s32 v);
    void func_0210eb34(u8 show);
    void func_0210ec5c();
    void func_0210ed60(const Unk_Vec2& pos, int a, int b, u8 c, int d, u8 e);
};

// The HUD's parts (src/unk_020b1454.h, with the counter above).
struct Unk_020b1770 {
    u8 unk_00;
    u8 unk_01;
    Unk_0203fb84_T<Unk_02070894> unk_04[3];

    Unk_020b1770();
    ~Unk_020b1770();
    void func_020b1574(u8 show);
    void func_020b1594();
    void func_020b1598();
    void func_020b1628(int mode);
};

struct Unk_020b1de4 {
    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    s32 unk_08;
    fx32 unk_0C;
    Unk_0203fb84_T<Unk_02070894> unk_10[5];

    Unk_020b1de4();
    ~Unk_020b1de4();
    void func_020b179c(u32 n);
    void func_020b1adc();
    void func_020b1aec(u8 show);
    void func_020b1b38();
    void func_020b1bcc(int mode);
};

struct Unk_020b2228 {
    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    u8 unk_08;
    Unk_Ptr<Unk_0208fd8c> unk_0C;
    Unk_Ptr<Unk_0208fd8c> unk_10;
    Unk_Ptr<Unk_0208fd8c> unk_14;

    Unk_020b2228();
    ~Unk_020b2228();
    void func_020b1e8c(u8 show);
    void func_020b1efc();
    void func_020b1f00();
    void func_020b1f04(int mode);
};

struct Unk_020b2548 {
    u8 unk_00;
    u8 unk_01;
    Unk_Ptr<Unk_0208fd8c> unk_04;
    Unk_ov002_0210f04c unk_08;
    Unk_Ptr<Unk_0208fd8c> unk_5C;
    Unk_ov002_0210f04c unk_60;

    Unk_020b2548();
    ~Unk_020b2548();
    void func_020b223c(s32 v);
    void func_020b2258(u8 show);
    void func_020b2290();
    void func_020b2294();
    void func_020b22a8(int mode);
};

// src/unk_020cdb94.cpp.
struct Unk_020cde4c {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    Unk_0203fb84_T<Unk_02070894> unk_04;
    s32 unk_08;
    s32 unk_0C;

    Unk_020cde4c();
    ~Unk_020cde4c();
    void func_020cdd24(BOOL b);
    void func_020cdc9c();
    void func_020cdc98();
    void func_020cdbac(s32 t);
    void func_020cdb94(u8 v);
};

// src/unk_020cdfec.cpp.
struct Unk_020ce7e4 {
    Unk_0203fb84_T<Unk_02070894> unk_00[9];
    Unk_0203fb84_T<Unk_020578d4> unk_24;
    Unk_0203fb84_T<Unk_02057d90> unk_28;
    fx32 unk_2C;
    u8 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    u8 unk_40;
    u8 unk_41;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    u8 unk_50;
    s32 unk_54;

    Unk_020ce7e4();
    ~Unk_020ce7e4();
    void func_020ce434();
    void func_020ce338();
    void func_020ce2fc(u8 v);
    static void func_020ce2e8(Unk_Vec2* pos);
    void func_020ce2ac();
    void func_020ce270();
    void func_020ce248(fx32 t);
};

// The hot seat panel (src/unk_020b536c.cpp), 0x254 bytes.
struct Unk_020b7068 {
    u32 unk_000[0x254 / 4];

    Unk_020b7068();
    ~Unk_020b7068();
    void func_020b5a10();
    void func_020b5b00();
};

// The network race's texts (src/unk_020c6010.cpp), 0x204 bytes.
struct Unk_020c6ffc {
    u32 unk_000[0x204 / 4];

    Unk_020c6ffc();
    ~Unk_020c6ffc();
    void func_020c6168();
    void func_020c6260();
};

// The HUD's backing quads (src/unk_0209f724.cpp).
struct Unk_0209f7ec : Unk_02077374_Sys {
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    s32 unk_18;

    Unk_0209f7ec(const char* name);
    virtual ~Unk_0209f7ec();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual BOOL vf2();
    virtual void vf3(VecFx32* right, VecFx32* up);
    void func_01ffeddc(BOOL b);
};

// Overlay 2's race object (data_ov002_0212e598); only what this file uses.
struct Unk_ov002_0212e598_58 {
    u8 unk_00[0x1c];
    s32 unk_1C;
};

struct Unk_ov002_0212e598 {
    u32 unk_00;
    Unk_02093828 unk_04;
    Unk_ov002_0212e598_58* unk_58;
    u8 unk_5C[0x24ac - 0x5c];
    s32 unk_24AC;  // the laps
};

// The hot seat race (src/unk_020b2570.cpp); only the member called here.
struct HotSeatRace {
    CarRecording* func_020b273c();
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Progression* progression;
extern Unk_020ffc08* data_020ffc08;

Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
u32 func_0208a390(const char* s);
void getPuzzleMedalTargets(Progression* p, s32* a, s32* b, s32* c, int mode, u32 d, u32 e);
void getPlatformMedalTargets(Progression* p, s32* a, s32* b, s32* c, int mode, u32 d, u32 e);
Unk_Ptr<Unk_02090a08> func_020b218c(struct Unk_0212e5c0* p);
Unk_Vec2 func_ov002_0210eb0c(int a);
void func_ov002_0210e894(Unk_ov002_0210f04c* p);
void func_ov002_0210e8a0(Unk_ov002_0210f04c* p);
void func_ov002_0210e8ac(Unk_ov002_0210f04c* p);
void func_ov002_0210e8c4(Unk_ov002_0210f04c* p);
void func_ov002_0210e930(Unk_ov002_0210f04c* p, int v);
void func_ov002_0210eb60(Unk_ov002_0210f04c* p);
void func_ov002_0210af48(elVisualParticle* p, Unk_020069b8_T<Unk_020f35f0> key);

// REVISIT: these members take an argument in the ROM (the callers pass it in r1) though dsd's names (and the units
// that define them) have none: called by their symbol names with the argument.
void _ZN12Unk_020b177013func_020b1454Ev(Unk_020b1770* p, int a);
void _ZN12Unk_020b1de413func_020b19b8Ev(Unk_020b1de4* p, int a);
void _ZN12Unk_020b222813func_020b1eb0Ev(Unk_020b2228* p, int a);
void _ZN12Unk_020b86ec13func_020b7ff8Ev(Unk_020b86ec* p, int a);
void _ZN12Unk_020b706813func_020b5fc4Ev(Unk_020b7068* p, int a);
void _ZN12Unk_020c6ffc13func_020c63b4Ev(Unk_020c6ffc* p, int a);
void _ZN12Unk_020ce7e413func_020ce538ERK8Unk_Vec2iihl(Unk_020ce7e4* p, const Unk_Vec2& pos, int a, int b, u8 c, s32 d,
                                                      int e);
}

void func_020baafc(Unk_02047bfc* e, const Unk_02047bfc::H& h);

// ---- the unit ----

typedef Unk_020069b8_T<Unk_020f3610> Unk_0212e5c0_H;

struct Unk_0212e5c0 {
    Unk_020b1de4 unk_004;
    u8 unk_028;
    Unk_020b1770 unk_02C;
    Unk_020b2228 unk_03C;
    u8 unk_054;
    Unk_020cde4c unk_058;
    Unk_020ce7e4 unk_068;
    Unk_020ce7e4 unk_0C0;
    s32 unk_118;
    u8 unk_11C;
    Unk_0203fb84_T<Unk_0209f7ec> unk_120;
    Unk_0203fb84_T<elVisualParticle> unk_124;
    Unk_ov002_0210f04c unk_128;
    u8 unk_17C;
    Unk_Ptr<Unk_0208fd8c> unk_180;
    Unk_Ptr<Unk_0208fd8c> unk_184;
    u8 unk_188;
    Unk_0203fb84_T<Unk_02047bfc> unk_18C;
    Unk_0203fb84_T<Unk_02047bfc> unk_190;
    fx32 unk_194;
    fx32 unk_198;
    u8 unk_19C;
    s32 unk_1A0;
    u32 unk_1A4;  // compared unsigned (0x0211ae08)
    s32 unk_1A8;
    Unk_020b2548 unk_1AC;
    u8 unk_260;
    Unk_020b86ec unk_264;
    u8 unk_294;
    Unk_020b7068 unk_298;
    Unk_020c6ffc unk_4EC;
    u8 unk_6F0;
    u8 unk_6F1;
    Unk_Ptr<Unk_02090a08> unk_6F4;
    Unk_Ptr<Unk_02090a08> unk_6F8;
    Unk_Ptr<Unk_0208e034> unk_6FC;
    s32 unk_700;
    u8 unk_704;
    fx32 unk_708;
    fx32 unk_70C;

    Unk_0212e5c0();
    virtual void vf0();
    virtual void vf1();
    virtual ~Unk_0212e5c0();

    // The laps: the lap sprites when there is more than one.
    void setLaps() {
        s32 n = data_ov002_0212e598->unk_24AC;
        if (n > 1) {
            unk_028 = 1;
            unk_004.func_020b179c(n);
            if (n > 9) {
                unk_120->func_01ffeddc(0);
            } else {
                unk_120->func_01ffeddc(1);
            }
        } else {
            unk_028 = 0;
        }
        unk_120->unk_15 = unk_028;
        if (unk_028) {
            unk_004.func_020b1aec(1);
        }
    }
};

// REVISIT: two pointers nothing uses (the compiler drops them, their strings stay in the pool): they put
// "HUD/Screen/Background" and "HUD/screen/HUD_palette" at the pool's start. The three used pointers are declared in
// the reverse of their .data order (0x0212d5fc, 0x0212d5f8, 0x0212d5f4), which alone gives the other pool order.
static const char* Unk_0212e5c0_background = "HUD/Screen/Background";
static const char* Unk_0212e5c0_palette = "HUD/screen/HUD_palette";

extern "C" {
const char* data_ov002_0212d5fc = "HUD/cell/HUD_UI_palette";
const char* data_ov002_0212d5f8 = "HUD/Backing";
const char* data_ov002_0212d5f4 = "HUD/screen/HUD_palette";
}

static Unk_Vec2 data_ov002_0212e5cc(0, 0);
static Unk_Vec2 data_ov002_0212e5d4(FX32_CONST(128), FX32_CONST(35));
static Unk_Vec2 data_ov002_0212e5c4(FX32_CONST(60), FX32_CONST(36));

// Defined after the statics above: the order of the .bss items follows (0x0212e5c0 first).
extern "C" Unk_0212e5c0* data_ov002_0212e5c0;
Unk_0212e5c0* data_ov002_0212e5c0;

extern "C" {
void func_ov002_0211a91c(Unk_0212e5c0* p, u8 v);
void func_ov002_0211a92c(char* buf, u32 size);
void func_ov002_0211a9fc(char* a, u32 aSize, char* b, u32 bSize);
void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c);
void func_ov002_0211aca8(s32 a, s32 b, s32 c, s32 v, s32* out, s32* idx);
void func_ov002_0211ad24(s32* a, s32* b, s32* c);
void func_ov002_0211ae08(Unk_0212e5c0* p);
void func_ov002_0211b318(Unk_0212e5c0* p, s32 v);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void func_ov002_0211b66c(Unk_0212e5c0* p);
void func_ov002_0211b748(Unk_0212e5c0* p);
void func_ov002_0211b860(Unk_0212e5c0* p);
void func_ov002_0211b8d8(Unk_0212e5c0* p);
void func_ov002_0211b924(Unk_0212e5c0* p, int arg);
void func_ov002_0211bb78(Unk_0212e5c0* p);
void func_ov002_0211bd20(Unk_0212e5c0* p);
void func_ov002_0211bd68(Unk_0212e5c0* p, fx32 x, fx32 y);
void func_ov002_0211cea8(Unk_0212e5c0* p);
void func_ov002_0211cef0(Unk_0212e5c0* p);
void func_ov002_0211cf38(Unk_0212e5c0* p);
void func_ov002_0211d078(Unk_0212e5c0* p);
void func_ov002_0211d144(Unk_0212e5c0* p, u32 sel);
void func_ov002_0211d21c(Unk_0212e5c0* p, u32 sel);
void func_ov002_0211d328(Unk_0212e5c0* p, u32 sel);
void func_ov002_0211d3ac(Unk_0212e5c0* p, u8 a);
void func_ov002_0211d454(Unk_0212e5c0* p);
}

Unk_0212e5c0::Unk_0212e5c0()
    : unk_028(0), unk_054(1), unk_118(0), unk_11C(0), unk_17C(1), unk_188(1), unk_194(0), unk_198(0), unk_1A0(0),
      unk_1A4(0), unk_1A8(0), unk_260(0), unk_294(0), unk_6F0(0), unk_6F1(0), unk_700(0), unk_704(0), unk_708(0),
      unk_70C(0) {}

Unk_0212e5c0::~Unk_0212e5c0() {}

void func_ov002_0211d454(Unk_0212e5c0* p) {
    Unk_020dd5c8* g = data_020e54c4;
    g->vf72(Unk_0212e5c0_H(data_ov002_0212d5fc), 1);
    g->vf72(Unk_0212e5c0_H(data_ov002_0212d5fc), 0);
}

void func_ov002_0211d3ac(Unk_0212e5c0* p, u8 a) {
    func_ov002_0210eb60(&p->unk_128);
    if (a) {
        p->unk_128.func_0210e8e0(0x3000);
        func_ov002_0210e8ac(&p->unk_128);
        p->unk_054 = 1;
        p->unk_058.func_020cdb94(1);
    } else {
        p->unk_128.func_0210e8e0(0);
        func_ov002_0210e8c4(&p->unk_128);
        p->unk_054 = 0;
        p->unk_058.func_020cdb94(0);
    }
    func_ov002_0211ae08(p);
    p->unk_118 = 0;
    p->unk_11C = 0;
    p->unk_120->unk_16 = p->unk_11C;
    p->unk_068.func_020ce2fc(0);
    p->unk_0C0.func_020ce2fc(0);
    func_ov002_0210e8a0(&p->unk_128);
}

// REVISIT (both mode tests here and in 0x0211d078): `!(m != 5 && m != 4)` gives the ROM's two compares; `m == 5 || m == 4`
// gives a range test.
void func_ov002_0211d328(Unk_0212e5c0* p, u32 sel) {
    Unk_020ffc58* g = data_020ffc58;
    if (g->unk_10 == 1 || g->unk_10 == 3) {
        func_ov002_0211d21c(p, sel);
    }
    if (!(g->unk_10 != 5 && g->unk_10 != 4)) {
        func_ov002_0211d144(p, sel);
    }
    if (g->unk_10 == 2) {
        p->unk_068.func_020ce248(p->unk_128.unk_28);
        p->unk_068.func_020ce2fc(1);
        p->unk_0C0.func_020ce2fc(0);
        p->unk_118 = 120;
        p->unk_11C = 1;
        p->unk_120->unk_16 = 1;
        p->unk_120->unk_17 = 1;
    }
}

void func_ov002_0211d21c(Unk_0212e5c0* p, u32 sel) {
    Unk_027e0bb4* pl = data_027e0bb4;
    Unk_ov002_0212e598* race = data_ov002_0212e598;
    u32 t = race->unk_24AC - race->unk_58->unk_1C;
    u32 best = 0;
    if (p->unk_1A8 < pl->unk_28 && func_ov002_02120068(pl, p->unk_1A8)->unk_D4) {
        if (sel == 255) {
            best = func_ov002_02120068(pl, p->unk_1A8)->unk_D4->unk_B0;
        } else {
            best = ((CarRecording*)func_ov002_02120068(pl, p->unk_1A8)->unk_D4)->getCheckpointTime(sel, t);
        }
    }
    s32 cur = p->unk_128.unk_28;
    s32 d = cur - best;
    if (d > 0) {
        p->unk_0C0.func_020ce270();
    } else {
        d *= -1;
        p->unk_0C0.func_020ce2ac();
    }
    p->unk_068.func_020ce248(cur);
    p->unk_0C0.func_020ce248(d);
    p->unk_068.func_020ce2fc(1);
    if (data_020ffc58->unk_28 != 6) {
        p->unk_120->unk_17 = 0;
        p->unk_0C0.func_020ce2fc(1);
    } else {
        p->unk_120->unk_17 = 1;
    }
    p->unk_118 = 120;
    p->unk_11C = 1;
    p->unk_120->unk_16 = p->unk_11C;
}

void func_ov002_0211d144(Unk_0212e5c0* p, u32 sel) {
    Unk_ov002_0212e598* race = data_ov002_0212e598;
    u32 t = race->unk_24AC - race->unk_58->unk_1C;
    u32 best = 0;
    GameState* o = stateMachine->getState(0x29);
    if (o != 0) {
        CarRecording* gh = ((HotSeatRace*)o)->func_020b273c();
        if (gh != 0) {
            if (sel == 255) {
                best = gh->finishTime;
            } else {
                best = gh->getCheckpointTime(sel, t);
            }
        }
    }
    s32 cur = p->unk_128.unk_28;
    s32 d = cur - best;
    if (d > 0) {
        p->unk_0C0.func_020ce270();
    } else {
        d *= -1;
        p->unk_0C0.func_020ce2ac();
    }
    p->unk_068.func_020ce248(cur);
    p->unk_0C0.func_020ce248(d);
    p->unk_068.func_020ce2fc(1);
    // REVISIT: u8 constants, so the result is not truncated again (as in src/unk_0208a960.h's func_0208c494).
    p->unk_0C0.func_020ce2fc(best != 0 ? (u8)1 : (u8)0);
    p->unk_118 = 120;
    p->unk_11C = 1;
    p->unk_120->unk_16 = p->unk_11C;
    p->unk_120->unk_17 = best != 0 ? 0 : 1;
}

void func_ov002_0211d078(Unk_0212e5c0* p) {
    Unk_020ffc58* g = data_020ffc58;
    if (g->unk_10 == 1 || g->unk_10 == 3) {
        func_ov002_0211d21c(p, 255);
    }
    if (!(g->unk_10 != 5 && g->unk_10 != 4)) {
        func_ov002_0211d144(p, 255);
    }
    if (g->unk_10 == 2) {
        p->unk_068.func_020ce248(p->unk_128.unk_28);
        p->unk_068.func_020ce2fc(1);
        p->unk_0C0.func_020ce2fc(0);
        p->unk_118 = 120;
        p->unk_11C = 1;
        p->unk_120->unk_16 = 1;
        p->unk_120->unk_17 = 1;
    }
    func_ov002_0210e894(&p->unk_128);
    func_ov002_0211cf38(p);
    if (p->unk_17C) {
        func_ov002_0210e930(&p->unk_128, 1000);
    }
    if (p->unk_294) {
        p->unk_264.func_020b7f7c(1000);
    }
}

void func_ov002_0211cf38(Unk_0212e5c0* p) {
    Unk_020ffc58* g = data_020ffc58;
    SaveTables* sv = saveTables;
    Unk_020cc8b0* rec = (Unk_020cc8b0*)sv->tables[sv->profile * 3 + 2].table;
    s32 mode = g->unk_10;
    if (mode == 2 || mode == 4 || mode == 5) {
        return;
    }
    if (mode == 6) {
        Unk_ov002_0212e598* race = data_ov002_0212e598;
        if (race->unk_04.unk_01 == 0) {
            s32 t = p->unk_128.unk_28;
            s32 lim = g->unk_18;
            if (t < lim || lim == 0) {
                p->unk_1AC.unk_60.func_0210e918(0);
                p->unk_1AC.unk_60.func_0210e8e0(t);
                func_ov002_0210e930(&p->unk_1AC.unk_60, 1000);
            }
            return;
        }
        s32 v = p->unk_264.func_020b7f80();
        if (v < race->unk_04.unk_02) {
            p->unk_264.func_020b7f40(v);
            p->unk_264.func_020b7f3c(1000);
        }
        return;
    }
    if (mode == 8) {
        s32 v = p->unk_264.func_020b7f80();
        if (v < rec->func_020cbed0(mode, g->unk_28, (u8)g->unk_2C)) {
            p->unk_264.func_020b7f40(v);
            p->unk_264.func_020b7f3c(1000);
        }
        return;
    }
    s32 t = p->unk_128.unk_28;
    s32 best;
    if (mode == 3 || mode == 1) {
        best = rec->func_020cbf78(g->unk_20, g->unk_28, (u8)g->unk_2C);
    } else if (mode == 7) {
        best = rec->func_020cbe50(g->unk_28, (u8)g->unk_2C);
    }
    if (t < best || best == 0) {
        p->unk_1AC.unk_60.func_0210e918(0);
        p->unk_1AC.unk_60.func_0210e8e0(t);
        func_ov002_0210e930(&p->unk_1AC.unk_60, 1000);
    }
}

void func_ov002_0211cef0(Unk_0212e5c0* p) {
    p->unk_17C = 1;
    p->unk_128.func_0210eb34(1);
    p->unk_260 = 1;
    p->unk_1AC.func_020b2258(1);
    p->unk_294 = 0;
    p->unk_264.func_020b7fb0(0);
}

void func_ov002_0211cea8(Unk_0212e5c0* p) {
    p->unk_17C = 0;
    p->unk_128.func_0210eb34(0);
    p->unk_260 = 0;
    p->unk_1AC.func_020b2258(0);
    p->unk_294 = 1;
    p->unk_264.func_020b7fb0(1);
}

// The two counters' places (unk_068 above unk_0C0, centred). REVISIT: this and the next helper are inline
// functions for vf0's stack slots: their locals and temporaries come after vf0's own (the ROM's order).
static inline void Unk_0212e5c0_placeTimes(Unk_0212e5c0* p) {
    Unk_Vec2 size;
    Unk_020ce7e4::func_020ce2e8(&size);
    fx32 x = FX32_CONST(128) - size.x / 2;
    _ZN12Unk_020ce7e413func_020ce538ERK8Unk_Vec2iihl(&p->unk_068, Unk_Vec2(x, FX32_CONST(12)), 0, 18, 0, 0, 1);
    _ZN12Unk_020ce7e413func_020ce538ERK8Unk_Vec2iihl(&p->unk_0C0, Unk_Vec2(x, FX32_CONST(31)), 0, 18, 0, 0, 1);
    p->unk_068.func_020ce2fc(0);
    p->unk_0C0.func_020ce2fc(0);
}

// The network icon (mode 2).
static inline void Unk_0212e5c0_netIcon(Unk_0212e5c0* p, Unk_020ffc08* m) {
    Unk_020ffc5c* net = data_020ffc5c;
    if (net->func_02095484()) {
        u32 kind = net->unk_00 ? 15 : 7;
        p->unk_6FC = func_02090e0c(m, kind, data_ov002_0212e5cc);
        p->unk_6F8->func_0209073c(p->unk_6FC);
        p->unk_700 = func_02091090(m, kind)->unk_09;
    }
}

void Unk_0212e5c0::vf0() {
    Unk_020ffc08* m;
    Unk_Vec2 namePos;
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    unk_6F4 = new Unk_02090a08(layer, 0);
    unk_6F8 = new Unk_02090a08(layer, 1);
    unk_03C.func_020b1f04(0);
    unk_058.func_020cdd24(0);
    unk_004.func_020b1bcc(0);
    unk_02C.func_020b1628(0);
    Unk_0212e5c0_placeTimes(this);
    func_ov002_0211bb78(this);
    setLaps();
    Unk_Vec2 pos(FX32_CONST(142), FX32_CONST(44));
    namePos = data_ov002_0212e5c4;
    s32 mode = data_020ffc58->unk_10;
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
    case 8: {
        Unk_Vec2 v = func_ov002_0210eb0c(0);
        pos = Unk_Vec2(FX32_CONST(128) - v.x / 2, FX32_CONST(95));
        namePos = data_ov002_0212e5d4;
        break;
    }
    case 2:
        m = data_020ffc08;
        Unk_0212e5c0_netIcon(this, m);
        break;
    case 4:
    case 5:
        break;
    default:
        return;
    }
    unk_1AC.func_020b22a8(1);
    unk_264.func_020b81cc(1);
    unk_128.func_0210ed60(pos, 1, 17, 0, 0, 0);
    if (unk_188) {
        func_ov002_0211bd68(this, namePos.x, namePos.y);
    }
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
        func_ov002_0211cef0(this);
        break;
    case 8:
        func_ov002_0211cea8(this);
        break;
    }
    if (mode == 7) {
        unk_18C = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("Editor/Screen/PauseTopBG"));
        unk_18C->unk_34 = 6;
        func_020baafc(unk_18C, Unk_02047bfc::H("Editor/Screen/Help_All"));
    } else if (mode == 6) {
        unk_18C = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/BlankTextStrip2"));
        unk_18C->unk_34 = 2;
        func_020baafc(unk_18C, Unk_02047bfc::H("HUD/Screen/hud_palette"));
    } else {
        unk_18C = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/BlankTextStrip"));
        unk_18C->unk_34 = 2;
        func_020baafc(unk_18C, Unk_02047bfc::H("HUD/Screen/hud_palette"));
    }
    unk_18C->func_02070a04(0, 1);
    unk_18C->unk_10 = 0;
    layer->func_02057ba4(unk_18C);
    Unk_020dd5c8* g = data_020e54c4;
    g->vf36(Unk_02047bfc::H("HUD/Screen/BlankTextStrip"), 0);
    g->vf36(Unk_02047bfc::H("HUD/Screen/BlankTextStrip2"), 0);
    g->vf36(Unk_02047bfc::H("HUD/Screen/pausebottomscreen"), 0);
    g->vf38(Unk_0212e5c0_H("fonts/cell/font48"));
    g->vf38(Unk_0212e5c0_H("fonts/cell/font32"));
    g->vf38(Unk_0212e5c0_H("fonts/cell/font20"));
    g->vf38(Unk_0212e5c0_H("hud/cell/pausedividers"));
    g->vf38(Unk_0212e5c0_H("hud/cell/timericon"));
    g->vf38(Unk_0212e5c0_H("hud/cell/coppers"));
    g->vf38(Unk_0212e5c0_H("hud/cell/ab"));
    g->vf38(Unk_0212e5c0_H("fe/cell/arrows_cursor"));
    unk_19C = 0;
    switch (mode) {
    case 1:
    case 3:
    case 6:
    case 7:
    case 8:
        unk_190 = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/SoloHUDBottomScreen"));
        unk_190->unk_34 = 4;
        func_020baafc(unk_190, Unk_02047bfc::H(data_ov002_0212d5f4));
        unk_190->func_02070a04(0, 1);
        layer->func_02057ba4(unk_190);
        break;
    case 4:
    case 5:
        unk_190 = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/HotSeatHUDBottomScreen"));
        unk_190->unk_34 = 4;
        func_020baafc(unk_190, Unk_02047bfc::H(data_ov002_0212d5f4));
        unk_190->func_02070a04(0, 1);
        layer->func_02057ba4(unk_190);
        break;
    case 2:
        unk_190 = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H("HUD/Screen/MultiHUDBottomScreen"));
        unk_190->unk_34 = 4;
        func_020baafc(unk_190, Unk_02047bfc::H(data_ov002_0212d5f4));
        unk_190->func_02070a04(0, 1);
        layer->func_02057ba4(unk_190);
        g->vf36(Unk_02047bfc::H("HUD/Screen/singlemulticardendofracebottombg"), 0);
        break;
    }
    if (unk_190.ptr) {
        g->vf36(Unk_02047bfc::H(unk_190->unk_38.func_020444e4()), 0);
    }
    func_ov002_0211b320(this);
    func_ov002_0211b50c(this);
}

void Unk_0212e5c0::vf1() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    if (unk_190.ptr) {
        layer->func_02057a10(unk_190);
    }
    unk_190 = 0;
    layer->func_02057a10(unk_18C);
    unk_18C = 0;
    layer->func_02057a10(unk_124);
    unk_124 = 0;
    unk_004.func_020b1b38();
    unk_02C.func_020b1598();
    unk_058.func_020cdc9c();
    unk_068.func_020ce434();
    unk_0C0.func_020ce434();
    unk_128.func_0210ec5c();
    unk_1AC.func_020b2294();
    unk_264.func_020b80a4();
    unk_03C.func_020b1f00();
    unk_120 = 0;
    unk_6F4 = 0;
    unk_6F8 = 0;
    unk_180 = 0;
    unk_184 = 0;
    unk_6FC = 0;
}

void func_ov002_0211bd68(Unk_0212e5c0* p, fx32 x, fx32 y) {
    char name[30];
    char car[11];
    func_ov002_0211a9fc(name, sizeof(name), car, sizeof(car));
    Unk_020ffc08* m = data_020ffc08;
    s32 w = func_0208a960(func_020910a4(m, 1).ptr, name);
    BOOL small;
    if (w < 0x64000) {
        small = TRUE;
    } else {
        small = FALSE;
    }
    if (!small) {
        BOOL big = func_0208a960(func_020910a4(data_020ffc08, 0).ptr, name) > 0x64000;
        if (big) {
            char t[64];
            func_0208a388(t, name);
            u32 n = func_0208a390(t);
            char* e = t + n;
            while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, t) > 0x64000) {
                if (n == 1) {
                    break;
                }
                e--;
                n--;
                *e = 0;
            }
            func_0208a388(name, t);
        }
    }
    p->unk_180 = func_02090fa4(m, name, x, y, small, 1, 0, 0xfc000);
    p->unk_6F8->func_0209073c(func_0208f868(p->unk_180.ptr));
    p->unk_180->func_0208c4d8(0);
    w = func_0208a960(func_020910a4(data_020ffc08, 0).ptr, car);
    if (w > 0x64000) {
        char t[64];
        func_0208a388(t, car);
        u32 n = func_0208a390(t);
        char* e = t + n;
        while (func_0208a960(func_020910a4(data_020ffc08, 0).ptr, t) > 0x64000) {
            if (n == 1) {
                break;
            }
            e--;
            n--;
            *e = 0;
        }
        func_0208a388(car, t);
    }
    p->unk_184 = func_02090fa4(m, car, x, y + FX32_CONST(15), 0, 1, 0, 0xfc000);
    p->unk_6F8->func_0209073c(func_0208f868(p->unk_184.ptr));
    p->unk_184->func_0208c4d8(0);
}

void func_ov002_0211bd20(Unk_0212e5c0* p) {
    if (p->unk_180.ptr && p->unk_184.ptr) {
        char name[30];
        char car[11];
        func_ov002_0211a9fc(name, sizeof(name), car, sizeof(car));
        p->unk_180->func_0208fbfc(name);
        p->unk_184->func_0208fbfc(car);
    }
}

void func_ov002_0211bb78(Unk_0212e5c0* p) {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    p->unk_120 = new Unk_0209f7ec(data_ov002_0212d5f8);
    p->unk_120->unk_15 = p->unk_028;
    p->unk_120->unk_16 = 0;
    p->unk_124 = new elVisualParticle();
    // REVISIT: both pointers read into locals first (the ROM's order of the loads).
    Unk_0209f7ec* sys = p->unk_120.ptr;
    elVisualParticle* e = p->unk_124.ptr;
    e->unk_18 = sys;
    func_ov002_0210af48(p->unk_124, Unk_020069b8_T<Unk_020f35f0>(data_ov002_0212d5f8));
    VEC_Set((VecFx32*)&p->unk_124->unk_28, FX32_ONE, FX32_ONE, FX32_ONE);
    p->unk_124->unk_10 = 0;
    p->unk_124->unk_08 = 255;
    p->unk_120->unk_17 = 0;
    layer->func_02057ba4(p->unk_124);
}

// ---- ARM ----

#include <nitro/code32.h>

void func_ov002_0211b924(Unk_0212e5c0* p, int arg) {
    if (p->unk_190.ptr && p->unk_19C) {
        p->unk_194 += 0x800;
        p->unk_198 += 0x800;
        Unk_02047bfc* bg = p->unk_190.ptr;
        bg->unk_2C = p->unk_194;
        bg->unk_30 = p->unk_198;
        bg->unk_6D_1 = 1;
    }
    if (data_020f3618->unk_B7 == 0) {
        arg = 1;
    }
    if (p->unk_6F0) {
        _ZN12Unk_020b177013func_020b1454Ev(&p->unk_02C, arg);
        _ZN12Unk_020b1de413func_020b19b8Ev(&p->unk_004, arg);
        _ZN12Unk_020b222813func_020b1eb0Ev(&p->unk_03C, arg);
    }
    p->unk_128.func_0210e9ac(arg);
    if (p->unk_260) {
        p->unk_1AC.func_020b223c(arg);
    }
    if (p->unk_294) {
        _ZN12Unk_020b86ec13func_020b7ff8Ev(&p->unk_264, arg);
    }
    if (p->unk_054) {
        p->unk_058.func_020cdbac(arg);
    }
    if (p->unk_11C) {
        p->unk_118--;
        if (p->unk_118 <= 0) {
            p->unk_068.func_020ce2fc(0);
            p->unk_0C0.func_020ce2fc(0);
            p->unk_11C = 0;
            p->unk_120->unk_16 = p->unk_11C;
        }
    }
    _ZN12Unk_020b706813func_020b5fc4Ev(&p->unk_298, arg);
    _ZN12Unk_020c6ffc13func_020c63b4Ev(&p->unk_4EC, arg);
    func_ov002_0211b860(p);
    if (p->unk_704) {
        func_ov002_0211b748(p);
    }
    if (p->unk_6F0 || p->unk_704) {
        p->unk_6F4->func_020901f8();
    }
    if (p->unk_6F1) {
        p->unk_6F8->func_020901f8();
    }
    if (p->unk_1A0 != 0) {
        p->unk_1A0--;
        if (p->unk_1A0 == 0) {
            p->unk_18C->unk_10 = 0;
        }
    }
}

void func_ov002_0211b8d8(Unk_0212e5c0* p) {
    p->unk_004.func_020b1adc();
    p->unk_02C.func_020b1594();
    p->unk_068.func_020ce338();
    p->unk_0C0.func_020ce338();
    p->unk_058.func_020cdc98();
    p->unk_1AC.func_020b2290();
    p->unk_264.func_020b809c();
    p->unk_03C.func_020b1efc();
}

void func_ov002_0211b860(Unk_0212e5c0* p) {
    if (p->unk_6FC.ptr) {
        u8 v = p->unk_700 + data_020ffc5c->func_02095370();
        Unk_0208b3b8* c = &p->unk_6FC->unk_88[0];
        c->unk_11 = v;
        c->unk_12 = v;
        c->unk_13 = v;
        Unk_02070894* sp = c->unk_0C.ptr;
        if (sp != 0) {
            sp->unk_4E_6 = 0;
            sp->unk_46 = v;
            c->unk_0C.ptr->unk_10 = data_020ffc5c->func_02095484();
        }
    }
}

void func_ov002_0211b748(Unk_0212e5c0* p) {
    if (p->unk_70C < p->unk_708) {
        p->unk_708 -= FX32_ONE;
        if (p->unk_708 < p->unk_70C) {
            p->unk_708 = p->unk_70C;
        }
    } else {
        p->unk_708 += FX32_ONE;
        if (p->unk_708 > p->unk_70C) {
            p->unk_708 = p->unk_70C;
        }
    }
    fx32 s = p->unk_708;
    fx32 h = (FX32_CONST(192) - s) / 2;
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    fx32 bottom = s + h - FX32_ONE;
    Unk_02057d90* l = layer.ptr;
    l->unk_14 = 0;
    l->unk_18 = h >> 12;
    l->unk_1C = 255;
    l->unk_20 = bottom >> 12;
    fx32 r = 0;
    if (p->unk_708 != 0) {
        r = FX_Div(FX32_CONST(256), p->unk_708);
    }
    layer->unk_28->unk_04 = r;
}

void func_ov002_0211b66c(Unk_0212e5c0* p) {
    p->unk_6F0 = 1;
    p->unk_6F4->func_02090460(p->unk_6F0);
    p->unk_03C.func_020b1e8c(1);
    p->unk_058.func_020cdb94(1);
    p->setLaps();
    p->unk_02C.func_020b1574(1);
    p->unk_124->unk_10 = 1;
}

void func_ov002_0211b50c(Unk_0212e5c0* p) {
    p->unk_6F0 = 0;
    p->unk_6F4->func_02090460(p->unk_6F0);
    Unk_Ptr<Unk_0208e034> n = func_020b218c(p)->func_02090060(31337);
    if (n.ptr) {
        n->func_0208c4d8(1);
    }
    // The ROM hides the two counters twice (the first time only when they are shown).
    if (p->unk_11C) {
        p->unk_068.func_020ce2fc(0);
        p->unk_0C0.func_020ce2fc(0);
    }
    p->unk_068.func_020ce2fc(0);
    p->unk_0C0.func_020ce2fc(0);
    p->unk_11C = 0;
    p->unk_120->unk_16 = p->unk_11C;
    p->unk_124->unk_10 = 0;
    p->unk_03C.func_020b1e8c(0);
    p->unk_058.func_020cdb94(0);
    p->unk_004.func_020b1aec(0);
    p->unk_02C.func_020b1574(0);
}

void func_ov002_0211b3b0(Unk_0212e5c0* p) {
    func_ov002_0211d454(p);
    p->unk_6F1 = 1;
    p->unk_6F8->func_02090460(p->unk_6F1);
    if (p->unk_190.ptr) {
        p->unk_190->unk_10 = p->unk_6F1;
    }
    if (p->unk_17C) {
        p->unk_128.func_0210eb34(1);
    } else {
        p->unk_128.func_0210eb34(0);
    }
    if (p->unk_260) {
        p->unk_1AC.func_020b2258(1);
    } else {
        p->unk_1AC.func_020b2258(0);
    }
    if (p->unk_294) {
        p->unk_264.func_020b7fb0(1);
    } else {
        p->unk_264.func_020b7fb0(0);
    }
    if (p->unk_188) {
        p->unk_180->func_0208c4d8(1);
        p->unk_184->func_0208c4d8(1);
    }
    p->unk_298.func_020b5b00();
    p->unk_4EC.func_020c6260();
}

void func_ov002_0211b320(Unk_0212e5c0* p) {
    p->unk_6F1 = 0;
    p->unk_6F8->func_02090460(p->unk_6F1);
    if (p->unk_190.ptr) {
        p->unk_190->unk_10 = p->unk_6F1;
    }
    p->unk_128.func_0210eb34(0);
    p->unk_1AC.func_020b2258(0);
    p->unk_264.func_020b7fb0(0);
    if (p->unk_188) {
        p->unk_180->func_0208c4d8(0);
        p->unk_184->func_0208c4d8(0);
    }
    p->unk_298.func_020b5a10();
    p->unk_4EC.func_020c6168();
}

void func_ov002_0211b318(Unk_0212e5c0* p, s32 v) {
    p->unk_1A4 = v;
}

void func_ov002_0211ae08(Unk_0212e5c0* p) {
    SaveTables* sv = saveTables;
    Unk_020ffc58* g = data_020ffc58;
    u8 track;
    u32 diff;
    s32 a, b;
    Unk_020cc8b0* rec;
    s32 mode;
    Progression* tracks;
    s32 env;
    tracks = progression;
    rec = (Unk_020cc8b0*)sv->tables[sv->profile * 3 + 2].table;
    track = g->unk_2C;
    mode = g->unk_10;
    env = g->unk_20;
    diff = g->unk_28;
    if (mode == 8) {
        p->unk_264.func_020b809c();
        p->unk_264.func_020b7f40(rec->func_020cbed0(mode, diff, track));
        s32 a, b, c;
        getPlatformMedalTargets(tracks, &a, &b, &c, mode, diff, track);
        p->unk_264.func_020b7f00(a);
        return;
    }
    if (mode == 7) {
        s32 t = rec->func_020cbe50(diff, track);
        func_ov002_0210eb60(&p->unk_1AC.unk_60);
        p->unk_1AC.unk_60.func_0210e8e0(t);
        if (t == 0) {
            p->unk_1AC.unk_60.func_0210e918(1);
        }
        s32 a, b, c;
        getPuzzleMedalTargets(tracks, &a, &b, &c, mode, diff, track);
        s32 v = a;
        if (p->unk_1A4 == 2) {
            v = b;
        } else if (p->unk_1A4 == 3) {
            v = c;
        }
        func_ov002_0210eb60(&p->unk_1AC.unk_08);
        p->unk_1AC.unk_08.func_0210e8e0(v);
        return;
    }
    if (mode == 6) {
        Unk_02093828* r = &data_ov002_0212e598->unk_04;
        if (r->unk_01 == 0) {
            s32 t = g->unk_18;
            func_ov002_0210eb60(&p->unk_1AC.unk_60);
            p->unk_1AC.unk_60.func_0210e8e0(t);
            if (t == 0) {
                p->unk_1AC.unk_60.func_0210e918(1);
            }
            func_ov002_0210eb60(&p->unk_1AC.unk_08);
            p->unk_1AC.unk_08.func_0210e8e0(t + 0x2000);
            return;
        }
        p->unk_264.func_020b809c();
        p->unk_264.func_020b7f40(r->unk_02);
        p->unk_264.func_020b7f00(r->unk_50);
        return;
    }
    if (mode != 1 && mode != 3) {
        return;
    }
    if (diff == 6) {
        Unk_02093828 r = data_ov002_0212e598->unk_04;
        func_ov002_0210eb60(&p->unk_1AC.unk_60);
        s32 t = r.unk_10;
        p->unk_1AC.unk_60.func_0210e8e0(t);
        func_ov002_0210eb60(&p->unk_1AC.unk_08);
        s32 out = 0;
        if (p->unk_1A4 == 4) {
            func_ov002_0211aca8(r.unk_4C, r.unk_48, r.unk_44, t, &out, &p->unk_1A8);
            p->unk_1AC.unk_08.func_0210e8e0(out);
        } else if (p->unk_1A4 <= 1) {
            p->unk_1AC.unk_08.func_0210e8e0(r.unk_44);
        } else if (p->unk_1A4 == 2) {
            p->unk_1AC.unk_08.func_0210e8e0(r.unk_48);
        } else if (p->unk_1A4 == 3) {
            p->unk_1AC.unk_08.func_0210e8e0(r.unk_4C);
        }
        p->unk_1A8 = 3;
        return;
    }
    s32 t = rec->func_020cbf78(env, diff, track);
    func_ov002_0210eb60(&p->unk_1AC.unk_60);
    p->unk_1AC.unk_60.func_0210e8e0(t);
    if (t == 0) {
        p->unk_1AC.unk_60.func_0210e918(1);
    }
    s32 out = 0;
    s32 c = 0;
    func_ov002_0211ad24(&a, &b, &c);
    func_ov002_0211aca8(a, b, c, t, &out, &p->unk_1A8);
    if (p->unk_1A4 == 4) {
    } else if (p->unk_1A4 <= 1) {
        p->unk_1A8 = 2;
        out = c;
    } else if (p->unk_1A4 == 2) {
        p->unk_1A8 = 1;
        out = b;
    } else if (p->unk_1A4 == 3) {
        p->unk_1A8 = 0;
        out = a;
    }
    p->unk_1AC.unk_08.func_0210e8e0(out);
}

// REVISIT: a helper for the three players' times: `i < unk_28` with a constant i keeps the ROM's unsigned compare
// (`cmp; bls`) where `unk_28 > 0` becomes `beq`.
static inline void Unk_0212e5c0_best(Unk_027e0bb4* pl, u32 i, s32* out) {
    if (i < pl->unk_28 && func_ov002_02120068(pl, i)->unk_D4) {
        *out = func_ov002_02120068(pl, i)->unk_D4->unk_B0;
    }
}

void func_ov002_0211ad24(s32* a, s32* b, s32* c) {
    Unk_027e0bb4* pl = data_027e0bb4;
    Unk_0212e5c0_best(pl, 0, a);
    Unk_0212e5c0_best(pl, 1, b);
    Unk_0212e5c0_best(pl, 2, c);
}

void func_ov002_0211aca8(s32 a, s32 b, s32 c, s32 v, s32* out, s32* idx) {
    if (v == 0) {
        *out = a;
        *idx = 0;
        return;
    }
    if (v > a) {
        *out = a;
        *idx = 0;
        return;
    }
    if (v > b) {
        *out = b;
        *idx = 1;
        return;
    }
    if (v > c) {
        *out = c;
        *idx = 2;
        return;
    }
    *out = v;
    *idx = 2;
}

void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c) {
    if (p->unk_18C.ptr) {
        p->unk_1A0 = 0;
        if (a == 0) {
            if (b == 0) {
                p->unk_1A0 = 2;
            } else {
                p->unk_18C->unk_10 = 0;
            }
        } else {
            p->unk_18C->unk_10 = 1;
        }
    }
    if (a) {
        func_ov002_0211b50c(p);
    } else if (c) {
        func_ov002_0211b66c(p);
    }
    if (a == 0) {
        if (p->unk_054 && c) {
            p->unk_058.func_020cdb94(1);
        }
    } else {
        p->unk_058.func_020cdb94(0);
    }
    if (a) {
        p->unk_03C.func_020b1e8c(0);
    }
}

// REVISIT: see func_ov002_0211a91c_time; the replay's text.
extern "C" const char* func_ov002_0211a9fc_replay() {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, "ReplayText"));
}

void func_ov002_0211a9fc(char* a, u32 aSize, char* b, u32 bSize) {
    Unk_020ffc58* g = data_020ffc58;
    if (g->unk_10 == 6) {
        func_0208a388(a, data_ov002_0212e598->unk_04.unk_14);
        func_0208a388(b, data_ov002_0212e598->unk_04.unk_20);
        return;
    }
    if (g->unk_28 != 6) {
        func_ov002_0211a92c(a, aSize);
        if (*(u8*)data_ov002_0212e598->unk_04.unk_20) {
            func_0208a388(b, data_ov002_0212e598->unk_04.unk_20);
        } else {
            func_0208a388(b, "Firebrand");
        }
        return;
    }
    Unk_02042720* m = data_020ffdc8;
    Unk_02093828 r;
    if (data_020f3618->unk_B7) {
        data_020ffdc8->func_020d0ec8(data_020f3618->unk_D8, &r);
    } else {
        m->func_020d199c(g->unk_2C, &r);
    }
    func_0208a388(a, r.unk_14);
    func_0208a388(b, r.unk_20);
}

void func_ov002_0211a92c(char* buf, u32 size) {
    Unk_020ffc58* g = data_020ffc58;
    const char* name;
    if (g->unk_10 == 7) {
        name = "PuzzleMode";
    } else if (g->unk_10 == 8) {
        name = "PlatformMode";
    } else if (g->unk_20 == 0) {
        name = "StadiumEnvironment";
    } else if (g->unk_20 == 1) {
        name = "DesertEnvironment";
    } else if (g->unk_20 == 2) {
        name = "RallyEnvironment";
    }
    // REVISIT: declared in this order for the ROM's registers.
    Unk_020ffbe0* t = data_020ffbe0;
    s32 n = g->unk_2C;
    s32 track = g->unk_28;
    const char* s = func_0208a4a4(t, func_0208a4c8(t, name));
    func_0208a344(buf, size, "%s%c%d", s, (s8)track + 'A', n + 1);
}

void func_ov002_0211a91c(Unk_0212e5c0* p, u8 v) {
    if (p->unk_120.ptr) {
        p->unk_120->unk_14 = v;
    }
}

// REVISIT: functions nothing in the ROM calls (the link drops them); their strings are in the ROM's pool where the
// file's compile order puts them: a time as text (compiled first, as the last function of the file).
extern "C" void func_ov002_0211a91c_time(char* buf, u32 size, s32 t, BOOL none) {
    if (none) {
        func_0208a388(buf, "--:--:--");
        return;
    }
    if (t < 0) {
        t = -t;
        func_0208a344(buf, size, "-%.2d:%.2d:%.2d", t / 60000, t / 1000 % 60, t / 10 % 100);
    } else {
        func_0208a344(buf, size, "%.2d:%.2d:%.2d", t / 60000, t / 1000 % 60, t / 10 % 100);
    }
}