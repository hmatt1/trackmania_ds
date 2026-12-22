// 0x020ced8c..0x020cf094 (.text), 0x020e4dc0..0x020e4e98 (.data): one translation unit, all ARM code.
//
// LoadConfirmScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x6f), derived from
// MenuScreen (src/menus/menu_screen.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "CustomDataLoadConfirm" to the tree; LoadConfirmScreen::getChoice reads choice of the instance 0x02042aa4 holds (0x0209c4f0
// calls it). The functions come in the reverse of their order here, after the destructor's
// copies.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "state_machine.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct EditorUi;
extern "C" {
extern EditorUi* editorUi;
void editorUiBlinkMeter(EditorUi* self, int frames);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: LoadConfirmScreen: state 0x6f, "CustomDataLoadConfirm" with "YesButtonText"/"NoButtonText"; the saved
//   track loader (0x020986dc) reads getChoice. Was Unk_020cf070.
struct LoadConfirmScreen : MenuScreen {
    s32 choice;  // EVIDENCE: the item chosen: 0 yes, 1 no; 2 on enter and back. Was unk_B4.

    LoadConfirmScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~LoadConfirmScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenCells();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);

    // EVIDENCE: getChoice: the instance's choice (0x020986dc: 0, 1, 2). Was func_020cede0.
    static s32 getChoice();
};

// REVISIT: the string comes from an inline function, as in src/menus/quit_save_query_screen.cpp (named for this file, so that the
// string copies do not share a name).
// Was func_020cf070_name: LoadConfirmScreen::LoadConfirmScreen's top-screen-cells text — "Editor/cell/EditorTop".
inline const char* LoadConfirmScreen_name() {
    return "Editor/cell/EditorTop";
}

LoadConfirmScreen::LoadConfirmScreen() : MenuScreen(0x6f) {}

void LoadConfirmScreen::enter(int prevState) {
    choice = 2;
    MenuScreen::enter(prevState);
}

void LoadConfirmScreen::update(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::update(frames);
}

void LoadConfirmScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, "CustomDataLoadConfirm", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void LoadConfirmScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->backScreen = prevScreen;
    layout_->backFade = 2;
    layout_->hasBack = 1;
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(100);
    layout_->itemStep = FX32_CONST(30);
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
}

BOOL LoadConfirmScreen::onItemChosen(u32 itemIndex) {
    choice = itemIndex;
    return TRUE;
}

BOOL LoadConfirmScreen::onBack() {
    choice = 2;
    return TRUE;
}

s32 LoadConfirmScreen::getChoice() {
    return ((LoadConfirmScreen*)stateMachine->getState(0x6f))->choice;
}

const char* LoadConfirmScreen::topScreenCells() {
    return LoadConfirmScreen_name();
}

