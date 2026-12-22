// Overlay 3, 0x021004ac..0x02100674 (.text), 0x02121d48..0x02121e6c (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// MainMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 5), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the main menu. Its vf25 makes six items ("SoloButton" leading to
// 0x5c, "EditorButton" 0x67, "NetworkButton" 0x34, "ShopButton" 0x78, "ProfileButton" 0x87, "OptionsButton" 6), all
// six shown, the first at y 7, step 26; its vf23 writes the item chosen (1..6) to the menu state menuState. The
// object starts with the copies of its inline functions (vf10, vf11) and of its base's vf22, then its Thumb functions
// in the reverse of their order here.
// See docs/2026-12-10_object_ov003_021004ac_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "graphics_manager.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct MenuState;
extern "C" {
extern MenuState* menuState;

// menuState's functions (overlay 3, ARM)
void menuStateSetMainMenuItem(MenuState* self, int mainMenuItem);
}

// ---- the unit ----

// EVIDENCE: MainMenuScreen: screen 5, the main menu: top "FrontEnd/Screen/ConceptTopBG", makeItems "SoloButton"
//   (0x5c), "EditorButton" (0x67), "NetworkButton" (0x34), "ShopButton" (0x78), "ProfileButton" (0x87),
//   "OptionsButton" (6); every sub-menu's back screen is 5. Was Unk_ov003_0210065c.
struct MainMenuScreen : FrontEndMenuScreen {
    MainMenuScreen();
    virtual ~MainMenuScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ConceptTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

MainMenuScreen::MainMenuScreen() : FrontEndMenuScreen(5) {}

MainMenuScreen::~MainMenuScreen() {}

void MainMenuScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
}

void MainMenuScreen::leave(int nextState) {
    FrontEndMenuScreen::leave(nextState);
    graphicsManager->releaseAllMaps();
}

void MainMenuScreen::updateScreen(int frames) {
    FrontEndMenuScreen::updateScreen(frames);
}

void MainMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("SoloButton", 0x5c, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("EditorButton", 0x67, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("NetworkButton", 0x34, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ShopButton", 0x78, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ProfileButton", 0x87, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("OptionsButton", 6, 0, 0, 0, 0));
    layout_->shownCount = 6;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
}

BOOL MainMenuScreen::onItemChosen(int itemIndex) {
    MenuState* menuState_ = menuState;
    switch (itemIndex) {
    case 0:
        menuStateSetMainMenuItem(menuState_, 1);
        break;
    case 1:
        menuStateSetMainMenuItem(menuState_, 2);
        break;
    case 2:
        menuStateSetMainMenuItem(menuState_, 3);
        break;
    case 3:
        menuStateSetMainMenuItem(menuState_, 4);
        break;
    case 4:
        menuStateSetMainMenuItem(menuState_, 5);
        break;
    case 5:
        menuStateSetMainMenuItem(menuState_, 6);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

