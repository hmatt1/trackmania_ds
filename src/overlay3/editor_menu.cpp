// Overlay 3, 0x02100824..0x02100a00 (.text), 0x02121f80..0x021220a0 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// EditorMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x67), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the editor menu. Its vf25 makes three items
// ("CreateChallengeButton" leading to 99, "LoadChallengeButton" 0x68, "ShareChallengeButton" 0x38), three shown, the
// first at y 7, step 26, back to screen 5 (the main menu), and sets the menu state's menuStateSetTrack value to -1;
// its vf8 adds the title "EditorMenuTitle"; its vf3 sets raceSetup->trackNumber to -1. The object starts with the
// copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02100824_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "race_setup.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// menuState's functions (overlay 3, ARM)
void menuStateSetTrack(MenuState* self, s32 track);
}

// ---- the unit ----

// EVIDENCE: EditorMenuScreen: screen 0x67, the editor menu: top "FrontEnd/Screen/EditorTopBG", title
//   "EditorMenuTitle", items "CreateChallengeButton" (99), "LoadChallengeButton" (0x68), "ShareChallengeButton"
//   (0x38); the main menu's "EditorButton" leads to it. Was Unk_ov003_021009e8.
struct EditorMenuScreen : FrontEndMenuScreen {
    EditorMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~EditorMenuScreen() {}
    virtual void enter(int prevState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/EditorTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

EditorMenuScreen::EditorMenuScreen() : FrontEndMenuScreen(0x67) {}

void EditorMenuScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
    raceSetup->trackNumber = -1;
}

void EditorMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("CreateChallengeButton", 99, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("LoadChallengeButton", 0x68, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ShareChallengeButton", 0x38, 0, 0, 0, 0));
    layout_->backScreen = 5;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
    menuStateSetTrack(menuState, -1);
}

void EditorMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "EditorMenuTitle"));
}

