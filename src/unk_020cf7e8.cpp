// 0x020cf7e8..0x020d0ac0 (.text), 0x020e4ef4..0x020e50b0 (.data): one translation unit, ARM code then Thumb code.
//
// ShopBlockListScreen, the screen with "ShopMenuTitle" (vf27, an inline function of its base): derived from overlay 3's
// ShopListScreen (src/unk_ov003_0211fbb0.h); overlay 3's 0x021189b4, 0x021187ec and 0x02118624 derive from it
// (src/unk_02042a10.cpp). It shows a model of the item at index blockId of record environment (vf22): its file is
// "Tracks/<getEnvironmentShortNameOf(environment)>/<blockModelNames[blockId]>", where blockModelNames maps numbers to names read from the script
// "screens/<...>/TrackPieceLayout" (the "TopFolder" table and the tables it names, readLayoutFolder). updateBlockModel
// turns the model (model, in layer) every frame. vf3 sets the backgrounds, the lights and the camera.
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0, then its bases' vf27, vf21, vf23),
// then its Thumb functions in the reverse of their order here (with the copies of the inline ARM functions after
// their first user), then the map's code.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <map>

#define UNK_OV003_0211FBB0_GETTERS
#include "unk_0208a960.h"
#include "unk_020065f0.h"
#include "unk_020559dc.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_02053a78.h"
#include "unk_02060a0c.h"
#include "unk_020935ac.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it): two parts the overlay's functions take (the
// top and the bottom screen's backgrounds?), whose fadeLeft the screen waits for.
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

// What getBlockShopEntry returns (four numbers in thousandths of a unit).
// EVIDENCE: a view of BlockShopEntry (src/unk_02042600.h; what getBlockShopEntry returns, its four numbers at 0x0c). Was Unk_020bce94_Rec.
struct BlockShopEntryView {
    u8 unk_00[0x0C];
    s32 modelScale;  // See src/unk_02042600.h. Was unk_0C.
    s32 offsetZ;  // See src/unk_02042600.h. Was unk_10.
    s32 offsetY;  // See src/unk_02042600.h. Was unk_14.
    s32 offsetX;  // See src/unk_02042600.h. Was unk_18.
};

extern "C" {
extern BackgroundFader* backgroundFader;

const char* getEnvironmentShortNameOf(s32 environment);
BlockShopEntryView* getBlockShopEntry(Progression* self, s32 environment, s32 blockIndex);
void audioManagerUpdate(AudioManager* p);
void mtxLookAt(MtxFx43* dst, const VecFx32* pos, const VecFx32* target, const VecFx32* up);

// backgroundFader's functions (overlay 3, ARM)
void updateBackgroundFades(BackgroundFader* self);
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}


// ---- the unit ----

#include "unk_020d0734.h"

#include <nitro/codereset.h>

extern "C" {
// EVIDENCE: "FrontEnd/Screen/BlankTopBG_1Bit", ShopBlockListScreen's top background (showBackground, screens[0]). Was
//   data_020e4ef4.
const char* shopBlockTopBackground = "FrontEnd/Screen/BlankTopBG_1Bit";
// EVIDENCE: "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit", ShopBlockListScreen's bottom background (screens[1]). Was
//   data_020e4ef8.
const char* shopBlockBottomBackground = "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit";
}

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_0205383c.cpp (a bool, so
// that the sine's and the cosine's copies each test the sign).
static inline int Unk_radToIdx(fx32 rad) {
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

// REVISIT: stand-ins for what vf3 does through inline functions (their locals come after vf3's own on the stack):
// the clear colour, a light (its direction normalized, (0, 0, 1) when zero, as src/unk_020567e0.cpp's vector does)
// and the camera's matrix.
static inline void Unk_setClear(GraphicsManagerBase* g, fx32 r, fx32 gg, fx32 b, fx32 a) {
    FxColor color(r, gg, b, a);
    g->setClearColor(&color);
}

static inline void Unk_setDir(VecFx32* dir, fx32 x, fx32 y, fx32 z) {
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

static inline void Unk_setLight(GraphicsManagerBase* self, int lightID, const VecFx32* dir) {
    FxColor color;
    self->setLight(lightID, dir, &color);
}

static inline void Unk_lookAt(Camera* cam, const VecFx32* eye) {
    VecFx32 at;
    VecFx32 up;
    VEC_Set(&up, 0, 0x1000, 0);
    VEC_Set(&at, 0, 0x1333, 0);
    mtxLookAt(&cam->matrix, eye, &at, &up);
}

// REVISIT: a stand-in. vf3 has this function's code in it (its locals after vf3's own on the stack); defined after
// loadBlockModel, it puts its strings before loadBlockModel's in the pool, as in the ROM (the compiler takes the
// literals in the reverse of the functions' order). Not inline: an inline function's literals are not in the pool.
// The copy the compiler also makes of it is not called, and the link drops it.
static void Unk_020cf7e8_layout(ShopBlockListScreen* self, const char* name);

ShopBlockListScreen::ShopBlockListScreen(u32 index_) : ShopListScreen(index_) {}

void ShopBlockListScreen::update(int frames) {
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
    updateBlockModel();
}

void ShopBlockListScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    ShopListScreen::makeMenus(titleMenu_, itemMenu_);
    layout.backFade = 2;
}

void ShopBlockListScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
    removeBackgrounds(backgroundFader, &backgroundFader->screens[1]);
    showBackground(backgroundFader, &backgroundFader->screens[1], NameId<MapNames>(shopBlockBottomBackground), 6);
    switch (prevState) {
    case 121:
    case 122:
        return;
    }
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    savedDisplayMode = graphicsManager_->getDisplayMode();
    graphicsManager_->setDisplayMode(1);
    graphicsManager_->setWaitForVBlank(1);
    Unk_setClear(graphicsManager_, 0x1000, 0x1000, 0x1000, 0);
    removeBackgrounds(backgroundFader, &backgroundFader->screens[0]);
    showBackground(backgroundFader, &backgroundFader->screens[0], NameId<MapNames>(shopBlockTopBackground), 3);
    FxColor ambient(0x47b, 0x47b, 0x47b, 0x1000);
    FxColor diffuse(0x852, 0x852, 0x852, 0x1000);
    FxColor specular;
    graphicsManager_->setMaterialColors(1, 12, ambient, diffuse, specular);
    VecFx32 dir;
    Unk_setDir(&dir, 0, -0x17ff, -0xfff);
    Unk_setLight(graphicsManager_, 2, &dir);
    layer = application->getLayer(0);
    model = 0;
    loadPending = 0;
    firstLoad = 1;
    modelScale = 0x1000;
    offsetZ = 0;
    offsetX = 0;
    offsetY = 0;
    fov = 0x37000;
    angle = 0;
    unk_130 = 0;
    unk_134 = 0;
    VecFx32 eye;
    eye.x = 0x519a;
    eye.y = 0x2b33;
    eye.z = 0;
    Camera* cam = application->getLayer(0)->camera;
    cam->setFov(fov);
    Unk_lookAt(cam, &eye);
    const char* name = getEnvironmentShortNameOf(environment);
    Unk_020cf7e8_layout(this, name);
    char batch[128];
    snprintf(batch, 128, "Tracks/%s/textureBatch", name);
    graphicsManager_->loadModel(NameId<GraphicsNames>(batch), FALSE);
    graphicsManager_->keepModel(NameId<GraphicsNames>(batch), 1);
    onSelectionChanged(selected);
}

void ShopBlockListScreen::leave(int nextState) {
    switch (nextState) {
    case 121:
    case 122:
        break;
    default: {
        blockModelNames.clear();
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

// EVIDENCE: replaces the shown model by "Tracks/<env>/<blockModelNames[id]>" (scaled and placed by the shop entry's
//   numbers) on the layer; onSelectionChanged and updateBlockModel call it for the block chosen. Was func_020cfce8.
void ShopBlockListScreen::loadBlockModel(int id) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    if (model != 0) {
        layer->removeVisual(model);
    }
    graphicsManager_->releaseAllModels();
    const char* name = getEnvironmentShortNameOf(environment);
    BlockShopEntryView* blockShopEntry = getBlockShopEntry(progression, environment, selected);
    modelScale = (int)((double)(blockShopEntry->modelScale << 12) + 0.5) / 1000;
    offsetZ = (int)((double)(blockShopEntry->offsetZ << 12) + 0.5) / 1000;
    offsetX = (int)((double)(blockShopEntry->offsetX << 12) + 0.5) / 1000;
    offsetY = (int)((double)(blockShopEntry->offsetY << 12) + 0.5) / 1000;
    char path[256];
    snprintf(path, 0x100, "Tracks/%s/%s", name, blockModelNames[id].c_str());
    if (graphicsManager_->modelExists(NameId<GraphicsNames>(path))) {
        model = new (visual3dPool) Visual3d();
        setModelName(model, NameId<GraphicsNames>(path));
        model->drawOrder = 14;
        fx32 modelScale_ = modelScale;
        VEC_Set((VecFx32*)&model->scaleX, modelScale_, modelScale_, modelScale_);
        layer->addVisual(model);
        layer->sortVisuals();
        graphicsManager_->loadModel(NameId<GraphicsNames>(path), FALSE);
        graphicsManager_->getModelSize(NameId<GraphicsNames>(path), &modelSize);
    } else {
        model = 0;
    }
}

static void Unk_020cf7e8_layout(ShopBlockListScreen* self, const char* name) {
    if (self->blockModelNames.size() == 0) {
        char path[200];
        snprintf(path, 200, "screens/%s/TrackPieceLayout", name);
        LuaScriptPtr obj = ScriptLoader::getInstance()->load(ScriptName(path));
        self->readLayoutFolder(obj.ptr, "TopFolder");
    }
}

// EVIDENCE: once a frame (update): loads the block asked for when the fade is over, then turns the model about Y. Was
//   func_020cfb40.
void ShopBlockListScreen::updateBlockModel() {
    if (loadPending != 0 && brightnessFade->fading == 0) {
        loadBlockModel(blockId);
        loadPending = 0;
        brightnessFadeToNormal(brightnessFade, 1, 1, 246);
    }
    MtxFx43 rotation;
    fx32 a = angle;
    MTX_RotY43(&rotation, FX_SinIdx(Unk_radToIdx(a)), FX_CosIdx(Unk_radToIdx(a)));
    fx32 z = offsetZ;
    fx32 x = offsetX;
    VecFx32 offset;
    offset.x = x;
    offset.y = 0;
    offset.z = z;
    MTX_MultVec33(&offset, (MtxFx33*)&rotation, &offset);
    Visual3d* model_ = model;
    if (model_ != 0) {
        fx32 b = angle;
        MtxFx43* pm = &model_->matrix;
        MTX_RotY43(pm, FX_SinIdx(Unk_radToIdx(b)), FX_CosIdx(Unk_radToIdx(b)));
        model->matrix._30 += offset.x;
        model->matrix._32 += offset.z;
        model->matrix._31 += offsetY;
    }
    angle += 41;
}

void ShopBlockListScreen::onSelectionChanged(int itemIndex) {
    blockId = menuItems[itemIndex].unk_14 >> 3;
    int id = blockId;
    blockId = id;
    if (firstLoad == 0) {
        brightnessFadeStart(brightnessFade, 0x1000, 0, 1, 1, 246, 246);
        loadPending = 1;
    } else {
        loadBlockModel(id);
    }
    firstLoad = 0;
}

// EVIDENCE: reads the "TrackPieceLayout" script's table name ("TopFolder" first): a string entry is a sub folder
//   (read in turn), a table entry a piece (its id and model name into blockModelNames). Was func_020cf998.
void ShopBlockListScreen::readLayoutFolder(LuaScript* obj, const char* name) {
    LuaRef table = obj->getGlobal(name);
    if (table.isNil()) {
        return;
    }
    for (LuaRef key = table.first(); key.type != 0; key = table.next(key)) {
        LuaRef entry = table.get(key);
        if (entry.isNil()) {
            return;
        }
        entry.getNumber(0);
        if (entry.getType(1) == 3) {
            readLayoutFolder(obj, entry.getString(1));
        } else if (entry.getType(1) == 4) {
            LuaRef sub = entry.get(1);
            int id = (int)strtod(sub.getString(0), NULL);
            const char* def = sub.getString(4);
            const char* modelName = NULL;
            if (sub.inRange(5)) {
                modelName = sub.getString(5);
                if (modelName[0] == 0) {
                    modelName = NULL;
                }
            }
            if (modelName != NULL) {
                blockModelNames[id] = modelName;
            } else {
                blockModelNames[id] = def;
            }
        }
    }
}
