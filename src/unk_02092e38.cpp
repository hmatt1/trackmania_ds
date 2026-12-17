// 0x02092e38..0x02093408 (.text), 0x020e1450..0x020e146c (.data): one translation unit. All of it is ARM code. Its
// .bss is empty in the ROM (0x020ffc54): its copies of three tag tables' s_instance are dropped by the link.
//
// Unk_02093408, the first of the three objects behind Unk_02091eb0's interface (src/unk_02091d48.cpp, its vtable in
// src/unk_02091efc.cpp). Its vf0 sets the screens and the sound up from the save tables' record and creates two of
// overlay 2's singletons and VehicleAndTrackNames (vehicleAndTrackNames); its vf1 deletes them, releases the 11th resource table's
// entries and empties three tag tables. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#define UNK_020069B8_NO_FUNC_02044DB4
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_02046e5c.h"
#include "unk_020ded30.h"
#include "unk_020f35d0.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>

#include "unk_020923ac.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceSetup;
extern "C" RaceSetup* raceSetup;

// The save tables' record of the current profile (SaveTables::tables[profile * 3]); only what this file reads.
// REVISIT: which of the SaveTable classes this is is not known; the fields are read through a cast (as in
// src/unk_02091efc.cpp).
struct Unk_02093194_Rec {
    u8 unk_00[0x23];
    u8 unk_23;
    u8 unk_24;
    u8 unk_25[2];
    u8 unk_27;
    s32 unk_28;
};

struct Unk_020e061c_I {
    virtual void vf0(int a);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};
extern "C" Unk_020e061c_I* data_020ffc48;

// src/unk_02006600.cpp has its functions.
struct VehicleAndTrackNames {
    u8 unk_00[0x18];
    VehicleAndTrackNames();
    ~VehicleAndTrackNames();
};

struct BackgroundFader {
    virtual ~BackgroundFader();
    u8 unk_04[0x34];
    BackgroundFader();
};

struct Unk_027e0c00 {
    u8 unk_00[0x44];
    Unk_027e0c00();
    // REVISIT: declared only so that delete tests the pointer first, as the ROM does (with none, it does not).
    ~Unk_027e0c00() {}
};

extern "C" {
extern VehicleAndTrackNames* vehicleAndTrackNames;
extern BackgroundFader* backgroundFader;
extern Unk_027e0c00* data_027e0c00;

void audioManagerSetSoundsOn(AudioManager* self, u8 enable, fx32 fadeSeconds);
void audioManagerSetAmbientOn(AudioManager* self, u8 enable);
void audioManagerSetMusicOn(AudioManager* self, u8 enable, fx32 fadeSeconds, s32 track);
void audioManagerUnloadSounds(AudioManager* self);
void audioManagerLoadMenuSounds(AudioManager* self);
// REVISIT: src/unk_0203d16c.cpp defines it with no parameter (it is empty); the ROM passes audioManager here.
void func_0203d938(AudioManager* self);
void raceSetupReset(RaceSetup* p);
}

// ---- the unit ----

// Rumble (data_020ffc48) is used while this is set (src/unk_02091efc.cpp has its own).
u8 data_020e1450 = 1;

// The interface of Unk_02091eb0's objects (src/unk_02091efc.cpp).
struct Unk_02091eb0_Elem {
    u32 unk_04;

    Unk_02091eb0_Elem(u32 n) : unk_04(n) {}
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual ~Unk_02091eb0_Elem() {}
};

struct Unk_02093408 : Unk_02091eb0_Elem {
    Unk_02093408();
    virtual void vf0();
    virtual void vf1();
    // REVISIT: inline only for the order of its copies (as Unk_02092da0's in src/unk_02091efc.cpp).
    virtual ~Unk_02093408() {}
};

Unk_02093408::Unk_02093408() : Unk_02091eb0_Elem(0) {}

void Unk_02093408::vf0() {
    GraphicsManagerBase* g;
    SaveTables* tables;
    Unk_02093194_Rec* rec;
    data_020f35e0->func_0203e0a8();
    data_020f35e0->unk_44 = 0;
    g = graphicsManager;
    g->vf2(4);
    g->vf25(0);
    g->vf26(0);
    g->vf27(0);
    g->vf28(0);
    if (data_020e1450) {
        data_020ffc48->vf0(1);
    }
    func_0203d938(audioManager);
    func_0208a728(data_020ffbe0, 1);
    if (data_027e0c00 == 0) {
        data_027e0c00 = new Unk_027e0c00();
    }
    if (backgroundFader == 0) {
        backgroundFader = new BackgroundFader();
    }
    stateMachine->loadAll(1);
    audioManagerLoadMenuSounds(audioManager);
    tables = saveTables;
    if (tables->unk_01) {
        rec = (Unk_02093194_Rec*)tables->tables[tables->profile * 3].table;
        audioManagerSetSoundsOn(audioManager, rec->unk_24, 0);
        audioManagerSetMusicOn(audioManager, rec->unk_23, 0, 1);
        audioManagerSetAmbientOn(audioManager, rec->unk_27);
        s32 mode = 1;
        switch (rec->unk_28) {
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        }
        soundSystem->setSoundMode(mode);
    }
    raceSetupReset(raceSetup);
    if (vehicleAndTrackNames == 0) {
        vehicleAndTrackNames = new VehicleAndTrackNames();
    }
    data_020ffc5c->func_020953c0(0);
    data_020f3618->unk_B7 = 0;
}

void Unk_02093408::vf1() {
    delete backgroundFader;
    backgroundFader = 0;
    delete vehicleAndTrackNames;
    vehicleAndTrackNames = 0;
    stateMachine->unloadAll(1);
    delete data_027e0c00;
    data_027e0c00 = 0;
    func_0208a6e0(data_020ffbe0);
    audioManagerUnloadSounds(audioManager);
    data_020f35e0->func_0203e970();
    ResourceTable<ScriptTable>::func_releaseAll_b();
    graphicsManager->releaseAllModels();
    graphicsManager->releaseAllAnims();
    graphicsManager->releaseAll2d();
    func_clearTable<Unk_020f35f8>();
    func_clearTable<GraphicsNames>();
    func_clearTable<AnimNames>();
    data_020ffc48->vf3();
    if (data_020e1450) {
        data_020ffc48->vf1();
    }
    data_020f35e0->func_0203e490(TRUE, 0, 0);
}
