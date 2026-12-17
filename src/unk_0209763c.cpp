// 0x0209763c..0x02097eb0 (.text), 0x020e1a90..0x020e1afc (.data): one translation unit, Thumb.
//
// Unk_02097e6c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x55): the screen shown while
// the save tables are written, read or deleted ("savescreen", "Saving", "Deleting", "ErrorSaveFailed",
// "ErrorLoadFailed", "SaveCorrupt"). func_0209763c sets which job it does (unk_14) and where it goes afterwards
// (unk_10, unk_18). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02042750.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_0208a960.h"
#include "unk_020ffc44.h"
#include "unk_020935ac.h"

// ---- what the unit uses from elsewhere ----

extern "C" TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                                       fx32 width);
extern SoundSystemBase* soundSystem;

// ---- the unit ----

struct Unk_02097e6c : GameState {
    s32 unk_10;  // the object to switch to when done
    s32 unk_14;  // the job: 0..5
    s32 unk_18;  // 3: switch with setNextState, else switchMode(unk_18, unk_10, 1)
    s32 unk_1C;
    s32 unk_20;  // the state
    s32 unk_24;  // frames in the state
    s32 unk_28;  // the job's result
    Unk_0203fb84_T<Menu> unk_2C;
    Unk_0203fb84_T<Layer> unk_30;
    u8 unk_34;
    u8 unk_35;

    Unk_02097e6c();
    virtual ~Unk_02097e6c();
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
};

Unk_02097e6c::Unk_02097e6c()
    : GameState(0x55, -1), unk_10(0x98), unk_14(0), unk_18(3), unk_20(1), unk_24(0), unk_28(0), unk_34(0),
      unk_35(0) {
}

Unk_02097e6c::~Unk_02097e6c() {
}

void Unk_02097e6c::enter(int arg) {
    unk_35 = graphicsManager->isMainOnBottom();
    cardBackup->setBusy(1);
    SaveTables* tables = saveTables;
    Unk_0203fb84_T<Layer> a = application->getLayer(0);
    Unk_0203fb84_T<Layer> b = application->getLayer(1);
    unk_34 = a->unk_2C;
    a->unk_2C = 0;
    if (b) {
        b->unk_2C = 0;
    }
    unk_30 = new Layer(NameId<Unk_020f35f8>("savescreen"), 0, 0x80);
    if (unk_14 == 1 && !tables->func_02041c78()) {
        unk_28 = tables->save();
        unk_20 = 3;
        return;
    }
    if (unk_14 == 5) {
        unk_20 = 3;
    } else {
        unk_20 = 0;
    }
    graphicsManager->setMainOnBottom(0);
}

void Unk_02097e6c::update(int arg) {
    s32 choice;
    if (unk_2C) {
        choice = unk_2C->update();
    } else {
        choice = -1;
    }
    unk_24++;
    switch (unk_20) {
    case 0: {
        unk_2C = new Menu(unk_30, 1);
        const char* s = 0;
        switch (unk_14) {
        case 0:
            break;
        case 1:
            s = "Saving";
            break;
        case 2:
            s = "Saving";
            break;
        case 3:
            s = "Deleting";
            break;
        case 4:
            break;
        }
        if (s) {
            unk_2C->addNode(makeTextByName(uiFactory, s, 0x80000, 0x60000, 0, 1, 1, 0xf2000));
        }
        if (unk_14 != 4) {
            application->showLoadingScreen(TRUE, 6, 1);
        }
        brightnessFadeTo(brightnessFade, 0, 0x3f, 0x3f, 0xf6);
        unk_24 = 0;
        unk_20 = 1;
        unk_28 = 0;
        return;
    }
    case 1: {
        if (unk_24 < 30) {
            return;
        }
        SaveTables* tables = saveTables;
        switch (unk_14) {
        case 0:
            unk_28 = tables->load();
            unk_20 = 3;
            return;
        case 1:
            unk_28 = tables->save();
            unk_20 = 2;
            return;
        case 2:
            unk_28 = savedTracks->writeTrack();
            if (unk_28 == 0) {
                unk_28 = tables->save();
            }
            unk_20 = 2;
            return;
        case 3:
            unk_28 = tables->erase();
            unk_20 = 2;
            return;
        case 4:
            if (!tables->canReadStorage()) {
                unk_28 = 2;
            } else {
                unk_28 = 0;
            }
            unk_20 = 3;
            return;
        }
        return;
    }
    case 2:
        if (unk_24 >= 60) {
            unk_20 = 3;
        }
        return;
    case 3: {
        if (unk_14 != 4 && unk_14 != 5) {
            application->showLoadingScreen(FALSE, 0, 1);
        }
        if (unk_28 == 0) {
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            unk_20 = 6;
            return;
        }
        const char* s = 0;
        switch (unk_28) {
        case 1:
            s = "ErrorSaveFailed";
            break;
        case 2:
            s = "ErrorLoadFailed";
            break;
        case 3:
            s = "SaveCorrupt";
            break;
        }
        cardBackup->setBusy(0);
        brightnessFadeToNormal(brightnessFade, 0x10, 0x10, 0xf6);
        UiFactory* fonts = uiFactory;
        unk_2C = new Menu(unk_30, 1);
        unk_2C->addNode(makeTextByName(fonts, s, 0x80000, 0x60000, 0, 1, 1, 0xf2000));
        if (unk_28 == 3) {
            Unk_Ptr<MenuNode> n = new MenuNode(0, 0, 0x100000, 0xc0000, 0);
            unk_2C->addNode(n);
            unk_20 = 5;
        } else {
            soundSystem->stopAll(0);
            unk_20 = 4;
        }
        return;
    }
    case 5:
        if (choice == 0) {
            unk_14 = 1;
            unk_20 = 0;
        }
        return;
    case 6:
        if (brightnessFade->fading) {
            return;
        }
        if (unk_18 == 3) {
            stateMachine->setNextState(unk_10);
        } else {
            switchMode(unk_18, unk_10, 1);
        }
        return;
    }
}

void Unk_02097e6c::leave(int arg) {
    cardBackup->setBusy(0);
    unk_2C = 0;
    unk_30 = 0;
    graphicsManager->setMainOnBottom(unk_35);
    Unk_0203fb84_T<Layer> a = application->getLayer(0);
    Unk_0203fb84_T<Layer> b = application->getLayer(1);
    a->unk_2C = unk_34;
    if (b) {
        b->unk_2C = unk_34;
    }
}

extern "C" void func_0209763c(s32 next, s32 job, BOOL now, s32 how) {
    Unk_02097e6c* p = (Unk_02097e6c*)stateMachine->getState(0x55);
    p->unk_10 = next;
    p->unk_14 = job;
    p->unk_18 = how;
    if (now) {
        stateMachine->setNextState(0x55);
    }
}
