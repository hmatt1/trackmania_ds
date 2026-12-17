// Overlay 3, 0x0210e5d0..0x0210f570 (.text), 0x021249f8..0x02124ac0 (.data), 0x02121a6c..0x02121abc (.init),
// 0x02121c2c..0x02121c30 (.ctor), 0x02126e40..0x02126e60 (.bss): one translation unit, Thumb code.
//
// The vehicle select: VehicleSelectScreen (index 0x8f), derived from the car viewer CarViewerScreen
// (src/unk_ov003_0210e594.h). vf3 lists the three cars (raceSetup's names), sets the backgrounds and the cells, and
// makes the trees: the buttons, the left and right arrows, the car's name and its colour ("%d/%d" of 16) and, in the
// second tree, the colour of each car; then shows the car chosen. vf4 changes the car (keys 1004/1005) or its colour
// (1008/1009, skipping colours isSkinLocked refuses), keeps the colours (1001) and leaves (1000, 1001), and turns the
// camera around the car (updateCarView); onCarLoaded writes the name and the colour, onFadedOut goes to the next screen.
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

struct UiSpriteTable;

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it; as src/unk_020cf7e8.cpp has it).
struct BackgroundFaderScreen {
    u8 unk_00[0x18];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen unk_04;
    BackgroundFaderScreen unk_1C;
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern BackgroundFader* backgroundFader;

void mtxLookAt(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);
const char* raceSetupGetEnvironmentName(RaceSetup* p, s32 n);
void profileSetCarSkin(Profile* p, u32 i, s32 v);
s32 profileGetCarSkin(Profile* p, u32 i);
u8 isSkinLocked(Progression* p, s32 a, s32 b);
TextNode* makeFittedTextByName(UiSpriteTable* p, const char* name);
MenuNode* makeAButton(UiSpriteTable* p, u32 kind);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
MenuNode* makeLButton(UiSpriteTable* p, u32 kind);
MenuNode* makeRButton(UiSpriteTable* p, u32 kind);
MenuNode* makeButton(UiFactory* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* p);

// backgroundFader's functions (overlay 3, ARM)
void removeBackgrounds(BackgroundFader* o, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* o, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int n);
}

// ---- the unit ----

// EVIDENCE: VehicleSelectScreen: screen 0x8f, the profile menu's "ProfileVehicleButton":
//   "FrontEnd/screen/VehicleSelectTopBG", "FrontEnd/screen/VehicleSelectBackGround", the car's name ("CarName%s")
//   and colour ("%d/%d"), isSkinLocked. Was Unk_ov003_0210f504.
struct VehicleSelectScreen : CarViewerScreen {
    std::vector<Unk_020069b8> unk_40;   // the cars' names
    s32 unk_4C;                         // the car chosen
    s32 unk_50;                         // the car whose name is shown (onCarLoaded)
    s32 unk_54;                         // its colour (0..15)
    s32 unk_58;                         // the camera's setFov
    fx32 unk_5C;                        // the camera's angle around the car
    fx32 unk_60;                        // its height, going to unk_64
    fx32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    Unk_Ptr<Menu> unk_70;       // the buttons' tree
    Unk_Ptr<Menu> unk_74;       // the title's and the colours' tree
    Unk_Ptr<TextNode> unk_78;       // the car's name
    Unk_Ptr<TextNode> unk_7C;       // its colour
    Unk_Ptr<TextNode> unk_80[3];    // each car's colour
    s32 unk_8C[3];                      // each car's colour when the screen opened
    u8 unk_98;                          // leaving
    u8 unk_99;                          // set by vf3, cleared when no fade runs; the car and colour keys wait
    s32 unk_9C;                         // the next screen

    VehicleSelectScreen();
    virtual ~VehicleSelectScreen();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void onCarLoaded();  // EVIDENCE: shows "CarName<car>" and the colour "%d/%d" of the car loaded. Was vf7.
    virtual void onFadedOut();  // EVIDENCE: stateMachine->setNextState(unk_9C), the next screen. Was vf8.

    void updateCarView();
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
static inline Profile* Unk_ov003_0210f504_rec() {
    SaveTables* t = saveTables;
    return (Profile*)t->tables[t->profile * 3].table;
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

static inline void Unk_ov003_0210f504_setLight(GraphicsManagerBase* g, int i, const VecFx32* dir, fx32 r, fx32 gg, fx32 b,
                                               fx32 a) {
    FxColor c(r, gg, b, a);
    g->setLight(i, dir, &c);
}

static inline void Unk_ov003_0210f504_lookAt(Camera* cam, const VecFx32* eye) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, 0x733, 0);
    mtxLookAt(&cam->matrix, eye, &at, &up);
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
    removeBackgrounds(backgroundFader, &backgroundFader->unk_04);
    removeBackgrounds(backgroundFader, &backgroundFader->unk_1C);
    CarViewerScreen::enter(arg);
    graphicsManager->setSpritePalette(NameId<SpriteNames>(data_ov003_021249f8), 1);
    graphicsManager->setSpritePalette(NameId<SpriteNames>(data_ov003_021249f8), 0);
    showBackground(backgroundFader, &backgroundFader->unk_04,
                        NameId<MapNames>("FrontEnd/screen/VehicleSelectBackGround"), 2);
    showBackground(backgroundFader, &backgroundFader->unk_1C,
                        NameId<MapNames>("FrontEnd/screen/VehicleSelectTopBG"), 6);
    UiSpriteTable* p = uiSpriteTable;
    RefPtr<Layer> layer = application->getLayer(0);
    unk_70 = new Menu(layer, 0);
    unk_74 = new Menu(layer, 1);
    Unk_Ptr<TextNode> title = makeFittedTextByName(uiSpriteTable, "VehicleEditorMenuTitle");
    title->setPos(0xf7000, 0x34000);
    unk_74->addNode(toNodePtr(title.ptr));
    unk_70->addNode(makeAButton(p, 0x17));
    unk_70->addNode(makeBButton(p, 0x19));
    unk_70->addNode(makeLButton(p, 0x1a));
    unk_70->addNode(makeRButton(p, 0x1b));
    Unk_Ptr<MenuNode> left = makeButton(uiFactory, 0x15, 0x3f0, 0x20, data_ov003_02126e58);
    left->unk_50 = 0;
    unk_70->addNode(left);
    Unk_Ptr<MenuNode> right = makeButton(uiFactory, 0x16, 0x3f1, 0x10, data_ov003_02126e40);
    right->unk_50 = 0;
    unk_70->addNode(right);
    unk_78 = makeTextByName(uiFactory, "", data_ov003_02126e50.x, data_ov003_02126e50.y, 1, 1, 2, 0xa0000);
    unk_70->addNode(toNodePtr(unk_78.ptr));
    unk_7C = makeTextByName(uiFactory, "", data_ov003_02126e48.x, data_ov003_02126e48.y, 1, 1, 2, 0xfc000);
    unk_70->addNode(toNodePtr(unk_7C.ptr));
    fx32 x = 0x32000;
    for (int i = 0; i < 3; i++) {
        unk_8C[i] = profileGetCarSkin(Unk_ov003_0210f504_rec(), i);
        char s[8];
        formatString(s, 7, "%d/%d", unk_8C[i] + 1, 16);
        unk_80[i] = makeText(uiFactory, s, x, 0x4b000, 1, 0, 0, 0xfc000);
        unk_74->addNode(toNodePtr(unk_80[i].ptr));
        x += 0x50000;
    }
    unk_54 = profileGetCarSkin(Unk_ov003_0210f504_rec(), unk_4C);
    requestCar(unk_40[unk_4C], 0, unk_54);
    unk_70->slideIn(15);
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
        removeBackgrounds(backgroundFader, &backgroundFader->unk_04);
        removeBackgrounds(backgroundFader, &backgroundFader->unk_1C);
        graphicsManager->clearSpritePalette(1);
        CarViewerScreen::leave(arg);
    }
}

void VehicleSelectScreen::update(int arg) {
    CarViewerScreen::update(arg);
    Progression* s = progression;
    if (!unk_98) {
        if (!brightnessFade->fading) {
            unk_99 = 0;
        }
        s32 key = unk_70->update();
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
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), unk_4C, unk_54);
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
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), unk_4C, unk_54);
                }
                break;
            case 1001:
                for (int i = 0; i < 3; i++) {
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), i, unk_8C[i]);
                }
            case 1000:
                if (!brightnessFade->fading) {
                    unk_9C = 0x87;
                    unk_98 = 1;
                    fadeOut(FALSE);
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
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), old, unk_54);
                    unk_54 = profileGetCarSkin(Unk_ov003_0210f504_rec(), unk_4C);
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
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), old, unk_54);
                    unk_54 = profileGetCarSkin(Unk_ov003_0210f504_rec(), unk_4C);
                }
                break;
            }
            if (changed) {
                requestCar(unk_40[unk_4C], 0, unk_54);
            }
        }
        updateCarView();
    }
}

void VehicleSelectScreen::onCarLoaded() {
    char count[7];
    char name[0x40];
    formatString(name, 0x40, "CarName%s", unk_40[unk_4C].c_str());
    unk_78->setTextByName(name);
    formatString(count, 7, "%d/%d", unk_54 + 1, 16);
    unk_7C->setText(count);
    unk_80[unk_4C]->setText(count);
    unk_50 = unk_4C;
}

void VehicleSelectScreen::onFadedOut() {
    stateMachine->setNextState(unk_9C);
}

// EVIDENCE: once a frame (vf4): turns the camera around the car and sets the lights from it. Was func_0210e5d0.
void VehicleSelectScreen::updateCarView() {
    Camera* cam = application->getLayer(0)->camera;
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
    cam->setFov(unk_58);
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
    GraphicsManagerBase* g = graphicsManager;
    VecFx32 f;
    Unk_ov003_0210f504_setDir(&f, cam->matrix._20, 0, cam->matrix._22);
    VecFx32 d0;
    Unk_ov003_0210f504_setDir(&d0, f.x, -0x1665, f.z);
    Unk_ov003_0210f504_setLight(g, 0, &d0, 0xfd7, 0xfae, 0xfae, 0x1000);
    VecFx32 s;
    Unk_ov003_0210f504_setDir(&s, cam->matrix._20, 0, cam->matrix._22);
    VecFx32 d1;
    Unk_ov003_0210f504_setDir(&d1, s.z, -0x2ccc, s.x);
    Unk_ov003_0210f504_setLight(g, 1, &d1, 0x59a, 0x59a, 0x59a, 0x59a);
}
