// Overlay 3, 0x02115fec..0x02117010 (.text), 0x021218bc..0x021218d0 (.rodata), 0x02124de8..0x0212514c (.data): one
// translation unit, Thumb code but the copies of the inline functions (ARM).
//
// The hot seat's game setup ("SetupGameTitle"): NetworkGameSetupScreen (index 0x37), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Its vf8 makes six choice nodes: the game mode (modeChoice: rounds, time attack,
// championship), the time limit (timeLimitChoice, shown in time attack) or the points (pointsChoice, the other modes), the
// environment (environmentChoice; Desert and Rally only off line, networkGame->downloadPlay clear), the difficulty (difficultyChoice, made by
// makeDifficultyChoice: the difficulties the progression tables do not lock, and "custom" when a saved track exists) and the
// order of the tracks (orderChoice: sorted, random, select). Key 1000 (vf7) writes the choices to networkGame's
// unk_8DC and the menu state (applySettings) and goes on to 0x5b (or, to select the tracks, to 0x45); 1001 goes back
// to 0x41. In a network game that has changed or ended it goes to 0x3c.
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02115fec_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "application.h"
#include "network_game.h"
#include "network_link.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);

// the progression tables' (src/unk_020bc444.cpp)
BOOL isDifficultyLocked(Progression* self, s32 mode, s32 difficulty);

// menuState's functions (overlay 3, ARM)
void menuStateSetListTrack(MenuState* self, int trackIndex, s32 track);
s32 menuStateGetListTrack(MenuState* self, int trackIndex);
void menuStateSetTrackCount(MenuState* self, int trackCount);
void menuStateSetTrack(MenuState* self, s32 track);
void menuStateSetDifficulty(MenuState* self, int difficulty);
void menuStateSetEnvironment(MenuState* self, s32 environment);

// NOTE: see the REVISIT at frontEndCyclePalette in src/unk_ov003_02111904.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: NetworkGameSetupScreen: screen 0x37: title "SetupGameTitle", top "Frontend/Screen/MultiPlayerTopBG",
//   mode (rounds, time attack, championship), limit, environment (Desert and Rally only off line), difficulty
//   ("HotseatDifficultyPrefix"..), order; writes them to the network game (networkGame->settings); back to 0x41
//   (NetworkWarningScreen). Was Unk_ov003_02116fe4.
struct NetworkGameSetupScreen : FrontEndScreen {
    Unk_Ptr<ChoiceNode> modeChoice;  // the game mode (0 rounds, 1 time attack, 2 championship). EVIDENCE. Was unk_58.
    Unk_Ptr<ChoiceNode> timeLimitChoice;  // the time limit. EVIDENCE. Was unk_5C.
    Unk_Ptr<ChoiceNode> pointsChoice;  // the points. EVIDENCE. Was unk_60.
    Unk_Ptr<ChoiceNode> environmentChoice;  // the environment. EVIDENCE. Was unk_64.
    Unk_Ptr<ChoiceNode> difficultyChoice;  // the difficulty. EVIDENCE. Was unk_68.
    Unk_Ptr<ChoiceNode> orderChoice;  // the order of the tracks (0 sorted, 1 random, 2 select). EVIDENCE. Was unk_6C.
    s32 choiceDifficulties[7];  // the difficulty of each of difficultyChoice's choices. EVIDENCE. Was unk_70.
    s32 choiceDifficultyCount;  // how many choiceDifficulties holds. EVIDENCE. Was unk_8C.
    s32 lastOrderChoice;  // orderChoice's last choice. EVIDENCE. Was unk_90.
    u32 playerMask;  // EVIDENCE: networkLink->getPlayerMask() when enter ran. Was unk_94.

    NetworkGameSetupScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~NetworkGameSetupScreen() {}
    virtual void enter(int prevState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "Frontend/Screen/MultiPlayerTopBG"; }
    virtual const char* bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }

    void makeDifficultyChoice(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    void applySettings();
};

#include <nitro/codereset.h>

// the choice nodes' heights
static const fx32 s_ys[5] = {FX32_CONST(12), FX32_CONST(41), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

NetworkGameSetupScreen::NetworkGameSetupScreen() : FrontEndScreen(0x37), lastOrderChoice(0) {}

void NetworkGameSetupScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    modeChoice->setChoice(1);
    timeLimitChoice->setChoice(2);
    pointsChoice->setChoice(4);
    environmentChoice->setChoice(0);
    difficultyChoice->setChoice(difficultyChoice->choices.size() > 1);
    orderChoice->setChoice(1);
    playerMask = networkLink->getPlayerMask();
}

void NetworkGameSetupScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    u8 net = networkGame->downloadPlay;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "SetupGameTitle"));

    modeChoice = new ChoiceNode(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    modeChoice->setLabelByName("HotseatGameModePrefix");
    modeChoice->addChoiceByName("NetRoundMode");
    modeChoice->addChoiceByName("HotseatGameModeTimeAttack");
    modeChoice->addChoiceByName("NetChampMode");
    itemMenu_.ptr->addNode(choiceNodePtr(modeChoice.ptr));

    timeLimitChoice = new ChoiceNode(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 6, 0, FX32_CONST(128));
    timeLimitChoice->setLabelByName("HotseatTimeLimitPrefix");
    timeLimitChoice->addChoiceByName("HotseatTimeLimit_1");
    timeLimitChoice->addChoiceByName("HotseatTimeLimit_2");
    timeLimitChoice->addChoiceByName("HotseatTimeLimit_3");
    timeLimitChoice->addChoiceByName("HotseatTimeLimit_4");
    timeLimitChoice->addChoiceByName("HotseatTimeLimit_5");
    timeLimitChoice->addChoiceByName("HotseatTimeLimit_6");
    itemMenu_.ptr->addNode(choiceNodePtr(timeLimitChoice.ptr));

    pointsChoice = new ChoiceNode(FX32_CONST(128), s_ys[1], FX32_CONST(240), 2, 5, 0, FX32_CONST(128));
    pointsChoice->setLabelByName("NetPoints");
    pointsChoice->addChoiceByName("NetPoints10");
    pointsChoice->addChoiceByName("NetPoints20");
    pointsChoice->addChoiceByName("NetPoints30");
    pointsChoice->addChoiceByName("NetPoints40");
    pointsChoice->addChoiceByName("NetPoints50");
    pointsChoice->addChoiceByName("NetPoints60");
    pointsChoice->addChoiceByName("NetPoints70");
    pointsChoice->addChoiceByName("NetPoints80");
    pointsChoice->addChoiceByName("NetPoints90");
    pointsChoice->addChoiceByName("NetPoints100");
    itemMenu_.ptr->addNode(choiceNodePtr(pointsChoice.ptr));

    environmentChoice = new ChoiceNode(FX32_CONST(128), s_ys[2], FX32_CONST(240), 3, 3, 0, FX32_CONST(128));
    environmentChoice->setLabelByName("HotseatEnvironmentPrefix");
    environmentChoice->addChoiceByName("HotseatEnvironmentStadium");
    if (net == 0) {
        environmentChoice->addChoiceByName("HotseatEnvironmentDesert");
        environmentChoice->addChoiceByName("HotseatEnvironmentRally");
    }
    itemMenu_.ptr->addNode(choiceNodePtr(environmentChoice.ptr));

    makeDifficultyChoice(titleMenu_, itemMenu_);

    orderChoice = new ChoiceNode(FX32_CONST(128), s_ys[4], FX32_CONST(240), 5, 3, 0, FX32_CONST(128));
    orderChoice->setLabelByName("HotseatOrderPrefix");
    orderChoice->addChoiceByName("HotseatOrderSorted");
    orderChoice->addChoiceByName("HotseatOrderRandom");
    orderChoice->addChoiceByName("HotseatOrderSelect");
    itemMenu_.ptr->addNode(choiceNodePtr(orderChoice.ptr));

    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 23));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 25));
}

void NetworkGameSetupScreen::updateScreen(int frames) {
    if (!networkLink->isConnected() || playerMask != networkLink->getPlayerMask()) {
        networkLink->end(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    s32 mode = modeChoice->choice;
    if (mode == 0 || mode == 2) {
        timeLimitChoice->setVisible(0);
        pointsChoice->setVisible(1);
        if (modeChoice->choice == 2) {
            pointsChoice->setChoice(4);
            pointsChoice->setDisabled(1, 1);
        } else {
            pointsChoice->setDisabled(0, 0);
        }
    } else if (mode == 1) {
        timeLimitChoice->setVisible(1);
        pointsChoice->setVisible(0);
    }
    if (choiceDifficulties[difficultyChoice->choice] == 6) {
        environmentChoice->setDisabled(1, 1);
    } else {
        environmentChoice->setDisabled(0, 0);
    }
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (choiceDifficulties[difficultyChoice->choice] == 6 && orderChoice->choice == 0) {
        if (lastOrderChoice == 1) {
            lastOrderChoice = 2;
        } else {
            lastOrderChoice = 1;
        }
        orderChoice->setChoice(lastOrderChoice);
    }
    lastOrderChoice = orderChoice->choice;
    switch (key) {
    case 1000:
        applySettings();
        break;
    case 1001:
        goTo(0x41, 2, 0, 0, 1);
        break;
    }
    frontEndCyclePalette(this);
}

void NetworkGameSetupScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    modeChoice = (ChoiceNode*)0;
    timeLimitChoice = (ChoiceNode*)0;
    pointsChoice = (ChoiceNode*)0;
    environmentChoice = (ChoiceNode*)0;
    difficultyChoice = (ChoiceNode*)0;
    orderChoice = (ChoiceNode*)0;
}

// EVIDENCE: key 1000: writes the choices to networkGame's settings and the menu state (the track order: sorted,
//   random, or 0x45 to select them), sends them (sendSettings) and goes on to 0x5b. Was func_02116574.
void NetworkGameSetupScreen::applySettings() {
    // REVISIT: declared here (used only in the random order's loop) for the ROM's stack slots (found below settings).
    BOOL found;
    NetworkGame* game = networkGame;
    NetworkGameSettings* settings = &game->settings;
    settings->playerMask = networkLink->getPlayerMask();
    settings->mode = modeChoice->choice;
    settings->environment = environmentChoice->choice;
    settings->difficulty = choiceDifficulties[difficultyChoice->choice];
    MenuState* state = menuState;
    menuStateSetEnvironment(state, environmentChoice->choice);
    menuStateSetDifficulty(state, choiceDifficulties[difficultyChoice->choice]);
    if (settings->mode == 1) {
        settings->limit = timeLimitChoice->choice + 1;
    } else {
        settings->limit = pointsChoice->choice + 1;
    }
    if (orderChoice->choice == 0) {
        menuStateSetTrack(state, 0);
        menuStateSetTrackCount(state, 5);
        for (int i = 0; i < 5; i++) {
            menuStateSetListTrack(state, i, i);
            settings->tracks[i] = i;
        }
    } else if (orderChoice->choice == 1) {
        menuStateSetTrack(state, 1);
        menuStateSetTrackCount(state, 5);
        for (int i = 0; i < 5; i++) {
            s32 randomValue = application->random.next() & 0x7fff;
            if (settings->difficulty == 6) {
                SavedTracks* tracks = savedTracks;
                s32 n = tracks->savedCount();
                TrackInfo rec;
                randomValue %= n;
                tracks->getInfo(randomValue, &rec);
                if (rec.isValidated()) {
                    menuStateSetListTrack(state, i, randomValue);
                    settings->tracks[i] = randomValue;
                } else {
                    i--;
                }
            } else {
                randomValue %= 5;
                found = FALSE;
                for (int j = 0; j < i; j++) {
                    if (randomValue == menuStateGetListTrack(state, j)) {
                        found = TRUE;
                    }
                }
                if (!found) {
                    menuStateSetListTrack(state, i, randomValue);
                    settings->tracks[i] = randomValue;
                } else {
                    i--;
                }
            }
        }
    } else {
        menuStateSetTrack(state, 2);
        goTo(0x45, 0, 0, 0, 1);
        return;
    }
    game->sendSettings();
    goTo(0x5b, 2, 0, 0, 1);
}

// EVIDENCE: makes difficultyChoice ("HotseatDifficultyPrefix"): the difficulties the progression does not lock,
//   the custom one when a saved track is validated. Was func_021162f4.
void NetworkGameSetupScreen::makeDifficultyChoice(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    Progression* progression_ = progression;
    choiceDifficultyCount = 0;
    u8 net = networkGame->downloadPlay;
    difficultyChoice = new ChoiceNode(FX32_CONST(128), s_ys[3], FX32_CONST(240), 4, 6, 0, FX32_CONST(128));
    difficultyChoice->setLabelByName("HotseatDifficultyPrefix");
    if (!isDifficultyLocked(progression_, 1, 0)) {
        difficultyChoice->addChoiceByName("HotseatDifficultyPractice");
        choiceDifficulties[choiceDifficultyCount++] = 0;
    }
    if (!isDifficultyLocked(progression_, 1, 1)) {
        difficultyChoice->addChoiceByName("HotseatDifficultyEasy");
        choiceDifficulties[choiceDifficultyCount++] = 1;
    }
    if (net == 0) {
        if (!isDifficultyLocked(progression_, 1, 2)) {
            difficultyChoice->addChoiceByName("HotseatDifficultyMedium");
            choiceDifficulties[choiceDifficultyCount++] = 2;
        }
        if (!isDifficultyLocked(progression_, 1, 3)) {
            difficultyChoice->addChoiceByName("HotseatDifficultyHard");
            choiceDifficulties[choiceDifficultyCount++] = 3;
        }
        if (!isDifficultyLocked(progression_, 1, 4)) {
            difficultyChoice->addChoiceByName("HotseatDifficultyExpert");
            choiceDifficulties[choiceDifficultyCount++] = 4;
        }
        if (!isDifficultyLocked(progression_, 1, 5)) {
            difficultyChoice->addChoiceByName("HotseatDifficultyInsane");
            choiceDifficulties[choiceDifficultyCount++] = 5;
        }
        BOOL found;
        SavedTracks* savedTracks_ = savedTracks;
        s32 n = savedTracks_->savedCount();
        found = FALSE;
        for (int i = 0; i < n; i++) {
            TrackInfo rec;
            savedTracks_->getInfo(i, &rec);
            if (rec.isValidated()) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            difficultyChoice->addChoiceByName("HotseatDifficultyCustom");
            choiceDifficulties[choiceDifficultyCount++] = 6;
        }
    }
    itemMenu_.ptr->addNode(choiceNodePtr(difficultyChoice.ptr));
}

