// Overlay 2, 0x020ffe00..0x021019d8 (.text), 0x0212c740..0x0212c870 (.data): one translation unit, all ARM code.
//
// PauseScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x50), derived from
// MenuScreen (src/menus/menu_screen.h): the pause screen. Its items depend on the game mode (raceSetup->mode):
// "ResumeMsg", "RetireMsg", "DropOutMsg", "RestartRaceMsg", "EditorMsg", "ChangeTrackMsg", "SkipTrackMsg",
// "QuitMsg" (which asks "QuitConfirmMsg" on screen 0x51 first). In a network race (networkGame->inNetworkGame) the
// players' pauses are kept in step. The functions come in the reverse of their order here, after the destructor's
// copies. See docs/2026-12-10_object_ov002_020ffe00_notes.md. Names are placeholders except where the code shows
// what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "race_setup.h"
#include "network_game.h"
#include "network_link.h"
#include "state_machine.h"
#include "audio_manager.h"
#include "race_state_machine.h"
#include "wireless_layer.h"
#include "brightness_fade.h"
#include "input.h"
#include "sound_system.h"
#include "graphics_manager.h"
#include "application.h"
#include "overlay2/ov002_race_hud.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's singleton carAudio (0x318 bytes, constructor 0x02119484), as src/menus/race_result_screens.cpp has it.
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// Overlay 2's race object raceTrack; nothing of it is read here.
struct RaceTrack;

// carRumble (0x48 bytes, constructor 0x020a79ac), as src/menus/race_result_screens.cpp has it.
struct CarRumble {
    u8 unk_00[0x48];
    CarRumble();
};

// Two of the classes 0x02042b70 creates (src/core/state_machine_states.cpp): only the functions this file calls.
struct NetworkRace {
    void retire();
};
struct HotSeatRace {
    void endTurn();
};

// The object of index 0x56 (one of the classes 0x02042b70 creates); only the two bytes used here are known.
// REVISIT: src/menus/race_result_screens.cpp has the same class as TrackEditorView (endTestDrive only); not joined in a header.
// EVIDENCE: a view of TrackEditor (index 0x56; testDriving, endTestDrive). Was Unk_ov002_0210199c_56.
struct TrackEditorView {
    u8 unk_00[0xe5];
    u8 testDriving;  // See src/editor/track_editor.cpp. Was unk_E5.
    u8 endTestDrive;  // See src/editor/track_editor.cpp. Was unk_E6.
};

struct UiSpriteTable;

extern "C" {
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern CarRumble* carRumble;
extern UiSpriteTable* uiSpriteTable;
extern SoundSystemBase* soundSystem;

BOOL raceSetupHasShuffledTrackLeft(RaceSetup* self);
void carRumbleStop(CarRumble* self);
void audioManagerFadeOutAll(AudioManager* p, s32 id);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
// REVISIT: as in src/menus/race_result_screens.cpp (src/menus/ui_nodes.h, PtrFrom); its real form is not known.
Ptr<MenuNode> toNodePtr(MenuNode* text);

void yesNoQuerySetEditorBackground(u8 editorBackground);
void yesNoQuerySetFadesWhite(u8 yesFadesWhite, u8 noFadesWhite);
u8 yesNoQueryAnsweredYes();
void yesNoQuerySetMessage(const char* text);
void yesNoQueryShowMessage(u8 showMessage);
void yesNoQuerySetTitle(const char* text);
void yesNoQueryShowTitle(u8 showTitle);

void raceTrackReleaseNearPieces(RaceTrack* self);
void raceTrackResetWithHud(RaceTrack* self);
void raceTrackRestart(RaceTrack* self, int toStart);
void raceHudShowTop(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void raceHudHideTop(RaceHud* race);
void raceHudHideBottom(RaceHud* self);
void raceHudUpdateNetIcon(RaceHud* self);
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop);
void carAudioFadeOut(CarAudio* self, int frames);
void carAudioFadeIn(CarAudio* self, int frames);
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
    // EVIDENCE: network race: makeItems sets it when this player pauses the game (no pause on yet: networkGame->pause())
    //   and clears it when another player's pause is on; then only the pauser gets the B button and can resume, the
    //   others wait for anyPaused to clear (ready, updateScreen). enter clears it (session 20261217-143041 f11243, not a
    //   network race). Network sessions: the host's START (20261217-180351 f30732) ran networkGame->pause() from makeItems
    //   (0x02100ac4) on the host only, the other console's pause screen showed Resume greyed; the client's START
    //   (-180352 f16508) the other way round, the host's Resume greyed. Was unk_BC.
    u8 ownsPause;
    u8 networkLost;      // the network game was left. EVIDENCE: set when networkLink->isConnected() fails;
                         //   updateScreen then leaves for screen 60. Was unk_BD.

    PauseScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~PauseScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);

    // EVIDENCE: the item functions: changeTrack leaves for the track list of the mode (100..104; in mode 2 it is
    //   "RetireMsg": back to the race and NetworkRace's retire); restartRace runs raceTrackRestart and shows
    //   the HUD; resumeRace hides the menus and shows the HUD as it was; runItem runs an item that stays (onItemChosen)
    //   and runConfirmedItem one confirmed on the yes/no dialog (screen 0x51). Were func_ov002_020ffe90,
    //   func_ov002_020fff9c, func_ov002_02100268, func_ov002_02100884, func_ov002_021004ac.
    //   Workbench session 20261217-122327 (StadiumA1, mode 1): "Restart" (item 1) chosen at f7070 -> onItemChosen ->
    //   runItem -> restartRace -> raceTrackReleaseNearPieces, raceTrackRestart; START at f7775 and f7843 -> enter;
    //   A on "Resume" (item 0) at f7808 -> runItem -> resumeRace; B at f7866 -> onBack, then updateScreen -> resumeRace.
    //   runConfirmedItem and changeTrack did not run.
    void changeTrack();
    void restartRace();
    void resumeRace();
    void runConfirmedItem(u32 item);
    void runItem(u32 item);

    // Leaves the pause screen for screen `next` (0x020935ac).
    // EVIDENCE: exitPause: renamed so as not to hide GameState::leave (vf5), the slot's new name. Was leave.
    void exitPause(s32 next) {
        if (prevScreen == 0x56) {
            stateMachine->getState(prevScreen)->leave(5);
        }
        audioManager->fullUnload = 1;
        switchMode(0, next, 1);
    }

    // FALSE while another player's pause is still on (a network race).
    BOOL ready() {
        BOOL ok = TRUE;
        NetworkGame* networkGame_ = networkGame;
        if (networkGame_->inNetworkGame) {
            if (ownsPause || !networkGame_->anyPaused) {
                networkGame_->resume();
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

void PauseScreen::enter(int prevState) {
    graphicsManager->setWaitForVBlank(1);
    setCellPalettes = 0;
    if (prevState == 0x51) {
        if (yesNoQueryAnsweredYes()) {
            runConfirmedItem(chosenItem);
            return;
        }
    } else {
        RaceHud* raceHud_ = raceHud;
        topWasShown = raceHud_->topShown;
        bottomWasShown = raceHud_->bottomShown;
        raceHudHideTop(raceHud_);
        raceHudHideBottom(raceHud_);
        graphicsManager->paused = 1;
        if (carAudio == 0) {
            carAudio = new CarAudio();
        }
        carAudioFadeOut(carAudio, 30);
        if (carRumble == 0) {
            carRumble = new CarRumble();
        }
        carRumbleStop(carRumble);
        if (raceSetup->mode == 7) {
            editorItems = ((TrackEditorView*)stateMachine->getState(0x56))->testDriving;
            setCellPalettes = 1;
        }
        ownsPause = 0;
    }
    raceHudSetMenuOpen(raceHud, 1, 0, 1);
    MenuScreen::enter(prevState);
    chosenItem = 0;
    networkLost = 0;
    backPressed = 0;
}

void PauseScreen::leave(int nextState) {
    if (nextState == 0x51) {
        yesNoQuerySetTitle("PauseMsg");
        yesNoQueryShowTitle(1);
        yesNoQuerySetMessage("QuitConfirmMsg");
        yesNoQueryShowMessage(1);
        yesNoQuerySetEditorBackground(0);
        BOOL restart = (prevScreen == 0x29 && chosenItem == 1) || (prevScreen == 0x27 && chosenItem == 1);
        yesNoQuerySetFadesWhite(!restart, raceSetup->mode == 7);
    } else {
        if (nextState == 0x56) {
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
    MenuScreen::leave(nextState);
    graphicsManager->setWaitForVBlank(0);
}

void PauseScreen::updateScreen(int frames) {
    BOOL check;
    NetworkGame* networkGame_ = networkGame;
    if (networkGame_->inNetworkGame) {
        networkGame_->receiveMessages(frames);
        networkGame_->sendUpdate(frames);
        raceHudUpdateNetIcon(raceHud);
        if (!ownsPause && !networkGame_->anyPaused) {
            resumeRace();
            goTo(prevScreen, 0, 0, 0, 1);
        }
        if (!networkLink->isConnected()) {
            brightnessFadeToWhite(brightnessFade, 63, 63, 246);
            audioManagerFadeOutAll(audioManager, 0xc00);
            networkLost = 1;
        }
        check = ownsPause;
    } else {
        check = TRUE;
    }
    if (networkLost) {
        if (!brightnessFade->fading) {
            NetworkGame* networkGame_ = networkGame;
            networkGame_->unk_B3 = 0;
            networkGame_->downloadPlay = 0;
            networkGame_->inNetworkGame = 0;
            networkLink->end(0);
            audioManager->fullUnload = 1;
            switchMode(0, 60, 1);
        }
        return;
    }
    MenuScreen::updateScreen(frames);
    if (check && (inputDevice->isPressed(8) || inputDevice->isPressed(2) || backPressed)) {
        soundSystem->play(uiFactory->selectSound);
        resumeRace();
        goTo(prevScreen, 0, 0, 0, 1);
    }
    backPressed = 0;
}

void PauseScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    RefPtr<MenuNode> message = makeFittedTextByName(uiSpriteTable, "PauseMsg");
    titleMenu_.ptr->addNode(toNodePtr(message.ptr));
    BOOL show = TRUE;
    RaceSetup* raceSetup_ = raceSetup;
    if (networkGame->inNetworkGame && !ownsPause) {
        show = FALSE;
    }
    if (show) {
        if (raceSetup_->mode != 7 && raceSetup_->mode != 6) {
            getItemMenu().ptr->addNode(makeBButton(uiSpriteTable, 141));
        } else {
            getItemMenu().ptr->addNode(makeBButton(uiSpriteTable, 25));
        }
    } else if (bButton) {
        bButton->setVisible(0);
    }
}

void PauseScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    s32 resume;
    s32 next;
    NetworkGame* game = networkGame;
    if (game->inNetworkGame) {
        if (!game->anyPaused || ownsPause) {
            resume = prevScreen;
            selected = 0;
            ownsPause = 1;
            game->pause();
        } else {
            selected = 2;
            ownsPause = 0;
            resume = 0x98;
        }
    }
    switch (raceSetup->mode) {
    case 2:
        items->push_back(MenuItem("ResumeMsg", resume, 0, 0));
        items->push_back(MenuItem("RetireMsg", 0x51, 0, 0));
        items->push_back(MenuItem("QuitMsg", 0x51, 0, 0));
        layout_->shownCount = 3;
        layout_->firstY = FX32_CONST(26);
        layout_->itemStep = FX32_CONST(36);
        break;
    case 4:
    case 5:
        items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("DropOutMsg", 0x51, 0, 0));
        items->push_back(MenuItem("QuitMsg", 0x51, 0, 0));
        layout_->shownCount = 3;
        layout_->firstY = FX32_CONST(26);
        layout_->itemStep = FX32_CONST(36);
        break;
    case 6:
        items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("RestartRaceMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("EditorMsg", prevScreen, 0, 0));
        layout_->shownCount = 3;
        layout_->firstY = FX32_CONST(26);
        layout_->itemStep = FX32_CONST(36);
        break;
    case 7:
        if (editorItems) {
            items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
            items->push_back(MenuItem("RestartRaceMsg", prevScreen, 0, 0));
            items->push_back(MenuItem("EditorMsg", prevScreen, 2, 0));
            items->push_back(MenuItem("ChangeTrackMsg", 0x51, 2, 0));
            items->push_back(MenuItem("QuitMsg", 0x51, 2, 0));
        } else {
            items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
            items->push_back(MenuItem("ChangeTrackMsg", 0x51, 2, 0));
            items->push_back(MenuItem("QuitMsg", 0x51, 2, 0));
        }
        layout_->shownCount = 5;
        layout_->firstY = FX32_CONST(18);
        layout_->itemStep = FX32_CONST(30);
        break;
    case 1:
        next = raceSetup->difficulty == 6 ? 0x57 : 0x58;
        items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("RestartRaceMsg", next, 0, 0));
        items->push_back(MenuItem("ChangeTrackMsg", 0x51, 0, 0));
        items->push_back(MenuItem("QuitMsg", 0x51, 0, 0));
        layout_->shownCount = 4;
        layout_->firstY = FX32_CONST(24);
        layout_->itemStep = FX32_CONST(37);
        break;
    case 3:
        next = 0x98;
        if (raceSetupHasShuffledTrackLeft(raceSetup)) {
            next = 0x51;
        }
        items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("RestartRaceMsg", 0x58, 0, 0));
        items->push_back(MenuItem("SkipTrackMsg", next, 0, 0));
        items->push_back(MenuItem("QuitMsg", 0x51, 0, 0));
        layout_->shownCount = 4;
        layout_->firstY = FX32_CONST(24);
        layout_->itemStep = FX32_CONST(37);
        break;
    case 8:
    default:
        items->push_back(MenuItem("ResumeMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("RestartRaceMsg", prevScreen, 0, 0));
        items->push_back(MenuItem("ChangeTrackMsg", 0x51, 0, 0));
        items->push_back(MenuItem("QuitMsg", 0x51, 0, 0));
        layout_->shownCount = 4;
        layout_->firstY = FX32_CONST(24);
        layout_->itemStep = FX32_CONST(37);
        break;
    }
}

BOOL PauseScreen::onItemChosen(u32 itemIndex) {
    chosenItem = itemIndex;
    runItem(itemIndex);
    return 1;
}

BOOL PauseScreen::onBack() {
    backPressed = 1;
    return 0;
}

void PauseScreen::runItem(u32 item) {
    switch (raceSetup->mode) {
    case 2:
        if (item == 0) {
            resumeRace();
        }
        break;
    case 4:
    case 5:
        if (item == 0) {
            resumeRace();
        }
        break;
    case 6:
        if (item == 0) {
            resumeRace();
        } else if (item == 1) {
            restartRace();
        } else if (item == 2) {
            ((TrackEditorView*)stateMachine->getState(0x56))->endTestDrive = 1;
            goTo(0x56, 2, 0, 0, 1);
        }
        break;
    case 7:
        if (item == 0) {
            resumeRace();
        } else if (editorItems && item == 1) {
            restartRace();
        } else if (editorItems && item == 2) {
            ((TrackEditorView*)stateMachine->getState(0x56))->endTestDrive = 1;
            goTo(0x56, 2, 0, 0, 1);
        }
        break;
    case 8:
    default:
        if (item == 0) {
            resumeRace();
        } else if (item == 1) {
            restartRace();
        }
        break;
    }
}

void PauseScreen::runConfirmedItem(u32 item) {
    switch (raceSetup->mode) {
    case 2:
        if (item == 1) {
            changeTrack();
        } else if (item == 2) {
            NetworkGame* game = networkGame;
            game->unk_B3 = 0;
            game->downloadPlay = 0;
            game->inNetworkGame = 0;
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
        if (item == 1) {
            HotSeatRace* hotSeat = (HotSeatRace*)stateMachine->getState(0x29);
            if (hotSeat) {
                hotSeat->endTurn();
            }
            resumeRace();
            stateMachine->setNextState(prevScreen);
        } else if (item == 2) {
            exitPause(5);
        }
        break;
    case 6:
        if (item == 3) {
            exitPause(5);
        }
        break;
    case 7:
        if (editorItems) {
            if (item == 3) {
                changeTrack();
            } else if (item == 4) {
                exitPause(5);
            }
        } else {
            if (item == 1) {
                changeTrack();
            } else if (item == 2) {
                exitPause(5);
            }
        }
        break;
    case 3:
        if (item == 2) {
            audioManager->fullUnload = 1;
            switchMode(1, 0x59, 1);
        }
        if (item == 3) {
            exitPause(5);
        }
        break;
    case 8:
    default:
        if (item == 2) {
            changeTrack();
        } else if (item == 3) {
            exitPause(5);
        }
        break;
    }
}

void PauseScreen::resumeRace() {
    if (!ready()) {
        return;
    }
    if (getTitleMenu().ptr) {
        getTitleMenu().ptr->removeAllNodes();
    }
    if (getItemMenu().ptr) {
        getItemMenu().ptr->removeAllNodes();
    }
    RefPtr<Layer> layer = application->getLayer(0);
    RaceHud* raceHud_ = raceHud;
    if (topWasShown) {
        raceHudShowTop(raceHud_);
    }
    if (bottomWasShown) {
        raceHudShowBottom(raceHud_);
    }
    ownsPause = 0;
}

void PauseScreen::restartRace() {
    if (!ready()) {
        return;
    }
    raceTrackReleaseNearPieces(raceTrack);
    raceTrackRestart(raceTrack, 1);
    if (getTitleMenu().ptr) {
        getTitleMenu().ptr->removeAllNodes();
    }
    if (getItemMenu().ptr) {
        getItemMenu().ptr->removeAllNodes();
    }
    s32 mode = raceSetup->mode;
    if (mode == 1 || mode == 3) {
        if (raceSetup->difficulty == 6) {
            RaceHud* raceHud_ = raceHud;
            raceHudShowTop(raceHud_);
            raceHudShowBottom(raceHud_);
            raceTrackResetWithHud(raceTrack);
        }
        return;
    }
    if (mode != 6) {
        raceTrackResetWithHud(raceTrack);
    }
    RefPtr<Layer> layer = application->getLayer(0);
    RaceHud* raceHud_ = raceHud;
    if (topWasShown) {
        raceHudShowTop(raceHud_);
    }
    if (bottomWasShown) {
        raceHudShowBottom(raceHud_);
    }
}

void PauseScreen::changeTrack() {
    s32 next;
    RaceSetup* raceSetup_ = raceSetup;
    s32 mode = raceSetup_->mode;
    s32 kind = raceSetup_->difficulty;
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
        NetworkRace* race = (NetworkRace*)stateMachine->getState(0x27);
        if (race) {
            race->retire();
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

