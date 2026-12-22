// 0x02003000..0x0200342c (.text), ITCM 0x01ff831c..0x01ff842c (.itcm), DTCM 0x027e0058..0x027e0060 (.dtcm) and
// 0x027e0480..0x027e049c (.dtcm.bss): one translation unit, Thumb.
//
// NitroMain, the game's entry point (crt0 calls it; the SDK's name). Nintendo's linker script puts this object's
// .text first in the static module (OBJECT(NitroMain,*); 12 KB in with the clone boot script, see the README), and
// its ITCM code and DTCM data where the object stands in the link order: before every other game object's (the
// VBlank handler is the first game code in ITCM, its DTCM data and .bss come right after the SDK's and minizip's).
// NitroMain starts the SDK, creates the game's singletons, then runs the frame loop: the lid closed (the screens off
// while wifiBackend->linkUp is set, else sleep when getWirelessLayer()'s getState gives 3 and cardBackupObject's
// isBusy gives 0) or opened (the screens on), the frames counted by the VBlank handler passed to the root
// object's runFrames (Application, src/core/application.h). See docs/2026-12-10_object_02003000_notes.md.
// The VBlank handler (vblankHandler, ITCM, set with OS_SetIrqFunction) starts a DMA of block (frames / 4) % 6 of
// six 0x800-byte blocks, steps the level in sprite 0's palette number up to 14 and down to 0, flags a closed lid,
// and calls the graphics manager's palette copies (GraphicsManager::onVBlank, 0x02047ffc).
// 0x027e049c..0x027e04a4 (data_027e049c, graphicsManagerObject) come next in DTCM .bss but are not this object's:
// .bss is sorted by size, and in one object with lidClosed the u8 data_027e049c would come before the six words.
// They are src/graphics/graphics_manager.cpp's (2026-12-10).
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>
#include <new>

#include "input.h"
#include "wireless_layer.h"
#include "file_system.h"
#include "polled_task_list.h"
#include "video_player.h"
#include "wifi_backend.h"
#include "menus/text_table.h"
#include "brightness_fade.h"

extern "C" void func_020052c8(void);
extern "C" void initMainHeap(void);
extern "C" void createOwnerInfo(void);

// REVISIT: stand-ins for four classes whose headers (src/graphics/graphics_manager.h, src/core/application.h, src/menus/ui_nodes.h,
// src/sound/sound_system.h) include MSL's <algorithm>: an object that does has its two nibble tables (multidef .rodata), and
// this object's copies, the first in link order, would be the ROM's, in the other order (leading, trailing; in
// every variant tried). The ROM's 0x020d8490 has them as src/race/race_state.cpp gives them (trailing, leading), so
// the original object had none: it did not include <vector> or <algorithm>. Only the size (operator new's
// argument), the constructor and the functions NitroMain calls; the virtual functions in their slots' order.
struct GraphicsManager {
    u8 unk_00[0xb80];
    GraphicsManager();
    void drawFrame();
    void onVBlank();
    BOOL initialize();
};

struct HrzArchiveSource;
// See src/core/application.h.
struct Application {
    virtual void start();
    virtual void runFrames(u32 frames);
    virtual HrzArchiveSource* getArchive();
    virtual u8 vf3();
    virtual ~Application();
    u8 unk_04[0x48 - 4];
    static Application* getInstance();
};

struct UiFactory {
    u8 unk_00[0x30];
    UiFactory();
};
#include "menus/ui_factory.h"

struct SoundSystem {
    virtual ~SoundSystem();
    virtual void loadArchive();
    virtual void loadArchiveFromMemory();
    virtual void unloadArchive();
    virtual void load();
    virtual void unloadLast();
    virtual void unloadAll();
    virtual void play();
    virtual void playStream();
    virtual void playSequence();
    virtual void playWave();
    virtual void stop();
    virtual void stopAll();
    virtual void pauseAll();
    virtual void resumeAll();
    virtual void setPan();
    virtual void setVolume();
    virtual void setPitch();
    virtual void setTempo();
    virtual void isPlaying();
    virtual void isValid();
    virtual void noHandle();
    virtual void setSoundMode();
    virtual void getSoundMode();
    virtual void setSfxVolume();
    virtual void getSfxVolume();
    virtual void setMusicVolume();
    virtual void getMusicVolume();
    virtual void update();
    u8 unk_04[0x114 - 4];
    SoundSystem();
};

// REVISIT: stand-ins for classes other units declare in their .cpp files (src/core/pad_touch_input.cpp,
// src/io/game_card_backup.cpp, src/core/rumble_pak.cpp, src/sound/world_sounds.cpp, src/core/build_name.cpp, src/network/wireless_layer.cpp):
// only the size, the constructor and the slots NitroMain uses.
struct PadTouchInput : Input {
    u8 unk_04[0x2c - 4];
    PadTouchInput();
    virtual ~PadTouchInput();
    virtual BOOL isHeld(int mask);
    virtual void ignoreUntilReleased(int mask);
    virtual BOOL isPressed(int mask);
    virtual BOOL isReleased(int mask);
    virtual u16 getPreviousKeys();
    virtual u16 getKeys();
    virtual void setTouchMode(int touchMode_, int autoSampleCount_);
    virtual u8 isTouching();
    virtual void getTouchPoint(int touchPointIndex, s32* x, s32* y);
    virtual s32 getTouchPointCount();
    virtual BOOL isTouchStarted();
    virtual BOOL isTouchEnded();
    virtual void update();
    BOOL initTouchPanel();
};

struct CardBackup {
    virtual ~CardBackup();
    virtual u32 getSize();
    virtual u32 read(u32 src, void* dst, u32 len);
    virtual BOOL write(u32 dst, const void* src, u32 len);
    virtual void setBusy(u8 busy_);
    virtual u8 isBusy();
    u8 unk_04[0xc - 4];
    CardBackup();
    void identify(u32 type);
};

struct RumblePak {
    virtual ~RumblePak();
    u8 unk_04[8 - 4];
    RumblePak();
    void init();
    static RumblePak* getInstance();
};

struct CollisionWorld {
    virtual ~CollisionWorld();
    u8 unk_04[0x44 - 4];
    CollisionWorld();
};

struct WorldSounds {
    virtual ~WorldSounds();
    virtual void setListener();
    virtual void setListenerFromCamera();
    virtual void playAtXyz();
    virtual void playAtMatrix();
    virtual void playAt();
    virtual void playWaveAt();
    virtual void stop();
    virtual void stopAll();
    virtual void setPositionXyz();
    virtual void setPositionMatrix();
    virtual void setPosition();
    virtual void setVolume();
    virtual void setPitch();
    virtual void isValid();
    virtual void noHandle();
    virtual void update();
    u8 unk_04[0xd3c - 4];
    WorldSounds();
};

// See src/core/build_name.cpp.
struct BuildName {
    virtual ~BuildName();
    u8 unk_04[0xc - 4];
    BuildName();
};

struct WirelessLayer : WirelessLayerBase {
    BOOL setDmaNo(u32 dma);
    void update();
};
void createWirelessLayer();
WirelessLayer* getWirelessLayer();

// Other objects' singletons and globals (all in .bss gaps but rumblePakInstance, polledTaskList). buildNameObject,
// graphicsManagerObject, soundSystemObject and worldSoundsObject: see their definitions.
extern BuildName* buildNameObject;
extern "C" GraphicsManager* graphicsManagerObject;
extern PadTouchInput* padTouchInput;
extern CardBackup* cardBackupObject;
extern "C" RumblePak* rumblePakInstance;
extern "C" PolledTaskList* polledTaskList;
extern SoundSystem* soundSystemObject;
extern WorldSounds* worldSoundsObject;

// The singletons NitroMain makes on first use (the frame loop does it again for three of them).
// NOTE: RumblePak's is written as its class's own getInstance (RumblePak::getInstance, declared in the view above).
// REVISIT: PadTouchInput's, CardBackup's and PolledTaskList's are free functions with our names; the originals were
// probably their classes' own getInstance functions too.
static inline PadTouchInput* getPadTouchInputInstance() {
    if (padTouchInput == 0) {
        padTouchInput = new PadTouchInput();
    }
    return padTouchInput;
}

inline RumblePak* RumblePak::getInstance() {
    if (rumblePakInstance == 0) {
        rumblePakInstance = new RumblePak();
    }
    return rumblePakInstance;
}

// EVIDENCE: cardBackupObject, made if missing. Was Unk_020f5730_get.
static inline CardBackup* getCardBackup() {
    if (cardBackupObject == 0) {
        cardBackupObject = new CardBackup();
    }
    return cardBackupObject;
}

static inline PolledTaskList* getPolledTaskList() {
    if (polledTaskList == 0) {
        polledTaskList = new PolledTaskList();
    }
    return polledTaskList;
}

// The definitions are in the order the size sort turns into the ROM's (0x027e0484 upwards; see
// docs/2026-11-30_mwcc_compiler_behaviour.md, "Order of data").
#include <nitro/dtcm_begin.h>
// The loading animation: GraphicsManager::setLoadingSprites, which shows the loading screen's sprites
// (Application::showLoadingScreen), sets the DMA (setLoadingAnimDma) and the palette level (0 or -1); the VBlank
// handler then copies one of six 0x800-byte frames every 4 VBlanks and moves sprite 0's palette number.
// EVIDENCE: the palette level's direction: 1 up, 0 down (vblankHandler). Was data_027e0058.
u8 loadingPaletteRising = 1;
// EVIDENCE: sprite 0's palette number, stepped 0..14..0 by vblankHandler; -1 when off (GraphicsManager::setLoadingSprites).
//   Was data_027e005c.
s32 loadingPaletteLevel = -1;
u8 lidClosed;  // EVIDENCE: set by vblankHandler when PAD_DetectFold; NitroMain clears it. Was data_027e0480.
// EVIDENCE: VBlanks since the frame loop last took them (runFrames' argument; reset to 0 there). Was data_027e048c.
u32 pendingFrames;
// EVIDENCE: the graphics manager vblankHandler calls (GraphicsManager::onVBlank); NitroMain sets it. Was data_027e0488.
GraphicsManager* vblankGraphicsManager;
u32 vblankCount;  // EVIDENCE: vblankHandler counts every VBlank; picks the animation frame. Was data_027e0490.
s32 loadingAnimSize;  // EVIDENCE: the animation DMA's size (setLoadingAnimDma). Was data_027e0484.
// REVISIT: volatile only because the handler loads it twice (the test, then the address); not known.
vs32 loadingAnimFrames;  // EVIDENCE: the six frames the DMA copies from; 0: no DMA (setLoadingAnimDma). Was data_027e0494.
s32 loadingAnimDest;  // EVIDENCE: the DMA's destination (setLoadingAnimDma). Was data_027e0498.
#include <nitro/dtcm_end.h>

#include <nitro/itcm_begin.h>

// EVIDENCE: the loading animation DMA's callback (vblankHandler passes it); empty. Was func_01ff8428.
extern "C" void loadingAnimDmaDone(void* arg) {
}

// EVIDENCE: the VBlank interrupt handler: NitroMain sets it with OS_SetIrqFunction(OS_IE_V_BLANK, ...); it ends with
//   OS_SetIrqCheckFlag(OS_IE_V_BLANK). Was func_01ff831c.
extern "C" void vblankHandler(void) {
    if (loadingAnimFrames != 0) {
        u32 src = loadingAnimFrames + vblankCount / 4 % 6 * 0x800;
        MI_DmaCopy16Async(3, (void*)src, (void*)loadingAnimDest, loadingAnimSize, loadingAnimDmaDone, NULL);
        if (loadingPaletteLevel != -1) {
            if (loadingPaletteRising) {
                loadingPaletteLevel++;
                if (loadingPaletteLevel >= 14) {
                    loadingPaletteRising = 0;
                    loadingPaletteLevel = 14;
                }
            } else {
                loadingPaletteLevel--;
                if (loadingPaletteLevel <= 0) {
                    loadingPaletteRising = 1;
                    loadingPaletteLevel = 0;
                }
            }
            // REVISIT: in three statements for the ROM's registers (as one expression r1 and r2 swap).
            u32 v = *(vu16*)(HW_OAM + 4);
            v &= 0x0fff;
            v |= loadingPaletteLevel << 12;
            *(vu16*)(HW_OAM + 4) = (u16)v;
        }
        G2_SetBlendBrightness(GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |
                                  GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD,
                              16);
    }
    if (PAD_DetectFold()) {
        lidClosed = 1;
    }
    if (vblankGraphicsManager != 0) {
        vblankGraphicsManager->onVBlank();
    }
    pendingFrames++;
    vblankCount++;
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

#include <nitro/itcm_end.h>

void NitroMain(void) {
    OS_Init();
    func_020052c8();
    GX_SetPower(GX_POWER_ALL);
    GX_Init();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitThread();
    RTC_Init();
    GX_DispOff();
    GXS_DispOff();
    OS_SetIrqFunction(OS_IE_V_BLANK, vblankHandler);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    OS_EnableIrqMask(OS_IE_SPFIFO_RECV);
    (void)OS_EnableIrq();
    FS_Init(2);
    GX_SetDefaultDMA(3);
    (void)GX_VBlankIntr(TRUE);

    initMainHeap();
    createOwnerInfo();
    FileSystem::create();
    if (Application::getInstance()->getArchive()) {
        FileSystem* fs = fileSystem;  // read before the call, as in the ROM
        fs->mountArchive(Application::getInstance()->getArchive());
    }
    fileSystem->setUseZip(1);
    buildNameObject = new BuildName();
    if (graphicsManagerObject == 0) {
        graphicsManagerObject = new GraphicsManager();
    }
    graphicsManagerObject->initialize();
    getPadTouchInputInstance()->initTouchPanel();
    createWirelessLayer();
    getWirelessLayer()->setDmaNo(0);
    if (!wirelessLayer->isMultiBootChild()) {
        getCardBackup()->identify(2);
    }
    RumblePak::getInstance()->init();
    soundSystemObject = new SoundSystem();
    worldSoundsObject = new WorldSounds();
    new CollisionWorld();
    if (wifiBackend == 0) {
        wifiBackend = new WifiBackend();
    }
    wifiBackendInit(wifiBackend);
    vblankGraphicsManager = graphicsManagerObject;
    if (textTable == 0) {
        textTable = new TextTable();
    }
    if (brightnessFade == 0) {
        brightnessFade = new BrightnessFade();
    }
    if (uiFactory == 0) {
        uiFactory = new UiFactory();
    }
    getPolledTaskList();
    Application::getInstance()->start();

    BOOL on = TRUE;
    for (;;) {
        if (lidClosed) {
            getWirelessLayer()->end();
            getWirelessLayer()->update();
            lidClosed = 0;
        }
        if (PAD_DetectFold()) {
            if (wifiBackend->linkUp) {
                if (on) {
                    PM_SetLCDPower(PM_LCD_POWER_OFF);
                    on = FALSE;
                }
            } else if (getWirelessLayer()->getState() == 3) {
                videoPlayer->stop();
                if (getCardBackup()->isBusy() == 0) {
                    PM_GoSleepMode(PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD, 0, 0);
                    lidClosed = 0;
                }
            }
        } else if (!on) {
            if (PM_SetLCDPower(PM_LCD_POWER_ON) == TRUE) {
                on = TRUE;
            } else {
                on = FALSE;
            }
        }
        u32 frames = pendingFrames;
        pendingFrames = 0;
        getPadTouchInputInstance()->update();
        Application::getInstance()->runFrames(frames);
        if (Application::getInstance()->vf3() && pendingFrames == 0) {
            OS_WaitVBlankIntr();
            getWirelessLayer()->update();
            func_0208a060(wifiBackend);
        }
        getPolledTaskList()->pollAll();
        fileSystem->wakeLoader();
        graphicsManagerObject->drawFrame();
        func_0208a060(wifiBackend);
        worldSoundsObject->update();
        soundSystemObject->update();
    }
}

