// Overlay 3, 0x02118458..0x021189d4 (.text), 0x02125634..0x021257e4 (.data): one translation unit, Thumb code but the
// copies of the inline vf27 (ARM).
//
// The shop's block lists: three classes derived from the main module's ShopBlockListScreen (src/menus/shop_block_list_screen.h), one per
// environment, which 0x02042b70 creates (src/core/state_machine_states.cpp): ShopBlocksStadiumScreen (index 0x7e, the stadium's
// blocks), ShopBlocksDesertScreen (0x7f, the desert's) and ShopBlocksRallyScreen (0x80, the rally's). The constructor sets
// the environment (environment, was unk_E8); vf25 adds the environment's blocks (progression's count, the base's vf28 of kind 1)
// and goes back to the shop's environment menu (0x7b); vf27 is the title "ShopBlocksButton". onLButton makes the next
// environment the menu state's and goes to its block list; onRButton goes to the screen 0x84..0x86 of the same
// environment.
// The object starts with the copies of the inline vf27 (ARM), then the Thumb functions in the reverse of their order
// here. The destructors are out of line (an implicit one is a copy at the start of the object); their D2 is not used
// and the link drops it, as the constructors' C2.
// See docs/2026-12-10_object_ov003_02118458_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>
#include <map>

#include "menus/ui_nodes.h"
#include "ref_counted.h"
#include "visual3d.h"
#include "application.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include "menus/shop_block_list_screen.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct MenuState;
extern "C" {
extern MenuState* menuState;

void saveScreenStart(int a, int b, int c, int d);

// menuState's functions (overlay 3, ARM)
void menuStateSetEnvironment(MenuState* self, s32 environment);
}

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: ShopBlocksStadiumScreen: screen 0x7e, the stadium's blocks (environment 0):
//   ShopBlocksEnvironmentScreen's "EnvironmentStadiumButton" leads to it; title "ShopBlocksButton". Was
//   Unk_ov003_021189b4.
struct ShopBlocksStadiumScreen : ShopBlockListScreen {
    ShopBlocksStadiumScreen();
    virtual ~ShopBlocksStadiumScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopBlocksButton"; }
};

// EVIDENCE: ShopBlocksDesertScreen: screen 0x7f, the desert's blocks (environment 1; "EnvironmentDesertButton" of
//   0x7b); title "ShopBlocksButton". Was Unk_ov003_021187ec.
struct ShopBlocksDesertScreen : ShopBlockListScreen {
    ShopBlocksDesertScreen();
    virtual ~ShopBlocksDesertScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopBlocksButton"; }
};

// EVIDENCE: ShopBlocksRallyScreen: screen 0x80, the rally's blocks (environment 2; "EnvironmentRallyButton" of
//   0x7b); title "ShopBlocksButton". Was Unk_ov003_02118624.
struct ShopBlocksRallyScreen : ShopBlockListScreen {
    ShopBlocksRallyScreen();
    virtual ~ShopBlocksRallyScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopBlocksButton"; }
};

#include <nitro/codereset.h>

ShopBlocksStadiumScreen::ShopBlocksStadiumScreen() : ShopBlockListScreen(0x7e) {
    environment = 0;
}

ShopBlocksStadiumScreen::~ShopBlocksStadiumScreen() {}

void ShopBlocksStadiumScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7b;
    s32 n = progression->blockCounts[0];
    for (int i = 0; i < n; i++) {
        addShopItem(items, 1, i);
    }
}

void ShopBlocksStadiumScreen::onRButton() {
    saveScreenStart(0x84, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopBlocksStadiumScreen::onLButton() {
    menuStateSetEnvironment(menuState, 1);
    saveScreenStart(0x7f, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

ShopBlocksDesertScreen::ShopBlocksDesertScreen() : ShopBlockListScreen(0x7f) {
    environment = 1;
}

ShopBlocksDesertScreen::~ShopBlocksDesertScreen() {}

void ShopBlocksDesertScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7b;
    s32 n = progression->blockCounts[1];
    for (int i = 0; i < n; i++) {
        addShopItem(items, 1, i);
    }
}

void ShopBlocksDesertScreen::onRButton() {
    saveScreenStart(0x85, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopBlocksDesertScreen::onLButton() {
    menuStateSetEnvironment(menuState, 2);
    saveScreenStart(0x80, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

ShopBlocksRallyScreen::ShopBlocksRallyScreen() : ShopBlockListScreen(0x80) {
    environment = 2;
}

ShopBlocksRallyScreen::~ShopBlocksRallyScreen() {}

void ShopBlocksRallyScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7b;
    s32 n = progression->blockCounts[2];
    for (int i = 0; i < n; i++) {
        addShopItem(items, 1, i);
    }
}

void ShopBlocksRallyScreen::onRButton() {
    saveScreenStart(0x86, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopBlocksRallyScreen::onLButton() {
    menuStateSetEnvironment(menuState, 0);
    saveScreenStart(0x7e, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

