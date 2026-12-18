// Overlay 3, 0x0211a4b4..0x0211b4c4 (.text), 0x021218d4..0x021218e8 (.rodata), 0x02126040..0x021263f8 (.data): one
// translation unit, Thumb code but the copies of the inline functions vf10, vf11 and vf15 (ARM).
//
// The hot seat's game setup ("HotseatMenuTitle"): HotSeatSetupScreen (index 0x39), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Its vf8 makes six choice nodes: the game mode (modeChoice: tries, time attack), the time
// limit (timeLimitChoice, shown in time attack) or the tries (triesChoice, the other mode) on the same row, the environment
// (environmentChoice), the difficulty (difficultyChoice, made by makeDifficultyChoice: the difficulties the progression tables do not lock, and
// "custom" when a saved track exists) and the order of the tracks (orderChoice: sorted, random, select). vf5 writes the
// choices to the menu state menuState (with the random order's five tracks); vf3 sets the defaults and the
// players' default names, or, coming back from the player count (0x3a), shows the menu state's choices again. Key
// 1000 (vf7) goes on to the player count 0x3a, 1001 back to 0x34.
// The object starts with the copies of the inline functions (vf10, vf11, vf15), then its Thumb functions in the
// reverse of their order here. The network game's setup is src/unk_ov003_02115fec.cpp, with the same difficulty
// helper.
// See docs/2026-12-10_object_ov003_0211a4b4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "application.h"
#include "save_tables.h"
#include "menus/text_table.h"
#include "menus/string_helpers.h"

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
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
void profileSetHotSeatName(Profile* self, u32 playerIndex, const char* name);

// the progression tables' (src/unk_020bc444.cpp)
BOOL isDifficultyLocked(Progression* self, s32 mode, s32 difficulty);

// menuState's functions (overlay 3, ARM)
void menuStateSetListTrack(MenuState* self, int trackIndex, s32 track);
s32 menuStateGetListTrack(MenuState* self, int trackIndex);
void menuStateSetTrackCount(MenuState* self, int trackCount);
s32 menuStateGetTries(MenuState* self);
void menuStateSetTries(MenuState* self, s32 tries);
fx32 menuStateGetTimeLimit(MenuState* self);
void menuStateSetTimeLimit(MenuState* self, fx32 timeLimit);
s32 menuStateGetTrack(MenuState* self);
void menuStateSetTrack(MenuState* self, s32 track);
s32 menuStateGetDifficulty(MenuState* self);
void menuStateSetDifficulty(MenuState* self, int difficulty);
s32 menuStateGetEnvironment(MenuState* self);
void menuStateSetEnvironment(MenuState* self, s32 environment);
s32 menuStateGetRaceMode(MenuState* self);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);

// NOTE: see the REVISIT at frontEndCyclePalette in src/unk_ov003_02111904.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: HotSeatSetupScreen: screen 0x39, the multiplayer menu's "ButtonHotseat": top
//   "Frontend/Screen/HotSeatTopBG", title "HotseatMenuTitle", mode (tries, time attack), limit, environment,
//   difficulty ("HotseatDifficultyPrefix"..), order; goes on to 0x3a (HotSeatPlayersScreen). Was
//   Unk_ov003_0211b498.
struct HotSeatSetupScreen : FrontEndScreen {
    Unk_Ptr<ChoiceNode> modeChoice;  // the game mode (0 tries, 1 time attack). EVIDENCE. Was unk_58.
    Unk_Ptr<ChoiceNode> timeLimitChoice;  // the time limit. EVIDENCE. Was unk_5C.
    Unk_Ptr<ChoiceNode> triesChoice;  // the tries. EVIDENCE. Was unk_60.
    Unk_Ptr<ChoiceNode> environmentChoice;  // the environment. EVIDENCE. Was unk_64.
    Unk_Ptr<ChoiceNode> difficultyChoice;  // the difficulty. EVIDENCE. Was unk_68.
    Unk_Ptr<ChoiceNode> orderChoice;  // the order of the tracks (0 sorted, 1 random, 2 select). EVIDENCE. Was unk_6C.
    s32 choiceDifficulties[7];  // the difficulty of each of difficultyChoice's choices. EVIDENCE. Was unk_70.
    s32 choiceDifficultyCount;  // how many choiceDifficulties holds. EVIDENCE. Was unk_8C.
    s32 lastOrderChoice;  // orderChoice's last choice. EVIDENCE. Was unk_90.

    HotSeatSetupScreen();
    virtual ~HotSeatSetupScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "Frontend/Screen/HotSeatTopBG"; }
    virtual const char* bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }
    // REVISIT: a slot of its own (no other class of overlay 3 has a 16th); nothing is known to call it.
    virtual s32 vf15() { return 0; }

    void makeDifficultyChoice(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
};

#include <nitro/codereset.h>

// the choice nodes' heights
static const fx32 s_ys[5] = {FX32_CONST(12), FX32_CONST(41), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

// A player's name in the profile.
// REVISIT: the u32 index keeps vf3's loop from strength-reducing the address (as src/unk_ov003_02117010.cpp).
static inline char* Unk_ov003_0211a4b4_name(Profile* self, u32 playerIndex) {
    return self->hotSeatNames[playerIndex];
}

HotSeatSetupScreen::HotSeatSetupScreen() : FrontEndScreen(0x39), lastOrderChoice(0) {}

HotSeatSetupScreen::~HotSeatSetupScreen() {}

void HotSeatSetupScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    if (prevState != 0x3a) {
        modeChoice->setChoice(1);
        timeLimitChoice->setChoice(2);
        triesChoice->setChoice(4);
        environmentChoice->setChoice(0);
        difficultyChoice->setChoice(difficultyChoice->choices.size() > 1);
        orderChoice->setChoice(1);
        // REVISIT: i declared before the profile for the ROM's registers (the profile r4, i r5).
        int i;
        SaveTables* saveTables_ = saveTables;
        Profile* profile = (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
        profileSetHotSeatName(profile, 0, profile->name);
        for (i = 1; i < 8; i++) {
            char name[12];
            if (*(u8*)Unk_ov003_0211a4b4_name(profile, i) == 0) {
                TextTable* textTable_ = textTable;
                formatString(name, sizeof(name), textTableGetText(textTable_, textTableFindId(textTable_, "HotseatDefault")), i + 1);
                profileSetHotSeatName(profile, i, name);
            }
        }
        return;
    }
    MenuState* menuState_ = menuState;
    BOOL tries = menuStateGetRaceMode(menuState_) != 5;
    modeChoice->setChoice(tries);
    fx32 limit = FX_Div(menuStateGetTimeLimit(menuState_), FX32_CONST(60));
    timeLimitChoice->setChoice((limit >> FX32_SHIFT) - 1);
    triesChoice->setChoice(menuStateGetTries(menuState_) - 1);
    environmentChoice->setChoice(menuStateGetEnvironment(menuState_));
    difficultyChoice->setChoice(0);
    for (int i = 0; i < choiceDifficultyCount; i++) {
        if (choiceDifficulties[i] == menuStateGetDifficulty(menuState_)) {
            difficultyChoice->setChoice(i);
            break;
        }
    }
    orderChoice->setChoice(menuStateGetTrack(menuState_));
}

void HotSeatSetupScreen::leave(int nextState) {
    MenuState* state = menuState;
    if (modeChoice->choice == 0) {
        menuStateSetRaceMode(state, 5);
    } else {
        menuStateSetRaceMode(state, 4);
    }
    switch (triesChoice->choice) {
    case 0:
        menuStateSetTries(state, 1);
        break;
    case 1:
        menuStateSetTries(state, 2);
        break;
    case 2:
        menuStateSetTries(state, 3);
        break;
    case 3:
        menuStateSetTries(state, 4);
        break;
    case 4:
        menuStateSetTries(state, 5);
        break;
    case 5:
        menuStateSetTries(state, 6);
        break;
    case 6:
        menuStateSetTries(state, 7);
        break;
    case 7:
        menuStateSetTries(state, 8);
        break;
    case 8:
        menuStateSetTries(state, 9);
        break;
    case 9:
        menuStateSetTries(state, 10);
        break;
    }
    switch (timeLimitChoice->choice) {
    case 0:
        menuStateSetTimeLimit(state, FX32_CONST(60));
        break;
    case 1:
        menuStateSetTimeLimit(state, FX32_CONST(120));
        break;
    case 2:
        menuStateSetTimeLimit(state, FX32_CONST(180));
        break;
    case 3:
        menuStateSetTimeLimit(state, FX32_CONST(240));
        break;
    case 4:
        menuStateSetTimeLimit(state, FX32_CONST(300));
        break;
    case 5:
        menuStateSetTimeLimit(state, FX32_CONST(360));
        break;
    }
    switch (environmentChoice->choice) {
    case 0:
        menuStateSetEnvironment(state, 0);
        break;
    case 1:
        menuStateSetEnvironment(state, 1);
        break;
    case 2:
        menuStateSetEnvironment(state, 2);
        break;
    }
    menuStateSetDifficulty(state, choiceDifficulties[difficultyChoice->choice]);
    switch (orderChoice->choice) {
    case 0:
        menuStateSetTrack(state, 0);
        break;
    case 1:
        menuStateSetTrack(state, 1);
        break;
    case 2:
        menuStateSetTrack(state, 2);
        break;
    }
    if (orderChoice->choice == 0) {
        menuStateSetTrackCount(state, 5);
        for (int i = 0; i < 5; i++) {
            menuStateSetListTrack(state, i, i);
        }
    } else if (orderChoice->choice == 1) {
        menuStateSetTrackCount(state, 5);
        for (int i = 0; i < 5; i++) {
            s32 randomValue = application->random.next() & 0x7fff;
            if (menuStateGetDifficulty(state) == 6) {
                SavedTracks* tracks = savedTracks;
                s32 n = tracks->savedCount();
                TrackInfo rec;
                randomValue %= n;
                tracks->getInfo(randomValue, &rec);
                if (rec.isValidated()) {
                    menuStateSetListTrack(state, i, randomValue);
                } else {
                    i--;
                }
            } else {
                randomValue %= 5;
                BOOL found = FALSE;
                for (int j = 0; j < i; j++) {
                    if (randomValue == menuStateGetListTrack(state, j)) {
                        found = TRUE;
                    }
                }
                if (!found) {
                    menuStateSetListTrack(state, i, randomValue);
                } else {
                    i--;
                }
            }
        }
    }
    FrontEndScreen::leave(nextState);
}

void HotSeatSetupScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "HotseatMenuTitle");
    titleMenu_.ptr->addNode(toNodePtr(title.get()));

    modeChoice = new ChoiceNode(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    modeChoice->setLabelByName("HotseatGameModePrefix");
    modeChoice->addChoiceByName("HotseatGameModeTries");
    modeChoice->addChoiceByName("HotseatGameModeTimeAttack");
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

    triesChoice = new ChoiceNode(FX32_CONST(128), s_ys[1], FX32_CONST(240), 2, 6, 0, FX32_CONST(128));
    triesChoice->setLabelByName("HotseatTryLimitPrefix");
    triesChoice->addChoiceByName("HotseatTryLimit_1");
    triesChoice->addChoiceByName("HotseatTryLimit_2");
    triesChoice->addChoiceByName("HotseatTryLimit_3");
    triesChoice->addChoiceByName("HotseatTryLimit_4");
    triesChoice->addChoiceByName("HotseatTryLimit_5");
    triesChoice->addChoiceByName("HotseatTryLimit_6");
    triesChoice->addChoiceByName("HotseatTryLimit_7");
    triesChoice->addChoiceByName("HotseatTryLimit_8");
    triesChoice->addChoiceByName("HotseatTryLimit_9");
    triesChoice->addChoiceByName("HotseatTryLimit_10");
    itemMenu_.ptr->addNode(choiceNodePtr(triesChoice.ptr));

    environmentChoice = new ChoiceNode(FX32_CONST(128), s_ys[2], FX32_CONST(240), 3, 3, 0, FX32_CONST(128));
    environmentChoice->setLabelByName("HotseatEnvironmentPrefix");
    environmentChoice->addChoiceByName("HotseatEnvironmentStadium");
    environmentChoice->addChoiceByName("HotseatEnvironmentDesert");
    environmentChoice->addChoiceByName("HotseatEnvironmentRally");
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

void HotSeatSetupScreen::updateScreen(int frames) {
    s32 mode = modeChoice->choice;
    if (mode == 0) {
        timeLimitChoice->setVisible(0);
        triesChoice->setVisible(1);
    } else if (mode == 1) {
        timeLimitChoice->setVisible(1);
        triesChoice->setVisible(0);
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
        goTo(0x3a, 0, 0, 0, 1);
        break;
    case 1001:
        goTo(0x34, 0, 0, 0, 1);
        break;
    }
    frontEndCyclePalette(this);
}

void HotSeatSetupScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    modeChoice = (ChoiceNode*)0;
    timeLimitChoice = (ChoiceNode*)0;
    triesChoice = (ChoiceNode*)0;
    environmentChoice = (ChoiceNode*)0;
    difficultyChoice = (ChoiceNode*)0;
    orderChoice = (ChoiceNode*)0;
}

// EVIDENCE: makes difficultyChoice ("HotseatDifficultyPrefix"): each difficulty the progression does not lock
//   (isDifficultyLocked), and the custom one when a saved track is validated. Was func_0211a4d4.
void HotSeatSetupScreen::makeDifficultyChoice(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    Progression* progression_ = progression;
    choiceDifficultyCount = 0;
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
    itemMenu_.ptr->addNode(choiceNodePtr(difficultyChoice.ptr));
}

