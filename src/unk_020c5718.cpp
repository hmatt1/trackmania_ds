// 0x020c5718..0x020c59f8 (.text), 0x020e4018..0x020e40e4 (.data): one translation unit, all ARM code.
//
// QuitSaveQueryScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6b), derived from
// MenuScreen (src/unk_020bb914.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "ExitConfirm" to the tree. The functions come in the reverse of their order here, after the destructor's
// copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct EditorUi;
extern "C" {
extern EditorUi* editorUi;
void editorUiBlinkMeter(EditorUi* p, int arg);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: the track editor's quit query (state 0x6b, "ExitConfirm" with "YesButtonText" / "NoButtonText"):
//   TrackEditor::quit comes here when the track is modified; answer 0 saves then quits (0x71, then state 5),
//   1 quits (state 5), 2 (B) goes back to the editor (src/unk_020986dc.cpp).
//   Was Unk_020c59d4.
struct QuitSaveQueryScreen : MenuScreen {
    s32 answer;  // EVIDENCE: the item chosen (onItemChosen), 2 for B (onBack); TrackEditor reads it. Was unk_B4.

    QuitSaveQueryScreen();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~QuitSaveQueryScreen() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* p);
    virtual const char* topScreenCells();
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
};

// REVISIT: the string comes from an inline function: the ROM has it in a pool of its own (aligned, after the vtable),
// as an inline function's strings are, not in the file's pool. TrackCheckScreen's object (before 0x020c4f64) has the
// same string the same way, so it may be a shared header's.
inline const char* func_editorTop() {
    return "Editor/cell/EditorTop";
}

QuitSaveQueryScreen::QuitSaveQueryScreen() : MenuScreen(0x6b) {}

void QuitSaveQueryScreen::enter(int arg) {
    answer = 2;
    MenuScreen::enter(arg);
}

void QuitSaveQueryScreen::update(int arg) {
    editorUiBlinkMeter(editorUi, arg);
    MenuScreen::update(arg);
}

void QuitSaveQueryScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    MenuScreen::makeMenus(a, b);
    b.ptr->addNode(makeTextByName(uiFactory, "ExitConfirm", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void QuitSaveQueryScreen::makeItems(MenuItems* items, MenuItemLayout* p) {
    p->backScreen = prevScreen;
    p->backFade = 2;
    p->hasBack = 1;
    p->shownCount = 2;
    p->firstY = FX32_CONST(100);
    p->itemStep = FX32_CONST(30);
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
}

BOOL QuitSaveQueryScreen::onItemChosen(u32 i) {
    answer = i;
    return TRUE;
}

BOOL QuitSaveQueryScreen::onBack() {
    answer = 2;
    return TRUE;
}

const char* QuitSaveQueryScreen::topScreenCells() {
    return func_editorTop();
}
