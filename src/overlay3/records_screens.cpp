// Overlay 3, 0x021013f8..0x021037c0 (.text), 0x02121918..0x02121958 (.init), 0x02121c18..0x02121c1c (.ctor),
// 0x02122688..0x02122c64 (.data), 0x02126de8..0x02126e00 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf10/vf27/vf28 (ARM).
//
// The records screens: ChallengeSelectScreen, an abstract class derived from FrontEndMenuScreen
// (src/unk_ov003_0211fbb0.h), and three classes derived from it, which 0x02042b70 creates (src/unk_02042a10.cpp):
// RaceChallengeSelectScreen (index 100, race: the top background by the environment), PuzzleChallengeSelectScreen (0x65, puzzle)
// and PlatformChallengeSelectScreen (0x66, platform). Its vf25 makes an item per challenge of the menu state's mode,
// difficulty and environment (5, 3 for puzzle and platform, the saved tracks for difficulty 6), named
// "<prefix><difficulty letter><number>" (getChallengeName); a challenge the progression tables call locked leads
// to 0x95 (choosing it shows a message: vf29 for the fifth, which is bought, vf30 for the others, with the medals
// still needed), the others to vf28() with a medal mark from the third save table. vf8 reads the challenges' times
// (readChallengeTimes: the ghosts' times from "ghosts/..." files for race, the progression tables' for puzzle and
// platform) and makes the four medal sprites and texts (makeMedalNodes), which vf22 fills for the current item; onLButton
// and onRButton change the environment and the difficulty.
// The object starts with the copies of the race class's and the base's inline functions, then the derived classes'
// constructors and the base's Thumb functions in the reverse of their order here, then the other derived classes'
// copies.
// See docs/2026-12-10_object_ov003_021013f8_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"
#include "menus/text_table.h"
#include "race_setup.h"
#include "file_stream.h"
#include "file_system.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeSubtitleByName(UiSpriteTable* self, const char* name);
MenuNode* makeLButton(UiSpriteTable* self, u32 kind);
MenuNode* makeRButton(UiSpriteTable* self, u32 kind);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const Unk_Vec2& pos);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
void copyString(char* dst, const char* src);

// the progression tables' (src/unk_020bc444.cpp)
void getRequiredMedals(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge, s32 environment);
BOOL isLocked(Progression* self, s32 mode, s32 difficulty, s32 challenge, s32 environment);
void getPuzzleMedalTargets(Progression* self, s32* gold, s32* silver, s32* bronze, s32 mode, s32 difficulty, s32 challenge);
void getPlatformMedalTargets(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge);

// the names of the environments, difficulties and ghosts (src/unk_02093890.cpp)
const char* getEnvironmentShortNameOf(s32 environment);
const char* raceSetupGetDifficultyNameOf(RaceSetup* self, s32 difficulty);
const char* raceSetupGetMedalName(RaceSetup* self, s32 medal);

// menuState's functions (overlay 3, ARM)
void menuStateSetTrack(MenuState* self, s32 track);
s32 menuStateGetDifficulty(MenuState* self);
void menuStateSetDifficulty(MenuState* self, int difficulty);
s32 menuStateGetEnvironment(MenuState* self);
void menuStateSetEnvironment(MenuState* self, s32 environment);
s32 menuStateGetRaceMode(MenuState* self);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);
BOOL menuStateGetMainMenuItem(MenuState* self);
void menuStateSetMainMenuItem(MenuState* self, int mainMenuItem);

// the message box (overlay 3, Thumb)
void messageScreenSetLine2(const char* text);
void messageScreenSetLine2ByName(const char* name);
void messageScreenShowLine2(int showLine2);
void messageScreenSetLine1(const char* text);
void messageScreenShowLine1(int showLine1);
void messageScreenSetTextByName(const char* name);
void messageScreenShowText(u8 showText);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowTitle(int showTitle);

// NOTE: draws the three medal counts at pos; see the REVISIT at drawMedalCounts in src/unk_ov003_02111904.cpp.
void drawMedalCounts(FrontEndScreen* self, Unk_Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, Unk_Vec2* pos);

// this file's, with C names (the hot seat challenge screen, src/unk_ov003_020ffe00.cpp, and the statistics pages,
// src/unk_ov003_0210c80c.cpp, call them)
s32 getChallengeCount(s32 mode, s32 diff);
void getChallengeName(char* buf, int size, s32 mode, s32 diff, int challenge, s32 env);
}

// ---- the unit ----

// The times of a challenge (challengeTimes): the gold, silver and bronze ghosts' and the best (race, read from the ghosts'
// files and the third save table) or the medals' (puzzle and platform, the progression tables'), or the points
// needed and made (mode 8).
// EVIDENCE: as above, one per challenge (readChallengeTimes fills them, onSelectionChanged shows them). Was
//   Unk_ov003_02103314_Rec.
struct ChallengeTimes {
    s32 goldTime;  // EVIDENCE: race: readGhostTime(.., 2); puzzle: getPuzzleMedalTargets' gold; shown by the gold icon (0x87); a best under it ranks 0. Was unk_00.
    s32 silverTime;  // EVIDENCE: readGhostTime(.., 1) / the silver target; shown by the silver icon (0x86); rank 1. Was unk_04.
    s32 bronzeTime;  // EVIDENCE: readGhostTime(.., 0) / the bronze target; shown by the bronze icon (0x85); rank 2. Was unk_08.
    s32 bestTime;  // EVIDENCE: getRaceBestTime / getPuzzleBestTime; bestText shows it, ranked against the three. Was unk_0C.
    s32 unk_10;  // NOTE: not read or written here.
    u32 goldRetries;  // EVIDENCE: platform (mode 8): getPlatformMedalTargets' gold; a best at or under it ranks 0. Was unk_14.
    u32 silverRetries;  // EVIDENCE: platform: the silver target; rank 1. Was unk_18.
    u32 bronzeRetries;  // EVIDENCE: platform: the bronze target; rank 2. Was unk_1C.
    u32 bestRetries;  // EVIDENCE: platform: getPlatformBestRetries (0xff none, shown "--"). Was unk_20.
};

// constructor 0x02103314; vtable 0x0212270c.
// EVIDENCE: ChallengeSelectScreen: the abstract base of the challenge lists 100/0x65/0x66: makeItems adds an item
//   per challenge of the menu state's mode, difficulty and environment, named "<prefix><difficulty letter><number>"
//   (getChallengeName), each leading to 0x5b (StartRaceState) unless locked; title "EnvironmentStadiumTitle"..
//   for race, "PuzzleModeTitle"/"PlatformModeTitle" else; shows the challenges' times. (The overlays survey calls
//   them the records screens.) Was Unk_ov003_02103314.
// EVIDENCE: slots (were vf27..vf30, the derived classes' with them): backScreen vf27 (makeItems' back screen:
//   0x60, 0x5e, 0x5f), itemScreen vf28 (where every unlocked challenge leads, 0x5b), showPurchaseRequiredMessage
//   vf29 (the fifth challenge locked: "LockedGenericMessage", "LockedRequirementPurchase"), showLockedMessage
//   vf30 (the others: the medals needed), both into MessageScreen.
struct ChallengeSelectScreen : FrontEndMenuScreen {
    char challengeNames[5][30];  // EVIDENCE: makeItems fills them with getChallengeName and names the items by them. Was unk_E8.
    ChallengeTimes challengeTimes[5];  // EVIDENCE: readChallengeTimes fills one per challenge; onSelectionChanged shows the item's. Was unk_180.
    Unk_Ptr<MenuNode> bronzeIcon;  // EVIDENCE: makeMedalNodes' sprite 0x85, beside bronzeText (bronzeTime/bronzeRetries). Was unk_234.
    Unk_Ptr<MenuNode> silverIcon;  // EVIDENCE: sprite 0x86, beside silverText. Was unk_238.
    Unk_Ptr<MenuNode> goldIcon;  // EVIDENCE: sprite 0x87 (the gold icon, 135), beside goldText. Was unk_23C.
    Unk_Ptr<MenuNode> bestIcon;  // EVIDENCE: sprite 0xa0, the player's, beside bestText. Was unk_240.
    Unk_Ptr<TextNode> bronzeText;  // EVIDENCE: onSelectionChanged writes bronzeRetries (mode 8) or bronzeTime into it. Was unk_244.
    Unk_Ptr<TextNode> silverText;  // EVIDENCE: silverRetries or silverTime. Was unk_248.
    Unk_Ptr<TextNode> goldText;  // EVIDENCE: goldRetries or goldTime. Was unk_24C.
    Unk_Ptr<TextNode> bestText;  // EVIDENCE: bestRetries or bestTime. Was unk_250.
    Unk_Ptr<TextNode> unk_254;

    ChallengeSelectScreen(u32 index_);
    // NOTE: inline for its ARM copies (D1, D0 near the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ChallengeSelectScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void chooseItem(int menuItemIndex);
    virtual void onConfirmNoItem();
    virtual void onLButton();
    virtual void onRButton();
    virtual void onSelectionChanged(int itemIndex);
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual u32 backScreen() = 0;
    virtual u32 itemScreen() { return 0x5b; }
    // REVISIT: declared after vf28 for the order of the ARM copies (vf28's first, as in the ROM).
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void showPurchaseRequiredMessage(u32 text, int menuItemIndex);
    virtual void showLockedMessage();

    void makeMedalNodes(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    void formatTime(fx32 time, char* buf);
    s32 readGhostTime(s32 env, s32 diff, int challenge, s32 kind);
    void readChallengeTimes();
    const char* difficultyTextName();
    const char* titleTextName();
    void addChallengeItem(FrontEndMenuItems* items, u32 challenge);
};

#include <nitro/codereset.h>

// The places of the medals' column: mode 8's, the others' (set by __sinit_ov003_02121918), and of an item's medal
// mark.
// EVIDENCE: ChallengeSelectScreen: an item's medal mark place (spritePos). Was data_ov003_02126df8.
static Unk_Vec2 challengeMedalMarkPos(FX32_CONST(6), FX32_CONST(19));
// REVISIT: two unused statics (dropped by the link) only to steer the size sort of the data items: they give the
// ROM's .bss order de8, df0, df8 (see "The .bss order is the size sort's heapsort" in
// docs/2026-11-30_mwcc_compiler_behaviour.md). What the original had there is not known.
static int data_ov003_021013f8_unused0[4];
static int data_ov003_021013f8_unused1[4];
// EVIDENCE: ChallengeSelectScreen: the best rank icon's place in the other modes. Was data_ov003_02126df0.
static Unk_Vec2 challengeMedalPos(FX32_CONST(180), FX32_CONST(110));
// EVIDENCE: ChallengeSelectScreen: the best rank icon's place in race mode 8. Was data_ov003_02126de8.
static Unk_Vec2 challengeMode8MedalPos(FX32_CONST(210), FX32_CONST(110));

static inline const char* Unk_ov003_021013f8_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

ChallengeSelectScreen::ChallengeSelectScreen(u32 index_) : FrontEndMenuScreen(index_) {
    useWidestText = 1;
    bronzeText = 0;
    silverText = 0;
    goldText = 0;
    bestText = 0;
    unk_254 = 0;
    bronzeIcon = 0;
    silverIcon = 0;
    goldIcon = 0;
    bestIcon = 0;
}

void ChallengeSelectScreen::enter(int prevState) {
    MenuState* menuState_ = menuState;
    RaceSetup* raceSetup_ = raceSetup;
    if (!menuStateGetMainMenuItem(menuState_)) {
        menuStateSetMainMenuItem(menuState_, 1);
        menuStateSetRaceMode(menuState_, raceSetup_->mode);
        menuStateSetEnvironment(menuState_, raceSetup_->environment);
        menuStateSetDifficulty(menuState_, raceSetup_->difficulty);
    }
    FrontEndMenuScreen::enter(prevState);
    onSelectionChanged(selected);
}

void ChallengeSelectScreen::leave(int nextState) {
    bronzeText = 0;
    silverText = 0;
    goldText = 0;
    bestText = 0;
    unk_254 = 0;
    bronzeIcon = 0;
    silverIcon = 0;
    goldIcon = 0;
    bestIcon = 0;
    FrontEndMenuScreen::leave(nextState);
}

void ChallengeSelectScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    MenuState* menuState_ = menuState;
    s32 n = getChallengeCount(menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_));
    for (int i = 0; i < n; i++) {
        addChallengeItem(items, i);
    }
    layout_->backScreen = backScreen();
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 7;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

// EVIDENCE: adds the item of challenge (a challenge number, as isLocked takes it): its name (getChallengeName), leading to 0x95 when locked, else to itemScreen
//   with the medal mark of the best medal won (getMedals). Was func_02102eb0.
void ChallengeSelectScreen::addChallengeItem(FrontEndMenuItems* items, u32 challenge) {
    u32 next = itemScreen();
    MenuState* menuState_ = menuState;
    Progression* progression_ = progression;
    // REVISIT: the first name written as the row's offset and the others as rows: the ROM forms the address at each
    // use and shares only the multiply; written alike, the three were one value. What the original had is not known.
    getChallengeName((char*)challengeNames + challenge * 30, 30, menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_), challenge, menuStateGetEnvironment(menuState_));
    if (isLocked(progression_, menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_), challenge, menuStateGetEnvironment(menuState_))) {
        items->push_back(FrontEndMenuItem(challengeNames[challenge], 0x95, 2, 0, 0, 0));
        return;
    }
    FrontEndMenuItem item(challengeNames[challenge], next, 2, 0, 0, 0);
    SaveTables* saveTables_ = saveTables;
    ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
    u8 medals = rec->getMedals(menuStateGetRaceMode(menuState_), menuStateGetEnvironment(menuState_), menuStateGetDifficulty(menuState_), challenge);
    int medal = 0;
    if (medals & 1) {
        medal = 4;
    } else if (medals & 2) {
        medal = 3;
    } else if (medals & 4) {
        medal = 2;
    } else if (medals & 8) {
        medal = 1;
    }
    if (medal == 1) {
        item.sprite = 0x85;
    } else if (medal == 2) {
        item.sprite = 0x88;
    } else if (medal == 3) {
        item.sprite = 0x89;
    } else if (medal == 4) {
        item.sprite = 0x8a;
    }
    item.spritePos.x = challengeMedalMarkPos.x;
    item.spritePos.y = challengeMedalMarkPos.y;
    items->push_back(item);
}

BOOL ChallengeSelectScreen::onItemChosen(int itemIndex) {
    menuStateSetTrack(menuState, itemIndex);
    return TRUE;
}

void ChallengeSelectScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiSpriteTable* spriteTable = uiSpriteTable;
    itemMenu_.ptr->addNode(makeLButton(spriteTable, 0));
    itemMenu_.ptr->addNode(makeRButton(spriteTable, 0));
    MenuState* menuState_ = menuState;
    // the table read into a local before each call, as the ROM loads it (passed as is it was loaded after the call)
    UiSpriteTable* spriteTable2 = uiSpriteTable;
    Unk_Ptr<MenuNode> title = makeFittedTextByName(spriteTable2, titleTextName());
    title->setPos(FX32_CONST(247), FX32_CONST(56));
    titleMenu_.ptr->addNode(toNodePtr(title.ptr));
    UiSpriteTable* spriteTable3 = uiSpriteTable;
    titleMenu_.ptr->addNode(makeSubtitleByName(spriteTable3, difficultyTextName()));
    SaveTables* saveTables_ = saveTables;
    ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
    drawMedalCounts(this, itemMenu_, rec->getMedalCount(2, menuStateGetRaceMode(menuState_)),
                        rec->getMedalCount(1, menuStateGetRaceMode(menuState_)), rec->getMedalCount(0, menuStateGetRaceMode(menuState_)),
                        &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
    readChallengeTimes();
    makeMedalNodes(titleMenu_, itemMenu_);
}

void ChallengeSelectScreen::onSelectionChanged(int itemIndex) {
    char buf[12];
    if (menuItems[itemIndex].target == 0x95) {
        bronzeIcon->setVisible(0);
        silverIcon->setVisible(0);
        goldIcon->setVisible(0);
        bestIcon->setVisible(0);
        if (bronzeText.ptr != 0) {
            bronzeText->setText("");
        }
        if (silverText.ptr != 0) {
            silverText->setText("");
        }
        if (goldText.ptr != 0) {
            goldText->setText("");
        }
        if (bestText.ptr != 0) {
            bestText->setText("");
        }
        return;
    }
    bronzeIcon->setVisible(1);
    silverIcon->setVisible(1);
    goldIcon->setVisible(1);
    bestIcon->setVisible(1);
    MenuState* state = menuState;
    if (menuStateGetRaceMode(state) == 8) {
        if (challengeTimes[itemIndex].bronzeRetries == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", challengeTimes[itemIndex].bronzeRetries);
        }
    } else {
        formatTime(challengeTimes[itemIndex].bronzeTime, buf);
    }
    if (bronzeText.ptr != 0) {
        bronzeText->setText(buf);
    }
    if (menuStateGetRaceMode(state) == 8) {
        if (challengeTimes[itemIndex].silverRetries == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", challengeTimes[itemIndex].silverRetries);
        }
    } else {
        formatTime(challengeTimes[itemIndex].silverTime, buf);
    }
    if (silverText.ptr != 0) {
        silverText->setText(buf);
    }
    if (menuStateGetRaceMode(state) == 8) {
        if (challengeTimes[itemIndex].goldRetries == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", challengeTimes[itemIndex].goldRetries);
        }
    } else {
        formatTime(challengeTimes[itemIndex].goldTime, buf);
    }
    if (goldText.ptr != 0) {
        goldText->setText(buf);
    }
    int rank;
    if (menuStateGetRaceMode(state) == 8) {
        if (challengeTimes[itemIndex].bestRetries == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", challengeTimes[itemIndex].bestRetries);
        }
        u32 bestRetries = challengeTimes[itemIndex].bestRetries;
        if (bestRetries == 0xff) {
            rank = 3;
        } else if (bestRetries <= challengeTimes[itemIndex].goldRetries) {
            rank = 0;
        } else if (bestRetries <= challengeTimes[itemIndex].silverRetries) {
            rank = 1;
        } else if (bestRetries <= challengeTimes[itemIndex].bronzeRetries) {
            rank = 2;
        } else {
            rank = 3;
        }
    } else {
        formatTime(challengeTimes[itemIndex].bestTime, buf);
        s32 bestTime = challengeTimes[itemIndex].bestTime;
        if (bestTime == 0) {
            rank = 3;
        } else if (bestTime < challengeTimes[itemIndex].goldTime) {
            rank = 0;
        } else if (bestTime < challengeTimes[itemIndex].silverTime) {
            rank = 1;
        } else if (bestTime < challengeTimes[itemIndex].bronzeTime) {
            rank = 2;
        } else {
            rank = 3;
        }
    }
    if (bestText.ptr != 0) {
        bestText->setText(buf);
    }
    fx32 x;
    fx32 y;
    if (menuStateGetRaceMode(state) == 8) {
        x = challengeMode8MedalPos.x;
        y = challengeMode8MedalPos.y;
    } else {
        x = challengeMedalPos.x;
        y = challengeMedalPos.y;
    }
    if (rank == 0) {
        if (bestIcon.ptr != 0) {
            bestIcon->moveTo(x, y - FX32_CONST(19), 0);
        }
        if (bestText.ptr != 0) {
            bestText->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
        }
        y += FX32_CONST(25);
    }
    goldIcon->moveTo(x, y, 0);
    goldText->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
    y += FX32_CONST(25);
    if (rank == 1) {
        if (bestIcon.ptr != 0) {
            bestIcon->moveTo(x, y - FX32_CONST(19), 0);
        }
        if (bestText.ptr != 0) {
            bestText->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
        }
        y += FX32_CONST(25);
    }
    silverIcon->moveTo(x, y, 0);
    silverText->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
    y += FX32_CONST(25);
    if (rank == 2) {
        if (bestIcon.ptr != 0) {
            bestIcon->moveTo(x, y - FX32_CONST(19), 0);
        }
        if (bestText.ptr != 0) {
            bestText->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
        }
        y += FX32_CONST(25);
    }
    bronzeIcon->moveTo(x, y, 0);
    bronzeText->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
    if (rank == 3) {
        if (bestIcon.ptr != 0) {
            bestIcon->moveTo(x, y + FX32_CONST(6), 0);
        }
        if (bestText.ptr != 0) {
            bestText->moveTo(x + FX32_CONST(24), y + 0x14001, 0);
        }
    }
}

void ChallengeSelectScreen::chooseItem(int menuItemIndex) {
    FrontEndMenuScreen::chooseItem(menuItemIndex);
    FrontEndMenuItem* it = &menuItems[menuItemIndex];
    if (it->target == 0x95) {
        if (menuItemIndex == 4) {
            showPurchaseRequiredMessage(it->text, menuItemIndex);
            return;
        }
        showLockedMessage();
    }
}

void ChallengeSelectScreen::onConfirmNoItem() {
    FrontEndMenuItem* it = &menuItems[selected];
    if (it->target == 0x95) {
        if (selected == 4) {
            showPurchaseRequiredMessage(it->text, selected);
            return;
        }
        showLockedMessage();
    }
}

void ChallengeSelectScreen::onRButton() {
    MenuState* menuState_ = menuState;
    Progression* progression_ = progression;
    s32 difficulty = menuStateGetDifficulty(menuState_);
    int tries = 0;
    int max = 4;
    if (menuStateGetRaceMode(menuState_) == 1) {
        max = 5;
    }
    do {
        if (++tries > max) {
            difficulty = menuStateGetDifficulty(menuState_);
            break;
        }
        if (++difficulty > max) {
            difficulty = 0;
        }
    } while (isLocked(progression_, menuStateGetRaceMode(menuState_), difficulty, 0, menuStateGetEnvironment(menuState_)));
    menuStateSetDifficulty(menuState_, difficulty);
    goTo(index, 0, 0, 0, 1);
}

void ChallengeSelectScreen::onLButton() {
    MenuState* menuState_ = menuState;
    Progression* progression_ = progression;
    if (menuStateGetRaceMode(menuState_) == 1) {
        s32 env = menuStateGetEnvironment(menuState_);
        int tries = 0;
        do {
            if (++tries > 3) {
                env = menuStateGetEnvironment(menuState_);
                break;
            }
            if (++env >= 3) {
                env = 0;
            }
        } while (isLocked(progression_, menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_), 0, env));
        menuStateSetEnvironment(menuState_, env);
        goTo(index, 0, 0, 0, 1);
    }
}

void ChallengeSelectScreen::showPurchaseRequiredMessage(u32 text, int menuItemIndex) {
    char msg[100];
    formatString(msg, sizeof(msg), "%s %s", text, Unk_ov003_021013f8_text("LockedGenericMessage"));
    messageScreenSetTitleByName(titleTextName());
    messageScreenSetTextByName(difficultyTextName());
    messageScreenSetLine1(msg);
    messageScreenSetLine2ByName("LockedRequirementPurchase");
    messageScreenShowTitle(1);
    messageScreenShowText(1);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    goTo(0x96, 0, 0, 0, 1);
}

void ChallengeSelectScreen::showLockedMessage() {
    u32 gold;
    u32 silver;
    u32 bronze;
    char title[255];
    char need[100];
    char msg[255];
    // REVISIT: declared C style in this order for the stack slots (medals before progression_, as in the ROM).
    MenuState* state;
    s32 difficulty;
    const char* level;
    const char* locked;
    const char* medals;
    Progression* progression_;
    progression_ = progression;
    state = menuState;
    difficulty = menuStateGetDifficulty(state);
    if (difficulty == 0) {
        level = "DifficultyPracticeButton";
    } else if (difficulty == 1) {
        level = "DifficultyEasyButton";
    } else if (difficulty == 2) {
        level = "DifficultyMediumButton";
    } else if (difficulty == 3) {
        level = "DifficultyHardButton";
    } else if (difficulty == 4) {
        level = "DifficultyExtremeButton";
    } else if (difficulty == 5) {
        level = "DifficultyInsaneButton";
    }
    getRequiredMedals(progression_, &gold, &silver, &bronze, menuStateGetRaceMode(state), difficulty, 0, 0);
    switch (menuStateGetRaceMode(state)) {
    case 1:
        locked = "LockedRaceMessage";
        break;
    case 7:
        locked = "LockedPuzzleMessage";
        break;
    case 8:
        locked = "LockedPlatformMessage";
        break;
    }
    formatString(title, sizeof(title), "%s %s", Unk_ov003_021013f8_text(level), Unk_ov003_021013f8_text(locked));
    if (gold != 0 && silver != 0) {
        formatString(need, sizeof(need), Unk_ov003_021013f8_text("LockedRequirementBronzeSilverGold"), bronze, silver, gold);
    } else if (silver != 0) {
        formatString(need, sizeof(need), Unk_ov003_021013f8_text("LockedRequirementBronzeSilver"), bronze, silver);
    } else {
        formatString(need, sizeof(need), Unk_ov003_021013f8_text("LockedRequirementBronze"), bronze);
    }
    switch (index) {
    case 100:
        medals = "LockedRequirementRaceMedals";
        break;
    case 0x65:
        medals = "LockedRequirementPuzzleMedals";
        break;
    case 0x66:
        medals = "LockedRequirementPlatformMedals";
        break;
    }
    formatString(msg, sizeof(msg), "%s %s %s", need, Unk_ov003_021013f8_text(medals),
                  Unk_ov003_021013f8_text("LockedRequirementDifficulty"));
    messageScreenSetTitleByName(titleTextName());
    messageScreenSetTextByName(difficultyTextName());
    messageScreenSetLine1(title);
    messageScreenSetLine2(msg);
    messageScreenShowTitle(1);
    messageScreenShowText(1);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    goTo(0x96, 0, 0, 0, 1);
}

// The title: the environment's for race, else the mode's.
// EVIDENCE: returns the text name "EnvironmentStadiumTitle".., "PuzzleModeTitle", "PlatformModeTitle". Was
//   func_02102320.
const char* ChallengeSelectScreen::titleTextName() {
    MenuState* menuState_ = menuState;
    if (menuStateGetRaceMode(menuState_) == 1) {
        if (menuStateGetEnvironment(menuState_) == 0) {
            return "EnvironmentStadiumTitle";
        } else if (menuStateGetEnvironment(menuState_) == 1) {
            return "EnvironmentDesertTitle";
        } else if (menuStateGetEnvironment(menuState_) == 2) {
            return "EnvironmentRallyTitle";
        }
    } else if (menuStateGetRaceMode(menuState_) == 7) {
        return "PuzzleModeTitle";
    } else if (menuStateGetRaceMode(menuState_) == 8) {
        return "PlatformModeTitle";
    }
    return "PlatformModeTitle";
}

// The difficulty's name.
// EVIDENCE: returns the text name "DifficultyPracticeButton".."DifficultyCustomButton". Was func_021022a4.
// REVISIT: dont_inline keeps it a call in vf29 (the ROM calls it from its three callers); what the original had is
// not known.
#pragma dont_inline on
const char* ChallengeSelectScreen::difficultyTextName() {
    switch (menuStateGetDifficulty(menuState)) {
    case 0:
        return "DifficultyPracticeButton";
    case 1:
        return "DifficultyEasyButton";
    case 2:
        return "DifficultyMediumButton";
    case 3:
        return "DifficultyHardButton";
    case 4:
        return "DifficultyExtremeButton";
    case 5:
        return "DifficultyInsaneButton";
    case 6:
        return "DifficultyCustomButton";
    default:
        return "DifficultyCustomButton";
    }
}
#pragma dont_inline reset

// How many challenges a mode has at a difficulty: the saved tracks for difficulty 6, 3 for puzzle (7) and platform
// (8), else 5.
// EVIDENCE: as above; makeItems makes that many items. Was func_ov003_02102278.
extern "C" s32 getChallengeCount(s32 mode, s32 diff) {
    if (diff == 6) {
        return savedTracks->savedCount();
    }
    if ((u32)(mode - 7) <= 1) {
        return 3;
    }
    return 5;
}

// A challenge's name: a saved track's for difficulty 6, else "<the environment's or the mode's prefix><the
// difficulty's letter><challenge + 1>".
// EVIDENCE: as above ("%s%c%d" with "TrackStadiumPrefix".. and 'A' + difficulty). Was func_ov003_021021c4.
extern "C" void getChallengeName(char* buf, int size, s32 mode, s32 diff, int challenge, s32 env) {
    const char* prefix;
    if (diff == 6) {
        TrackInfo rec;
        savedTracks->getInfo(challenge, &rec);
        copyString(buf, rec.trackName);
    }
    if (mode == 1 || mode == 2 || (u32)(mode - 4) <= 1) {
        if (env == 0) {
            prefix = "TrackStadiumPrefix";
        } else if (env == 1) {
            prefix = "TrackDesertPrefix";
        } else if (env == 2) {
            prefix = "TrackRallyPrefix";
        }
    } else if (mode == 7) {
        prefix = "TrackPuzzlePrefix";
    } else if (mode == 8) {
        prefix = "TrackPlatformPrefix";
    }
    formatString(buf, size, "%s%c%d", Unk_ov003_021013f8_text(prefix), (char)diff + 'A', challenge + 1);
}

// EVIDENCE: fills each challenge's ChallengeTimes: the gold/silver/bronze ghosts' times (readGhostTime) and the best
//   time for race, the progression tables' targets for puzzle and platform. Was func_02102000.
void ChallengeSelectScreen::readChallengeTimes() {
    MenuState* menuState_ = menuState;
    SaveTables* saveTables_ = saveTables;
    ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
    Progression* progression_ = progression;
    s32 diff = menuStateGetDifficulty(menuState_);
    s32 env = menuStateGetEnvironment(menuState_);
    s32 n = getChallengeCount(menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_));
    for (u32 i = 0; (int)i < n; i++) {
        if (menuStateGetRaceMode(menuState_) == 8) {
            getPlatformMedalTargets(progression_, &challengeTimes[i].goldRetries, &challengeTimes[i].silverRetries, &challengeTimes[i].bronzeRetries, 8, diff, i);
            challengeTimes[i].bestRetries = rec->getPlatformBestRetries(8, diff, (u8)i);
        } else if (menuStateGetRaceMode(menuState_) == 1) {
            challengeTimes[i].goldTime = readGhostTime(env, diff, (u8)i, 2);
            challengeTimes[i].silverTime = readGhostTime(env, diff, (u8)i, 1);
            challengeTimes[i].bronzeTime = readGhostTime(env, diff, (u8)i, 0);
            challengeTimes[i].bestTime = rec->getRaceBestTime(env, diff, i);
        } else if (menuStateGetRaceMode(menuState_) == 7) {
            getPuzzleMedalTargets(progression_, &challengeTimes[i].goldTime, &challengeTimes[i].silverTime, &challengeTimes[i].bronzeTime, 7, diff, (u8)i);
            challengeTimes[i].bestTime = rec->getPuzzleBestTime(diff, (u8)i);
        }
    }
}

// A ghost's time (its file's second word, when the first is 4).
// EVIDENCE: reads "ghosts/<env>/<difficulty>/<i>/<medal>.bin". Was func_02101f5c.
// REVISIT: dont_inline keeps it a call in readChallengeTimes, as in the ROM; what the original had is not known.
#pragma dont_inline on
s32 ChallengeSelectScreen::readGhostTime(s32 env, s32 diff, int challenge, s32 kind) {
    char path[0x60];
    RaceSetup* raceSetup_ = raceSetup;
    snprintf(path, sizeof(path), "ghosts/%s/%s/%d/%s.bin", getEnvironmentShortNameOf(env), raceSetupGetDifficultyNameOf(raceSetup_, diff), challenge,
             raceSetupGetMedalName(raceSetup_, kind));
    s32 time = 0;
    FileStream* file = fileSystem->open(path, 1);
    if (file != 0 && file->isOpen()) {
        file->unk_08 = 0;
        s32 v = 0;
        file->read(&v, 4);
        if (v == 4) {
            file->read(&time, 4);
        }
        file->close();
    }
    delete file;
    return time;
}
#pragma dont_inline reset

// A time as minutes:seconds:hundredths.
// EVIDENCE: formats "%.2d:%.2d:%.2d" ("-- :-- :--" for 0). Was func_02101eb0.
void ChallengeSelectScreen::formatTime(fx32 time, char* buf) {
    BOOL negative = FALSE;
    if (time < 0) {
        time *= -1;
        negative = TRUE;
    }
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    if (time == 0) {
        formatString(buf, 12, "-- :-- :--");
        return;
    }
    s32 seconds = time >> FX32_SHIFT;
    fx32 frac = time - (seconds << FX32_SHIFT);
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    s32 hundredths = FX_MulInline(frac, FX32_CONST(100)) >> FX32_SHIFT;
    if (negative) {
        formatString(buf, 10, "-%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    } else {
        formatString(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    }
}

// EVIDENCE: makes the four medal sprites (entries 0x87, 0x86, 0x85, 0xa0) and their time texts in titleMenu_. Was
//   func_02101a04.
void ChallengeSelectScreen::makeMedalNodes(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    // REVISIT: a struct of one only for the stack slot (after the assignments' temporaries, as in the ROM); as a
    // plain local the pointer took the slot before them. What the original had is not known.
    struct { UiFactory* p; } m;
    m.p = uiFactory;
    fx32 x;
    fx32 y;
    if (menuStateGetRaceMode(menuState) == 8) {
        x = challengeMode8MedalPos.x;
        y = challengeMode8MedalPos.y;
    } else {
        x = challengeMedalPos.x;
        y = challengeMedalPos.y;
    }
    goldIcon = makeEntryNode(m.p, 0x87, Unk_Vec2(x, y));
    titleMenu_.ptr->addNode(goldIcon);
    goldText = makeText(m.p, "", x + FX32_CONST(24), y - 0x4fff, 0, 0, 0, FX32_CONST(252));
    titleMenu_.ptr->addNode(toNodePtr(goldText.ptr));
    silverIcon = makeEntryNode(m.p, 0x86, Unk_Vec2(x, y + FX32_CONST(25)));
    titleMenu_.ptr->addNode(silverIcon);
    silverText = makeText(m.p, "", x + FX32_CONST(24), y + 0x14001, 0, 0, 0, FX32_CONST(252));
    titleMenu_.ptr->addNode(toNodePtr(silverText.ptr));
    bronzeIcon = makeEntryNode(m.p, 0x85, Unk_Vec2(x, y + FX32_CONST(50)));
    titleMenu_.ptr->addNode(bronzeIcon);
    bronzeText = makeText(m.p, "", x + FX32_CONST(24), y + 0x2d001, 0, 0, 0, FX32_CONST(252));
    titleMenu_.ptr->addNode(toNodePtr(bronzeText.ptr));
    bestIcon = makeEntryNode(m.p, 0xa0, Unk_Vec2(x, y + FX32_CONST(56)));
    titleMenu_.ptr->addNode(bestIcon);
    bestText = makeText(m.p, "", x + FX32_CONST(24), y + 0x46001, 0, 0, 0, FX32_CONST(252));
    titleMenu_.ptr->addNode(toNodePtr(bestText.ptr));
}

// The race screen (the top background by the environment).
// EVIDENCE: RaceChallengeSelectScreen: screen 100, ChallengeSelectScreen for race: top background by the
//   environment ("FrontEnd/Screen/StadiumTopBG"/"DesertTopBG"/"RallyTopBG"), back to 0x60
//   (RaceEnvironmentSelectScreen). Was Unk_ov003_021019ec.
struct RaceChallengeSelectScreen : ChallengeSelectScreen {
    RaceChallengeSelectScreen();
    virtual const char* topScreenBackground();
    virtual u32 backScreen();
};

// EVIDENCE: PuzzleChallengeSelectScreen: screen 0x65, ChallengeSelectScreen for puzzle: top
//   "FrontEnd/Screen/PuzzleTopBG", back to 0x5e. Was Unk_ov003_02101990.
struct PuzzleChallengeSelectScreen : ChallengeSelectScreen {
    PuzzleChallengeSelectScreen();
    // REVISIT: vf27 declared first for the order of the ARM copies, as in the ROM.
    virtual u32 backScreen();
    virtual const char* topScreenBackground();
};

// EVIDENCE: PlatformChallengeSelectScreen: screen 0x66, ChallengeSelectScreen for platform: top
//   "FrontEnd/Screen/PlatformTopBG", back to 0x5f. Was Unk_ov003_02101978.
struct PlatformChallengeSelectScreen : ChallengeSelectScreen {
    PlatformChallengeSelectScreen();
    // REVISIT: vf27 declared first for the order of the ARM copies, as in the ROM.
    virtual u32 backScreen();
    virtual const char* topScreenBackground();
};

RaceChallengeSelectScreen::RaceChallengeSelectScreen() : ChallengeSelectScreen(100) {}

const char* RaceChallengeSelectScreen::topScreenBackground() {
    switch (menuStateGetEnvironment(menuState)) {
    case 0:
        return "FrontEnd/Screen/StadiumTopBG";
    case 1:
        return "FrontEnd/Screen/DesertTopBG";
    case 2:
        return "FrontEnd/Screen/RallyTopBG";
    }
    return NULL;
}

PuzzleChallengeSelectScreen::PuzzleChallengeSelectScreen() : ChallengeSelectScreen(0x65) {}
PlatformChallengeSelectScreen::PlatformChallengeSelectScreen() : ChallengeSelectScreen(0x66) {}

#include <nitro/code32.h>
inline u32 RaceChallengeSelectScreen::backScreen() { return 0x60; }
inline u32 PuzzleChallengeSelectScreen::backScreen() { return 0x5e; }
inline const char* PuzzleChallengeSelectScreen::topScreenBackground() { return "FrontEnd/Screen/PuzzleTopBG"; }
inline u32 PlatformChallengeSelectScreen::backScreen() { return 0x5f; }
inline const char* PlatformChallengeSelectScreen::topScreenBackground() { return "FrontEnd/Screen/PlatformTopBG"; }
#include <nitro/codereset.h>

