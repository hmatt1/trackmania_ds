// Overlay 3, 0x0210c654..0x0210c80c (.text), 0x0212444c..0x02124598 (.data): one translation unit, Thumb code but the
// two background names (ARM).
//
// StatisticsMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x88), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the statistics (results) menu. Its vf25 makes four items
// ("StatisticsRaceButton" leading to 0x89, "StatisticsPlatformButton" 0x8a, "StatisticsPuzzleButton" 0x8b,
// "StatisticsMultiplayerButton" 0x8c), four shown, the first at y 7, step 26, back to screen 0x87 (the profile menu);
// its vf8 adds the title "StatisticsMenuTitle". Unlike the main, shop, editor and profile menus, it declares no
// destructor: the implicit one's copies (D1, D0, Thumb, the class being read in Thumb mode) come first, then the
// copies of vf10 and vf11 (ARM: inline functions defined out of the class in an ARM block at the end, vf11 first for
// the order of their strings), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210c654_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
}

// ---- the unit ----

// EVIDENCE: StatisticsMenuScreen: screen 0x88, the profile menu's "ProfileStatisticsButton": top
//   "FrontEnd/Screen/ResultsTopBG", title "StatisticsMenuTitle", items "StatisticsRaceButton" (0x89),
//   "StatisticsPlatformButton" (0x8a), "StatisticsPuzzleButton" (0x8b), "StatisticsMultiplayerButton" (0x8c). Was
//   Unk_ov003_0210c7f4.
struct StatisticsMenuScreen : FrontEndMenuScreen {
    StatisticsMenuScreen();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

StatisticsMenuScreen::StatisticsMenuScreen() : FrontEndMenuScreen(0x88) {}

void StatisticsMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "StatisticsMenuTitle"));
}

void StatisticsMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("StatisticsRaceButton", 0x89, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("StatisticsPlatformButton", 0x8a, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("StatisticsPuzzleButton", 0x8b, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("StatisticsMultiplayerButton", 0x8c, 0, 0, 0, 0));
    layout_->backScreen = 0x87;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 4;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

#include <nitro/code32.h>

inline const char* StatisticsMenuScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericSixButtonBottomBG";
}

inline const char* StatisticsMenuScreen::topScreenBackground() {
    return "FrontEnd/Screen/ResultsTopBG";
}

#include <nitro/codereset.h>

