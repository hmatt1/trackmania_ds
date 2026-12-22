// Overlay 3, 0x0210de84..0x0210e5d0 (.text), 0x02124984..0x021249f8 (.data): one translation unit, Thumb code but
// the copies of the inline onCarLoaded and onFadedOut (ARM).
//
// CarViewerScreen, a screen (derived from GameState) that shows a car's model on the top screen: the base of
// the vehicle select (VehicleSelectScreen, the next object). enter sets up the graphics and the lights and takes the
// first layer (application's unk_04), vf5 puts them back; requestCar asks for a car ("cars/<name>/<b>/lod<a>"),
// loaded at once the first time and else after a fade out (vf4 loads it when the fade is over, then fades in);
// loadCarModel loads it into a Visual3d on the layer. The object starts with the copies of onCarLoaded and onFadedOut, then the
// Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210de84_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro.h>
#include <stdio.h>
#include <string>

#include "ref_counted.h"
#include "name_table.h"
#include "visual3d.h"
#include "application.h"
#include "graphics_manager.h"
#include "audio_manager.h"
#include "brightness_fade.h"
#include "game_state.h"
#include "car_viewer.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
void audioManagerUpdate(AudioManager* p);
// REVISIT: the sound fades of src/sound/audio_manager.cpp (its AudioManagerImpl; fade is &p->musicFade there).
void audioManagerFadeOut(AudioManager* p, void* fade, fx32 seconds);
}

// REVISIT: as in src/menus/shop_block_list_screen.cpp, where this ARM inline function's copy (0x020cff7c) is; whose it was in the
// original is not known.
struct ShopBlockListScreen {
    static void setModelName(Visual3d* visual, NameId<GraphicsNames> key);
};

// ---- the unit ----

// As in src/menus/shop_block_list_screen.cpp (the locals of inline functions go after the caller's on the stack).
static inline void setClearColor(GraphicsManagerBase* g, fx32 r, fx32 gg, fx32 b, fx32 a) {  // Was Unk_ov003_0210e594_setClear.
    FxColor color(r, gg, b, a);
    g->setClearColor(&color);
}

static inline void setLightDirection(GraphicsManagerBase* self, int lightID, const VecFx32* dir) {  // Was Unk_ov003_0210e594_setLight.
    FxColor color;
    self->setLight(lightID, dir, &color);
}

CarViewerScreen::CarViewerScreen(u32 index_) : GameState(index_, 1) {
    skipModelRelease = 0;
}

CarViewerScreen::~CarViewerScreen() {}

void CarViewerScreen::enter(int prevState) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    savedDisplayMode = graphicsManager_->getDisplayMode();
    graphicsManager_->setMainOnBottom(1);
    graphicsManager_->setDisplayMode(1);
    graphicsManager_->setWaitForVBlank(1);
    setClearColor(graphicsManager_, 0x1000, 0x1000, 0x1000, 0x1000);
    FxColor ambient(0x148, 0x148, 0x148, 0x1000);
    FxColor diffuse(0x852, 0x852, 0x852, 0x1000);
    FxColor specular;
    graphicsManager_->setMaterialColors(0, 3, ambient, diffuse, specular);
    layer = application->getLayer(0);
    requestedLod = 0;
    requestedCar.assign("");
    unk_30 = 2;
    requestedSkin = 0;
    fadingOut = 0;
    loadPending = 0;
    firstLoad = 1;
    VecFx32 dir;
    dir.x = 0;
    dir.y = -0x17ff;
    dir.z = -0xfff;
    if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
        dir.x = 0;
        dir.y = 0;
        dir.z = FX32_ONE;
    } else {
        VEC_Normalize(&dir, &dir);
    }
    setLightDirection(graphicsManager_, 0, &dir);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0x7b);
    skipModelRelease = 1;
}

void CarViewerScreen::leave(int nextState) {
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
    model = 0;
    layer = 0;
    std::string none;
    modelPath.swap(none);
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    graphicsManager_->setCaptureBlend(15, 0);
    graphicsManager_->releaseKeptModels();
    graphicsManager_->releaseAllModels();
    graphicsManager_->setMainOnBottom(0);
    FxColor clear(0, 0, 0, 0);
    graphicsManager_->setClearColor(&clear);
    graphicsManager_->setDisplayMode(savedDisplayMode);
}

// EVIDENCE: loads the car "cars/<name>/<b>/lod<a>" into a Visual3d on the layer. Was func_0210dfc0.
void CarViewerScreen::loadCarModel(VehicleNameId& name, s32 lod, s32 skin) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    if (model != 0) {
        layer->removeVisual(model);
    }
    graphicsManager_->releaseKeptModels();
    if (!skipModelRelease) {
        graphicsManager_->releaseAllModels();
    }
    skipModelRelease = 0;
    char path[256];
    snprintf(path, 0x100, "cars/%s/%d/lod%d", name.c_str(), skin, lod);
    modelPath = path;
    if (graphicsManager_->modelExists(NameId<GraphicsNames>(path))) {
        model = new (visual3dPool) Visual3d();
        ShopBlockListScreen::setModelName(model, NameId<GraphicsNames>(path));
        model->drawOrder = 14;
        layer->addVisual(model);
        layer->sortVisuals();
        graphicsManager_->loadModel(NameId<GraphicsNames>(path), FALSE);
    } else {
        model = 0;
    }
}

// EVIDENCE: asks for a car: loaded at once the first time, else after a fade out (update loads it). Was
//   func_0210df58.
void CarViewerScreen::requestCar(const VehicleNameId& name, s32 requestedLod_, s32 requestedSkin_) {
    requestedCar = name;
    requestedLod = requestedLod_;
    requestedSkin = requestedSkin_;
    if (!firstLoad) {
        brightnessFadeStart(brightnessFade, 0x1000, 0, 1, 1, 0xf6, 0xf6);
        loadPending = 1;
    } else {
        loadCarModel(requestedCar, requestedLod, requestedSkin);
        onCarLoaded();
    }
    firstLoad = 0;
}

void CarViewerScreen::update(int frames) {
    audioManagerUpdate(audioManager);
    if (loadPending) {
        if (!brightnessFade->fading) {
            graphicsManager->releaseAllModels();
            loadCarModel(requestedCar, requestedLod, requestedSkin);
            onCarLoaded();
            loadPending = 0;
            brightnessFadeToNormal(brightnessFade, 1, 1, 0xf6);
        }
    } else if (fadingOut && !brightnessFade->fading) {
        onFadedOut();
    }
}

void CarViewerScreen::fadeOut(BOOL fade) {
    fadingOut = 1;
    loadPending = 0;
    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
    if (fade) {
        AudioManager* audioManager_ = audioManager;
        audioManagerFadeOut(audioManager_, audioManager_->musicFade, 0x1ec);
        audioManager_->stopMusicAfterFade = 1;
    }
}

#include <nitro/code32.h>
inline void CarViewerScreen::onCarLoaded() {}
inline void CarViewerScreen::onFadedOut() {}
#include <nitro/codereset.h>
