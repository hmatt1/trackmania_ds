// Overlay 3, 0x0211d3f4..0x0211e1fc (.text), 0x021218e8..0x02121900 (.rodata), 0x021268a4..0x021269f8 (.data): one
// translation unit, Thumb code but the copies of the inline destructor (ARM).
//
// ShopSkinListScreen (src/unk_ov003_0211e1b0.h), the shop's skin lists' class, on the shop lists' base
// ShopListScreen: the twin of the main module's ShopBlockListScreen (src/unk_020cf7e8.cpp) with a car's skin in place of
// a block. vf3 sets the backgrounds, the lights and the camera and lists the three cars (raceSetup's names); vf22
// asks for the skin of item i (i + 6) of the car (car), loaded at once the first time and else after a fade out
// (updateSkinView loads it when the fade is over); loadSkinModel loads it ("cars/<name>/<skin>/lod<lod>shop") into an
// Visual3d on the layer, with the textures of lod 1 and of the wheels; updateSkinView turns the camera around it every
// frame (vf4) and lights it, as the vehicle select's updateCarView (src/unk_ov003_0210e5d0.cpp).
// The object starts with the copies of the inline destructor (D1, D0; the inline vf10/vf11 between them are dropped
// by the link for the derived lists' copies), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211d3f4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro.h>
#include <stdio.h>
#include <string>
#include <vector>

#include "menus/ui_nodes.h"
#include "ref_counted.h"
#include "name_table.h"
#include "visual3d.h"
#include "application.h"
#include "save_tables.h"
#include "state_machine.h"
#include "graphics_manager.h"
#include "race_state_machine.h"
#include "audio_manager.h"
#include "brightness_fade.h"
#include "race_setup.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include "shop_skin_viewer.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it; as src/unk_020cf7e8.cpp has it).
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 fadeLeft;  // See src/unk_ov003_02115570.cpp. Was unk_08.
    u8 unk_0C[0x18 - 0x0C];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen screens[2];  // See src/unk_ov003_02115570.cpp. Was unk_04, unk_1C.
    u8 unk_34[0x38 - 0x34];
};

extern "C" {
extern BackgroundFader* backgroundFader;

const char* raceSetupGetEnvironmentName(RaceSetup* self, s32 environment);
void audioManagerUpdate(AudioManager* p);
void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);

// backgroundFader's functions (overlay 3, ARM)
void updateBackgroundFades(BackgroundFader* self);
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}

// REVISIT: as in src/unk_020cf7e8.cpp, where this ARM inline function's copy (0x020cff7c) is; whose it was in the
// original is not known.
struct ShopBlockListScreen {
    static void setModelName(Visual3d* visual, NameId<GraphicsNames> key);
};

// ---- the unit ----

extern "C" {
// EVIDENCE: "FrontEnd/Screen/BlankTopBG_1Bit", ShopSkinListScreen's top background (showBackground, screens[0]). Was
//   data_ov003_021268a8.
const char* shopSkinTopBackground = "FrontEnd/Screen/BlankTopBG_1Bit";
// EVIDENCE: "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit", ShopSkinListScreen's bottom background (screens[1]). Was
//   data_ov003_021268a4.
const char* shopSkinBottomBackground = "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit";
}

// The camera for each car: the height it looks at and its distance.
// EVIDENCE: skinViewCameras: per car, the height ShopSkinListScreen's camera looks at and its distance. Was Unk_ov003_0211e1b0_Cam.
struct SkinViewCamera {
    fx32 y;
    fx32 dist;
};

// EVIDENCE: per car, the height ShopSkinListScreen's camera looks at and its distance. Was data_ov003_021218e8.
static const SkinViewCamera skinViewCameras[3] = {
    {0x1733, 0x5000},
    {0x2800, 0x6ccd},
    {0x2000, 0x6000},
};

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_020cf7e8.cpp.
static inline int Unk_ov003_0211e1b0_idx(fx32 rad) {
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
static inline void Unk_ov003_0211e1b0_setClear(GraphicsManagerBase* g, fx32 r, fx32 gg, fx32 b, fx32 a) {
    FxColor color(r, gg, b, a);
    g->setClearColor(&color);
}

static inline void Unk_ov003_0211e1b0_setDir(VecFx32* dir, fx32 x, fx32 y, fx32 z) {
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

static inline void Unk_ov003_0211e1b0_setLight(GraphicsManagerBase* self, int lightID, const VecFx32* dir) {
    FxColor color;
    self->setLight(lightID, dir, &color);
}

static inline void Unk_ov003_0211e1b0_setLightC(GraphicsManagerBase* g, int lightID, const VecFx32* dir, fx32 r, fx32 gg, fx32 b,
                                                fx32 a) {
    FxColor color(r, gg, b, a);
    g->setLight(lightID, dir, &color);
}

static inline void Unk_ov003_0211e1b0_lookAt(Camera* cam, const VecFx32* eye, const ShopSkinListScreen* self) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, skinViewCameras[self->car].y, 0);
    mtxLookAt(&cam->matrix, eye, &at, &up);
}

ShopSkinListScreen::ShopSkinListScreen(u32 index_) : ShopListScreen(index_) {}

void ShopSkinListScreen::update(int frames) {
    audioManagerUpdate(audioManager);
    updateBackgroundFades(backgroundFader);
    switch (leaving) {
    case 0:
        updateScreen(frames);
        break;
    case 1:
        getTitleMenu().ptr->update();
        getItemMenu().ptr->update();
        if (brightnessFade->fading != 0) {
            break;
        }
        if (getTitleMenu().ptr->root.ptr->isAnyMoving()) {
            break;
        }
        if (getItemMenu().ptr->root.ptr->isAnyMoving()) {
            break;
        }
        if (backgroundFader->screens[0].fadeLeft > 0 || backgroundFader->screens[1].fadeLeft > 0) {
            break;
        }
        switch (nextHow) {
        case 0:
            stateMachine->setNextState(nextScreen);
            break;
        case 1:
            switchMode(1, nextScreen, 1);
            break;
        case 2:
            switchMode(0, nextScreen, 1);
            break;
        }
        break;
    }
    if (cyclesTopBackground != 0) {
        cycleTopBackground();
    }
    updateSkinView();
}

void ShopSkinListScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    ShopListScreen::makeMenus(titleMenu_, itemMenu_);
    layout.backFade = 2;
}

void ShopSkinListScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
    removeBackgrounds(backgroundFader, &backgroundFader->screens[1]);
    showBackground(backgroundFader, &backgroundFader->screens[1], NameId<MapNames>(shopSkinBottomBackground), 6);
    switch (prevState) {
    case 121:
    case 122:
        return;
    }
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    savedDisplayMode = graphicsManager_->getDisplayMode();
    graphicsManager_->setDisplayMode(1);
    graphicsManager_->setWaitForVBlank(1);
    Unk_ov003_0211e1b0_setClear(graphicsManager_, 0x1000, 0x1000, 0x1000, 0);
    removeBackgrounds(backgroundFader, &backgroundFader->screens[0]);
    showBackground(backgroundFader, &backgroundFader->screens[0], NameId<MapNames>(shopSkinTopBackground), 3);
    FxColor ambient(0x148, 0x148, 0x148, 0x1000);
    FxColor diffuse(0x852, 0x852, 0x852, 0x1000);
    FxColor specular;
    graphicsManager_->setMaterialColors(0, 3, ambient, diffuse, specular);
    VecFx32 dir;
    Unk_ov003_0211e1b0_setDir(&dir, 0, -0x17ff, -0xfff);
    Unk_ov003_0211e1b0_setLight(graphicsManager_, 0, &dir);
    layer = application->getLayer(0);
    requestedCar.assign("");
    requestedLod = 0;
    loadedCar = 2;
    loadPending = 0;
    firstLoad = 1;
    fov = 0x37000;
    cameraAngle = 0;
    cameraHeight = 0;
    targetHeight = 0;
    carNames.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 0)));
    carNames.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 1)));
    carNames.push_back(Unk_020069b8(raceSetupGetEnvironmentName(raceSetup, 2)));
    onSelectionChanged(selected);
}

void ShopSkinListScreen::leave(int nextState) {
    switch (nextState) {
    case 121:
    case 122:
        break;
    default: {
        std::string none;
        modelPath.swap(none);
        std::vector<Unk_020069b8> names;
        carNames.swap(names);
        if (layer != 0) {
            layer->removeVisual(model);
            Layer* layer_ = layer;
            layer_->viewportX1 = 0;
            layer_->viewportY1 = 0;
            layer_->viewportX2 = 255;
            layer_->viewportY2 = 191;
            fx32 aspect = FX_Div(0x100000, 0xc0000);
            layer->camera->aspect = aspect;
        }
        layer = 0;
        model = 0;
        GraphicsManagerBase* graphicsManager_ = graphicsManager;
        graphicsManager_->setCaptureBlend(15, 0);
        graphicsManager_->releaseKeptModels();
        graphicsManager_->releaseAllModels();
        FxColor clear(0, 0, 0, 0);
        graphicsManager_->setClearColor(&clear);
        graphicsManager_->setDisplayMode(savedDisplayMode);
        break;
    }
    }
    ShopListScreen::leave(nextState);
}

// EVIDENCE: loads "cars/<name>/<skin>/lod<lod>shop" into a Visual3d on the layer (keeping lod 1's and the wheel's
//   textures). Was func_0211d940.
void ShopSkinListScreen::loadSkinModel(Unk_020069b8& name, s32 lod, s32 skin_) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    if (model != 0) {
        layer->removeVisual(model);
    }
    graphicsManager_->releaseKeptModels();
    graphicsManager_->releaseAllModels();
    char path[128];
    char lod1[128];
    char wheel[128];
    snprintf(path, 0x80, "cars/%s/%d/lod%dshop", name.c_str(), skin_, lod);
    snprintf(lod1, 0x80, "cars/%s/%d/lod%d", name.c_str(), skin_, 1);
    snprintf(wheel, 0x80, "cars/%s/lwheel", name.c_str());
    modelPath = path;
    if (graphicsManager_->modelExists(NameId<GraphicsNames>(path))) {
        model = new (visual3dPool) Visual3d();
        ShopBlockListScreen::setModelName(model, NameId<GraphicsNames>(path));
        model->drawOrder = 14;
        layer->addVisual(model);
        layer->sortVisuals();
        graphicsManager_->keepModel(NameId<GraphicsNames>(lod1), 1);
        graphicsManager_->keepModel(NameId<GraphicsNames>(wheel), 1);
        graphicsManager_->loadModel(NameId<GraphicsNames>(path), FALSE);
    } else {
        model = 0;
    }
}

// EVIDENCE: once a frame (update): loads the skin asked for when the fade is over, turns the camera around the car and
//   sets the two lights from it. Was func_0211d634.
void ShopSkinListScreen::updateSkinView() {
    if (loadPending && !brightnessFade->fading) {
        loadPending = 0;
        loadSkinModel(requestedCar, requestedLod, skin);
        loadedCar = car;
        updateSkinView();
        brightnessFadeToNormal(brightnessFade, 1, 1, 0xf6);
    }
    Camera* cam = application->getLayer(0)->camera;
    VecFx32 eye;
    eye.x = skinViewCameras[car].dist;
    eye.y = 0;
    eye.z = 0;
    MtxFx43 rotation;
    fx32 cameraAngle_ = cameraAngle;
    MTX_RotY43(&rotation, FX_SinIdx(Unk_ov003_0211e1b0_idx(cameraAngle_)), FX_CosIdx(Unk_ov003_0211e1b0_idx(cameraAngle_)));
    MTX_MultVec43(&eye, &rotation, &eye);
    // REVISIT: a copy of the vector onto itself is in the ROM here, as in the vehicle select.
    eye = eye;
    eye.y = cameraHeight + 0x1333;
    cam->setFov(fov);
    Unk_ov003_0211e1b0_lookAt(cam, &eye, this);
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
    Unk_ov003_0211e1b0_setDir(&f, cam->matrix._20, 0, cam->matrix._22);
    VecFx32 light0Dir;
    Unk_ov003_0211e1b0_setDir(&light0Dir, f.x, -0x1665, f.z);
    Unk_ov003_0211e1b0_setLightC(graphicsManager_, 0, &light0Dir, 0xfd7, 0xfae, 0xfae, 0x1000);
    VecFx32 s;
    Unk_ov003_0211e1b0_setDir(&s, cam->matrix._20, 0, cam->matrix._22);
    VecFx32 light1Dir;
    Unk_ov003_0211e1b0_setDir(&light1Dir, s.z, -0x2ccc, s.x);
    Unk_ov003_0211e1b0_setLightC(graphicsManager_, 1, &light1Dir, 0x59a, 0x59a, 0x59a, 0x59a);
}

// Asks for the skin of item i of the car (car) (as the car viewer's requestCar).
static inline void Unk_ov003_0211e1b0_ask(ShopSkinListScreen* self, const Unk_020069b8& name, s32 lod, s32 skin) {
    self->requestedCar = name;
    self->requestedLod = lod;
    self->skin = skin;
    if (!self->firstLoad) {
        brightnessFadeStart(brightnessFade, 0x1000, 0, 1, 1, 0xf6, 0xf6);
        self->loadPending = 1;
    } else {
        self->loadSkinModel(self->requestedCar, self->requestedLod, self->skin);
    }
    self->firstLoad = 0;
}

void ShopSkinListScreen::onSelectionChanged(int itemIndex) {
    skin = itemIndex + 6;
    Unk_ov003_0211e1b0_ask(this, carNames[car], requestedLod, skin);
}

