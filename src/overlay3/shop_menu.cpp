// Overlay 3, 0x02100674..0x02100824 (.text), 0x02121e6c..0x02121f80 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// ShopMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x78), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the shop menu. Its vf25 makes three items ("ShopSkinsButton" leading
// to 0x7c, "ShopBlocksButton" 0x7b, "ShopTracksButton" 0x7d), three shown, the first at y 7, step 26, back to screen
// 5 (the main menu); its vf8 adds the title "ShopMenuTitle". The object starts with the copies of its inline
// functions (D1, vf10, vf11, D0), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02100674_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
}

// ---- the unit ----

// EVIDENCE: ShopMenuScreen: screen 0x78, the shop menu: top "FrontEnd/Screen/ShopTopScreenBG", title
//   "ShopMenuTitle", items "ShopSkinsButton" (0x7c), "ShopBlocksButton" (0x7b), "ShopTracksButton" (0x7d); the main
//   menu's "ShopButton" leads to it. Was Unk_ov003_0210080c.
struct ShopMenuScreen : FrontEndMenuScreen {
    ShopMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ShopMenuScreen() {}
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ShopTopScreenBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

ShopMenuScreen::ShopMenuScreen() : FrontEndMenuScreen(0x78) {}

void ShopMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "ShopMenuTitle"));
}

void ShopMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("ShopSkinsButton", 0x7c, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ShopBlocksButton", 0x7b, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ShopTracksButton", 0x7d, 0, 0, 0, 0));
    layout_->backScreen = 5;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

