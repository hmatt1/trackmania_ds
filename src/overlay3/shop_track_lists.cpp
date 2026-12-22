// Overlay 3, 0x02119020..0x02119374 (.text), 0x02125988..0x02125b38 (.data): one translation unit, Thumb code but the
// copies of the inline vf27 (ARM).
//
// The shop's track lists: three classes derived from the shop lists' base ShopListScreen
// (src/overlay3/front_end_menu_item.h), one per environment, which 0x02042b70 creates (src/core/state_machine_states.cpp):
// ShopTracksStadiumScreen (index 0x84, environment 0), ShopTracksDesertScreen (0x85, 1) and ShopTracksRallyScreen (0x86, 2).
// vf25 adds the environment's tracks (progression's tracks whose environment is the list's, the base's vf28 of kind
// 0) and goes back to the shop's environment menu (0x7d); vf27 is the title "ShopTracksButton". onLButton makes the next
// environment the menu state's and goes to its list; onRButton goes to a skin list (0x81..0x83).
// The object starts with the copies of the inline vf27 (ARM), then the Thumb functions in the reverse of their order
// here. The destructors are out of line; their D2 is not used and the link drops it, as the constructors' C2.
// See docs/2026-12-10_object_ov003_02119020_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct MenuState;
extern "C" {
extern MenuState* menuState;

void saveScreenStart(int a, int b, int c, int d);
TrackShopEntry* getTrackShopEntry(Progression* self, s32 trackIndex);

// menuState's functions (overlay 3, ARM)
void menuStateSetEnvironment(MenuState* self, s32 environment);
}

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: ShopTracksStadiumScreen: screen 0x84, the tracks of environment 0: ShopTracksEnvironmentScreen's
//   "EnvironmentStadiumButton" leads to it; title "ShopTracksButton". Was Unk_ov003_0211935c.
struct ShopTracksStadiumScreen : ShopListScreen {
    ShopTracksStadiumScreen();
    virtual ~ShopTracksStadiumScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopTracksButton"; }
};

// EVIDENCE: ShopTracksDesertScreen: screen 0x85, the tracks of environment 1 ("EnvironmentDesertButton" of 0x7d);
//   title "ShopTracksButton". Was Unk_ov003_0211924c.
struct ShopTracksDesertScreen : ShopListScreen {
    ShopTracksDesertScreen();
    virtual ~ShopTracksDesertScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopTracksButton"; }
};

// EVIDENCE: ShopTracksRallyScreen: screen 0x86, the tracks of environment 2 ("EnvironmentRallyButton" of 0x7d);
//   title "ShopTracksButton". Was Unk_ov003_0211913c.
struct ShopTracksRallyScreen : ShopListScreen {
    ShopTracksRallyScreen();
    virtual ~ShopTracksRallyScreen();
    virtual void onLButton();
    virtual void onRButton();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    virtual const char* listTitle() { return "ShopTracksButton"; }
};

#include <nitro/codereset.h>

ShopTracksStadiumScreen::ShopTracksStadiumScreen() : ShopListScreen(0x84) {}

ShopTracksStadiumScreen::~ShopTracksStadiumScreen() {}

void ShopTracksStadiumScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7d;
    s32 n = progression->trackCount;
    for (int i = 0; i < n; i++) {
        if (getTrackShopEntry(progression, i)->environment == 0) {
            addShopItem(items, 0, i);
        }
    }
}

void ShopTracksStadiumScreen::onRButton() {
    saveScreenStart(0x81, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopTracksStadiumScreen::onLButton() {
    menuStateSetEnvironment(menuState, 1);
    saveScreenStart(0x85, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

ShopTracksDesertScreen::ShopTracksDesertScreen() : ShopListScreen(0x85) {}

ShopTracksDesertScreen::~ShopTracksDesertScreen() {}

void ShopTracksDesertScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7d;
    s32 n = progression->trackCount;
    for (int i = 0; i < n; i++) {
        if (getTrackShopEntry(progression, i)->environment == 1) {
            addShopItem(items, 0, i);
        }
    }
}

void ShopTracksDesertScreen::onRButton() {
    saveScreenStart(0x82, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopTracksDesertScreen::onLButton() {
    menuStateSetEnvironment(menuState, 2);
    saveScreenStart(0x86, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

ShopTracksRallyScreen::ShopTracksRallyScreen() : ShopListScreen(0x86) {}

ShopTracksRallyScreen::~ShopTracksRallyScreen() {}

void ShopTracksRallyScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    ShopListScreen::makeItems(items, layout_);
    layout_->backScreen = 0x7d;
    s32 n = progression->trackCount;
    for (int i = 0; i < n; i++) {
        if (getTrackShopEntry(progression, i)->environment == 2) {
            addShopItem(items, 0, i);
        }
    }
}

void ShopTracksRallyScreen::onRButton() {
    saveScreenStart(0x83, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

void ShopTracksRallyScreen::onLButton() {
    menuStateSetEnvironment(menuState, 0);
    saveScreenStart(0x84, 1, 0, 3);
    goTo(0x55, 2, 0, 0, 1);
}

