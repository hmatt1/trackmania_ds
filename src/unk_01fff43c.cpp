// 0x01fff43c..0x01fffa74 (ITCM): one function, func_01fff43c, the only part of its translation unit in the arm9
// binary. All ARM code.
//
// It is slot 9 of overlay 2's vtable at 0x0212d370 (a player of data_027e0bb4, src/unk_027e0bb4.h: the vehicle at
// unk_B4, the player's index at unk_50) and ends with the call to the base class's slot 9 (0x02110954). The rest of
// the class's code is overlay 2's (0x021118xx, not delinked), so this file has only the ITCM part.
// Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"
#include "unk_0205d1ac.h"

#include <nitro/code32.h>

// The players (src/unk_027e0bb4.h); only unk_34 is read here.
// REVISIT: a view of Unk_027e0bb4 (its header is not included: its Unk_027e0bb4_Elem has no room for the fields
// this function uses).
struct Unk_01fff43c_Players {
    u8 unk_00[0x34];
    s32 unk_34;  // the index of the player on this console (compared with the player's unk_50)
};

// Overlay 2's object at the player's unk_4C (src/unk_027e0bb4.h's Unk_027e0bb4_4C).
struct Unk_01fff43c_4C {
    u8 unk_000[0x26c];
    s32 unk_26C;
    s32 unk_270;
    u8 unk_274[0x284 - 0x274];
    fx32 unk_284;
    s32 unk_288;
};

// What overlay 2's 0x021108fc returns; only its position (unk_24) is read.
struct Unk_01fff43c_Target {
    u8 unk_00[0x24];
    Unk_020738a0_Vec unk_24;
};

// The player, overlay 2's class with the vtable 0x0212d370 (derived from Unk_027e0bb4_Elem).
// REVISIT: only the fields this function uses; 0x00 is the vtable.
struct Unk_ov002_0212d370 {
    u8 unk_00[0x4c];
    Unk_01fff43c_4C* unk_4C;
    s32 unk_50;
    u8 unk_54[0x88 - 0x54];
    Unk_020738a0_Vec unk_88;
    u8 unk_94[0xa0 - 0x94];
    fx32 unk_A0;
    u8 unk_A4[0xb4 - 0xa4];
    CarPhysics* unk_B4;
    u8 unk_B8[0xc0 - 0xb8];
    u8 unk_C0;
    u8 unk_C1;
    u8 unk_C2[0xcc - 0xc2];
    fx32 unk_CC;
    u8 unk_D0[0xd8 - 0xd0];
    fx32 unk_D8;
    u8 unk_DC[0xe5 - 0xdc];
    u8 unk_E5;
    u8 unk_E6[0xec - 0xe6];
    u8 unk_EC;
    fx32 unk_F0;
    s32 unk_F4;
};

// Overlay 2's object data_ov002_0212e5bc (0x318 bytes, made on first use).
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// The Rumble Pak's requests (src/unk_020a759c.cpp), made on first use.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// One of cameraManager's items (overlay 2's 0x0211dc34 gives them); only unk_84 is written here.
struct Unk_01fff43c_Item {
    u8 unk_00[0x84];
    u8 unk_84;
};
struct CameraManager;

struct Unk_020f35e0_View {
    u8 unk_00[0x20];
    Unk_0205d338 unk_20;  // a random number generator
};

extern "C" {
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_01fff43c_Players* data_027e0bb4;
extern Unk_020a79ac* data_020ffca4;
extern Unk_020f35e0_View* data_020f35e0;
extern fx32 data_020f3638;  // the frame time
extern CameraManager* cameraManager;

s32 _Z15getWheelSurfaceP10CarPhysicsi(CarPhysics* p, int i);
void func_020a7614(Unk_020a79ac* p, s32 a);
void func_020a78ac(Unk_020a79ac* p, s32 a);
void _ZN18Unk_ov002_02111c8419func_ov002_021118b4Ev(Unk_ov002_0212d370* p);
void _ZN18Unk_ov002_02110e0019func_ov002_02110bd8EPK7MtxFx43(Unk_ov002_0212d370* p, Unk_020a58ac_Mtx* m);
void _ZN18Unk_ov002_02110e003vf9Ei(Unk_ov002_0212d370* p, s32 a);
Unk_01fff43c_Target* func_ov002_021108fc(Unk_ov002_0212d370* p);
void func_ov002_0210cbcc(Unk_01fff43c_4C* p, BOOL b);
void func_ov002_0210cb80(Unk_01fff43c_4C* p, BOOL b);
void func_ov002_02117d08(Unk_ov002_02119484* p, BOOL a, BOOL b, BOOL c);
void func_ov002_02116f7c(Unk_ov002_02119484* p);
void func_ov002_02116ffc(Unk_ov002_02119484* p, s32 r, VecFx32* v, fx32 a, fx32 dot);
Unk_01fff43c_Item* cameraManagerGetCamera(CameraManager* p, int i);
s32 cameraManagerGetMainKind(CameraManager* p);
void cameraManagerSetSwitchEnabled(CameraManager* p, int a);
void cameraManagerFadeTo(CameraManager* p, s32 a, s32 b);
}

static inline Unk_ov002_02119484* Unk_ov002_02119484_getInstance() {
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    return data_ov002_0212e5bc;
}

static inline Unk_020a79ac* Unk_020a79ac_getInstance() {
    if (data_020ffca4 == 0) {
        data_020ffca4 = new Unk_020a79ac();
    }
    return data_020ffca4;
}

struct Unk_01fff43c_Vec : Unk_020738a0_Vec {
    Unk_01fff43c_Vec() {}
    Unk_01fff43c_Vec(fx32 x_, fx32 y_, fx32 z_) : Unk_020738a0_Vec(x_, y_, z_) {}
    Unk_01fff43c_Vec operator-(const VecFx32& o) const {
        return Unk_01fff43c_Vec(x - o.x, y - o.y, z - o.z);
    }
    Unk_01fff43c_Vec operator*(fx32 s) const {
        return Unk_01fff43c_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

#define V3(f) (*(Unk_020738a0_Vec*)&(f))

static inline fx32 Unk_01fff43c_distance(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b) {
    Unk_020738a0_Vec d(a.x - b.x, a.y - b.y, a.z - b.z);
    return VEC_Mag(&d);
}

static inline const Unk_020738a0_Vec& Unk_01fff43c_pos(const Unk_ov002_0212d370* p) {
    return p->unk_88;
}

#include <nitro/itcm_begin.h>

// 0x01fff43c: vtable slot 9 of the player class (Unk_ov002_02111c84, vtable 0x0212d370).
// REVISIT: a virtual member function; written as extern "C" with its mangled name because only the fields used are known.
extern "C" void _ZN18Unk_ov002_02111c843vf9Ei(Unk_ov002_0212d370* p, s32 a) {
    p->unk_E5 = 0;
    Unk_01fff43c_4C* m = p->unk_4C;
    Unk_ov002_02119484* o = Unk_ov002_02119484_getInstance();
    Unk_01fff43c_Players* players = data_027e0bb4;
    _ZN18Unk_ov002_02111c8419func_ov002_021118b4Ev(p);
    _ZN18Unk_ov002_02110e0019func_ov002_02110bd8EPK7MtxFx43(p, &p->unk_B4->matrix);
    Gearbox* s = p->unk_B4->gearbox;
    m->unk_288 = s->gear;
    fx32 cur = m->unk_284;
    fx32 tgt = s->rpm;
    fx32 k = cur > tgt ? 0x4cd : 0x19a;
    m->unk_284 = cur + FX_Mul(tgt - cur, k);
    func_ov002_0210cbcc(m, (p->unk_C1 && s->gear >= 0) || (p->unk_C0 && s->gear < 0));
    func_ov002_0210cb80(m, s->gear < 0);
    m->unk_26C = p->unk_B4->forwardSpeed;
    m->unk_270 = p->unk_B4->sideSpeed;
    if (players->unk_34 == p->unk_50) {
        s32 w2 = _Z15getWheelSurfaceP10CarPhysicsi(p->unk_B4, 2);
        s32 w3 = _Z15getWheelSurfaceP10CarPhysicsi(p->unk_B4, 3);
        BOOL b = w2 == 0 || w3 == 0;
        BOOL c = w2 != 0 || w3 != 0;
        s32 v = p->unk_B4->sideSpeed;
        BOOL fast = v > 0x1666 || v < -0x1665;
        func_ov002_02117d08(o, fast && p->unk_B4->onGround, b, c);
        if (fast && p->unk_B4->onGround) {
            func_020a78ac(Unk_020a79ac_getInstance(), v);
        }
        if (p->unk_A0 > p->unk_D8) {
            p->unk_D8 = p->unk_A0;
        }
        if (p->unk_B4->atBounds && p->unk_B4->speedMagnitude > 0x2000 && p->unk_CC <= 0) {
            if (Unk_01fff43c_distance(Unk_01fff43c_pos(p), func_ov002_021108fc(p)->unk_24) > 50) {
                func_020a7614(Unk_020a79ac_getInstance(), 0x14000);
                func_ov002_02116f7c(o);
                p->unk_CC = 0x800;
            }
        } else if (p->unk_B4->unk_30C && p->unk_CC <= 0) {
            Unk_020738a0_Vec u(V3(p->unk_B4->unk_13C));
            u.normalize();
            Unk_020738a0_Vec n(V3(p->unk_B4->velocityX));
            n.normalize();
            Unk_01fff43c_Vec dv = (*(Unk_01fff43c_Vec*)&p->unk_B4->unk_148 - p->unk_B4->matrix.row3) * 0x5000;
            s32 r = data_020f35e0->unk_20.func_0205d2ac() & 3;
            func_ov002_02116ffc(o, r, &dv, p->unk_A0, u.dot(n));
            p->unk_CC = 0x800;
        }
    }
    if (p->unk_CC > 0) {
        p->unk_CC -= data_020f3638;
    }
    CameraManager* items = cameraManager;
    if (p->unk_B4 != 0 && p->unk_B4->onLoopDeLoop && !p->unk_EC) {
        cameraManagerGetCamera(items, 3)->unk_84 = 1;
        p->unk_F4 = cameraManagerGetMainKind(items);
        cameraManagerSetSwitchEnabled(items, 0);
        cameraManagerFadeTo(items, 3, 0x1800);
        p->unk_EC = 1;
        p->unk_F0 = 0x333;
    } else if (p->unk_EC && !p->unk_B4->onLoopDeLoop) {
        p->unk_F0 -= data_020f3638;
        if (p->unk_F0 < 0) {
            p->unk_EC = 0;
            cameraManagerSetSwitchEnabled(items, 1);
            cameraManagerFadeTo(items, p->unk_F4, 0x20cd);
            cameraManagerGetCamera(items, 3)->unk_84 = 0;
        }
    }
    _ZN18Unk_ov002_02110e003vf9Ei(p, a);
}

#include <nitro/itcm_end.h>
