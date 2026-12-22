// 0x0203df5c..0x0203ff90 (.text), 0x020dd130..0x020dd228 (.data): one translation unit. All of it is ARM code.
//
// Application is a singleton (application) whose vtable slots 0 and 1 (start, runFrames) NitroMain calls once and
// every frame: start loads overlays 1 and 3, reserves room in the tag tables and creates the other singletons;
// runFrames runs the state table (stateMachine) once per elapsed frame. Its base ApplicationBase is abstract.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro/types.h>

#include <string.h>
#include <vector>
#include <list>

#include "application.h"
#include "network_game.h"
#include "ref_counted.h"
#include "name_table.h"
#include "network_link.h"
#include "save_tables.h"
#include "state_machine.h"
#include "input.h"
#include "audio_manager.h"
#include "wireless_layer.h"
#include "file_system.h"
#include "debug_draw.h"
#include "wifi_backend.h"
#include "menus/text_table.h"
#include "race_setup.h"

#include <nitro/code32.h>

// The tables' s_instance copies are in .bss in the reverse of the order the file first refers to them, and the ROM
// has them in the order of the tags' names (0x020f35f0 to 0x020f3610): the original referred to the tables in
// this order before Application::start, which refers to them in another. This unused function (the compiler emits
// no code for it) stands for whatever did.
// REVISIT: stand-in (no code). Find what in the original referred to the tables in this order first, probably
// a function the link removed or one in another object's inline code.
static inline void func_tables_0203df5c() {
    NameTable<SpriteNames>::getInstance();
    NameTable<SoundNames>::getInstance();
    NameTable<ScriptNames>::getInstance();
    NameTable<AnimNames>::getInstance();
    NameTable<MapNames>::getInstance();
    NameTable<CameraNames>::getInstance();
    NameTable<LayerNames>::getInstance();
    NameTable<XmlNames>::getInstance();
    NameTable<GraphicsNames>::getInstance();
}

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
typedef u32 FSOverlayID;
BOOL FS_LoadOverlay(int target, FSOverlayID id);
BOOL FS_UnloadOverlay(int target, FSOverlayID id);
u64 OS_GetTick(void);
// dsd's linker script defines these as the overlay numbers (NitroSDK's FS_OVERLAY_ID is such an address).
extern u32 OVERLAY_1_ID[];
extern u32 OVERLAY_2_ID[];
extern u32 OVERLAY_3_ID[];
}
#define OVERLAY_ID(n) ((FSOverlayID)OVERLAY_##n##_ID)

#include "graphics_manager.h"

struct ObjectPool;

#include "file_stream.h"

// A view of BuildName (src/core/build_name.cpp): its base's byte unk_04.
struct BuildName {
    u8 unk_00[4];
    u8 unk_04;
};

struct UiSpriteTable {
    u8 unk_00[0xa20];
    UiSpriteTable();
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;
}

// 0x0203e19c reads networkLink through a function: a local loaded straight from the global gets another register.
static inline NetworkLink* getNetworkLink() {
    return networkLink;
}

// The object's .bss has these at 0x020f35e0, 0x020f35e4, 0x020f35e8, 0x020f35ec; the compiler puts globals in
// the reverse of their order here, but the last one last.
extern "C" {
// EVIDENCE: what Application::getArchive returns when its first word is set; NitroMain mounts that as "HRZ". Medium:
//   nothing sets it. Was data_020f35e4.
HrzArchiveSource hrzArchiveSource;
// EVIDENCE: the wireless layer (WirelessLayer, src/network/wireless_layer.cpp, WM and MB calls), kept by WirelessLayerHolder.
//   Was data_020f35ec.
WirelessLayerBase* wirelessLayer;
// EVIDENCE: the one Application (getInstance creates it). Was data_020f35e0.
Application* application;
// EVIDENCE: the BuildName (src/core/build_name.cpp): its base BuildNameHolder points it at the object. Was data_020f35e8.
BuildName* buildName;
}

Application* Application::getInstance() {
    if (application == 0) {
        application = new Application();
    }
    return application;
}

Application::~Application() {
    FS_UnloadOverlay(0, OVERLAY_ID(1));
}

// EVIDENCE: NitroMain calls it once after making the singletons: loads overlays 1 and 3, reserves the tag tables,
//   readRegion, setLayers, loads the texts for the region, creates the game's singletons (stateMachine, progression,
//   saveTables, raceSetup, networkLink, networkGame, ...) and sets state 0. Was vf0.
void Application::start() {
    FS_LoadOverlay(0, OVERLAY_ID(1));
    FS_LoadOverlay(0, OVERLAY_ID(3));
    loadedOverlays = 1;
    NameTable<SpriteNames>::reserve(0x40);
    NameTable<MapNames>::reserve(0x20);
    NameTable<GeneralNames>::reserve(0xc0);
    NameTable<CameraNames>::reserve(0x200);
    NameTable<ScriptNames>::reserve(0x20);
    NameTable<LayerNames>::reserve(0x20);
    NameTable<XmlNames>::reserve(0x20);
    NameTable<SoundNames>::reserve(0xe0);
    NameTable<GraphicsNames>::reserve(0x180);
    NameTable<AnimNames>::reserve(0x20);
    ResourceTable<ScriptTable>::reserve(0x20);
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    buildName->unk_04 = 0;
    readRegion();
    setLayers(TRUE, 0, 0);
    GraphicsManagerBase* gfx = graphicsManager;
    gfx->setManualSort(1);
    gfx->setAutoClearMainText(0);
    gfx->setAutoClearSubText(0);
    TextTable* texts = textTable;
    switch (region) {
    case 0:
        texts->loadTokens(0);
        break;
    case 1:
        texts->loadTokens(1);
        break;
    }
    if (uiSpriteTable == 0) {
        uiSpriteTable = new UiSpriteTable();
    }
    if (audioManager == 0) {
        audioManager = new AudioManager();
    }
    if (stateMachine == 0) {
        stateMachine = new StateMachine();
    }
    if (textTable == 0) {
        textTable = new TextTable();
    }
    if (progression == 0) {
        progression = new Progression();
    }
    if (saveTables == 0) {
        saveTables = new SaveTables();
    }
    if (raceSetup == 0) {
        raceSetup = new RaceSetup();
    }
    if (networkLink == 0) {
        networkLink = new NetworkLink();
    }
    if (networkGame == 0) {
        networkGame = new NetworkGame();
    }
    wirelessLayer->setGgid(0x80022a);
    inputDevice->setTouchMode(1, 1);
    stateMachine->setNextState(0);
}

// EVIDENCE: NitroMain calls it every loop with the VBlanks since the last call (pendingFrames); it runs
//   stateMachine->updateCurrent that many times (1 to 3; see slowFrames, multiUpdate), reading the input between. Was vf1.
void Application::runFrames(u32 frames) {
    *(vu16*)0x05000000 = 0x7fff;
    u32 n = frames;
    if (multiUpdate != 0) {
        if (frames < 2) {
            n = 2;
        }
        if (n > 3) {
            n = 3;
        }
        if (frames < 2) {
            frames = 2;
        }
    } else {
        if (frames > 3) {
            n = 3;
        }
        BOOL afterSingle = lastFrames == 1 && n >= 2;
        if (afterSingle) {
            n = 1;
        }
        lastFrames = frames;
        if (n > 1) {
            slowFrames++;
        }
        if (slowFrames > 25) {
            slowFrames = -1;
            n = 1;
        }
        if (slowFrames < 0) {
            n = 1;
        }
    }
    if (frames > 4) {
        frames = 4;
    }
    while (n != 0) {
        if (debugDraw == 0) {
            debugDraw = new DebugDraw();
        }
        debugDraw->clear();
        stateMachine->updateCurrent(frames - n + 1);
        updateCount++;
        frames = 1;
        n--;
        if (n != 0) {
            inputDevice->update();
            func_0208a060(wifiBackend);
        }
    }
}

// EVIDENCE: NitroMain mounts what it gives (when not 0) through the file system's mountArchive (NNS_FndMountArchive "HRZ").
//   Was vf2.
HrzArchiveSource* Application::getArchive() {
    return hrzArchiveSource.isActive != 0 ? &hrzArchiveSource : 0;
}

// EVIDENCE: clears layer0 and layer1; the modes' leave calls it. Was func_0203e970.
// NOTE: it frees nothing: for each non-null layer it only calls layerGetVisualCount (elements.size()) and discards the
//   result (likely what is left of a check that the layer is empty).
void Application::releaseLayers() {
    if (layer0 != 0) {
        layerGetVisualCount(layer0);
    }
    layer0 = 0;
    if (layer1 != 0) {
        layerGetVisualCount(layer1);
    }
    layer1 = 0;
}

// EVIDENCE: replaces layer0/layer1 with layer0_ and layer1_, or with two new Layers sharing a new Camera when layer0_
//   is 0. Was func_0203e490. The old layers are always cleared, never freed; checkEmpty (was releaseOld) only gates a
//   layerGetVisualCount call on each old layer whose result is discarded (likely what is left of an emptiness check).
void Application::setLayers(BOOL checkEmpty, Layer* layer0_, Layer* layer1_) {
    if (layer0 != 0 && checkEmpty) {
        layerGetVisualCount(layer0);
    }
    if (layer1 != 0 && checkEmpty) {
        layerGetVisualCount(layer1);
    }
    layer0 = 0;
    layer1 = 0;
    if (layer0_ != 0) {
        layer0 = layer0_;
        layer1 = layer1_;
        return;
    }
    layer0 = new Layer(NameId<LayerNames>(""), 0, 0x200);
    layer1 = new Layer(NameId<LayerNames>(""), 1, 0x200);
    Camera* camera = new Camera();
    camera->farClip = 0x226000;
    layer0->setCamera(camera);
    layer1->setCamera(camera);
}

// 0x0203e19c calls these, twice each, where the compiler would inline them: it inlines a function that more than one
// call uses only while the function is small, and statements that make no code count (with 14 SDK_ASSERTs each,
// these are not inlined either). What made the original's bigger is not known; the pragma stands for it.
// REVISIT: the pragma stands for whatever made these functions too big to inline in the original (asserts in a
// debug macro? more statements?); remove it when found.
#pragma auto_inline off
// EVIDENCE: sets cellsName and hasCells (loadCells's name). Was func_0203e46c.
void Visual2dSprite::setCellsName(const H& cellsName_) {
    cellsName = cellsName_;
    hasCells = 1;
}

// EVIDENCE: sets charsName and hasChars (loadChars's name). Was func_0203e450.
void Visual2dSprite::setCharsName(const H& charsName_) {
    hasChars = 1;
    charsName = charsName_;
}

// EVIDENCE: sets paletteName and hasPalette (loadPalette's name). Was func_0203e434.
void Visual2dSprite::setPaletteName(const H& paletteName_) {
    hasPalette = 1;
    paletteName = paletteName_;
}

#pragma auto_inline reset

// EVIDENCE: TRUE: gives the graphics manager (setLoadingSprites) the "FrontEnd/cell/loading" sprites (a second one with the link
//   level in a network game); FALSE takes them away. Called before and after loading a race (src/core/in_game_mode.cpp).
//   Was func_0203e19c.
void Application::showLoadingScreen(BOOL show, int mode, u8 flag) {
    if (show) {
        if (loadingScreenShown) {
            return;
        }
        graphicsManager->setSpritePalette(Visual2dSprite::H("FrontEnd/cell/loading"), 0);
        Visual2dSprite* loadingSprite = new (spritePool) Visual2dSprite();
        loadingSprite->setCellsName(Visual2dSprite::H("FrontEnd/cell/loading"));
        loadingSprite->setCharsName(Visual2dSprite::H("FrontEnd/cell/loading"));
        loadingSprite->setPaletteName(Visual2dSprite::H("FrontEnd/cell/loading"));
        loadingSprite->x = 0x60000;
        loadingSprite->y = 0x80000;
        loadingSprite->screen = 0;
        loadingSprite->depth = 0;
        loadingSprite->visible = 1;
        loadingSprite->animated = 0;
        loadingSprite->cell = 0;
        Visual2dSprite* linkSprite = 0;
        NetworkLink* link = getNetworkLink();
        if (networkGame->inNetworkGame != 0 && link->getLinkLevel() != 0) {
            linkSprite = new (spritePool) Visual2dSprite();
            linkSprite->setCellsName(Visual2dSprite::H("FrontEnd/cell/loading"));
            linkSprite->setCharsName(Visual2dSprite::H("FrontEnd/cell/loading"));
            linkSprite->setPaletteName(Visual2dSprite::H("FrontEnd/cell/loading"));
            linkSprite->x = 0x78000;
            linkSprite->y = 0xa4000;
            linkSprite->screen = 0;
            linkSprite->depth = 0;
            linkSprite->visible = 1;
            s16 linkLevel = link->getLinkLevel() + 10;
            linkSprite->animated = 0;
            linkSprite->cell = linkLevel;
        }
        Visual2dSprite* sprites[2] = {loadingSprite, linkSprite};
        loadingScreenShown = 1;
        graphicsManager->setLoadingSprites(sprites, 2, mode, flag);
    } else {
        loadingScreenShown = 0;
        graphicsManager->setLoadingSprites(0, 0, 0, 1);
        graphicsManager->clearSpritePalette(0);
    }
}

// EVIDENCE: sets randomSeed and twisterSeed from OS_GetTick, then seedRandom. Was func_0203e164.
void Application::newRandomSeeds() {
    u32 tick = (u32)(OS_GetTick() & 0xffffffff);
    twisterSeed = tick;
    randomSeed = tick;
    seedRandom();
}

// EVIDENCE: seeds twister with twisterSeed and random with randomSeed. Was func_0203e140.
void Application::seedRandom() {
    twister.setSeed(twisterSeed);
    random.setSeed(randomSeed);
}

// EVIDENCE: unloads overlay 3 if loaded, loads overlay 2 if not, loadedOverlays = 2. Was func_0203e0f4.
void Application::switchToOverlay2() {
    if (loadedOverlays & 1) {
        FS_UnloadOverlay(0, OVERLAY_ID(3));
    }
    if (!(loadedOverlays & 2)) {
        FS_LoadOverlay(0, OVERLAY_ID(2));
    }
    loadedOverlays = 2;
}

// EVIDENCE: unloads overlay 2 if loaded, loads overlay 3 if not, loadedOverlays = 1. Was func_0203e0a8.
void Application::switchToOverlay3() {
    if (loadedOverlays & 2) {
        FS_UnloadOverlay(0, OVERLAY_ID(2));
    }
    if (!(loadedOverlays & 1)) {
        FS_LoadOverlay(0, OVERLAY_ID(3));
    }
    loadedOverlays = 1;
}

// EVIDENCE: gives region. Was func_0203e0a0.
s32 Application::getRegion() {
    return region;
}

// EVIDENCE: reads "raw:sku.bin": "eu" sets region 0, "us" 1, anything else 0. Was func_0203df64.
void Application::readRegion() {
    FileStream* file = fileSystem->open("raw:sku.bin", 1);
    if (file->isOpen()) {
        u32 n = file->getSize();
        if (n > 8) {
            n = 8;
        }
        char* buf = new char[n + 1];
        file->read(buf, n);
        buf[n] = 0;
        file->close();
        BOOL found = TRUE;
        if (strcmp(buf, "eu") == 0) {
            region = 0;
        } else if (strcmp(buf, "us") == 0) {
            region = 1;
        } else {
            found = FALSE;
        }
        if (!found) {
            region = 0;
        }
        delete[] buf;
    }
    delete file;
}

