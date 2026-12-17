// Overlay 3, 0x0210de84..0x0210e5d0 (.text), 0x02124984..0x021249f8 (.data): one translation unit, Thumb code but
// the copies of the inline onCarLoaded and onFadedOut (ARM).
//
// CarViewerScreen, a screen (derived from GameState) that shows a car's model on the top screen: the base of
// the vehicle select (VehicleSelectScreen, the next object). vf3 sets up the graphics and the lights and takes the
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

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_02042750.h"
#include "unk_ov003_0210e594.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
void audioManagerUpdate(AudioManager* p);
// REVISIT: the sound fades of src/unk_0203d16c.cpp (its AudioManagerImpl; fade is &p->unk_20 there).
void audioManagerFadeOut(AudioManager* p, void* fade, fx32 seconds);
}

// REVISIT: as in src/unk_020cf7e8.cpp, where this ARM inline function's copy (0x020cff7c) is; whose it was in the
// original is not known.
struct ShopBlockListScreen {
    static void func_020cff7c(Visual3d* v, NameId<GraphicsNames> key);
};

// ---- the unit ----

// As in src/unk_020cf7e8.cpp (the locals of inline functions go after the caller's on the stack).
static inline void Unk_ov003_0210e594_setClear(GraphicsManagerBase* g, fx32 r, fx32 gg, fx32 b, fx32 a) {
    FxColor c(r, gg, b, a);
    g->setClearColor(&c);
}

static inline void Unk_ov003_0210e594_setLight(GraphicsManagerBase* g, int i, const VecFx32* dir) {
    FxColor color;
    g->setLight(i, dir, &color);
}

CarViewerScreen::CarViewerScreen(u32 index) : GameState(index, 1) {
    unk_3F = 0;
}

CarViewerScreen::~CarViewerScreen() {}

void CarViewerScreen::enter(int arg) {
    GraphicsManagerBase* g = graphicsManager;
    unk_10 = g->getDisplayMode();
    g->setMainOnBottom(1);
    g->setDisplayMode(1);
    g->setWaitForVBlank(1);
    Unk_ov003_0210e594_setClear(g, 0x1000, 0x1000, 0x1000, 0x1000);
    FxColor a(0x148, 0x148, 0x148, 0x1000);
    FxColor b(0x852, 0x852, 0x852, 0x1000);
    FxColor c;
    g->setMaterialColors(0, 3, a, b, c);
    unk_18 = application->getLayer(0);
    unk_2C = 0;
    unk_28.assign("");
    unk_30 = 2;
    unk_34 = 0;
    unk_3C = 0;
    unk_3D = 0;
    unk_3E = 1;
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
    Unk_ov003_0210e594_setLight(g, 0, &dir);
    brightnessFadeToNormal(brightnessFade, 0x3f, 0x3f, 0x7b);
    unk_3F = 1;
}

void CarViewerScreen::leave(int arg) {
    if (unk_18 != 0) {
        unk_18->removeVisual(unk_14);
        Layer* l = unk_18;
        l->viewportX1 = 0;
        l->viewportY1 = 0;
        l->viewportX2 = 255;
        l->viewportY2 = 191;
        fx32 aspect = FX_Div(0x100000, 0xc0000);
        unk_18->camera->aspect = aspect;
    }
    unk_14 = 0;
    unk_18 = 0;
    std::string none;
    unk_1C.swap(none);
    GraphicsManagerBase* g = graphicsManager;
    g->setCaptureBlend(15, 0);
    g->releaseKeptModels();
    g->releaseAllModels();
    g->setMainOnBottom(0);
    FxColor clear(0, 0, 0, 0);
    g->setClearColor(&clear);
    g->setDisplayMode(unk_10);
}

// EVIDENCE: loads the car "cars/<name>/<b>/lod<a>" into a Visual3d on the layer. Was func_0210dfc0.
void CarViewerScreen::loadCarModel(Unk_020069b8& name, s32 a, s32 b) {
    GraphicsManagerBase* g = graphicsManager;
    if (unk_14 != 0) {
        unk_18->removeVisual(unk_14);
    }
    g->releaseKeptModels();
    if (!unk_3F) {
        g->releaseAllModels();
    }
    unk_3F = 0;
    char path[256];
    snprintf(path, 0x100, "cars/%s/%d/lod%d", name.c_str(), b, a);
    unk_1C = path;
    if (g->modelExists(NameId<GraphicsNames>(path))) {
        unk_14 = new (visual3dPool) Visual3d();
        ShopBlockListScreen::func_020cff7c(unk_14, NameId<GraphicsNames>(path));
        unk_14->drawOrder = 14;
        unk_18->addVisual(unk_14);
        unk_18->sortVisuals();
        g->loadModel(NameId<GraphicsNames>(path), FALSE);
    } else {
        unk_14 = 0;
    }
}

// EVIDENCE: asks for a car: loaded at once the first time, else after a fade out (vf4 loads it). Was
//   func_0210df58.
void CarViewerScreen::requestCar(const Unk_020069b8& name, s32 a, s32 b) {
    unk_28 = name;
    unk_2C = a;
    unk_34 = b;
    if (!unk_3E) {
        brightnessFadeStart(brightnessFade, 0x1000, 0, 1, 1, 0xf6, 0xf6);
        unk_3D = 1;
    } else {
        loadCarModel(unk_28, unk_2C, unk_34);
        onCarLoaded();
    }
    unk_3E = 0;
}

void CarViewerScreen::update(int arg) {
    audioManagerUpdate(audioManager);
    if (unk_3D) {
        if (!brightnessFade->fading) {
            graphicsManager->releaseAllModels();
            loadCarModel(unk_28, unk_2C, unk_34);
            onCarLoaded();
            unk_3D = 0;
            brightnessFadeToNormal(brightnessFade, 1, 1, 0xf6);
        }
    } else if (unk_3C && !brightnessFade->fading) {
        onFadedOut();
    }
}

void CarViewerScreen::fadeOut(BOOL fade) {
    unk_3C = 1;
    unk_3D = 0;
    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
    if (fade) {
        AudioManager* p = audioManager;
        audioManagerFadeOut(p, p->unk_20, 0x1ec);
        p->unk_2C[0] = 1;
    }
}

#include <nitro/code32.h>
inline void CarViewerScreen::onCarLoaded() {}
inline void CarViewerScreen::onFadedOut() {}
#include <nitro/codereset.h>
