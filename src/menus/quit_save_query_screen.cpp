// 0x020c5718..0x020c59f8 (.text), 0x020e4018..0x020e40e4 (.data): one translation unit, all ARM code.
//
// QuitSaveQueryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x6b), derived from
// MenuScreen (src/menus/menu_screen.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "ExitConfirm" to the tree. The functions come in the reverse of their order here, after the destructor's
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

// EVIDENCE: the track editor's quit query (state 0x6b, "ExitConfirm" with "YesButtonText" / "NoButtonText"):
//   TrackEditor::quit comes here when the track is modified; answer 0 saves then quits (0x71, then state 5),
//   1 quits (state 5), 2 (B) goes back to the editor (src/editor/track_editor.cpp).
//   Was Unk_020c59d4.
struct QuitSaveQueryScreen : MenuScreen {
    s32 answer;  // EVIDENCE: the item chosen (onItemChosen), 2 for B (onBack); TrackEditor reads it. Was unk_B4.

    QuitSaveQueryScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~QuitSaveQueryScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenCells();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

// REVISIT: the string comes from an inline function: the ROM has it in a pool of its own (aligned, after the vtable),
// as an inline function's strings are, not in the file's pool. TrackCheckScreen's object (before 0x020c4f64) has the
// same string the same way, so it may be a shared header's.
inline const char* func_editorTop() {
    return "Editor/cell/EditorTop";
}

QuitSaveQueryScreen::QuitSaveQueryScreen() : MenuScreen(0x6b) {}

void QuitSaveQueryScreen::enter(int prevState) {
    answer = 2;
    MenuScreen::enter(prevState);
}

void QuitSaveQueryScreen::update(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::update(frames);
}

void QuitSaveQueryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, "ExitConfirm", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void QuitSaveQueryScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->backScreen = prevScreen;
    layout_->backFade = 2;
    layout_->hasBack = 1;
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(100);
    layout_->itemStep = FX32_CONST(30);
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
}

BOOL QuitSaveQueryScreen::onItemChosen(u32 itemIndex) {
    answer = itemIndex;
    return TRUE;
}

BOOL QuitSaveQueryScreen::onBack() {
    answer = 2;
    return TRUE;
}

const char* QuitSaveQueryScreen::topScreenCells() {
    return func_editorTop();
}

