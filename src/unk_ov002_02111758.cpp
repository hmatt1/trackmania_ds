// Overlay 2, 0x02111758..0x02111d04 (.text), 0x0212d368..0x0212d3ac (.data): one translation unit, all ARM code.
//
// Unk_ov002_02111c84, the player that drives a car (data_027e0bb4's players, src/unk_027e0bb4.h), derived from the
// players' base class (src/unk_ov002_02110e00.h). Its car's physics (Unk_020a58ac, src/unk_020a58ac.h) is unk_B4.
// Its vf9 is ITCM code (0x01fff43c; draft docs/drafts/unk_01fff43c.cpp.txt), which calls func_ov002_021118b4 here.
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02111758_notes.md. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_020a58ac.h"
#include "unk_0205d1ac.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020f35d0.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Three words and a byte (src/unk_020a0350.cpp; func_020a0420 copies one to the car's unk_2E8..unk_2F4).
struct Unk_020a58ac_2E8 {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    u8 unk_0C;
};

void func_020a03fc(Unk_020a58ac* p);
void func_020a0408(Unk_020a58ac* p, u8 v);
void func_020a0420(Unk_020a58ac* p, const Unk_020a58ac_2E8* s);

// The sound effect names (src/unk_0203ddb0.cpp), made on first use; only the size and unk_48 matter here.
struct Unk_0203ddb0 {
    u8 unk_00[0x48];
    u8 unk_48[0x68 - 0x48];
    Unk_0203ddb0();
};

// The vehicles' settings (src/unk_020a863c.cpp); createCar makes a car's physics.
struct VehicleConfig {
    Unk_020a58ac* createCar(const Unk_020069b8& id);
};

// The recordings (src/unk_0209d598.cpp); unk_10 is the one being written.
struct Unk_020ffc60 {
    u8 unk_00[0x10];
    Unk_Ptr<Unk_0209f3d8> unk_10;
    Unk_Ptr<Unk_0209f3d8> unk_14;
};

// The race object data_ov002_0212e598; only what this file reads.
struct Unk_ov002_0212e598_58 {
    u8 unk_00[0x1c];
    s32 unk_1C;
};
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x58];
    Unk_ov002_0212e598_58* unk_58;
    u8 unk_005C[0x24ac - 0x5c];
    s32 unk_24AC;
};

// Overlay 2's object data_ov002_0212e5bc (0x318 bytes, made on first use).
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// The controls (data_027e0ba4's unk_04, copied to the player's unk_C0).
struct Unk_ov002_02111c84_Input {
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    s32 unk_04;
    u8 unk_08;
};
struct Unk_027e0ba4 {
    u8 unk_00[4];
    Unk_ov002_02111c84_Input unk_04;
};

extern "C" {
extern Unk_0203ddb0* data_020f35dc;
extern VehicleConfig* vehicleConfig;
extern Unk_020ffc60* data_020ffc60;
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_027e0ba4* data_027e0ba4;
extern void* cameraManager;

MtxFx43* func_ov002_021108fc(Unk_ov002_02110e00* p);
void func_ov002_0210c26c(Unk_ov002_02110e00_Car* car, int a);
void func_ov002_0210c288(Unk_ov002_02110e00_Car* car);
void func_ov002_02118020(Unk_ov002_02119484* p, int a);
void func_ov002_021127c0(Unk_020a58ac_308* p, s32 a);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, s32 a, int b);
}

static inline Unk_0203ddb0* Unk_0203ddb0_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

// ---- the unit ----

struct Unk_ov002_02111c84 : Unk_ov002_02110e00 {
    Unk_020a58ac* unk_B4;  // the car's physics (vf2 makes it)
    s32 unk_B8;
    s32 unk_BC;  // 0: the controls are read from data_027e0ba4
    Unk_ov002_02111c84_Input unk_C0;
    s32 unk_CC;
    s32 unk_D0;  // data_ov002_0212e5c0->unk_150 at the last vf14
    s32 unk_D4;  // the shortest time between two vf14s
    s32 unk_D8;
    s32 unk_DC;
    s32 unk_E0;
    u8 unk_E4;
    u8 unk_E5;
    u8 unk_E6;
    Unk_0205d338 unk_E8;  // a random number generator, seeded with the player's index
    u8 unk_EC;
    s32 unk_F0;
    s32 unk_F4;

    Unk_ov002_02111c84(s32 a);
    virtual ~Unk_ov002_02111c84();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(u8 a);
    virtual void vf5();
    virtual void vf8();
    virtual void vf9(int a);  // ITCM code (0x01fff43c)
    virtual void vf10(u32 a);
    virtual s32 vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();

    void func_ov002_021118b4();
};

// REVISIT: a member function (main calls it by this name, src/unk_020052cc.cpp, with its view of the player).
extern "C" void func_ov002_02111758(Unk_ov002_02111c84* p, int idx, u32 v);

Unk_ov002_02111c84::Unk_ov002_02111c84(s32 a) : Unk_ov002_02110e00(a) {
    unk_B4 = 0;
    unk_B8 = 0;
    unk_BC = 0;
    unk_C0.unk_00 = 0;
    unk_C0.unk_01 = 0;
    unk_C0.unk_02 = 0;
    unk_C0.unk_04 = 0;
    unk_C0.unk_08 = 0;
    unk_CC = 0;
    unk_D0 = 0;
    unk_D4 = 0;
    unk_D8 = 0;
    unk_DC = 0;
    unk_E0 = 0;
    unk_E4 = 0;
    unk_E5 = 0;
    unk_E6 = 0;
    unk_EC = 0;
    unk_F0 = 0;
    unk_F4 = 0;
    unk_E8.func_0205d338(unk_50);
}

Unk_ov002_02111c84::~Unk_ov002_02111c84() {}

void Unk_ov002_02111c84::vf2() {
    Unk_ov002_02110e00::vf2();
    Unk_ov002_02110e00_Car* car = unk_4C;
    unk_B4 = vehicleConfig->createCar(unk_04);
    // REVISIT: the car at unk_4C is the physics' Unk_020a58ac_304 (two views of one class).
    unk_B4->unk_304 = (Unk_020a58ac_304*)car;
    unk_B4->func_020a2e48(func_ov002_021108fc(this), TRUE);
    func_ov002_0210c26c(car, 12);
    for (s32 i = 0; i < 30; i++) {
        unk_B4->func_020a5320();
    }
}

void Unk_ov002_02111c84::vf3() {
    unk_B4 = 0;
    Unk_ov002_02110e00::vf3();
}

void Unk_ov002_02111c84::vf5() {
    if (unk_AC) {
        unk_E6 = 1;
    }
}

void Unk_ov002_02111c84::vf12() {
    Unk_ov002_02110e00::vf12();
    if (unk_B4) {
        unk_B4->func_020a2e48(func_ov002_021108fc(this), TRUE);
        for (s32 i = 0; i < 16; i++) {
            unk_B4->func_020a5320();
        }
    }
    if (unk_EC) {
        void* p = cameraManager;
        cameraManagerSetSwitchEnabled(p, 1);
        cameraManagerSwitchTo(p, unk_F4, 0);
        unk_EC = 0;
    }
    if (unk_4C) {
        func_ov002_0210c288(unk_4C);
    }
    unk_E5 = 1;
}

void Unk_ov002_02111c84::vf8() {
    unk_CC = 0;
    unk_D0 = 0;
    unk_D4 = 0;
    unk_EC = 0;
    unk_F0 = 0;
    unk_F4 = 0;
    unk_C0.unk_00 = 0;
    unk_C0.unk_01 = 0;
    unk_C0.unk_02 = 0;
    unk_C0.unk_04 = 0;
    unk_C0.unk_08 = 0;
    Unk_ov002_02110e00::vf8();
    unk_B4->func_020a5528();
    func_ov002_02118020(Unk_ov002_02119484_getInstance(), 0);
    unk_B8 = 0;
    unk_E4 = 0;
    unk_E5 = 0;
    unk_E6 = 0;
    unk_E8.func_0205d338(unk_50);
    vf12();
}

void Unk_ov002_02111c84::vf10(u32 a) {
    unk_A8 = a & ~0x1f;
    if (data_020ffc60->unk_10.ptr) {
        data_020ffc60->unk_10.ptr->unk_B0 = a;
    }
}

// Gives the car the controls (ITCM's vf9 calls it).
void Unk_ov002_02111c84::func_ov002_021118b4() {
    Unk_020a58ac_2E8 in;
    in.unk_00 = 0;
    in.unk_04 = 0;
    in.unk_08 = 0;
    in.unk_0C = 0;
    Unk_027e0ba4* src = data_027e0ba4;
    if (unk_BC == 0) {
        const Unk_ov002_02111c84_Input& s = src->unk_04;
        unk_C0.unk_00 = s.unk_00;
        unk_C0.unk_01 = s.unk_01;
        unk_C0.unk_02 = s.unk_02;
        unk_C0.unk_04 = s.unk_04;
        unk_C0.unk_08 = s.unk_08;
    }
    in.unk_00 = FX_Div((fx32)(0.5 + (unk_C0.unk_00 << FX32_SHIFT)), 0xff000);
    in.unk_04 = FX_Div((fx32)(0.5 + (unk_C0.unk_01 << FX32_SHIFT)), 0xff000);
    in.unk_08 = FX_Div((fx32)(0.5 + (unk_C0.unk_02 << FX32_SHIFT)), 0x7f000);
    in.unk_0C = unk_C0.unk_08;
    if (!unk_E6 || unk_A8) {
        in.unk_00 = 0;
        in.unk_04 = 0;
    }
    if (unk_B4) {
        func_020a0420(unk_B4, &in);
        Unk_020a58ac_308* s = unk_B4->unk_308;
        if (!s->unk_10) {
            func_ov002_021127c0(s, unk_C0.unk_04);
        }
    }
}

void Unk_ov002_02111c84::vf14() {
    s32 now = data_ov002_0212e5c0->unk_150;
    s32 last = unk_D0;
    unk_D0 = now;
    s32 d = now - last;
    if (d < unk_D4 || unk_D4 == 0) {
        unk_D4 = d;
    }
}

void Unk_ov002_02111c84::vf13() {
    Unk_ov002_02110e00::vf13();
}

void Unk_ov002_02111c84::vf4(u8 a) {
    Unk_ov002_02110e00::vf4(a);
    func_020a0408(unk_B4, a);
}

s32 Unk_ov002_02111c84::vf11() {
    if (unk_B4) {
        return unk_B4->unk_334 != 0;
    }
    return 0;
}

void func_ov002_02111758(Unk_ov002_02111c84* p, int idx, u32 v) {
    if (p->unk_B4) {
        func_020a03fc(p->unk_B4);
    }
    Unk_020f35d0* snd = data_020f35d0;
    snd->func_0203d16c(Unk_0203ddb0_getInstance()->unk_48);
    if (data_020ffc60->unk_10.ptr) {
        Unk_ov002_0212e598* race = data_ov002_0212e598;
        data_020ffc60->unk_10.ptr->func_0209e1e4(v, race->unk_24AC - race->unk_58->unk_1C,
                                                 data_ov002_0212e5c0->unk_150);
    }
}
