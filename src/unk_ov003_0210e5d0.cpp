// Overlay 3, 0x0210e5d0..0x0210f570 (.text), 0x021249f8..0x02124ac0 (.data), 0x02121a6c..0x02121abc (.init),
// 0x02121c2c..0x02121c30 (.ctor), 0x02126e40..0x02126e60 (.bss): one translation unit, Thumb code.
//
// The vehicle select: VehicleSelectScreen (index 0x8f), derived from the car viewer CarViewerScreen
// (src/unk_ov003_0210e594.h). vf3 lists the three cars (raceSetup's names), sets the backgrounds and the cells, and
// makes the trees: the buttons, the left and right arrows, the car's name and its colour ("%d/%d" of 16) and, in the
// second tree, the colour of each car; then shows the car chosen. vf4 changes the car (keys 1004/1005) or its colour
// (1008/1009, skipping colours isSkinLocked refuses), keeps the colours (1001) and leaves (1000, 1001), and turns the
// camera around the car (func_0210e5d0); vf7 writes the name and the colour, vf8 goes to the next screen.
// The object has its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210e5d0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro.h>
#include <vector>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"
#include "unk_ov003_0210e594.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it; as src/unk_020cf7e8.cpp has it).
struct Unk_027e0bfc_Bg {
    u8 unk_00[0x18];
};

struct Unk_027e0bfc {
    u8 unk_00[0x04];
    Unk_027e0bfc_Bg unk_04;
    Unk_027e0bfc_Bg unk_1C;
};

extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0bfc* data_027e0bfc;

void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);
const char* raceSetupGetEnvironmentName(RaceSetup* p, s32 n);
void func_020af874(Unk_020b00a4* p, u32 i, s32 v);
s32 func_020af8a8(Unk_020b00a4* p, u32 i);
u8 isSkinLocked(Progression* p, s32 a, s32 b);
Unk_0208fd8c* func_020acbd8(Unk_020ffcac* p, const char* name);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd60(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd28(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_02090de8(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);

// data_027e0bfc's functions (overlay 3, ARM)
void func_ov003_021159f8(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg);
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_020069b8_T<Unk_020f3600>& key, int n);
}

// ---- the unit ----

// EVIDENCE: VehicleSelectScreen: screen 0x8f, the profile menu's "ProfileVehicleButton":
//   "FrontEnd/screen/VehicleSelectTopBG", "FrontEnd/screen/VehicleSelectBackGround", the car's name ("CarName%s")
//   and colour ("%d/%d"), isSkinLocked. Was Unk_ov003_0210f504.
struct VehicleSelectScreen : CarViewerScreen {
    std::vector<Unk_020069b8> unk_40;   // the cars' names
    s32 unk_4C;                         // the car chosen
    s32 unk_50;                         // the car whose name is shown (vf7)
    s32 unk_54;                         // its colour (0..15)
    s32 unk_58;                         // the camera's func_0205383c
    fx32 unk_5C;                        // the camera's angle around the car
    fx32 unk_60;                        // its height, going to unk_64
    fx32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    Unk_Ptr<Unk_02090a08> unk_70;       // the buttons' tree
    Unk_Ptr<Unk_02090a08> unk_74;       // the title's and the colours' tree
    Unk_Ptr<Unk_0208fd8c> unk_78;       // the car's name
    Unk_Ptr<Unk_0208fd8c> unk_7C;       // its colour
    Unk_Ptr<Unk_0208fd8c> unk_80[3];    // each car's colour
    s32 unk_8C[3];                      // each car's colour when the screen opened
    u8 unk_98;                          // leaving
    u8 unk_99;                          // set by vf3, cleared when no fade runs; the car and colour keys wait
    s32 unk_9C;                         // the next screen

    VehicleSelectScreen();
    virtual ~VehicleSelectScreen();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void vf7();
    virtual void vf8();

    void func_0210e5d0();
};

// The places of the texts (unk_78, unk_7C) and of the arrows (left, right), built by the file's __sinit in this order.
// REVISIT: the compiler orders the file's data objects in .bss by something that changes with every data object
// defined in the file (not their names, uses or the order of the other declarations); the ROM's order (0x02126e40,
// e48, e50, e58) came with the two unused ints between them and the pointer after them, which stand in for whatever
// else the original file defined. Nothing refers to the ints; the link drops them.
static Unk_Vec2 data_ov003_02126e50(FX32_CONST(128), FX32_CONST(20));
static int Unk_ov003_0210e5d0_unused1;
static Unk_Vec2 data_ov003_02126e48(FX32_CONST(128), FX32_CONST(184));
static int Unk_ov003_0210e5d0_unused0;
static Unk_Vec2 data_ov003_02126e58(FX32_CONST(10), FX32_CONST(90));
static Unk_Vec2 data_ov003_02126e40(FX32_CONST(240), FX32_CONST(90));
const char* data_ov003_021249f8 = "FE/Cell/FrontEnd";

// The record of the current profile (as src/unk_020b536c.cpp reads it).
// REVISIT: read through a cast, as there; which SaveTable class the entry holds is not shown here.
static inline Unk_020b00a4* Unk_ov003_0210f504_rec() {
    SaveTables* t = saveTables;
    return (Unk_020b00a4*)t->tables[t->profile * 3].table;
}

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_020cf7e8.cpp.
static inline int Unk_ov003_0210f504_idx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// REVISIT: as src/unk_020cf7e8.cpp's helpers (their locals come after the caller's on the stack).
static inline void Unk_ov003_0210f504_setDir(VecFx32* v, fx32 x, fx32 y, fx32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        v->x = 0;
        v->y = 0;
        v->z = FX32_ONE;
    } else {
        VEC_Normalize(v, v);
    }
}

static inline void Unk_ov003_0210f504_setLight(Unk_020dd5c8* g, int i, const VecFx32* dir, fx32 r, fx32 gg, fx32 b,
                                               fx32 a) {
    Unk_020dd464_7B8 c(r, gg, b, a);
    g->vf10(i, dir, &c);
}

static inline void Unk_ov003_0210f504_lookAt(Unk_020538ec* cam, const VecFx32* eye) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, 0x733, 0);
    func_01ff9748(&cam->unk_28, eye, &at, &up);
}

VehicleSelectScreen::VehicleSelectScreen()
    : CarViewerScreen(0x8f), unk_4C(0), unk_50(0), unk_54(0), unk_5C(0), unk_60(0), unk_64(0), unk_98(0),
      unk_99(0), unk_9C(0x98) {}

VehicleSelectScreen::~VehicleSelectScreen() {}

void VehicleSelectScreen::enter(int arg) {
    unk_98 = 0;
    unk_9C = 0x98;
    if (arg == 0x87) {
        unk_4C = 0;
    }
    unk_58 = 0x37000;
    unk_5C = 0;
    unk_60 = 0;
    unk_64 = 0;
    unk_68 = 0;
    unk_6C = 0;
    unk_40.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0)));
    unk_40.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1)));
    unk_40.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 2)));
    func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_04);
    func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_1C);
    CarViewerScreen::enter(arg);
    data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>(data_ov003_021249f8), 1);
    data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>(data_ov003_021249f8), 0);
    func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_04,
                        Unk_020069b8_T<Unk_020f3600>("FrontEnd/screen/VehicleSelectBackGround"), 2);
    func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_1C,
                        Unk_020069b8_T<Unk_020f3600>("FrontEnd/screen/VehicleSelectTopBG"), 6);
    Unk_020ffcac* p = data_020ffcac;
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    unk_70 = new Unk_02090a08(layer, 0);
    unk_74 = new Unk_02090a08(layer, 1);
    Unk_Ptr<Unk_0208fd8c> title = func_020acbd8(data_020ffcac, "VehicleEditorMenuTitle");
    title->func_0208c7bc(0xf7000, 0x34000);
    unk_74->func_0209073c(func_0208f868(title.ptr));
    unk_70->func_0209073c(func_020acddc(p, 0x17));
    unk_70->func_0209073c(func_020acd98(p, 0x19));
    unk_70->func_0209073c(func_020acd60(p, 0x1a));
    unk_70->func_0209073c(func_020acd28(p, 0x1b));
    Unk_Ptr<Unk_0208e034> left = func_02090de8(data_020ffc08, 0x15, 0x3f0, 0x20, data_ov003_02126e58);
    left->unk_50 = 0;
    unk_70->func_0209073c(left);
    Unk_Ptr<Unk_0208e034> right = func_02090de8(data_020ffc08, 0x16, 0x3f1, 0x10, data_ov003_02126e40);
    right->unk_50 = 0;
    unk_70->func_0209073c(right);
    unk_78 = func_02091010(data_020ffc08, "", data_ov003_02126e50.x, data_ov003_02126e50.y, 1, 1, 2, 0xa0000);
    unk_70->func_0209073c(func_0208f868(unk_78.ptr));
    unk_7C = func_02091010(data_020ffc08, "", data_ov003_02126e48.x, data_ov003_02126e48.y, 1, 1, 2, 0xfc000);
    unk_70->func_0209073c(func_0208f868(unk_7C.ptr));
    fx32 x = 0x32000;
    for (int i = 0; i < 3; i++) {
        unk_8C[i] = func_020af8a8(Unk_ov003_0210f504_rec(), i);
        char s[8];
        func_0208a344(s, 7, "%d/%d", unk_8C[i] + 1, 16);
        unk_80[i] = func_02090fa4(data_020ffc08, s, x, 0x4b000, 1, 0, 0, 0xfc000);
        unk_74->func_0209073c(func_0208f868(unk_80[i].ptr));
        x += 0x50000;
    }
    unk_54 = func_020af8a8(Unk_ov003_0210f504_rec(), unk_4C);
    func_0210df58(unk_40[unk_4C], 0, unk_54);
    unk_70->func_02090190(15);
    unk_99 = 1;
}

void VehicleSelectScreen::leave(int arg) {
    if (arg != 0x4c) {
        unk_70 = 0;
        unk_74 = 0;
        unk_78 = 0;
        unk_7C = 0;
        for (int i = 0; i < 3; i++) {
            unk_80[i] = 0;
        }
        std::vector<Unk_020069b8> none;
        none.swap(unk_40);
        func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_04);
        func_ov003_021159f8(data_027e0bfc, &data_027e0bfc->unk_1C);
        data_020e54c4->vf73(1);
        CarViewerScreen::leave(arg);
    }
}

void VehicleSelectScreen::update(int arg) {
    CarViewerScreen::update(arg);
    Progression* s = progression;
    if (!unk_98) {
        if (!data_020ffc44->unk_1D) {
            unk_99 = 0;
        }
        s32 key = unk_70->func_020901f8();
        if (!unk_3D) {
            BOOL changed = FALSE;
            switch (key) {
            case -1:
                break;
            case 1008:
                if (!unk_99) {
                    s32 old = unk_54;
                    int n = 0;
                    do {
                        if (++n > 16) {
                            unk_54 = old;
                            break;
                        }
                        if (--unk_54 < 0) {
                            unk_54 = 15;
                        }
                    } while (isSkinLocked(s, unk_4C, unk_54));
                    changed = unk_54 != old;
                    func_020af874(Unk_ov003_0210f504_rec(), unk_4C, unk_54);
                }
                break;
            case 1009:
                if (!unk_99) {
                    s32 old = unk_54;
                    int n = 0;
                    do {
                        if (++n > 16) {
                            unk_54 = old;
                            break;
                        }
                        if (++unk_54 >= 16) {
                            unk_54 = 0;
                        }
                    } while (isSkinLocked(s, unk_4C, unk_54));
                    changed = unk_54 != old;
                    func_020af874(Unk_ov003_0210f504_rec(), unk_4C, unk_54);
                }
                break;
            case 1001:
                for (int i = 0; i < 3; i++) {
                    func_020af874(Unk_ov003_0210f504_rec(), i, unk_8C[i]);
                }
            case 1000:
                if (!data_020ffc44->unk_1D) {
                    unk_9C = 0x87;
                    unk_98 = 1;
                    func_0210de8c(FALSE);
                }
                break;
            case 1004:
                if (!unk_99) {
                    s32 old = unk_4C;
                    if (old == 0) {
                        unk_4C = unk_40.size() - 1;
                    } else {
                        unk_4C = old - 1;
                    }
                    changed = unk_4C != old;
                    func_020af874(Unk_ov003_0210f504_rec(), old, unk_54);
                    unk_54 = func_020af8a8(Unk_ov003_0210f504_rec(), unk_4C);
                }
                break;
            case 1005:
                if (!unk_99) {
                    s32 old = unk_4C;
                    if (old == unk_40.size() - 1) {
                        unk_4C = 0;
                    } else {
                        unk_4C = old + 1;
                    }
                    changed = unk_4C != old;
                    func_020af874(Unk_ov003_0210f504_rec(), old, unk_54);
                    unk_54 = func_020af8a8(Unk_ov003_0210f504_rec(), unk_4C);
                }
                break;
            }
            if (changed) {
                func_0210df58(unk_40[unk_4C], 0, unk_54);
            }
        }
        func_0210e5d0();
    }
}

void VehicleSelectScreen::vf7() {
    char count[7];
    char name[0x40];
    func_0208a344(name, 0x40, "CarName%s", unk_40[unk_4C].func_020444e4());
    unk_78->func_0208fd64(name);
    func_0208a344(count, 7, "%d/%d", unk_54 + 1, 16);
    unk_7C->func_0208fbfc(count);
    unk_80[unk_4C]->func_0208fbfc(count);
    unk_50 = unk_4C;
}

void VehicleSelectScreen::vf8() {
    stateMachine->setNextState(unk_9C);
}

void VehicleSelectScreen::func_0210e5d0() {
    Unk_020538ec* cam = data_020f35e0->func_0203dc64(0)->unk_28;
    VecFx32 eye;
    eye.x = 0x519a;
    eye.y = 0;
    eye.z = 0;
    MtxFx43 m;
    fx32 a = unk_5C;
    MTX_RotY43(&m, FX_SinIdx(Unk_ov003_0210f504_idx(a)), FX_CosIdx(Unk_ov003_0210f504_idx(a)));
    MTX_MultVec43(&eye, &m, &eye);
    // REVISIT: a copy of the vector onto itself is in the ROM here (an inline function returning it?).
    eye = eye;
    eye.y = unk_60 + 0x1333;
    cam->func_0205383c(unk_58);
    Unk_ov003_0210f504_lookAt(cam, &eye);
    unk_64 = 0;
    unk_5C += 41;
    if (unk_64 < 0x800) {
        unk_64 = 0x800;
    }
    if (unk_5C >= 0x6488) {
        unk_5C -= 0x6488;
    }
    if (unk_5C < 0) {
        unk_5C += 0x6488;
    }
    fx32 h = unk_60;
    unk_60 = h + FX_MulInline(unk_64 - h, 0xf33);
    Unk_020dd5c8* g = data_020e54c4;
    VecFx32 f;
    Unk_ov003_0210f504_setDir(&f, cam->unk_28._20, 0, cam->unk_28._22);
    VecFx32 d0;
    Unk_ov003_0210f504_setDir(&d0, f.x, -0x1665, f.z);
    Unk_ov003_0210f504_setLight(g, 0, &d0, 0xfd7, 0xfae, 0xfae, 0x1000);
    VecFx32 s;
    Unk_ov003_0210f504_setDir(&s, cam->unk_28._20, 0, cam->unk_28._22);
    VecFx32 d1;
    Unk_ov003_0210f504_setDir(&d1, s.z, -0x2ccc, s.x);
    Unk_ov003_0210f504_setLight(g, 1, &d1, 0x59a, 0x59a, 0x59a, 0x59a);
}
