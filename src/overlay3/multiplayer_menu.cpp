// Overlay 3, 0x02104afc..0x02104d2c (.text), 0x02123394..0x021234c0 (.data): one translation unit, Thumb code but the
// copies of vf10 and vf11 (ARM).
//
// MultiplayerMenuScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x34), derived from
// FrontEndMenuScreen (src/overlay3/front_end_menu_item.h): the multiplayer menu. Its vf25 makes four items ("ButtonHotseat"
// leading to 0x39, "ButtonMultiCardPlay" 0x36, "ButtonSingleCardPlay" 0x35, "ButtonShare" 0x38; the third with its
// unk_30..unk_38 set), four shown, the first at y 7, step 26, back to screen 5 (the main menu); its vf23 writes 3 to
// the menu state, and for the third item 3 to screen 0x35's lobbyMode; its vf8 adds the title "MultiplayerTitle". Like
// the statistics menu (src/overlay3/statistics_menu.cpp) it declares no destructor: the implicit one's copies (D1, D0,
// Thumb) come first, then the copies of vf10 and vf11 (ARM, inline functions defined out of the class in an ARM block
// at the end, vf11 first for the order of their strings), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_02104afc_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "state_machine.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Only its lobbyMode is used here.
// EVIDENCE: a view of NetworkLobbyScreen (index 0x35; lobbyMode at 0x5c, src/overlay3/network_lobby.cpp). Was Unk_ov003_02104b44_35.
struct NetworkLobbyScreenView {
    u8 unk_00[0x5c];
    s32 lobbyMode;
};

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);

// menuState's functions (overlay 3, ARM)
void menuStateSetMainMenuItem(MenuState* self, int mainMenuItem);
}

// ---- the unit ----

// EVIDENCE: MultiplayerMenuScreen: screen 0x34, the multiplayer menu: top "Frontend/Screen/MultiPlayerTopBG", title
//   "MultiplayerTitle", items "ButtonHotseat" (0x39), "ButtonMultiCardPlay" (0x36), "ButtonSingleCardPlay" (0x35),
//   "ButtonShare" (0x38); the main menu's "NetworkButton" leads to it. Was Unk_ov003_02104d14.
struct MultiplayerMenuScreen : FrontEndMenuScreen {
    MultiplayerMenuScreen();
    virtual void enter(int prevState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

MultiplayerMenuScreen::MultiplayerMenuScreen() : FrontEndMenuScreen(0x34) {}

void MultiplayerMenuScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
}

void MultiplayerMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    // REVISIT: the title is kept in a counted pointer and passed through toNodePtr, unlike the other menus.
    Ptr<MenuNode> title(makeFittedTextByName(uiSpriteTable, "MultiplayerTitle"));
    titleMenu_.ptr->addNode(toNodePtr(title.ptr));
}

void MultiplayerMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("ButtonHotseat", 0x39, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ButtonMultiCardPlay", 0x36, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ButtonSingleCardPlay", 0x35, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ButtonShare", 0x38, 0, 0, 0, 0));
    // REVISIT: both stored through one pointer to spritePos (an FxVec2, src/menus/front_end_menu_item.h); perhaps set by an inline
    // function.
    FxVec2* spritePos = &(*items)[2].spritePos;
    spritePos->x = 0x5000;
    spritePos->y = 0x2000;
    (*items)[2].sprite = 1;
    layout_->backScreen = 5;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 4;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

BOOL MultiplayerMenuScreen::onItemChosen(int itemIndex) {
    if (itemIndex == 2) {
        ((NetworkLobbyScreenView*)stateMachine->getState(0x35))->lobbyMode = 3;
    }
    menuStateSetMainMenuItem(menuState, 3);
    return TRUE;
}

#include <nitro/code32.h>

inline const char* MultiplayerMenuScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericSixButtonBottomBG";
}

inline const char* MultiplayerMenuScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>

