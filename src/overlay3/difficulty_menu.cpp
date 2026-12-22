// Overlay 3, 0x021037c0..0x02103f74 (.text), 0x02121958..0x02121970 (.init), 0x02121c1c..0x02121c20 (.ctor),
// 0x02122c64..0x021230d4 (.data), 0x02126e00..0x02126e08 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf10/vf27/vf28 (ARM).
//
// The difficulty menu of a game mode (titles "RaceModeTitle", "PuzzleModeTitle", "PlatformModeTitle" by the menu
// state's menuStateGetRaceMode): DifficultySelectScreen, an abstract class derived from FrontEndMenuScreen
// (src/overlay3/front_end_screen.h), and three classes derived from it, which 0x02042b70 creates (src/core/state_machine_states.cpp):
// RaceDifficultySelectScreen (index 0x5d, race, all six difficulties), PuzzleDifficultySelectScreen (0x5e, puzzle) and
// PlatformDifficultySelectScreen (0x5f, platform). Its vf25 makes an item per difficulty ("DifficultyPracticeButton" ..
// "DifficultyExtremeButton", and "DifficultyInsaneButton" while insaneOffered is set); a difficulty the progression tables
// call locked (isDifficultyLocked) leads to 0x95 (Insane is left out instead), choosing it (vf15/vf16 call vf29) shows a
// message with the medals still needed; the others get a medal mark (unk_30) from the third save table and the place
// difficultyMedalMarkPos. vf8 draws the mode's three medal counts; vf23 stores the difficulty in the menu state.
// The object starts with the copies of the base's inline functions (D1, vf11, D0; vf10 is FrontEndScreen's),
// then the derived classes' constructors and the base's Thumb functions in the reverse of their order here, then the
// derived classes' copies.
// See docs/2026-12-10_object_ov003_021037c0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_screen.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// the progression tables' (src/io/progression.cpp)
void getRequiredMedals(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge, s32 environment);
BOOL isDifficultyLocked(Progression* self, s32 mode, s32 difficulty);

// menuState's functions (overlay 3, ARM)
void menuStateSetDifficulty(MenuState* self, int difficulty);
s32 menuStateGetRaceMode(MenuState* self);

// the message box (overlay 3, Thumb)
void messageScreenSetLine2(const char* text);
void messageScreenShowLine2(int showLine2);
void messageScreenSetLine1(const char* text);
void messageScreenShowLine1(int showLine1);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowTitle(int showTitle);

// NOTE: draws the three medal counts at pos; see the REVISIT at drawMedalCounts in src/overlay3/front_end_screen.cpp.
void drawMedalCounts(FrontEndScreen* self, Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, FxVec2* pos);
}

// ---- the unit ----

static const char* difficultyTitle(MenuState* self);


// REVISIT: named after its vtable (its constructor is inline in the three derived classes' constructors).
// EVIDENCE: DifficultySelectScreen: the abstract base of a game mode's difficulty menus 0x5d..0x5f: items
//   "DifficultyPracticeButton" .. "DifficultyExtremeButton" (and "DifficultyInsaneButton"), titles
//   "RaceModeTitle"/"PuzzleModeTitle"/"PlatformModeTitle", locked ones (isDifficultyLocked) show the medals needed;
//   back to 0x5c (SoloMenuScreen). Was Unk_ov003_02122c64.
// EVIDENCE: slots (were vf27..vf29, the derived classes' with them): itemScreen vf27 (where every difficulty
//   item leads: 0x60, 0x65, 0x66), backScreen vf28 (makeItems' back screen, 0x5c), showLockedMessage vf29
//   (chooseItem/onConfirmNoTarget on a locked item, 0x95: the medals needed into MessageScreen).
struct DifficultySelectScreen : FrontEndMenuScreen {
    u8 insaneOffered;  // EVIDENCE: makeItems adds "DifficultyInsaneButton" while it is set; RaceDifficultySelectScreen's constructor sets it. Was unk_E8.

    DifficultySelectScreen(u32 index_) : FrontEndMenuScreen(index_), insaneOffered(0) {}
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~DifficultySelectScreen() {}
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void chooseItem(int menuItemIndex);
    virtual void onConfirmNoTarget();
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual u32 itemScreen() = 0;
    virtual u32 backScreen() = 0;
    virtual void showLockedMessage(u32 text, int level);

    void addDifficultyItem(FrontEndMenuItems* items, int level, const char* name);
};

#include <nitro/codereset.h>

// The place of the medal mark (set by __sinit_ov003_02121958).
// EVIDENCE: DifficultySelectScreen: an item's medal mark place (spritePos). Was data_ov003_02126e00.
static FxVec2 difficultyMedalMarkPos(FX32_CONST(6), FX32_CONST(19));

static inline const char* lockedRequirementText(const char* name) {  // Was Unk_ov003_021037c0_text.
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

void DifficultySelectScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    addDifficultyItem(items, 0, "DifficultyPracticeButton");
    addDifficultyItem(items, 1, "DifficultyEasyButton");
    addDifficultyItem(items, 2, "DifficultyMediumButton");
    addDifficultyItem(items, 3, "DifficultyHardButton");
    addDifficultyItem(items, 4, "DifficultyExtremeButton");
    if (insaneOffered != 0) {
        addDifficultyItem(items, 5, "DifficultyInsaneButton");
    }
    layout_->shownCount = 6;
    layout_->backScreen = backScreen();
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

// EVIDENCE: adds the button of one difficulty ("DifficultyPracticeButton" ...): to 0x95 when the progression locks
//   it, else to the next screen with the best medal of its tracks (getMedals). Was func_02103c70.
void DifficultySelectScreen::addDifficultyItem(FrontEndMenuItems* items, int level, const char* name) {
    u32 next = itemScreen();
    if (level == 6) {
        next = 0x5b;
    }
    MenuState* menuState_ = menuState;
    Progression* progression_ = progression;
    SaveTables* saveTables_ = saveTables;
    ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
    if (isDifficultyLocked(progression_, menuStateGetRaceMode(menuState_), level)) {
        if (level != 5) {
            items->push_back(FrontEndMenuItem(name, 0x95, 0, 0, 0, 0));
        }
        return;
    }
    FrontEndMenuItem item(name, next, 0, 0, 0, 0);
    u8 best = 7;
    for (int k = 0; k < 3; k++) {
        int n = 3;
        if (index == 0x5d) {
            n = 5;
        }
        for (int i = 0; i < n; i++) {
            u8 medals = rec->getMedals(menuStateGetRaceMode(menuState_), k, level, i);
            u8 medalRank = ((u8)(medals & 1) << 3) | (medals >> 1);
            if (medalRank == 0) {
                best = 0;
                break;
            }
            if (medalRank < best) {
                best = medalRank;
            }
        }
    }
    u8 w = ((u8)(best & 8) >> 1) | (best << 1);
    if (w & 1) {
        item.sprite = 0x8a;
    }
    if (w & 2) {
        item.sprite = 0x89;
    } else if (w & 4) {
        item.sprite = 0x88;
    } else if (w & 8) {
        item.sprite = 0x85;
    }
    item.spritePos.x = difficultyMedalMarkPos.x;
    item.spritePos.y = difficultyMedalMarkPos.y;
    items->push_back(item);
}

BOOL DifficultySelectScreen::onItemChosen(int itemIndex) {
    menuStateSetDifficulty(menuState, itemIndex);
    return TRUE;
}

void DifficultySelectScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    MenuState* menuState_ = menuState;
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable_, difficultyTitle(menuState_)));
    SaveTables* saveTables_ = saveTables;
    ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
    drawMedalCounts(this, itemMenu_, rec->getMedalCount(2, menuStateGetRaceMode(menuState_)),
                        rec->getMedalCount(1, menuStateGetRaceMode(menuState_)), rec->getMedalCount(0, menuStateGetRaceMode(menuState_)),
                        &FxVec2(FX32_CONST(82), FX32_CONST(187)));
}

void DifficultySelectScreen::chooseItem(int menuItemIndex) {
    FrontEndMenuScreen::chooseItem(menuItemIndex);
    FrontEndMenuItem* it = &menuItems[menuItemIndex];
    if (it->target == 0x95) {
        showLockedMessage(it->text, menuItemIndex);
    }
}

void DifficultySelectScreen::onConfirmNoTarget() {
    FrontEndMenuItem* it = &menuItems[selected];
    if (it->target == 0x95) {
        showLockedMessage(it->text, selected);
    }
}

void DifficultySelectScreen::showLockedMessage(u32 text, int level) {
    u32 gold;
    u32 silver;
    u32 bronze;
    char title[255];
    char need[100];
    char msg[255];
    if (level == 6) {
        return;
    }
    Progression* progression_ = progression;
    getRequiredMedals(progression_, &gold, &silver, &bronze, menuStateGetRaceMode(menuState), level, 0, 0);
    const char* locked;
    switch (index) {
    case 0x5d:
        locked = "LockedRaceMessage";
        break;
    case 0x5e:
        locked = "LockedPuzzleMessage";
        break;
    case 0x5f:
        locked = "LockedPlatformMessage";
        break;
    }
    formatString(title, sizeof(title), "%s %s", text, lockedRequirementText(locked));
    if (gold != 0 && silver != 0) {
        formatString(need, sizeof(need), lockedRequirementText("LockedRequirementBronzeSilverGold"), bronze, silver, gold);
    } else if (silver != 0) {
        formatString(need, sizeof(need), lockedRequirementText("LockedRequirementBronzeSilver"), bronze, silver);
    } else {
        formatString(need, sizeof(need), lockedRequirementText("LockedRequirementBronze"), bronze);
    }
    const char* medals;
    switch (index) {
    case 0x5d:
        medals = "LockedRequirementRaceMedals";
        break;
    case 0x5e:
        medals = "LockedRequirementPuzzleMedals";
        break;
    case 0x5f:
        medals = "LockedRequirementPlatformMedals";
        break;
    }
    formatString(msg, sizeof(msg), "%s %s %s", need, lockedRequirementText(medals),
                  lockedRequirementText("LockedRequirementDifficulty"));
    messageScreenSetTitleByName(difficultyTitle(menuState));
    messageScreenSetLine1(title);
    messageScreenSetLine2(msg);
    messageScreenShowTitle(1);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    goTo(0x96, 0, 0, 0, 1);
}

// EVIDENCE: RaceDifficultySelectScreen: screen 0x5d, DifficultySelectScreen for race: the solo menu's "RaceButton"
//   leads to it, its items to 0x60 (RaceEnvironmentSelectScreen). Was Unk_ov003_02103864.
struct RaceDifficultySelectScreen : DifficultySelectScreen {
    RaceDifficultySelectScreen();
    virtual const char* topScreenBackground();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

// EVIDENCE: PuzzleDifficultySelectScreen: screen 0x5e, DifficultySelectScreen for puzzle: the solo menu's
//   "PuzzleButton" leads to it, its items to 0x65. Was Unk_ov003_0210383c.
struct PuzzleDifficultySelectScreen : DifficultySelectScreen {
    PuzzleDifficultySelectScreen();
    virtual const char* topScreenBackground();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

// EVIDENCE: PlatformDifficultySelectScreen: screen 0x5f, DifficultySelectScreen for platform: the solo menu's
//   "PlatformButton" leads to it, its items to 0x66. Was Unk_ov003_02103814.
struct PlatformDifficultySelectScreen : DifficultySelectScreen {
    PlatformDifficultySelectScreen();
    virtual const char* topScreenBackground();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

RaceDifficultySelectScreen::RaceDifficultySelectScreen() : DifficultySelectScreen(0x5d) {
    insaneOffered = 1;
}
PuzzleDifficultySelectScreen::PuzzleDifficultySelectScreen() : DifficultySelectScreen(0x5e) {}
PlatformDifficultySelectScreen::PlatformDifficultySelectScreen() : DifficultySelectScreen(0x5f) {}

// The title by the menu state's mode (1 race, 7 puzzle, else platform). Both callers inline it.
// REVISIT: a static function defined last, for the place of its strings in the pool (right after the inline
// functions', before showLockedMessage's); its unused copy is dropped by the link. What the original had is not known.
static const char* difficultyTitle(MenuState* self) {  // Was Unk_ov003_021037c0_title.
    if (menuStateGetRaceMode(self) == 1) {
        return "RaceModeTitle";
    } else if (menuStateGetRaceMode(self) == 7) {
        return "PuzzleModeTitle";
    }
    return "PlatformModeTitle";
}

#include <nitro/code32.h>
inline const char* RaceDifficultySelectScreen::topScreenBackground() { return "FrontEnd/Screen/RaceTopBG"; }
inline u32 RaceDifficultySelectScreen::itemScreen() { return 0x60; }
inline u32 RaceDifficultySelectScreen::backScreen() { return 0x5c; }
inline const char* PuzzleDifficultySelectScreen::topScreenBackground() { return "FrontEnd/Screen/PuzzleTopBG_B"; }
inline u32 PuzzleDifficultySelectScreen::itemScreen() { return 0x65; }
inline u32 PuzzleDifficultySelectScreen::backScreen() { return 0x5c; }
inline const char* PlatformDifficultySelectScreen::topScreenBackground() { return "FrontEnd/Screen/PlatformTopBG_B"; }
inline u32 PlatformDifficultySelectScreen::itemScreen() { return 0x66; }
inline u32 PlatformDifficultySelectScreen::backScreen() { return 0x5c; }
#include <nitro/codereset.h>

