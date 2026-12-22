// Overlay 3, 0x0211bd7c..0x0211bf74 (.text), 0x02126488..0x021265a8 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The time of day menu ("DaytimeMenuTitle"): TimeOfDayMenuScreen (index 0x69), derived from FrontEndMenuScreen
// (src/overlay3/front_end_screen.h). Its vf25 makes three items ("DaytimeSunriseButton", "DaytimeDaytimButton",
// "DaytimeSunsetButton"), each leading to 0x5b, three shown, back to 99 (the last of the environment menus); its vf23
// stores the chosen time (0..2) in the menu state (menuStateSetTimeOfDay).
// The object starts with the copies of the inline functions (D1, vf11, vf10, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0211bd7c_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"

#include <nitro/code32.h>
#include "front_end_screen.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// menuState's functions (overlay 3, ARM, src/overlay3/menu_state.cpp)
void menuStateSetTimeOfDay(MenuState* self, s32 timeOfDay);
}

// ---- the unit ----

// EVIDENCE: TimeOfDayMenuScreen: screen 0x69: top "FrontEnd/Screen/SunsetTopBG", title "DaytimeMenuTitle", items
//   "DaytimeSunriseButton"/"DaytimeDaytimButton"/"DaytimeSunsetButton" (to 0x5b), back to 99
//   (EditorEnvironmentSelectScreen). Was Unk_ov003_0211bf5c.
struct TimeOfDayMenuScreen : FrontEndMenuScreen {
    TimeOfDayMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~TimeOfDayMenuScreen() {}
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    // REVISIT: bottomScreenBackground declared before topScreenBackground for the order of their copies and strings (bottomScreenBackground's first in the ROM).
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/SunsetTopBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

TimeOfDayMenuScreen::TimeOfDayMenuScreen() : FrontEndMenuScreen(0x69) {}

void TimeOfDayMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("DaytimeSunriseButton", 0x5b, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("DaytimeDaytimButton", 0x5b, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("DaytimeSunsetButton", 0x5b, 2, 0, 0, 0));
    layout_->backScreen = 99;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

BOOL TimeOfDayMenuScreen::onItemChosen(int itemIndex) {
    MenuState* menuState_ = menuState;
    switch (itemIndex) {
    case 0:
        menuStateSetTimeOfDay(menuState_, 0);
        break;
    case 1:
        menuStateSetTimeOfDay(menuState_, 1);
        break;
    case 2:
        menuStateSetTimeOfDay(menuState_, 2);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void TimeOfDayMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "DaytimeMenuTitle"));
}

