// Overlay 3, 0x0210c44c..0x0210c654 (.text), 0x02124348..0x0212444c (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The share menu ("ButtonShare" as its title): ShareMenuScreen (index 0x38), derived from FrontEndMenuScreen
// (src/overlay3/front_end_screen.h); the multiplayer menu's fourth item leads to it. Its vf25 makes two items,
// "ButtonSend" (to screen 0x46) and "ButtonReceive" (0x47), each with its unk_30..unk_38 set as the multiplayer
// menu's third item, three shown, back to the multiplayer menu (0x34) or, when the menu state's menuStateGetMainMenuItem
// gives 2, to 0x67 (kept in unk_10). vf3, vf5 and vf7 only call the base's.
// The object starts with the copies of the inline functions (vf27, vf10, vf11), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0210c44c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"

#include <nitro/code32.h>
#include "front_end_screen.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);

// menuState's functions (overlay 3, ARM)
s32 menuStateGetMainMenuItem(MenuState* self);
}

// ---- the unit ----

// EVIDENCE: ShareMenuScreen: screen 0x38: title "ButtonShare", items "ButtonSend" (0x46) and "ButtonReceive"
//   (0x47); the multiplayer menu's "ButtonShare" and the editor menu's "ShareChallengeButton" lead to it. Was
//   Unk_ov003_0210c63c.
struct ShareMenuScreen : FrontEndMenuScreen {
    // REVISIT: a slot of this class's own (FrontEndMenuScreen has 27, so it is slot 27 wherever it is declared);
    // what it is is not known. Declared first for the order of the copies (vf27, topScreenBackground, bottomScreenBackground).
    virtual BOOL vf27() { return FALSE; }

    ShareMenuScreen();
    virtual ~ShareMenuScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "Frontend/Screen/MultiPlayerTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

ShareMenuScreen::ShareMenuScreen() : FrontEndMenuScreen(0x38) {}

ShareMenuScreen::~ShareMenuScreen() {}

void ShareMenuScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
}

void ShareMenuScreen::leave(int nextState) {
    FrontEndMenuScreen::leave(nextState);
}

void ShareMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("ButtonSend", 0x46, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ButtonReceive", 0x47, 0, 0, 0, 0));
    // REVISIT: as in src/overlay3/multiplayer_menu.cpp (both stored through one pointer to the FxVec2 spritePos).
    FxVec2* spritePos = &(*items)[0].spritePos;
    spritePos->x = 0x5000;
    spritePos->y = 0x2000;
    (*items)[0].sprite = 1;
    spritePos = &(*items)[1].spritePos;
    spritePos->x = 0x5000;
    spritePos->y = 0x2000;
    (*items)[1].sprite = 1;
    if (menuStateGetMainMenuItem(menuState) == 2) {
        prevScreen = 0x67;
    } else {
        prevScreen = 0x34;
    }
    layout_->backScreen = prevScreen;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

BOOL ShareMenuScreen::onItemChosen(int itemIndex) {
    return TRUE;
}

void ShareMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    // REVISIT: as in src/overlay3/multiplayer_menu.cpp (the title kept in a counted pointer, passed through toNodePtr).
    Ptr<MenuNode> title(makeFittedTextByName(uiSpriteTable, "ButtonShare"));
    titleMenu_.ptr->addNode(toNodePtr(title.ptr));
}

void ShareMenuScreen::updateScreen(int frames) {
    FrontEndMenuScreen::updateScreen(frames);
}


