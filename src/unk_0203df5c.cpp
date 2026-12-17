// 0x0203df5c..0x0203ff90 (.text), 0x020dd130..0x020dd228 (.data): one translation unit. All of it is ARM code.
//
// Unk_020f35e0 is a singleton (data_020f35e0) whose vtable slots 0 and 1 the game calls once and every frame: slot 0
// loads overlays 1 and 3, reserves room in the tag tables and creates the other singletons; slot 1 runs the state
// table (stateMachine) once per elapsed frame. Its base Unk_020dd174 is abstract.
// Names are placeholders except where the code shows what a thing is: getInstance, refCount, reserve.
#include <nitro/types.h>

#include <string.h>
#include <vector>
#include <list>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_020f35d0.h"
#include "unk_020f35ec.h"
#include "unk_020f5720.h"
#include "unk_020f5728.h"
#include "unk_020ffadc.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// The tables' s_instance copies are in .bss in the reverse of the order the file first refers to them, and the ROM
// has them in the order of the tags' names (0x020f35f0 to 0x020f3610): the original referred to the tables in
// this order before Unk_020f35e0::vf0, which refers to them in another. This unused function (the compiler emits
// no code for it) stands for whatever did.
// REVISIT: stand-in (no code). Find what in the original referred to the tables in this order first, probably
// a function the link removed or one in another object's inline code.
static inline void func_tables_0203df5c() {
    NameTable<SpriteNames>::getInstance();
    NameTable<SoundNames>::getInstance();
    NameTable<ScriptNames>::getInstance();
    NameTable<AnimNames>::getInstance();
    NameTable<MapNames>::getInstance();
    NameTable<Unk_020f35fc>::getInstance();
    NameTable<Unk_020f35f8>::getInstance();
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

#include "unk_02046e5c.h"

struct Unk_020fbef4;

#include "unk_020dd150.h"

struct Unk_020f35e8 {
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
static inline NetworkLink* Unk_020ffc5c_get() {
    return networkLink;
}

// The object's .bss has these at 0x020f35e0, 0x020f35e4, 0x020f35e8, 0x020f35ec; the compiler puts globals in
// the reverse of their order here, but the last one last.
extern "C" {
Unk_020f35e4 data_020f35e4;
// EVIDENCE: the wireless layer (WirelessLayer, src/unk_0206472c.cpp, WM and MB calls), kept by Unk_020df4ec_T.
//   Was data_020f35ec.
WirelessLayerBase* wirelessLayer;
Unk_020f35e0* data_020f35e0;
Unk_020f35e8* data_020f35e8;
}

Unk_020f35e0* Unk_020f35e0::getInstance() {
    if (data_020f35e0 == 0) {
        data_020f35e0 = new Unk_020f35e0();
    }
    return data_020f35e0;
}

Unk_020f35e0::~Unk_020f35e0() {
    FS_UnloadOverlay(0, OVERLAY_ID(1));
}

void Unk_020f35e0::vf0() {
    FS_LoadOverlay(0, OVERLAY_ID(1));
    FS_LoadOverlay(0, OVERLAY_ID(3));
    unk_3C = 1;
    NameTable<SpriteNames>::reserve(0x40);
    NameTable<MapNames>::reserve(0x20);
    NameTable<Unk_020e54cc>::reserve(0xc0);
    NameTable<Unk_020f35fc>::reserve(0x200);
    NameTable<ScriptNames>::reserve(0x20);
    NameTable<Unk_020f35f8>::reserve(0x20);
    NameTable<XmlNames>::reserve(0x20);
    NameTable<SoundNames>::reserve(0xe0);
    NameTable<GraphicsNames>::reserve(0x180);
    NameTable<AnimNames>::reserve(0x20);
    ResourceTable<ScriptTable>::reserve(0x20);
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    data_020f35e8->unk_04 = 0;
    func_0203df64();
    func_0203e490(TRUE, 0, 0);
    GraphicsManagerBase* p = graphicsManager;
    p->vf8(1);
    p->vf25(0);
    p->vf26(0);
    Unk_020ffbe0* q = data_020ffbe0;
    switch (unk_40) {
    case 0:
        q->func_0208a7c0(0);
        break;
    case 1:
        q->func_0208a7c0(1);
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
    if (data_020ffbe0 == 0) {
        data_020ffbe0 = new Unk_020ffbe0();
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

void Unk_020f35e0::vf1(u32 frames) {
    *(vu16*)0x05000000 = 0x7fff;
    u32 n = frames;
    if (unk_44 != 0) {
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
        BOOL b = unk_2C == 1 && n >= 2;
        if (b) {
            n = 1;
        }
        unk_2C = frames;
        if (n > 1) {
            unk_24++;
        }
        if (unk_24 > 25) {
            unk_24 = -1;
            n = 1;
        }
        if (unk_24 < 0) {
            n = 1;
        }
    }
    if (frames > 4) {
        frames = 4;
    }
    while (n != 0) {
        if (data_020f5728 == 0) {
            data_020f5728 = new Unk_020f5728();
        }
        data_020f5728->func_0205b1e0();
        stateMachine->updateCurrent(frames - n + 1);
        unk_28++;
        frames = 1;
        n--;
        if (n != 0) {
            inputDevice->update();
            func_0208a060(data_020ffadc);
        }
    }
}

Unk_020f35e4* Unk_020f35e0::vf2() {
    return data_020f35e4.unk_00 != 0 ? &data_020f35e4 : 0;
}

void Unk_020f35e0::func_0203e970() {
    if (unk_04 != 0) {
        func_02057a08(unk_04);
    }
    unk_04 = 0;
    if (unk_08 != 0) {
        func_02057a08(unk_08);
    }
    unk_08 = 0;
}

void Unk_020f35e0::func_0203e490(BOOL a, Layer* b, Layer* c) {
    if (unk_04 != 0 && a) {
        func_02057a08(unk_04);
    }
    if (unk_08 != 0 && a) {
        func_02057a08(unk_08);
    }
    unk_04 = 0;
    unk_08 = 0;
    if (b != 0) {
        unk_04 = b;
        unk_08 = c;
        return;
    }
    unk_04 = new Layer(NameId<Unk_020f35f8>(""), 0, 0x200);
    unk_08 = new Layer(NameId<Unk_020f35f8>(""), 1, 0x200);
    Camera* p = new Camera();
    p->farClip = 0x226000;
    unk_04->setCamera(p);
    unk_08->setCamera(p);
}

// 0x0203e19c calls these, twice each, where the compiler would inline them: it inlines a function that more than one
// call uses only while the function is small, and statements that make no code count (with 14 SDK_ASSERTs each,
// these are not inlined either). What made the original's bigger is not known; the pragma stands for it.
// REVISIT: the pragma stands for whatever made these functions too big to inline in the original (asserts in a
// debug macro? more statements?); remove it when found.
#pragma auto_inline off
// EVIDENCE: sets cellsName and hasCells (loadCells's name). Was func_0203e46c.
void Visual2dSprite::setCellsName(const H& h) {
    cellsName = h;
    hasCells = 1;
}

// EVIDENCE: sets charsName and hasChars (loadChars's name). Was func_0203e450.
void Visual2dSprite::setCharsName(const H& h) {
    hasChars = 1;
    charsName = h;
}

// EVIDENCE: sets paletteName and hasPalette (loadPalette's name). Was func_0203e434.
void Visual2dSprite::setPaletteName(const H& h) {
    hasPalette = 1;
    paletteName = h;
}

#pragma auto_inline reset

void Unk_020f35e0::func_0203e19c(BOOL show, int a, u8 b) {
    if (show) {
        if (unk_30) {
            return;
        }
        graphicsManager->setSpritePalette(Visual2dSprite::H("FrontEnd/cell/loading"), 0);
        Visual2dSprite* s1 = new (spritePool) Visual2dSprite();
        s1->setCellsName(Visual2dSprite::H("FrontEnd/cell/loading"));
        s1->setCharsName(Visual2dSprite::H("FrontEnd/cell/loading"));
        s1->setPaletteName(Visual2dSprite::H("FrontEnd/cell/loading"));
        s1->x = 0x60000;
        s1->y = 0x80000;
        s1->screen = 0;
        s1->depth = 0;
        s1->unk_10 = 1;
        s1->animated = 0;
        s1->cell = 0;
        Visual2dSprite* s2 = 0;
        NetworkLink* c = Unk_020ffc5c_get();
        if (networkGame->inNetworkGame != 0 && c->getLinkLevel() != 0) {
            s2 = new (spritePool) Visual2dSprite();
            s2->setCellsName(Visual2dSprite::H("FrontEnd/cell/loading"));
            s2->setCharsName(Visual2dSprite::H("FrontEnd/cell/loading"));
            s2->setPaletteName(Visual2dSprite::H("FrontEnd/cell/loading"));
            s2->x = 0x78000;
            s2->y = 0xa4000;
            s2->screen = 0;
            s2->depth = 0;
            s2->unk_10 = 1;
            s16 v = c->getLinkLevel() + 10;
            s2->animated = 0;
            s2->cell = v;
        }
        Visual2dSprite* s[2] = {s1, s2};
        unk_30 = 1;
        graphicsManager->vf50(s, 2, a, b);
    } else {
        unk_30 = 0;
        graphicsManager->vf50(0, 0, 0, 1);
        graphicsManager->clearSpritePalette(0);
    }
}

void Unk_020f35e0::func_0203e164() {
    u32 t = (u32)(OS_GetTick() & 0xffffffff);
    unk_38 = t;
    unk_34 = t;
    func_0203e140();
}

void Unk_020f35e0::func_0203e140() {
    unk_0C.func_0205d388(unk_38);
    unk_20.func_0205d338(unk_34);
}

void Unk_020f35e0::func_0203e0f4() {
    if (unk_3C & 1) {
        FS_UnloadOverlay(0, OVERLAY_ID(3));
    }
    if (!(unk_3C & 2)) {
        FS_LoadOverlay(0, OVERLAY_ID(2));
    }
    unk_3C = 2;
}

void Unk_020f35e0::func_0203e0a8() {
    if (unk_3C & 2) {
        FS_UnloadOverlay(0, OVERLAY_ID(2));
    }
    if (!(unk_3C & 1)) {
        FS_LoadOverlay(0, OVERLAY_ID(3));
    }
    unk_3C = 1;
}

s32 Unk_020f35e0::func_0203e0a0() {
    return unk_40;
}

void Unk_020f35e0::func_0203df64() {
    Unk_020dd150* f = data_020f5720->vf0("raw:sku.bin", 1);
    if (f->vf2()) {
        u32 n = f->vf6();
        if (n > 8) {
            n = 8;
        }
        char* buf = new char[n + 1];
        f->vf3(buf, n);
        buf[n] = 0;
        f->vf5();
        BOOL found = TRUE;
        if (strcmp(buf, "eu") == 0) {
            unk_40 = 0;
        } else if (strcmp(buf, "us") == 0) {
            unk_40 = 1;
        } else {
            found = FALSE;
        }
        if (!found) {
            unk_40 = 0;
        }
        delete[] buf;
    }
    delete f;
}
