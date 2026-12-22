// 0x020c2054..0x020c2230 (.text), 0x020e3b78..0x020e3c48 (.data): one translation unit, Thumb code but vf23 (ARM).
//
// ClearAllQueryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x6a), derived from
// MenuScreen (src/menus/menu_screen.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "QueryClearAll" to the tree; vf9 and vf10 set a byte of overlay 2's editorUi (1 for the first
// item, else 0). A near twin of LoadConfirmScreen (src/menus/load_confirm_screen.cpp). The functions come in the reverse of their order
// here, after the destructor's copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct EditorUi {
    u8 unk_00[0x148];
    u8 clearAllConfirmed;  // See src/overlay2/ov002_editor_ui.cpp. Was unk_148.
};
extern "C" {
extern EditorUi* editorUi;
void editorUiBlinkMeter(EditorUi* self, int frames);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: the editor's clear-all question (state 0x6a): the text "QueryClearAll" with "YesButtonText"/"NoButtonText";
//   the answer goes to editorUi->clearAllConfirmed, and TrackEditor restarts (clears) the track when it is yes. Was
//   Unk_020c2218.
struct ClearAllQueryScreen : MenuScreen {
    ClearAllQueryScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ClearAllQueryScreen() {}
    virtual void update(int frames);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenCells();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

// REVISIT: the string comes from an inline function, as in src/menus/quit_save_query_screen.cpp (named for this file, so that the
// string copies do not share a name).
// Was func_020c2218_name: ClearAllQueryScreen::ClearAllQueryScreen's top-screen-cells text — "Editor/cell/EditorTop".
inline const char* ClearAllQueryScreen_name() {
    return "Editor/cell/EditorTop";
}

ClearAllQueryScreen::ClearAllQueryScreen() : MenuScreen(0x6a) {}

void ClearAllQueryScreen::update(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::update(frames);
}

void ClearAllQueryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, "QueryClearAll", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void ClearAllQueryScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
    layout_->backScreen = prevScreen;
    layout_->hasBack = 1;
    layout_->backFade = 2;
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(100);
    layout_->itemStep = FX32_CONST(30);
}

BOOL ClearAllQueryScreen::onItemChosen(u32 itemIndex) {
    editorUi->clearAllConfirmed = itemIndex == 0 ? 1 : 0;
    return TRUE;
}

BOOL ClearAllQueryScreen::onBack() {
    editorUi->clearAllConfirmed = 0;
    return TRUE;
}

#include <nitro/code32.h>

const char* ClearAllQueryScreen::topScreenCells() {
    return ClearAllQueryScreen_name();
}

