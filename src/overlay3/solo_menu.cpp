// Overlay 3, 0x02103f74..0x0210435c (.text), 0x021230d4..0x0212324c (.data): one translation unit, Thumb code but the
// copies of the class's inline functions (ARM).
//
// The solo menu ("SoloMenuTitle"): SoloMenuScreen (index 0x5c), derived from FrontEndMenuScreen
// (src/unk_ov003_0211fbb0.h). Its vf25 makes five items: "RaceButton" (to 0x5d), "PlatformButton" (0x5f) and
// "PuzzleButton" (0x5e), each locked (0x95) until the progression tables open it, "QuickRaceButton" (0x5b) and
// "CustomRaceButton" (0x68 while a saved custom track is in use, else 0x98). Choosing a locked one (vf15/vf16) shows
// a message box; vf23 stores the game mode in the menu state (1 race, 8 platform, 7 puzzle, 3 quick race; custom race:
// 1 and the difficulty 6, unless it leads to 0x98).
// See docs/2026-12-10_object_ov003_02103f74_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;
extern SavedTracks* savedTracks;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// the progression tables' (src/unk_020bc444.cpp): the platform and puzzle modes are open
BOOL isPlatformModeOpen(Progression* self);
u8 isPuzzleModeOpen(Progression* self);

// menuState's functions (overlay 3, ARM)
void menuStateSetDifficulty(MenuState* self, int difficulty);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);

// the message box (overlay 3, Thumb)
void messageScreenSetLine2ByName(const char* name);
void messageScreenShowLine2(int showLine2);
void messageScreenSetLine1ByName(const char* name);
void messageScreenShowLine1(int showLine1);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowTitle(int showTitle);
}

// ---- the unit ----

// EVIDENCE: SoloMenuScreen: screen 0x5c, the solo menu: title "SoloMenuTitle", items "RaceButton" (0x5d),
//   "PlatformButton" (0x5f), "PuzzleButton" (0x5e), "QuickRaceButton" (0x5b), "CustomRaceButton"; the main menu's
//   "SoloButton" leads to it. Was Unk_ov003_02104344.
struct SoloMenuScreen : FrontEndMenuScreen {
    SoloMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~SoloMenuScreen() {}
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/GameModeTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void chooseItem(int menuItemIndex);
    virtual void onConfirmNoItem();
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

SoloMenuScreen::SoloMenuScreen() : FrontEndMenuScreen(0x5c) {}

void SoloMenuScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "SoloMenuTitle"));
}

void SoloMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    // REVISIT: i and used declared first, for their registers and stack places.
    s32 i;
    BOOL used;
    Progression* progression_ = progression;
    SavedTracks* save = savedTracks;
    used = FALSE;
    for (i = 0; i < save->savedCount(); i++) {
        TrackInfo rec;
        save->getInfo(i, &rec);
        if (rec.isValidated()) {
            used = TRUE;
            break;
        }
    }
    u32 custom = used ? 0x68 : 0x98;
    u32 platform = isPlatformModeOpen(progression_) ? 0x5f : 0x95;
    u32 puzzle = isPuzzleModeOpen(progression_) ? 0x5e : 0x95;
    items->push_back(FrontEndMenuItem("RaceButton", 0x5d, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("PlatformButton", platform, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("PuzzleButton", puzzle, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("QuickRaceButton", 0x5b, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("CustomRaceButton", custom, 0, 0, 0, 0));
    layout_->backScreen = 5;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 5;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

void SoloMenuScreen::chooseItem(int menuItemIndex) {
    FrontEndMenuScreen::chooseItem(menuItemIndex);
    if (menuItems[menuItemIndex].target == 0x95) {
        if (menuItemIndex == 1) {
            messageScreenSetTitleByName("PlatformButton");
            messageScreenSetLine1ByName("LockedPlatformMessage");
            messageScreenSetLine2ByName("LockedPlatformMode");
        } else {
            messageScreenSetTitleByName("PuzzleButton");
            messageScreenSetLine1ByName("LockedPuzzleMessage");
            messageScreenSetLine2ByName("LockedPuzzleMode");
        }
        messageScreenShowTitle(1);
        messageScreenShowLine1(1);
        messageScreenShowLine2(1);
        goTo(0x96, 0, 0, 0, 1);
    }
}

void SoloMenuScreen::onConfirmNoItem() {
    if (menuItems[selected].target == 0x95) {
        if (selected == 1) {
            messageScreenSetTitleByName("PlatformButton");
            messageScreenSetLine1ByName("LockedPlatformMessage");
            messageScreenSetLine2ByName("LockedPlatformMode");
        } else {
            messageScreenSetTitleByName("PuzzleButton");
            messageScreenSetLine1ByName("LockedPuzzleMessage");
            messageScreenSetLine2ByName("LockedPuzzleMode");
        }
        messageScreenShowTitle(1);
        messageScreenShowLine1(1);
        messageScreenShowLine2(1);
        goTo(0x96, 0, 0, 0, 1);
    }
}

BOOL SoloMenuScreen::onItemChosen(int itemIndex) {
    MenuState* menuState_ = menuState;
    switch (itemIndex) {
    case 0:
        menuStateSetRaceMode(menuState_, 1);
        break;
    case 1:
        menuStateSetRaceMode(menuState_, 8);
        break;
    case 2:
        menuStateSetRaceMode(menuState_, 7);
        break;
    case 3:
        menuStateSetRaceMode(menuState_, 3);
        break;
    case 4:
        if (menuItems[4].target == 0x98) {
            return FALSE;
        }
        menuStateSetRaceMode(menuState_, 1);
        menuStateSetDifficulty(menuState_, 6);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

