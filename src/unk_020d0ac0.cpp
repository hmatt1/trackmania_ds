// 0x020d0ac0..0x020d0da0 (.text), 0x020e50b0..0x020e5180 (.data): one translation unit, all ARM code.
//
// QuitQueryScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6c), derived from
// MenuScreen (src/unk_020bb914.h); src/unk_020c5718.cpp's QuitQueryScreen is its twin. Its vf15 adds two items
// ("NoButtonText", "YesButtonText"), its vf26 adds the text "QueryClearAll" to the tree. The functions come in the reverse of their order here, after the destructor's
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

// EVIDENCE: the track editor's quit query (state 0x6c, "QueryClearAll" with "NoButtonText" / "YesButtonText"):
//   TrackEditor::quit comes here when there is nothing to save; answer 1 (yes) quits (state 5), 0 and 2 (B) go back
//   to the editor (src/unk_020986dc.cpp).
//   Was Unk_020d0d7c.
struct QuitQueryScreen : MenuScreen {
    s32 answer;  // EVIDENCE: the item chosen (onItemChosen), 2 for B (onBack); TrackEditor reads it. Was unk_B4.

    QuitQueryScreen();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~QuitQueryScreen() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* p);
    virtual const char* topScreenCells();
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
};

// REVISIT: the string comes from an inline function, as in src/unk_020c5718.cpp (named for this file, so that the
// two string copies do not share a name).
inline const char* func_020d0b08_name() {
    return "Editor/cell/EditorTop";
}

QuitQueryScreen::QuitQueryScreen() : MenuScreen(0x6c) {}

void QuitQueryScreen::enter(int arg) {
    answer = 2;
    MenuScreen::enter(arg);
}

void QuitQueryScreen::update(int arg) {
    editorUiBlinkMeter(editorUi, arg);
    MenuScreen::update(arg);
}

void QuitQueryScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    MenuScreen::makeMenus(a, b);
    b.ptr->addNode(makeTextByName(uiFactory, "QueryClearAll", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void QuitQueryScreen::makeItems(MenuItems* items, MenuItemLayout* p) {
    p->backScreen = prevScreen;
    p->backFade = 2;
    p->hasBack = 1;
    p->shownCount = 2;
    p->firstY = FX32_CONST(100);
    p->itemStep = FX32_CONST(30);
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
}

BOOL QuitQueryScreen::onItemChosen(u32 i) {
    answer = i;
    return TRUE;
}

BOOL QuitQueryScreen::onBack() {
    answer = 2;
    return TRUE;
}

const char* QuitQueryScreen::topScreenCells() {
    return func_020d0b08_name();
}
