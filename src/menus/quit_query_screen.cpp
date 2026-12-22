// 0x020d0ac0..0x020d0da0 (.text), 0x020e50b0..0x020e5180 (.data): one translation unit, all ARM code.
//
// QuitQueryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x6c), derived from
// MenuScreen (src/menus/menu_screen.h); src/menus/quit_save_query_screen.cpp's QuitQueryScreen is its twin. Its vf15 adds two items
// ("NoButtonText", "YesButtonText"), its vf26 adds the text "QueryClearAll" to the tree. The functions come in the reverse of their order here, after the destructor's
// copies.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"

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

#include "menus/quit_query_screens.h"

// REVISIT: the string comes from an inline function, as in src/menus/quit_save_query_screen.cpp (named for this file, so that the
// two string copies do not share a name).
// Was func_020d0b08_name: QuitQueryScreen::topScreenCells' text — "Editor/cell/EditorTop".
inline const char* topScreenCells_name() {
    return "Editor/cell/EditorTop";
}

QuitQueryScreen::QuitQueryScreen() : MenuScreen(0x6c) {}

void QuitQueryScreen::enter(int prevState) {
    answer = 2;
    MenuScreen::enter(prevState);
}

void QuitQueryScreen::update(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::update(frames);
}

void QuitQueryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, "QueryClearAll", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void QuitQueryScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->backScreen = prevScreen;
    layout_->backFade = 2;
    layout_->hasBack = 1;
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(100);
    layout_->itemStep = FX32_CONST(30);
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
}

BOOL QuitQueryScreen::onItemChosen(u32 itemIndex) {
    answer = itemIndex;
    return TRUE;
}

BOOL QuitQueryScreen::onBack() {
    answer = 2;
    return TRUE;
}

const char* QuitQueryScreen::topScreenCells() {
    return topScreenCells_name();
}

