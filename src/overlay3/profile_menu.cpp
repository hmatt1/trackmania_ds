// Overlay 3, 0x02100a00..0x02100c3c (.text), 0x021220a0..0x021221d8 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// ProfileMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x87), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the profile menu. Its vf25 makes four items ("ProfileNameButton"
// leading to 8, "ProfileVehicleButton" 0x8f, "ProfileStatisticsButton" 0x88, "ProfileSwitchButton" 0x90), five shown,
// the first at y 7, step 26, back to screen 5 (the main menu); its vf8 adds the title "ProfileMenuTitle"; its vf24
// refuses to leave while the save tables' isDirty is true (a message, screen 0x55); its leave, leaving for the
// name entry (8), hands the current profile's name to nameEntryScreenSetName. The object starts with the copies of its
// inline functions (D1, vf10, vf11, D0), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02100a00_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Profile (src/io/save_tables.h) in place of a view; Profile was Unk_ov003_02100bfc_Profile (a view) here.

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
void saveScreenStart(int a, int b, int c, int d);

// overlay 3 (Thumb)
void nameEntryScreenSetName(char* name);
}

// ---- the unit ----

// EVIDENCE: ProfileMenuScreen: screen 0x87, the profile menu: top "FrontEnd/Screen/ProfileTopBG", title
//   "ProfileMenuTitle", items "ProfileNameButton" (8), "ProfileVehicleButton" (0x8f), "ProfileStatisticsButton"
//   (0x88), "ProfileSwitchButton" (0x90); the main menu's "ProfileButton" leads to it. Was Unk_ov003_02100c24.
struct ProfileMenuScreen : FrontEndMenuScreen {
    ProfileMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ProfileMenuScreen() {}
    virtual void leave(int nextState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ProfileTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onBack();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

ProfileMenuScreen::ProfileMenuScreen() : FrontEndMenuScreen(0x87) {}

void ProfileMenuScreen::leave(int nextState) {
    FrontEndMenuScreen::leave(nextState);
    if (nextState == 8) {
        SaveTables* saveTables_ = saveTables;
        nameEntryScreenSetName(((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->name);
    }
}

void ProfileMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("ProfileNameButton", 8, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ProfileVehicleButton", 0x8f, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ProfileStatisticsButton", 0x88, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ProfileSwitchButton", 0x90, 0, 0, 0, 0));
    layout_->backScreen = 5;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 5;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

void ProfileMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "ProfileMenuTitle"));
}

BOOL ProfileMenuScreen::onBack() {
    if (saveTables->isDirty()) {
        saveScreenStart(5, 1, 0, 3);
        goTo(0x55, 2, 0, 0, 1);
        return FALSE;
    }
    return TRUE;
}

