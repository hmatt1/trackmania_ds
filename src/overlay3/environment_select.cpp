// Overlay 3, 0x02100c3c..0x021013f8 (.text), 0x02121900..0x02121918 (.init), 0x02121c14..0x02121c18 (.ctor),
// 0x021221d8..0x02122688 (.data), 0x02126de0..0x02126de8 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf27/vf28 (ARM).
//
// The environment menu (title "RaceEnviromentSelectMenuTitle"): EnvironmentSelectScreen, an abstract class derived from
// FrontEndMenuScreen (src/unk_ov003_0211fbb0.h), and four classes derived from it, which 0x02042b70 creates
// (src/unk_02042a10.cpp): RaceEnvironmentSelectScreen (index 0x60), PuzzleEnvironmentSelectScreen (0x61), PlatformEnvironmentSelectScreen (0x62) and
// EditorEnvironmentSelectScreen (99). They differ only in vf27 (where an environment's item leads) and vf28 (the screen to go
// back to). Its vf25 makes three items ("EnvironmentStadiumButton", "EnvironmentDesertButton",
// "EnvironmentRallyButton", environments 0..2); an environment the progression tables (progression, isEnvironmentLocked)
// say is locked leads to 0x95 instead (only for index 0x60), and choosing it (vf15/vf16 call vf29) shows a message
// with the medals still needed for the menu state's difficulty. For index 0x60 each item also gets a medal mark
// (unk_30) from the third save table and the place environmentMedalMarkPos, and vf8 draws the medal counts
// (drawMedalCounts). vf23 stores the chosen environment in the menu state (menuStateSetEnvironment).
// The object starts with the copies of the base's inline functions (D1, vf10, vf11, D0), then the derived classes'
// constructors and the base's Thumb functions in the reverse of their order here, then the derived classes' copies.
// See docs/2026-12-10_object_ov003_02100c3c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// the progression tables' (src/unk_020bc444.cpp)
void getRequiredMedals(Progression* self, u32* gold, u32* silver, u32* bronze, s32 mode, s32 difficulty, s32 challenge, s32 environment);
BOOL isEnvironmentLocked(Progression* self, s32 unused, s32 difficulty, s32 environment);

// menuState's functions (overlay 3, ARM)
s32 menuStateGetDifficulty(MenuState* self);
void menuStateSetEnvironment(MenuState* self, s32 environment);
s32 menuStateGetRaceMode(MenuState* self);

// the message box (overlay 3, Thumb)
void messageScreenSetLine2(const char* text);
void messageScreenShowLine2(int showLine2);
void messageScreenSetLine1(const char* text);
void messageScreenShowLine1(int showLine1);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowTitle(int showTitle);

// NOTE: draws the three medal counts at pos; see the REVISIT at drawMedalCounts in src/unk_ov003_02111904.cpp.
void drawMedalCounts(FrontEndScreen* self, Unk_Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, Unk_Vec2* pos);
}

// ---- the unit ----

// REVISIT: named after its vtable (its constructor is inline in the four derived classes' constructors).
// EVIDENCE: EnvironmentSelectScreen: the abstract base of the environment menus 0x60..0x63: top
//   "FrontEnd/Screen/EnvironmentTopBG", title "RaceEnviromentSelectMenuTitle", items
//   "EnvironmentStadiumButton"/"EnvironmentDesertButton"/"EnvironmentRallyButton" (environments 0..2), onItemChosen
//   stores the environment in the menu state; locked ones show "LockedStadiumMessage".. with the medals needed. Was
//   Unk_ov003_021221d8.
// EVIDENCE: slots (were vf27..vf29, the derived classes' with them): itemScreen vf27 (the screen every
//   environment item leads to: 100, 0x65, 0x66, 0x69), backScreen vf28 (makeItems' back screen: 0x5d, 0x5e, 0x5f,
//   0x67), showLockedMessage vf29 (chooseItem/onConfirmNoItem on a locked item, 0x95: "Locked<Env>Message" and
//   the medals needed into MessageScreen). addEnvironmentItem was func_021010f8 (adds one environment's item).
struct EnvironmentSelectScreen : FrontEndMenuScreen {
    u8 unk_E8;

    EnvironmentSelectScreen(u32 index_) : FrontEndMenuScreen(index_), unk_E8(0) {}
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~EnvironmentSelectScreen() {}
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/EnvironmentTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void chooseItem(int menuItemIndex);
    virtual void onConfirmNoItem();
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual u32 itemScreen() = 0;
    virtual u32 backScreen() = 0;
    virtual void showLockedMessage(u32 text, int env);

    void addEnvironmentItem(FrontEndMenuItems* items, int env, const char* name);
};

#include <nitro/codereset.h>

// The place of the medal mark (set by __sinit_ov003_02121900).
// EVIDENCE: EnvironmentSelectScreen: an item's medal mark place (spritePos). Was data_ov003_02126de0.
static Unk_Vec2 environmentMedalMarkPos(FX32_CONST(6), FX32_CONST(19));

static inline const char* Unk_ov003_02100c3c_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

void EnvironmentSelectScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    addEnvironmentItem(items, 0, "EnvironmentStadiumButton");
    addEnvironmentItem(items, 1, "EnvironmentDesertButton");
    addEnvironmentItem(items, 2, "EnvironmentRallyButton");
    layout_->backScreen = backScreen();
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

// REVISIT: the menu state read through an inline function in addEnvironmentItem: its local then takes r4 and `this` r5,
// as in the ROM (read from the global, the two are swapped); what the original had is not known.
static inline MenuState* Unk_ov003_02100c3c_state() { return menuState; }

void EnvironmentSelectScreen::addEnvironmentItem(FrontEndMenuItems* items, int env, const char* name) {
    u32 next = itemScreen();
    MenuState* state = Unk_ov003_02100c3c_state();
    Progression* progression_ = progression;
    if (index == 0x60 && isEnvironmentLocked(progression_, 1, menuStateGetDifficulty(state), env)) {
        items->push_back(FrontEndMenuItem(name, 0x95, unk_E8 ? 2 : 0, 0, 0, 0));
        return;
    }
    FrontEndMenuItem item(name, next, unk_E8 ? 2 : 0, 0, 0, 0);
    if (index == 0x60) {
        SaveTables* saveTables_ = saveTables;
        ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
        u8 best = 7;
        for (int i = 0; i < 5; i++) {
            u8 medals = rec->getMedals(menuStateGetRaceMode(state), env, menuStateGetDifficulty(state), i);
            u8 medalRank = ((u8)(medals & 1) << 3) | (medals >> 1);
            if (medalRank == 0) {
                best = 0;
                break;
            }
            if (medalRank < best) {
                best = medalRank;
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
        item.spritePos.x = environmentMedalMarkPos.x;
        item.spritePos.y = environmentMedalMarkPos.y;
    }
    items->push_back(item);
}

BOOL EnvironmentSelectScreen::onItemChosen(int itemIndex) {
    menuStateSetEnvironment(menuState, itemIndex);
    return TRUE;
}

void EnvironmentSelectScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "RaceEnviromentSelectMenuTitle"));
    if (index == 0x60) {
        SaveTables* saveTables_ = saveTables;
        ProfileProgress* rec = (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
        drawMedalCounts(this, itemMenu_, rec->getMedalCount(2, 1), rec->getMedalCount(1, 1), rec->getMedalCount(0, 1),
                            &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
    }
}

void EnvironmentSelectScreen::chooseItem(int menuItemIndex) {
    FrontEndMenuScreen::chooseItem(menuItemIndex);
    FrontEndMenuItem* it = &menuItems[menuItemIndex];
    if (it->target == 0x95) {
        showLockedMessage(it->text, menuItemIndex);
    }
}

void EnvironmentSelectScreen::onConfirmNoItem() {
    FrontEndMenuItem* it = &menuItems[selected];
    if (it->target == 0x95) {
        showLockedMessage(it->text, selected);
    }
}

void EnvironmentSelectScreen::showLockedMessage(u32 text, int env) {
    u32 gold;
    u32 silver;
    u32 bronze;
    char title[255];
    char need[100];
    char msg[255];
    Progression* progression_ = progression;
    MenuState* state = menuState;
    getRequiredMedals(progression_, &gold, &silver, &bronze, menuStateGetRaceMode(state), menuStateGetDifficulty(state), 0, env);
    const char* level;
    switch (menuStateGetDifficulty(state)) {
    case 0:
        level = "DifficultyPracticeButton";
        break;
    case 1:
        level = "DifficultyEasyButton";
        break;
    case 2:
        level = "DifficultyMediumButton";
        break;
    case 3:
        level = "DifficultyHardButton";
        break;
    case 4:
        level = "DifficultyExtremeButton";
        break;
    case 5:
        level = "DifficultyInsaneButton";
        break;
    }
    const char* locked;
    switch (env) {
    case 0:
        locked = "LockedStadiumMessage";
        break;
    case 1:
        locked = "LockedDesertMessage";
        break;
    case 2:
        locked = "LockedRallyMessage";
        break;
    }
    formatString(title, sizeof(title), "%s %s", Unk_ov003_02100c3c_text(level), Unk_ov003_02100c3c_text(locked));
    if (gold != 0 && silver != 0) {
        formatString(need, sizeof(need), Unk_ov003_02100c3c_text("LockedRequirementBronzeSilverGold"), bronze, silver, gold);
    } else if (silver != 0) {
        formatString(need, sizeof(need), Unk_ov003_02100c3c_text("LockedRequirementBronzeSilver"), bronze, silver);
    } else {
        formatString(need, sizeof(need), Unk_ov003_02100c3c_text("LockedRequirementBronze"), bronze);
    }
    formatString(msg, sizeof(msg), "%s %s %s", need, Unk_ov003_02100c3c_text("LockedRequirementRaceMedals"),
                  Unk_ov003_02100c3c_text("LockedRequirementEnvironment"));
    messageScreenSetTitleByName("RaceEnviromentSelectMenuTitle");
    messageScreenSetLine1(title);
    messageScreenSetLine2(msg);
    messageScreenShowTitle(1);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    goTo(0x96, 0, 0, 0, 1);
}

// EVIDENCE: RaceEnvironmentSelectScreen: screen 0x60, EnvironmentSelectScreen for race: its items lead to 100
//   (RaceChallengeSelectScreen), back to 0x5d (RaceDifficultySelectScreen); only 0x60 checks isEnvironmentLocked
//   and draws medal marks. Was Unk_ov003_02100d14.
struct RaceEnvironmentSelectScreen : EnvironmentSelectScreen {
    RaceEnvironmentSelectScreen();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

// EVIDENCE: PuzzleEnvironmentSelectScreen: screen 0x61, EnvironmentSelectScreen for puzzle: items lead to 0x65
//   (PuzzleChallengeSelectScreen), back to 0x5e (PuzzleDifficultySelectScreen). Was Unk_ov003_02100cec.
struct PuzzleEnvironmentSelectScreen : EnvironmentSelectScreen {
    PuzzleEnvironmentSelectScreen();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

// EVIDENCE: PlatformEnvironmentSelectScreen: screen 0x62, EnvironmentSelectScreen for platform: items lead to 0x66
//   (PlatformChallengeSelectScreen), back to 0x5f (PlatformDifficultySelectScreen). Was Unk_ov003_02100cc4.
struct PlatformEnvironmentSelectScreen : EnvironmentSelectScreen {
    PlatformEnvironmentSelectScreen();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

// EVIDENCE: EditorEnvironmentSelectScreen: screen 99, EnvironmentSelectScreen of the editor: the editor menu's
//   "CreateChallengeButton" leads to it, its items lead to 0x69 (TimeOfDayMenuScreen), back to 0x67
//   (EditorMenuScreen). Was Unk_ov003_02100c9c.
struct EditorEnvironmentSelectScreen : EnvironmentSelectScreen {
    EditorEnvironmentSelectScreen();
    virtual u32 itemScreen();
    virtual u32 backScreen();
};

RaceEnvironmentSelectScreen::RaceEnvironmentSelectScreen() : EnvironmentSelectScreen(0x60) {}
PuzzleEnvironmentSelectScreen::PuzzleEnvironmentSelectScreen() : EnvironmentSelectScreen(0x61) {}
PlatformEnvironmentSelectScreen::PlatformEnvironmentSelectScreen() : EnvironmentSelectScreen(0x62) {}
EditorEnvironmentSelectScreen::EditorEnvironmentSelectScreen() : EnvironmentSelectScreen(99) {}

#include <nitro/code32.h>
inline u32 RaceEnvironmentSelectScreen::itemScreen() { return 100; }
inline u32 RaceEnvironmentSelectScreen::backScreen() { return 0x5d; }
inline u32 PuzzleEnvironmentSelectScreen::itemScreen() { return 0x65; }
inline u32 PuzzleEnvironmentSelectScreen::backScreen() { return 0x5e; }
inline u32 PlatformEnvironmentSelectScreen::itemScreen() { return 0x66; }
inline u32 PlatformEnvironmentSelectScreen::backScreen() { return 0x5f; }
inline u32 EditorEnvironmentSelectScreen::itemScreen() { return 0x69; }
inline u32 EditorEnvironmentSelectScreen::backScreen() { return 0x67; }
#include <nitro/codereset.h>

