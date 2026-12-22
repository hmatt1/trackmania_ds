// Overlay 3, 0x021189d4..0x02119020 (.text), 0x021257e4..0x02125988 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The shop's skin lists: three classes derived from ShopSkinListScreen (src/overlay3/shop_skin_viewer.h), one per car,
// which 0x02042b70 creates (src/core/state_machine_states.cpp): ShopSkinsStadiumScreen (index 0x81, car 0), ShopSkinsDesertScreen (0x82,
// car 1) and ShopSkinsRallyScreen (0x83, car 2). The constructor sets the car (car, was unk_E8); vf25 adds the car's skins
// (progression's skins whose car is the list's, the base's vf28 of kind 2) and goes back to 0x7c; vf27 is the title
// "ShopSkinsButton". onLButton makes the next car the menu state's and goes to its list; onRButton goes to a block list
// (0x7e..0x80).
// The object starts with the copies of the inline functions (the three vf27, then ShopSkinListScreen's vf10 and vf11,
// which the link keeps here), then the Thumb functions in the reverse of their order here. The destructors are out
// of line; their D2 is not used and the link drops it, as the constructors' C2.
// See docs/2026-12-10_object_ov003_021189d4_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>
#include <vector>

#include "menus/ui_nodes.h"
#include "ref_counted.h"
#include "name_table.h"
#include "visual3d.h"
#include "application.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include "shop_skin_viewer.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct MenuState;
extern "C" {
extern MenuState* menuState;

void saveScreenStart(int a, int b, int c, int d);
SkinShopEntry* getSkinShopEntry(Progression* self, s32 skinIndex);

// menuState's functions (overlay 3, ARM)
void menuStateSetEnvironment(MenuState* self, s32 environment);
}

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: ShopSkinsStadiumScreen: screen 0x81, the skins of car 0: ShopSkinsEnvironmentScreen's
//   "EnvironmentStadiumButton" leads to it; title "ShopSkinsButton". Was Unk_ov003_02119000.
struct ShopSkinsStadiumScreen : ShopSkinListScreen {
    ShopSkinsStadiumScreen();
    virtual ~ShopSkinsStadiumScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopSkinsButton"; }
};

// EVIDENCE: ShopSkinsDesertScreen: screen 0x82, the skins of car 1 ("EnvironmentDesertButton" of 0x7c); title
//   "ShopSkinsButton". Was Unk_ov003_02118df8.
struct ShopSkinsDesertScreen : ShopSkinListScreen {
    ShopSkinsDesertScreen();
    virtual ~ShopSkinsDesertScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopSkinsButton"; }
};

// EVIDENCE: ShopSkinsRallyScreen: screen 0x83, the skins of car 2 ("EnvironmentRallyButton" of 0x7c); title
//   "ShopSkinsButton". Was Unk_ov003_02118bf0.
struct ShopSkinsRallyScreen : ShopSkinListScreen {
    ShopSkinsRallyScreen();
    virtual ~ShopSkinsRallyScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopSkinsButton"; }
};

#include <nitro/codereset.h>

ShopSkinsStadiumScreen::ShopSkinsStadiumScreen() : ShopSkinListScreen(0x81) {
    car = 0;
}

ShopSkinsStadiumScreen::~ShopSkinsStadiumScreen() {}

void ShopSkinsStadiumScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7c;
    s32 n = progression->skinCount;
    for (int i = 0; i < n; i++) {
        if (getSkinShopEntry(progression, i)->car == 0) {
            addShopItem(items, 2, i);
        }
    }
}

void ShopSkinsStadiumScreen::onRButton() {
    saveScreenStart(0x7e, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopSkinsStadiumScreen::onLButton() {
    menuStateSetEnvironment(menuState, 1);
    saveScreenStart(0x82, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

ShopSkinsDesertScreen::ShopSkinsDesertScreen() : ShopSkinListScreen(0x82) {
    car = 1;
}

ShopSkinsDesertScreen::~ShopSkinsDesertScreen() {}

void ShopSkinsDesertScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7c;
    s32 n = progression->skinCount;
    for (int i = 0; i < n; i++) {
        if (getSkinShopEntry(progression, i)->car == 1) {
            addShopItem(items, 2, i);
        }
    }
}

void ShopSkinsDesertScreen::onRButton() {
    saveScreenStart(0x7f, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopSkinsDesertScreen::onLButton() {
    menuStateSetEnvironment(menuState, 2);
    saveScreenStart(0x83, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

ShopSkinsRallyScreen::ShopSkinsRallyScreen() : ShopSkinListScreen(0x83) {
    car = 2;
}

ShopSkinsRallyScreen::~ShopSkinsRallyScreen() {}

void ShopSkinsRallyScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7c;
    s32 n = progression->skinCount;
    for (int i = 0; i < n; i++) {
        if (getSkinShopEntry(progression, i)->car == 2) {
            addShopItem(items, 2, i);
        }
    }
}

void ShopSkinsRallyScreen::onRButton() {
    saveScreenStart(0x80, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopSkinsRallyScreen::onLButton() {
    menuStateSetEnvironment(menuState, 0);
    saveScreenStart(0x81, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

