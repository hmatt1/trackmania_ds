// 0x0209763c..0x02097eb0 (.text), 0x020e1a90..0x020e1afc (.data): one translation unit, Thumb.
//
// SaveScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x55): the screen shown while
// the save tables are written, read or deleted ("savescreen", "Saving", "Deleting", "ErrorSaveFailed",
// "ErrorLoadFailed", "SaveCorrupt"). saveScreenStart sets which job it does (job) and where it goes afterwards
// (nextState, nextMode). The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "game_state.h"
#include "state_machine.h"
#include "save_tables.h"
#include "application.h"
#include "graphics_manager.h"
#include "menus/ui_nodes.h"
#include "brightness_fade.h"
#include "race_state_machine.h"

// ---- what the unit uses from elsewhere ----

extern "C" TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                                       fx32 width);
extern SoundSystemBase* soundSystem;

// ---- the unit ----

// EVIDENCE: SaveScreen: state 0x55 on the "savescreen" layer, shown while saveTables are loaded, saved or erased or a
//   track written ("Saving", "Deleting", "ErrorSaveFailed", "ErrorLoadFailed", "SaveCorrupt"); saveScreenStart
//   and saveScreenShowResult set it up. Was Unk_02097e6c.
struct SaveScreen : GameState {
    s32 nextState;  // the object to switch to when done. EVIDENCE. Was unk_10.
    s32 job;  // the job: 0 load, 1 save, 2 write the track and save, 3 erase, 4 check storage, 5 show a result. EVIDENCE. Was unk_14.
    s32 nextMode;  // 3: switch with setNextState, else switchMode(nextMode, nextState, 1). EVIDENCE. Was unk_18.
    s32 unk_1C;
    s32 step;  // update's state (0 show, 1 work, 2 wait, 3 result, 4/5 error, 6 fade out). EVIDENCE. Was unk_20.
    s32 frames;  // frames in the state. EVIDENCE. Was unk_24.
    s32 result;  // the job's result (0 OK, 1 save failed, 2 load failed, 3 corrupt). EVIDENCE. Was unk_28.
    RefPtr<Menu> menu;  // EVIDENCE: the Menu with the job's or error's text. Was unk_2C.
    RefPtr<Layer> layer;  // EVIDENCE: the "savescreen" layer. Was unk_30.
    // EVIDENCE: layer 0's visible at enter (which then hides layers 0 and 1); leave gives it back to both. Was unk_34,
    //   then savedLayerFlag.
    u8 savedLayerVisible;
    u8 savedMainOnBottom;  // EVIDENCE: graphicsManager->isMainOnBottom() at enter, set again by leave. Was unk_35.

    SaveScreen();
    virtual ~SaveScreen();
    virtual void enter(int prevState);
    virtual void update(int frames_);
    virtual void leave(int nextState_);
};

SaveScreen::SaveScreen()
    : GameState(0x55, -1), nextState(0x98), job(0), nextMode(3), step(1), frames(0), result(0), savedLayerVisible(0),
      savedMainOnBottom(0) {
}

SaveScreen::~SaveScreen() {
}

void SaveScreen::enter(int prevState) {
    savedMainOnBottom = graphicsManager->isMainOnBottom();
    cardBackup->setBusy(1);
    SaveTables* tables = saveTables;
    RefPtr<Layer> layer0 = application->getLayer(0);
    RefPtr<Layer> layer1 = application->getLayer(1);
    savedLayerVisible = layer0->visible;
    layer0->visible = 0;
    if (layer1) {
        layer1->visible = 0;
    }
    layer = new Layer(NameId<LayerNames>("savescreen"), 0, 0x80);
    if (job == 1 && !tables->needsSavingMessage()) {
        result = tables->save();
        step = 3;
        return;
    }
    if (job == 5) {
        step = 3;
    } else {
        step = 0;
    }
    graphicsManager->setMainOnBottom(0);
}

void SaveScreen::update(int frames_) {
    s32 choice;
    if (menu) {
        choice = menu->update();
    } else {
        choice = -1;
    }
    frames++;
    switch (step) {
    case 0: {
        menu = new Menu(layer, 1);
        const char* text = 0;
        switch (job) {
        case 0:
            break;
        case 1:
            text = "Saving";
            break;
        case 2:
            text = "Saving";
            break;
        case 3:
            text = "Deleting";
            break;
        case 4:
            break;
        }
        if (text) {
            menu->addNode(makeTextByName(uiFactory, text, 0x80000, 0x60000, 0, 1, 1, 0xf2000));
        }
        if (job != 4) {
            application->showLoadingScreen(TRUE, 6, 1);
        }
        brightnessFadeTo(brightnessFade, 0, 0x3f, 0x3f, 0xf6);
        frames = 0;
        step = 1;
        result = 0;
        return;
    }
    case 1: {
        if (frames < 30) {
            return;
        }
        SaveTables* tables = saveTables;
        switch (job) {
        case 0:
            result = tables->load();
            step = 3;
            return;
        case 1:
            result = tables->save();
            step = 2;
            return;
        case 2:
            result = savedTracks->writeTrack();
            if (result == 0) {
                result = tables->save();
            }
            step = 2;
            return;
        case 3:
            result = tables->erase();
            step = 2;
            return;
        case 4:
            if (!tables->canReadStorage()) {
                result = 2;
            } else {
                result = 0;
            }
            step = 3;
            return;
        }
        return;
    }
    case 2:
        if (frames >= 60) {
            step = 3;
        }
        return;
    case 3: {
        if (job != 4 && job != 5) {
            application->showLoadingScreen(FALSE, 0, 1);
        }
        if (result == 0) {
            brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
            step = 6;
            return;
        }
        const char* text = 0;
        switch (result) {
        case 1:
            text = "ErrorSaveFailed";
            break;
        case 2:
            text = "ErrorLoadFailed";
            break;
        case 3:
            text = "SaveCorrupt";
            break;
        }
        cardBackup->setBusy(0);
        brightnessFadeToNormal(brightnessFade, 0x10, 0x10, 0xf6);
        UiFactory* fonts = uiFactory;
        menu = new Menu(layer, 1);
        menu->addNode(makeTextByName(fonts, text, 0x80000, 0x60000, 0, 1, 1, 0xf2000));
        if (result == 3) {
            Ptr<MenuNode> n = new MenuNode(0, 0, 0x100000, 0xc0000, 0);
            menu->addNode(n);
            step = 5;
        } else {
            soundSystem->stopAll(0);
            step = 4;
        }
        return;
    }
    case 5:
        if (choice == 0) {
            job = 1;
            step = 0;
        }
        return;
    case 6:
        if (brightnessFade->fading) {
            return;
        }
        if (nextMode == 3) {
            stateMachine->setNextState(nextState);
        } else {
            switchMode(nextMode, nextState, 1);
        }
        return;
    }
}

void SaveScreen::leave(int nextState_) {
    cardBackup->setBusy(0);
    menu = 0;
    layer = 0;
    graphicsManager->setMainOnBottom(savedMainOnBottom);
    RefPtr<Layer> layer0 = application->getLayer(0);
    RefPtr<Layer> layer1 = application->getLayer(1);
    layer0->visible = savedLayerVisible;
    if (layer1) {
        layer1->visible = savedLayerVisible;
    }
}

// EVIDENCE: saveScreenStart: sets SaveScreen's nextState, job and nextMode, and goes to 0x55 when now. Was
//   func_0209763c.
extern "C" void saveScreenStart(s32 next, s32 job, BOOL now, s32 how) {
    SaveScreen* screen = (SaveScreen*)stateMachine->getState(0x55);
    screen->nextState = next;
    screen->job = job;
    screen->nextMode = how;
    if (now) {
        stateMachine->setNextState(0x55);
    }
}

