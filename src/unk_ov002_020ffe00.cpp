// Overlay 2, 0x020ffe00..0x021019d8 (.text), 0x0212c740..0x0212c870 (.data): one translation unit, all ARM code.
//
// PauseScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x50), derived from
// MenuScreen (src/unk_020bb914.h): the pause screen. Its items depend on the game mode (raceSetup->mode):
// "ResumeMsg", "RetireMsg", "DropOutMsg", "RestartRaceMsg", "EditorMsg", "ChangeTrackMsg", "SkipTrackMsg",
// "QuitMsg" (which asks "QuitConfirmMsg" on screen 0x51 first). In a network race (networkGame->inNetworkGame) the
// players' pauses are kept in step. The functions come in the reverse of their order here, after the destructor's
// copies. See docs/2026-12-10_object_ov002_020ffe00_notes.md. Names are placeholders except where the code shows
// what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_020ffc58.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042aa4.h"
#include "unk_020f35d0.h"
#include "unk_020935ac.h"
#include "unk_020f35ec.h"
#include "unk_020ffc44.h"
#include "unk_020e54c0.h"
#include "unk_020ded30.h"
#include "unk_02046e5c.h"
#include "unk_0203df5c.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's singleton carAudio (0x318 bytes, constructor 0x02119484), as src/unk_020bdbf0.cpp has it.
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// Overlay 2's race object raceTrack; nothing of it is read here.
struct RaceTrack;

// data_020ffca4 (0x48 bytes, constructor 0x020a79ac), as src/unk_020bdbf0.cpp has it.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// Two of the classes 0x02042b70 creates (src/unk_02042a10.cpp): only the functions this file calls.
struct NetworkRace {
    void retire();
};
struct HotSeatRace {
    void func_020b28b8();
};

// The object of index 0x56 (one of the classes 0x02042b70 creates); only the two bytes used here are known.
// REVISIT: src/unk_020bdbf0.cpp has the same class as Unk_020bdbf0_56 (unk_E6 only); not joined in a header.
struct Unk_ov002_0210199c_56 {
    u8 unk_00[0xe5];
    u8 testDriving;  // See src/unk_020986dc.cpp. Was unk_E5.
    u8 endTestDrive;  // See src/unk_020986dc.cpp. Was unk_E6.
};

struct UiSpriteTable;

extern "C" {
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern Unk_020a79ac* data_020ffca4;
extern UiSpriteTable* uiSpriteTable;
extern SoundSystemBase* soundSystem;

BOOL raceSetupHasShuffledTrackLeft(RaceSetup* p);
void func_020a76c8(Unk_020a79ac* p);
void audioManagerFadeOutAll(AudioManager* p, s32 id);
MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeBButton(UiSpriteTable* p, int i);
// REVISIT: as in src/unk_020bdbf0.cpp (src/unk_0208a960.h, Unk_ptrFrom); its real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);

void func_020bd640(u8 a);
void func_020bd664(u8 a, u8 b);
u8 func_020bd698();
void func_020bd6c0(const char* s);
void func_020bd6f4(u8 a);
void func_020bd718(const char* s);
void func_020bd744(u8 a);

void func_ov002_02115c18(RaceTrack* p);
void func_ov002_02115bac(RaceTrack* p);
void raceTrackRestart(RaceTrack* p, int a);
void raceHudShowTop(RaceHud* p);
void raceHudShowBottom(RaceHud* p);
void raceHudHideTop(RaceHud* p);
void raceHudHideBottom(RaceHud* p);
void raceHudUpdateNetIcon(RaceHud* p);
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c);
void carAudioFadeOut(CarAudio* p, int a);
void carAudioFadeIn(CarAudio* p, int a);
}

// ---- the unit ----

// EVIDENCE: the race's pause menu: "PauseMsg" title, "ResumeMsg", "RetireMsg", "RestartRaceMsg", "QuitMsg", ...;
//   RaceState::update opens it (state 0x50) on START (inputDevice->isPressed(8)). Was Unk_ov002_0210199c.
struct PauseScreen : MenuScreen {
    u32 chosenItem;      // the item chosen (onItemChosen). EVIDENCE: kept for runConfirmedItem after the dialog. Was unk_B4.
    u8 editorItems;      // from TrackEditor (index 0x56; mode 7). EVIDENCE: when set the items have "RestartRaceMsg"
                         //   and "EditorMsg". Was unk_B8.
    u8 backPressed;      // EVIDENCE: set by onBack; updateScreen then resumes. Was unk_B9.
    u8 topWasShown;      // EVIDENCE: raceHud->topShown when the screen opened; resumeRace shows it again. Was unk_BA.
    u8 bottomWasShown;   // EVIDENCE: raceHud->bottomShown, the same. Was unk_BB.
    // NOTE: network race: set when this player's pause is the one kept (makeItems), cleared by resumeRace.
    u8 unk_BC;
    u8 networkLost;      // the network game was left. EVIDENCE: set when networkLink->func_02095484() fails;
                         //   updateScreen then leaves for screen 60. Was unk_BD.

    PauseScreen();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_020ced8c.cpp.
    virtual ~PauseScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);

    // EVIDENCE: the item functions: changeTrack leaves for the track list of the mode (100..104; in mode 2 it is
    //   "RetireMsg": back to the race and NetworkRace's func_020a7a5c); restartRace runs raceTrackRestart and shows
    //   the HUD; resumeRace hides the menus and shows the HUD as it was; runItem runs an item that stays (onItemChosen)
    //   and runConfirmedItem one confirmed on the yes/no dialog (screen 0x51). Were func_ov002_020ffe90,
    //   func_ov002_020fff9c, func_ov002_02100268, func_ov002_02100884, func_ov002_021004ac.
    void changeTrack();
    void restartRace();
    void resumeRace();
    void runConfirmedItem(u32 i);
    void runItem(u32 i);

    // Leaves the pause screen for screen `next` (0x020935ac).
    // EVIDENCE: exitPause: renamed so as not to hide GameState::leave (vf5), the slot's new name. Was leave.
    void exitPause(s32 next) {
        if (prevScreen == 0x56) {
            stateMachine->getState(prevScreen)->leave(5);
        }
        audioManager->unk_2C[1] = 1;
        switchMode(0, next, 1);
    }

    // FALSE while another player's pause is still on (a network race).
    BOOL ready() {
        BOOL ok = TRUE;
        NetworkGame* g = networkGame;
        if (g->inNetworkGame) {
            if (unk_BC || !g->anyPaused) {
                g->resume();
            } else {
                ok = FALSE;
            }
        }
        return ok;
    }
};

PauseScreen::PauseScreen() : MenuScreen(0x50) {
    chosenItem = 0;
    backPressed = 0;
    topWasShown = 0;
    bottomWasShown = 0;
    networkLost = 0;
}

void PauseScreen::enter(int arg) {
    graphicsManager->setWaitForVBlank(1);
    unk_18 = 0;
    if (arg == 0x51) {
        if (func_020bd698()) {
            runConfirmedItem(chosenItem);
            return;
        }
    } else {
        RaceHud* r = raceHud;
        topWasShown = r->topShown;
        bottomWasShown = r->bottomShown;
        raceHudHideTop(r);
        raceHudHideBottom(r);
        graphicsManager->paused = 1;
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeOut(carAudio, 30);
        if (data_020ffca4 == 0) {
            data_020ffca4 = new Unk_020a79ac();
        }
        func_020a76c8(data_020ffca4);
        if (raceSetup->mode == 7) {
            editorItems = ((Unk_ov002_0210199c_56*)stateMachine->getState(0x56))->testDriving;
            unk_18 = 1;
        }
        unk_BC = 0;
    }
    raceHudSetMenuOpen(raceHud, 1, 0, 1);
    MenuScreen::enter(arg);
    chosenItem = 0;
    networkLost = 0;
    backPressed = 0;
}

void PauseScreen::leave(int arg) {
    if (arg == 0x51) {
        func_020bd718("PauseMsg");
        func_020bd744(1);
        func_020bd6c0("QuitConfirmMsg");
        func_020bd6f4(1);
        func_020bd640(0);
        BOOL restart = (prevScreen == 0x29 && chosenItem == 1) || (prevScreen == 0x27 && chosenItem == 1);
        func_020bd664(!restart, raceSetup->mode == 7);
    } else {
        if (arg == 0x56) {
            raceHudSetMenuOpen(raceHud, 0, 1, 0);
        } else {
            raceHudSetMenuOpen(raceHud, 0, 0, 1);
        }
        graphicsManager->paused = 0;
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeIn(carAudio, 30);
    }
    MenuScreen::leave(arg);
    graphicsManager->setWaitForVBlank(0);
}

void PauseScreen::updateScreen(int arg) {
    BOOL check;
    NetworkGame* g = networkGame;
    if (g->inNetworkGame) {
        g->receiveMessages(arg);
        g->sendUpdate(arg);
        raceHudUpdateNetIcon(raceHud);
        if (!unk_BC && !g->anyPaused) {
            resumeRace();
            goTo(prevScreen, 0, 0, 0, 1);
        }
        if (!networkLink->isConnected()) {
            brightnessFadeToWhite(brightnessFade, 63, 63, 246);
            audioManagerFadeOutAll(audioManager, 0xc00);
            networkLost = 1;
        }
        check = unk_BC;
    } else {
        check = TRUE;
    }
    if (networkLost) {
        if (!brightnessFade->fading) {
            NetworkGame* g = networkGame;
            g->unk_B3 = 0;
            g->downloadPlay = 0;
            g->inNetworkGame = 0;
            networkLink->end(0);
            audioManager->unk_2C[1] = 1;
            switchMode(0, 60, 1);
        }
        return;
    }
    MenuScreen::updateScreen(arg);
    if (check && (inputDevice->isPressed(8) || inputDevice->isPressed(2) || backPressed)) {
        soundSystem->play(uiFactory->selectSound);
        resumeRace();
        goTo(prevScreen, 0, 0, 0, 1);
    }
    backPressed = 0;
}

void PauseScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    MenuScreen::makeMenus(a, b);
    Unk_0203fb84_T<MenuNode> t = makeFittedTextByName(uiSpriteTable, "PauseMsg");
    a.ptr->addNode(func_0208f868(t.ptr));
    BOOL show = TRUE;
    RaceSetup* s = raceSetup;
    if (networkGame->inNetworkGame && !unk_BC) {
        show = FALSE;
    }
    if (show) {
        if (s->mode != 7 && s->mode != 6) {
            func_020b9428().ptr->addNode(makeBButton(uiSpriteTable, 141));
        } else {
            func_020b9428().ptr->addNode(makeBButton(uiSpriteTable, 25));
        }
    } else if (unk_28) {
        unk_28->setVisible(0);
    }
}

void PauseScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    s32 resume;
    s32 next;
    NetworkGame* g = networkGame;
    if (g->inNetworkGame) {
        if (!g->anyPaused || unk_BC) {
            resume = prevScreen;
            selected = 0;
            unk_BC = 1;
            g->pause();
        } else {
            selected = 2;
            unk_BC = 0;
            resume = 0x98;
        }
    }
    switch (raceSetup->mode) {
    case 2:
        items->push_back(Unk_020bb9d0("ResumeMsg", resume, 0, 0));
        items->push_back(Unk_020bb9d0("RetireMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 3;
        p->unk_18 = FX32_CONST(26);
        p->unk_1C = FX32_CONST(36);
        break;
    case 4:
    case 5:
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("DropOutMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 3;
        p->unk_18 = FX32_CONST(26);
        p->unk_1C = FX32_CONST(36);
        break;
    case 6:
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("EditorMsg", prevScreen, 0, 0));
        p->unk_10 = 3;
        p->unk_18 = FX32_CONST(26);
        p->unk_1C = FX32_CONST(36);
        break;
    case 7:
        if (editorItems) {
            items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
            items->push_back(Unk_020bb9d0("RestartRaceMsg", prevScreen, 0, 0));
            items->push_back(Unk_020bb9d0("EditorMsg", prevScreen, 2, 0));
            items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 2, 0));
            items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 2, 0));
        } else {
            items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
            items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 2, 0));
            items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 2, 0));
        }
        p->unk_10 = 5;
        p->unk_18 = FX32_CONST(18);
        p->unk_1C = FX32_CONST(30);
        break;
    case 1:
        next = raceSetup->difficulty == 6 ? 0x57 : 0x58;
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", next, 0, 0));
        items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 4;
        p->unk_18 = FX32_CONST(24);
        p->unk_1C = FX32_CONST(37);
        break;
    case 3:
        next = 0x98;
        if (raceSetupHasShuffledTrackLeft(raceSetup)) {
            next = 0x51;
        }
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", 0x58, 0, 0));
        items->push_back(Unk_020bb9d0("SkipTrackMsg", next, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 4;
        p->unk_18 = FX32_CONST(24);
        p->unk_1C = FX32_CONST(37);
        break;
    case 8:
    default:
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 4;
        p->unk_18 = FX32_CONST(24);
        p->unk_1C = FX32_CONST(37);
        break;
    }
}

BOOL PauseScreen::onItemChosen(u32 i) {
    chosenItem = i;
    runItem(i);
    return 1;
}

BOOL PauseScreen::onBack() {
    backPressed = 1;
    return 0;
}

void PauseScreen::runItem(u32 i) {
    switch (raceSetup->mode) {
    case 2:
        if (i == 0) {
            resumeRace();
        }
        break;
    case 4:
    case 5:
        if (i == 0) {
            resumeRace();
        }
        break;
    case 6:
        if (i == 0) {
            resumeRace();
        } else if (i == 1) {
            restartRace();
        } else if (i == 2) {
            ((Unk_ov002_0210199c_56*)stateMachine->getState(0x56))->endTestDrive = 1;
            goTo(0x56, 2, 0, 0, 1);
        }
        break;
    case 7:
        if (i == 0) {
            resumeRace();
        } else if (editorItems && i == 1) {
            restartRace();
        } else if (editorItems && i == 2) {
            ((Unk_ov002_0210199c_56*)stateMachine->getState(0x56))->endTestDrive = 1;
            goTo(0x56, 2, 0, 0, 1);
        }
        break;
    case 8:
    default:
        if (i == 0) {
            resumeRace();
        } else if (i == 1) {
            restartRace();
        }
        break;
    }
}

void PauseScreen::runConfirmedItem(u32 i) {
    switch (raceSetup->mode) {
    case 2:
        if (i == 1) {
            changeTrack();
        } else if (i == 2) {
            NetworkGame* g = networkGame;
            g->unk_B3 = 0;
            g->downloadPlay = 0;
            g->inNetworkGame = 0;
            s32 next = 5;
            networkLink->end(0);
            if (wirelessLayer->isMultiBootChild()) {
                next = 63;
            }
            exitPause(next);
        }
        break;
    case 4:
    case 5:
        if (i == 1) {
            HotSeatRace* s = (HotSeatRace*)stateMachine->getState(0x29);
            if (s) {
                s->func_020b28b8();
            }
            resumeRace();
            stateMachine->setNextState(prevScreen);
        } else if (i == 2) {
            exitPause(5);
        }
        break;
    case 6:
        if (i == 3) {
            exitPause(5);
        }
        break;
    case 7:
        if (editorItems) {
            if (i == 3) {
                changeTrack();
            } else if (i == 4) {
                exitPause(5);
            }
        } else {
            if (i == 1) {
                changeTrack();
            } else if (i == 2) {
                exitPause(5);
            }
        }
        break;
    case 3:
        if (i == 2) {
            audioManager->unk_2C[1] = 1;
            switchMode(1, 0x59, 1);
        }
        if (i == 3) {
            exitPause(5);
        }
        break;
    case 8:
    default:
        if (i == 2) {
            changeTrack();
        } else if (i == 3) {
            exitPause(5);
        }
        break;
    }
}

void PauseScreen::resumeRace() {
    if (!ready()) {
        return;
    }
    if (func_020ba594().ptr) {
        func_020ba594().ptr->removeAllNodes();
    }
    if (func_020b9428().ptr) {
        func_020b9428().ptr->removeAllNodes();
    }
    Unk_0203fb84_T<Layer> layer = application->getLayer(0);
    RaceHud* r = raceHud;
    if (topWasShown) {
        raceHudShowTop(r);
    }
    if (bottomWasShown) {
        raceHudShowBottom(r);
    }
    unk_BC = 0;
}

void PauseScreen::restartRace() {
    if (!ready()) {
        return;
    }
    func_ov002_02115c18(raceTrack);
    raceTrackRestart(raceTrack, 1);
    if (func_020ba594().ptr) {
        func_020ba594().ptr->removeAllNodes();
    }
    if (func_020b9428().ptr) {
        func_020b9428().ptr->removeAllNodes();
    }
    s32 mode = raceSetup->mode;
    if (mode == 1 || mode == 3) {
        if (raceSetup->difficulty == 6) {
            RaceHud* r = raceHud;
            raceHudShowTop(r);
            raceHudShowBottom(r);
            func_ov002_02115bac(raceTrack);
        }
        return;
    }
    if (mode != 6) {
        func_ov002_02115bac(raceTrack);
    }
    Unk_0203fb84_T<Layer> layer = application->getLayer(0);
    RaceHud* r = raceHud;
    if (topWasShown) {
        raceHudShowTop(r);
    }
    if (bottomWasShown) {
        raceHudShowBottom(r);
    }
}

void PauseScreen::changeTrack() {
    s32 next;
    RaceSetup* s = raceSetup;
    s32 mode = s->mode;
    s32 kind = s->difficulty;
    switch (mode) {
    case 1:
        next = kind == 6 ? 104 : 100;
        break;
    case 7:
        next = 101;
        break;
    case 8:
        next = kind == 6 ? 104 : 102;
        break;
    case 2: {
        resumeRace();
        stateMachine->setNextState(prevScreen);
        NetworkRace* r = (NetworkRace*)stateMachine->getState(0x27);
        if (r) {
            r->retire();
        }
        return;
    }
    default:
        next = 5;
        break;
    }
    exitPause(next);
}

const char* PauseScreen::topScreenBackground() {
    return raceSetup->mode == 6 ? "Editor/Screen/PauseTopBG" : 0;
}

const char* PauseScreen::topScreenPalette() {
    return raceSetup->mode == 6 ? "Editor/Screen/help_all" : 0;
}
