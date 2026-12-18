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

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "ref_counted.h"
#include "name_table.h"
#include "visual3d.h"
#include "application.h"
#include "save_tables.h"
#include "state_machine.h"
#include "graphics_manager.h"
#include "brightness_fade.h"
#include "race_setup.h"
#include "unk_ov003_0210e594.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it; as src/unk_020cf7e8.cpp has it).
struct BackgroundFaderScreen {
    u8 unk_00[0x18];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen screens[2];  // See src/unk_ov003_02115570.cpp. Was unk_04, unk_1C.
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern BackgroundFader* backgroundFader;

void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);
const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
void profileSetCarSkin(Profile* self, u32 environment, s32 skin);
s32 profileGetCarSkin(Profile* self, u32 environment);
u8 isSkinLocked(Progression* self, s32 car, s32 skin);
TextNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
MenuNode* makeLButton(UiSpriteTable* self, u32 kind);
MenuNode* makeRButton(UiSpriteTable* self, u32 kind);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);

// backgroundFader's functions (overlay 3, ARM)
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}

// ---- the unit ----

// EVIDENCE: VehicleSelectScreen: screen 0x8f, the profile menu's "ProfileVehicleButton":
//   "FrontEnd/screen/VehicleSelectTopBG", "FrontEnd/screen/VehicleSelectBackGround", the car's name ("CarName%s")
//   and colour ("%d/%d"), isSkinLocked. Was Unk_ov003_0210f504.
struct VehicleSelectScreen : CarViewerScreen {
    std::vector<Unk_020069b8> carNames;  // EVIDENCE: the environments' car names (raceSetupGetEnvironmentName; requestCar). Was unk_40.
    s32 car;  // EVIDENCE: the car chosen (keys 1004/1005 step it; profileGetCarSkin's car). Was unk_4C.
    s32 shownCar;  // EVIDENCE: the car whose name is shown (onCarLoaded). Was unk_50.
    s32 skin;  // EVIDENCE: its colour (0..15; profileSetCarSkin, isSkinLocked skips locked ones). Was unk_54.
    s32 fov;  // EVIDENCE: the camera's setFov (enter: 0x37000). Was unk_58.
    fx32 cameraAngle;  // EVIDENCE: the camera's angle around the car (updateCarView adds 41 a frame). Was unk_5C.
    fx32 cameraHeight;  // EVIDENCE: the camera's height, eased toward targetHeight. Was unk_60.
    fx32 targetHeight;  // EVIDENCE: see cameraHeight (at least 0x800). Was unk_64.
    s32 unk_68;  // NOTE: unk_68, unk_6C: cleared by enter, nothing reads them (session 20261217-143041 f13851: enter's 0s only)
    s32 unk_6C;
    Unk_Ptr<Menu> buttonMenu;  // EVIDENCE: the buttons' tree (A, B, L, R, the arrows, the texts). Was unk_70.
    Unk_Ptr<Menu> titleMenu;  // EVIDENCE: the title's and the colours' tree. Was unk_74.
    Unk_Ptr<TextNode> carNameText;  // EVIDENCE: the car's name ("CarName%s"). Was unk_78.
    Unk_Ptr<TextNode> skinText;  // EVIDENCE: its colour ("%d/%d" of 16). Was unk_7C.
    Unk_Ptr<TextNode> skinTexts[3];  // EVIDENCE: each car's colour. Was unk_80.
    s32 savedSkins[3];  // EVIDENCE: each car's colour when the screen opened (put back on B). Was unk_8C.
    u8 leaving;  // EVIDENCE: set with nextScreen; updateScreen stops reading keys. Was unk_98.
    u8 waitForFade;  // EVIDENCE: set by enter, cleared when no fade runs; the car and colour keys wait for it. Was unk_99.
    s32 nextScreen;  // EVIDENCE: onFadedOut's stateMachine->setNextState. Was unk_9C.

    VehicleSelectScreen();
    virtual ~VehicleSelectScreen();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void onCarLoaded();  // EVIDENCE: shows "CarName<car>" and the colour "%d/%d" of the car loaded. Was vf7.
    virtual void onFadedOut();  // EVIDENCE: stateMachine->setNextState(nextScreen), the next screen. Was vf8.

    void updateCarView();
};

// The places of the texts (carNameText, skinText) and of the arrows (left, right), built by the file's __sinit in this order.
// REVISIT: the compiler orders the file's data objects in .bss by something that changes with every data object
// defined in the file (not their names, uses or the order of the other declarations); the ROM's order (0x02126e40,
// e48, e50, e58) came with the two unused ints between them and the pointer after them, which stand in for whatever
// else the original file defined. Nothing refers to the ints; the link drops them.
// EVIDENCE: VehicleSelectScreen's carNameText. Was data_ov003_02126e50.
static Unk_Vec2 vehicleSelectCarNameTextPos(FX32_CONST(128), FX32_CONST(20));
static int Unk_ov003_0210e5d0_unused1;
// EVIDENCE: VehicleSelectScreen's skinText. Was data_ov003_02126e48.
static Unk_Vec2 vehicleSelectSkinTextPos(FX32_CONST(128), FX32_CONST(184));
static int Unk_ov003_0210e5d0_unused0;
// EVIDENCE: VehicleSelectScreen's left arrow button (0x3f0). Was data_ov003_02126e58.
static Unk_Vec2 vehicleSelectLeftArrowPos(FX32_CONST(10), FX32_CONST(90));
// EVIDENCE: VehicleSelectScreen's right arrow button (0x3f1). Was data_ov003_02126e40.
static Unk_Vec2 vehicleSelectRightArrowPos(FX32_CONST(240), FX32_CONST(90));
// EVIDENCE: "FE/Cell/FrontEnd": VehicleSelectScreen's sprite palette on both screens. Was data_ov003_021249f8.
const char* vehicleSelectCellName = "FE/Cell/FrontEnd";

// The record of the current profile (as src/unk_020b536c.cpp reads it).
// Read through a cast, as there; the entry holds Profile (src/unk_02042600.h: SaveTables::tables[profile * 3]).
static inline Profile* Unk_ov003_0210f504_rec() {
    SaveTables* saveTables_ = saveTables;
    return (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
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
static inline void Unk_ov003_0210f504_setDir(VecFx32* dir, fx32 x, fx32 y, fx32 z) {
    dir->x = x;
    dir->y = y;
    dir->z = z;
    if (dir->x == 0 && dir->y == 0 && dir->z == 0) {
        dir->x = 0;
        dir->y = 0;
        dir->z = FX32_ONE;
    } else {
        VEC_Normalize(dir, dir);
    }
}

static inline void Unk_ov003_0210f504_setLight(GraphicsManagerBase* g, int lightID, const VecFx32* dir, fx32 r, fx32 gg, fx32 b,
                                               fx32 a) {
    FxColor color(r, gg, b, a);
    g->setLight(lightID, dir, &color);
}

static inline void Unk_ov003_0210f504_lookAt(Camera* cam, const VecFx32* eye) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, 0x733, 0);
    mtxLookAt(&cam->matrix, eye, &at, &up);
}

VehicleSelectScreen::VehicleSelectScreen()
    : CarViewerScreen(0x8f), car(0), shownCar(0), skin(0), cameraAngle(0), cameraHeight(0), targetHeight(0), leaving(0),
      waitForFade(0), nextScreen(0x98) {}

VehicleSelectScreen::~VehicleSelectScreen() {}

void VehicleSelectScreen::enter(int prevState) {
    leaving = 0;
    nextScreen = 0x98;
    if (prevState == 0x87) {
        car = 0;
    }
    fov = 0x37000;
    cameraAngle = 0;
    cameraHeight = 0;
    targetHeight = 0;
    unk_68 = 0;
    unk_6C = 0;
    carNames.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0)));
    carNames.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1)));
    carNames.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 2)));
    removeBackgrounds(backgroundFader, &backgroundFader->screens[0]);
    removeBackgrounds(backgroundFader, &backgroundFader->screens[1]);
    CarViewerScreen::enter(prevState);
    graphicsManager->setSpritePalette(NameId<SpriteNames>(vehicleSelectCellName), 1);
    graphicsManager->setSpritePalette(NameId<SpriteNames>(vehicleSelectCellName), 0);
    showBackground(backgroundFader, &backgroundFader->screens[0],
                        NameId<MapNames>("FrontEnd/screen/VehicleSelectBackGround"), 2);
    showBackground(backgroundFader, &backgroundFader->screens[1],
                        NameId<MapNames>("FrontEnd/screen/VehicleSelectTopBG"), 6);
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    RefPtr<Layer> layer_ = application->getLayer(0);
    buttonMenu = new Menu(layer_, 0);
    titleMenu = new Menu(layer_, 1);
    Unk_Ptr<TextNode> title = makeFittedTextByName(uiSpriteTable, "VehicleEditorMenuTitle");
    title->setPos(0xf7000, 0x34000);
    titleMenu->addNode(toNodePtr(title.ptr));
    buttonMenu->addNode(makeAButton(uiSpriteTable_, 0x17));
    buttonMenu->addNode(makeBButton(uiSpriteTable_, 0x19));
    buttonMenu->addNode(makeLButton(uiSpriteTable_, 0x1a));
    buttonMenu->addNode(makeRButton(uiSpriteTable_, 0x1b));
    Unk_Ptr<MenuNode> left = makeButton(uiFactory, 0x15, 0x3f0, 0x20, vehicleSelectLeftArrowPos);
    left->unk_50 = 0;
    buttonMenu->addNode(left);
    Unk_Ptr<MenuNode> right = makeButton(uiFactory, 0x16, 0x3f1, 0x10, vehicleSelectRightArrowPos);
    right->unk_50 = 0;
    buttonMenu->addNode(right);
    carNameText = makeTextByName(uiFactory, "", vehicleSelectCarNameTextPos.x, vehicleSelectCarNameTextPos.y, 1, 1, 2, 0xa0000);
    buttonMenu->addNode(toNodePtr(carNameText.ptr));
    skinText = makeTextByName(uiFactory, "", vehicleSelectSkinTextPos.x, vehicleSelectSkinTextPos.y, 1, 1, 2, 0xfc000);
    buttonMenu->addNode(toNodePtr(skinText.ptr));
    fx32 x = 0x32000;
    for (int i = 0; i < 3; i++) {
        savedSkins[i] = profileGetCarSkin(Unk_ov003_0210f504_rec(), i);
        char skinStr[8];
        formatString(skinStr, 7, "%d/%d", savedSkins[i] + 1, 16);
        skinTexts[i] = makeText(uiFactory, skinStr, x, 0x4b000, 1, 0, 0, 0xfc000);
        titleMenu->addNode(toNodePtr(skinTexts[i].ptr));
        x += 0x50000;
    }
    skin = profileGetCarSkin(Unk_ov003_0210f504_rec(), car);
    requestCar(carNames[car], 0, skin);
    buttonMenu->slideIn(15);
    waitForFade = 1;
}

void VehicleSelectScreen::leave(int nextState) {
    if (nextState != 0x4c) {
        buttonMenu = 0;
        titleMenu = 0;
        carNameText = 0;
        skinText = 0;
        for (int i = 0; i < 3; i++) {
            skinTexts[i] = 0;
        }
        std::vector<Unk_020069b8> none;
        none.swap(carNames);
        removeBackgrounds(backgroundFader, &backgroundFader->screens[0]);
        removeBackgrounds(backgroundFader, &backgroundFader->screens[1]);
        graphicsManager->clearSpritePalette(1);
        CarViewerScreen::leave(nextState);
    }
}

void VehicleSelectScreen::update(int frames) {
    CarViewerScreen::update(frames);
    Progression* progression_ = progression;
    if (!leaving) {
        if (!brightnessFade->fading) {
            waitForFade = 0;
        }
        s32 key = buttonMenu->update();
        if (!loadPending) {
            BOOL changed = FALSE;
            switch (key) {
            case -1:
                break;
            case 1008:
                if (!waitForFade) {
                    s32 old = skin;
                    int n = 0;
                    do {
                        if (++n > 16) {
                            skin = old;
                            break;
                        }
                        if (--skin < 0) {
                            skin = 15;
                        }
                    } while (isSkinLocked(progression_, car, skin));
                    changed = skin != old;
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), car, skin);
                }
                break;
            case 1009:
                if (!waitForFade) {
                    s32 old = skin;
                    int n = 0;
                    do {
                        if (++n > 16) {
                            skin = old;
                            break;
                        }
                        if (++skin >= 16) {
                            skin = 0;
                        }
                    } while (isSkinLocked(progression_, car, skin));
                    changed = skin != old;
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), car, skin);
                }
                break;
            case 1001:
                for (int i = 0; i < 3; i++) {
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), i, savedSkins[i]);
                }
            case 1000:
                if (!brightnessFade->fading) {
                    nextScreen = 0x87;
                    leaving = 1;
                    fadeOut(FALSE);
                }
                break;
            case 1004:
                if (!waitForFade) {
                    s32 old = car;
                    if (old == 0) {
                        car = carNames.size() - 1;
                    } else {
                        car = old - 1;
                    }
                    changed = car != old;
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), old, skin);
                    skin = profileGetCarSkin(Unk_ov003_0210f504_rec(), car);
                }
                break;
            case 1005:
                if (!waitForFade) {
                    s32 old = car;
                    if (old == carNames.size() - 1) {
                        car = 0;
                    } else {
                        car = old + 1;
                    }
                    changed = car != old;
                    profileSetCarSkin(Unk_ov003_0210f504_rec(), old, skin);
                    skin = profileGetCarSkin(Unk_ov003_0210f504_rec(), car);
                }
                break;
            }
            if (changed) {
                requestCar(carNames[car], 0, skin);
            }
        }
        updateCarView();
    }
}

void VehicleSelectScreen::onCarLoaded() {
    char count[7];
    char name[0x40];
    formatString(name, 0x40, "CarName%s", carNames[car].c_str());
    carNameText->setTextByName(name);
    formatString(count, 7, "%d/%d", skin + 1, 16);
    skinText->setText(count);
    skinTexts[car]->setText(count);
    shownCar = car;
}

void VehicleSelectScreen::onFadedOut() {
    stateMachine->setNextState(nextScreen);
}

// EVIDENCE: once a frame (update): turns the camera around the car and sets the lights from it. Was func_0210e5d0.
void VehicleSelectScreen::updateCarView() {
    Camera* cam = application->getLayer(0)->camera;
    VecFx32 eye;
    eye.x = 0x519a;
    eye.y = 0;
    eye.z = 0;
    MtxFx43 rotation;
    fx32 cameraAngle_ = cameraAngle;
    MTX_RotY43(&rotation, FX_SinIdx(Unk_ov003_0210f504_idx(cameraAngle_)), FX_CosIdx(Unk_ov003_0210f504_idx(cameraAngle_)));
    MTX_MultVec43(&eye, &rotation, &eye);
    // REVISIT: a copy of the vector onto itself is in the ROM here (an inline function returning it?).
    eye = eye;
    eye.y = cameraHeight + 0x1333;
    cam->setFov(fov);
    Unk_ov003_0210f504_lookAt(cam, &eye);
    targetHeight = 0;
    cameraAngle += 41;
    if (targetHeight < 0x800) {
        targetHeight = 0x800;
    }
    if (cameraAngle >= 0x6488) {
        cameraAngle -= 0x6488;
    }
    if (cameraAngle < 0) {
        cameraAngle += 0x6488;
    }
    fx32 cameraHeight_ = cameraHeight;
    cameraHeight = cameraHeight_ + FX_MulInline(targetHeight - cameraHeight_, 0xf33);
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    VecFx32 f;
    Unk_ov003_0210f504_setDir(&f, cam->matrix._20, 0, cam->matrix._22);
    VecFx32 light0Dir;
    Unk_ov003_0210f504_setDir(&light0Dir, f.x, -0x1665, f.z);
    Unk_ov003_0210f504_setLight(graphicsManager_, 0, &light0Dir, 0xfd7, 0xfae, 0xfae, 0x1000);
    VecFx32 s;
    Unk_ov003_0210f504_setDir(&s, cam->matrix._20, 0, cam->matrix._22);
    VecFx32 light1Dir;
    Unk_ov003_0210f504_setDir(&light1Dir, s.z, -0x2ccc, s.x);
    Unk_ov003_0210f504_setLight(graphicsManager_, 1, &light1Dir, 0x59a, 0x59a, 0x59a, 0x59a);
}

