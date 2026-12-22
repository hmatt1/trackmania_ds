// Overlay 3, 0x02117e0c..0x02117fd0 (.text), 0x021253fc..0x02125508 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// DeleteDataMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0xc), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the delete data menu. Its vf25 makes two items ("DeleteCustomButton"
// and "DeleteAllButton", both leading to 0xd, the delete data screen), the first at y 7, step 26, back to screen 6
// (the options menu); its vf23 tells screen 0xd what to delete (3 or 4, deleteDataScreenSetTarget); its vf8 adds the title
// "DataMenuTitle". The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb
// functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02117e0c_notes.md.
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

// REVISIT: overlay 3 (Thumb, the delete data screen's object 0x02117794): stores a and b in screen 0xd (its 0xf0,
// 0xf4) and clears its 0xec.
void deleteDataScreenSetTarget(s32 a, u8 b);
}

// ---- the unit ----

// EVIDENCE: DeleteDataMenuScreen: screen 0xc: top "FrontEnd/Screen/DeleteGameDataTopBG", title "DataMenuTitle",
//   items "DeleteCustomButton" and "DeleteAllButton" (both to 0xd, DeleteDataScreen). Was Unk_ov003_02117fb8.
struct DeleteDataMenuScreen : FrontEndMenuScreen {
    DeleteDataMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~DeleteDataMenuScreen() {}
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/DeleteGameDataTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

DeleteDataMenuScreen::DeleteDataMenuScreen() : FrontEndMenuScreen(0xc) {}

void DeleteDataMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("DeleteCustomButton", 0xd, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("DeleteAllButton", 0xd, 0, 0, 0, 0));
    layout_->backScreen = 6;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->itemRightX = FX32_CONST(247);
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

void DeleteDataMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "DataMenuTitle"));
}

BOOL DeleteDataMenuScreen::onItemChosen(int itemIndex) {
    switch (itemIndex) {
    case 0:
        deleteDataScreenSetTarget(3, 0xff);
        break;
    case 1:
        deleteDataScreenSetTarget(4, 0xff);
        break;
    }
    return TRUE;
}

