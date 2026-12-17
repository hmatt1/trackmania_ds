// 0x02003000..0x0200342c (.text), ITCM 0x01ff831c..0x01ff842c (.itcm), DTCM 0x027e0058..0x027e0060 (.dtcm) and
// 0x027e0480..0x027e049c (.dtcm.bss): one translation unit, Thumb.
//
// NitroMain, the game's entry point (crt0 calls it; the SDK's name). Nintendo's linker script puts this object's
// .text first in the static module (OBJECT(NitroMain,*); 12 KB in with the clone boot script, see the README), and
// its ITCM code and DTCM data where the object stands in the link order: before every other game object's (the
// VBlank handler is the first game code in ITCM, its DTCM data and .bss come right after the SDK's and minizip's).
// NitroMain starts the SDK, creates the game's singletons, then runs the frame loop: the lid closed (the screens off
// while data_020ffadc->unk_2B53 is set, else sleep when getWirelessLayer()'s vf17 gives 3 and data_020f5730's
// func_0204382c gives 0) or opened (the screens on), the frames counted by the VBlank handler passed to the startup
// object's vf1. See docs/2026-12-10_object_02003000_notes.md.
// The VBlank handler (func_01ff831c, ITCM, set with OS_SetIrqFunction) starts a DMA of block (frames / 4) % 6 of
// six 0x800-byte blocks, steps the level in sprite 0's palette number up to 14 and down to 0, flags a closed lid,
// and calls the graphics manager's palette copies (func_02047ffc).
// 0x027e049c..0x027e04a4 (data_027e049c, data_027e04a0) come next in DTCM .bss but are not this object's: .bss is
// sorted by size, and in one object with data_027e0480 the u8 data_027e049c would come before the six words. They
// are src/unk_02046e5c.cpp's (2026-12-10).
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <new>

#include "unk_020e54c0.h"
#include "unk_020f35ec.h"
#include "unk_020f5720.h"
#include "unk_020fc1b0.h"
#include "unk_020fc1b4.h"
#include "unk_020ffadc.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc44.h"

extern "C" void func_020052c8(void);
extern "C" void func_020772d8(void);
extern "C" void func_0207ac4c(void);

// REVISIT: stand-ins for four classes whose headers (unk_02046e5c.h, unk_0203df5c.h, unk_0208a960.h,
// unk_020ded30.h) include MSL's <algorithm>: an object that does has its two nibble tables (multidef .rodata), and
// this object's copies, the first in link order, would be the ROM's, in the other order (leading, trailing; in
// every variant tried). The ROM's 0x020d8490 has them as src/unk_020052cc.cpp gives them (trailing, leading), so
// the original object had none: it did not include <vector> or <algorithm>. Only the size (operator new's
// argument), the constructor and the functions NitroMain calls; the virtual functions in their slots' order.
struct GraphicsManager {
    u8 unk_00[0xb80];
    GraphicsManager();
    void func_01ff897c();
    void func_02047ffc();
    BOOL func_0204d8e4();
};

struct Unk_020f35e4;
struct Unk_020f35e0 {
    virtual void vf0();
    virtual void vf1(u32 frames);
    virtual Unk_020f35e4* vf2();
    virtual u8 vf3();
    virtual ~Unk_020f35e0();
    u8 unk_04[0x48 - 4];
    static Unk_020f35e0* getInstance();
};

struct UiFactory {
    u8 unk_00[0x30];
    UiFactory();
};
extern UiFactory* uiFactory;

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

// REVISIT: stand-ins for classes other units declare in their .cpp files (src/unk_02053314.cpp,
// src/unk_0205cc9c.cpp, src/unk_02091b64.cpp, src/unk_02063748.cpp, src/unk_02088700.cpp, src/unk_0206472c.cpp):
// only the size, the constructor and the slots NitroMain uses.
struct PadTouchInput : Input {
    u8 unk_04[0x2c - 4];
    PadTouchInput();
    virtual ~PadTouchInput();
    virtual BOOL isHeld(int arg);
    virtual void ignoreUntilReleased(int arg);
    virtual BOOL isPressed(int arg);
    virtual BOOL isReleased(int arg);
    virtual u16 getPreviousKeys();
    virtual u16 getKeys();
    virtual void setTouchMode(int a, int b);
    virtual u8 isTouching();
    virtual void getTouchPoint(int i, s32* x, s32* y);
    virtual s32 getTouchPointCount();
    virtual BOOL isTouchStarted();
    virtual BOOL isTouchEnded();
    virtual void update();
    BOOL initTouchPanel();
};

struct Unk_0204382c {
    virtual ~Unk_0204382c();
    virtual u32 vf2();
    virtual u32 vf3(u32 src, void* dst, u32 len);
    virtual BOOL vf4(u32 dst, const void* src, u32 len);
    virtual void vf5(u8 v);
    virtual u8 func_0204382c();
    u8 unk_04[0xc - 4];
    Unk_0204382c();
    void func_0205cdd0(u32 type);
};

struct Unk_02091c98 {
    virtual ~Unk_02091c98();
    u8 unk_04[8 - 4];
    Unk_02091c98();
    void func_02091c1c();
    static Unk_02091c98* getInstance();
};

struct Unk_020deacc {
    virtual ~Unk_020deacc();
    u8 unk_04[0x44 - 4];
    Unk_020deacc();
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

struct Unk_020f35e8 {
    virtual ~Unk_020f35e8();
    u8 unk_04[0xc - 4];
    Unk_020f35e8();
};

struct WirelessLayer : WirelessLayerBase {
    BOOL setDmaNo(u32 dma);
    void update();
};
void createWirelessLayer();
WirelessLayer* getWirelessLayer();

// Other objects' singletons and globals (all in .bss gaps but data_020ffc4c, data_020fc1b0).
extern Unk_020f35e8* data_020ff964;
extern "C" GraphicsManager* data_027e04a0;
extern PadTouchInput* padTouchInput;
extern Unk_0204382c* data_020f5730;
extern "C" Unk_02091c98* data_020ffc4c;
extern "C" Unk_020fc1b0* data_020fc1b0;
extern SoundSystem* data_027e0508;
extern WorldSounds* data_027e088c;

// The singletons NitroMain makes on first use (the frame loop does it again for three of them).
// REVISIT: names and places are ours; the originals were probably the classes' own getInstance functions.
static inline PadTouchInput* Unk_027e0504_get() {
    if (padTouchInput == 0) {
        padTouchInput = new PadTouchInput();
    }
    return padTouchInput;
}

inline Unk_02091c98* Unk_02091c98::getInstance() {
    if (data_020ffc4c == 0) {
        data_020ffc4c = new Unk_02091c98();
    }
    return data_020ffc4c;
}

static inline Unk_0204382c* Unk_020f5730_get() {
    if (data_020f5730 == 0) {
        data_020f5730 = new Unk_0204382c();
    }
    return data_020f5730;
}

static inline Unk_020fc1b0* Unk_020fc1b0_get() {
    if (data_020fc1b0 == 0) {
        data_020fc1b0 = new Unk_020fc1b0();
    }
    return data_020fc1b0;
}

// The definitions are in the order the size sort turns into the ROM's (0x027e0484 upwards; see
// docs/2026-11-30_mwcc_compiler_behaviour.md, "Order of data").
#include <nitro/dtcm_begin.h>
u8 data_027e0058 = 1;  // the level's direction: 1 up, 0 down
s32 data_027e005c = -1;  // the level (sprite 0's palette number), -1 when off
u8 data_027e0480;  // set by the VBlank handler while the lid is closed
u32 data_027e048c;  // frames since the frame loop last looked
GraphicsManager* data_027e0488;  // the graphics manager, for the VBlank handler
u32 data_027e0490;  // frames
s32 data_027e0484;  // the DMA's size (src/unk_020437a0.cpp sets it)
// REVISIT: volatile only because the handler loads it twice (the test, then the address); not known.
vs32 data_027e0494;  // the DMA's six blocks
s32 data_027e0498;  // the DMA's destination
#include <nitro/dtcm_end.h>

#include <nitro/itcm_begin.h>

// The DMA's callback: nothing.
extern "C" void func_01ff8428(void* arg) {
}

extern "C" void func_01ff831c(void) {
    if (data_027e0494 != 0) {
        u32 src = data_027e0494 + data_027e0490 / 4 % 6 * 0x800;
        MI_DmaCopy16Async(3, (void*)src, (void*)data_027e0498, data_027e0484, func_01ff8428, NULL);
        if (data_027e005c != -1) {
            if (data_027e0058) {
                data_027e005c++;
                if (data_027e005c >= 14) {
                    data_027e0058 = 0;
                    data_027e005c = 14;
                }
            } else {
                data_027e005c--;
                if (data_027e005c <= 0) {
                    data_027e0058 = 1;
                    data_027e005c = 0;
                }
            }
            // REVISIT: in three statements for the ROM's registers (as one expression r1 and r2 swap).
            u32 v = *(vu16*)(HW_OAM + 4);
            v &= 0x0fff;
            v |= data_027e005c << 12;
            *(vu16*)(HW_OAM + 4) = (u16)v;
        }
        G2_SetBlendBrightness(GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |
                                  GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD,
                              16);
    }
    if (PAD_DetectFold()) {
        data_027e0480 = 1;
    }
    if (data_027e0488 != 0) {
        data_027e0488->func_02047ffc();
    }
    data_027e048c++;
    data_027e0490++;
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
    OS_SetIrqFunction(OS_IE_V_BLANK, func_01ff831c);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    OS_EnableIrqMask(OS_IE_SPFIFO_RECV);
    (void)OS_EnableIrq();
    FS_Init(2);
    GX_SetDefaultDMA(3);
    (void)GX_VBlankIntr(TRUE);

    func_020772d8();
    func_0207ac4c();
    Unk_020f5720::func_02076560();
    if (Unk_020f35e0::getInstance()->vf2()) {
        Unk_020f5720* fs = data_020f5720;  // read before the call, as in the ROM
        fs->vf5(Unk_020f35e0::getInstance()->vf2());
    }
    data_020f5720->vf3(1);
    data_020ff964 = new Unk_020f35e8();
    if (data_027e04a0 == 0) {
        data_027e04a0 = new GraphicsManager();
    }
    data_027e04a0->func_0204d8e4();
    Unk_027e0504_get()->initTouchPanel();
    createWirelessLayer();
    getWirelessLayer()->setDmaNo(0);
    if (!wirelessLayer->isMultiBootChild()) {
        Unk_020f5730_get()->func_0205cdd0(2);
    }
    Unk_02091c98::getInstance()->func_02091c1c();
    data_027e0508 = new SoundSystem();
    data_027e088c = new WorldSounds();
    new Unk_020deacc();
    if (data_020ffadc == 0) {
        data_020ffadc = new Unk_020ffadc();
    }
    func_0208a06c(data_020ffadc);
    data_027e0488 = data_027e04a0;
    if (data_020ffbe0 == 0) {
        data_020ffbe0 = new Unk_020ffbe0();
    }
    if (data_020ffc44 == 0) {
        data_020ffc44 = new Unk_020ffc44();
    }
    if (uiFactory == 0) {
        uiFactory = new UiFactory();
    }
    Unk_020fc1b0_get();
    Unk_020f35e0::getInstance()->vf0();

    BOOL on = TRUE;
    for (;;) {
        if (data_027e0480) {
            getWirelessLayer()->end();
            getWirelessLayer()->update();
            data_027e0480 = 0;
        }
        if (PAD_DetectFold()) {
            if (data_020ffadc->unk_2B53) {
                if (on) {
                    PM_SetLCDPower(PM_LCD_POWER_OFF);
                    on = FALSE;
                }
            } else if (getWirelessLayer()->getState() == 3) {
                data_020f363c->vf3();
                if (Unk_020f5730_get()->func_0204382c() == 0) {
                    PM_GoSleepMode(PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD, 0, 0);
                    data_027e0480 = 0;
                }
            }
        } else if (!on) {
            if (PM_SetLCDPower(PM_LCD_POWER_ON) == TRUE) {
                on = TRUE;
            } else {
                on = FALSE;
            }
        }
        u32 frames = data_027e048c;
        data_027e048c = 0;
        Unk_027e0504_get()->update();
        Unk_020f35e0::getInstance()->vf1(frames);
        if (Unk_020f35e0::getInstance()->vf3() && data_027e048c == 0) {
            OS_WaitVBlankIntr();
            getWirelessLayer()->update();
            func_0208a060(data_020ffadc);
        }
        Unk_020fc1b0_get()->func_0207beb0();
        data_020f5720->func_0207583c();
        data_027e04a0->func_01ff897c();
        func_0208a060(data_020ffadc);
        data_027e088c->update();
        data_027e0508->update();
    }
}
