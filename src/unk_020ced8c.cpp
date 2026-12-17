// 0x020ced8c..0x020cf094 (.text), 0x020e4dc0..0x020e4e98 (.data): one translation unit, all ARM code.
//
// LoadConfirmScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6f), derived from
// MenuScreen (src/unk_020bb914.h). Its vf15 adds two items ("YesButtonText", "NoButtonText"), its vf26 adds the
// text "CustomDataLoadConfirm" to the tree; func_020cede0 reads choice of the instance 0x02042aa4 holds (0x0209c4f0
// calls it). The functions come in the reverse of their order here, after the destructor's
// copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"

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

// EVIDENCE: LoadConfirmScreen: state 0x6f, "CustomDataLoadConfirm" with "YesButtonText"/"NoButtonText"; the saved
//   track loader (0x020986dc) reads getChoice. Was Unk_020cf070.
struct LoadConfirmScreen : MenuScreen {
    s32 choice;  // EVIDENCE: the item chosen: 0 yes, 1 no; 2 on enter and back. Was unk_B4.

    LoadConfirmScreen();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~LoadConfirmScreen() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* p);
    virtual const char* topScreenCells();
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);

    // EVIDENCE: getChoice: the instance's choice (0x020986dc: 0, 1, 2). Was func_020cede0.
    static s32 getChoice();
};

// REVISIT: the string comes from an inline function, as in src/unk_020c5718.cpp (named for this file, so that the
// string copies do not share a name).
inline const char* func_020cf070_name() {
    return "Editor/cell/EditorTop";
}

LoadConfirmScreen::LoadConfirmScreen() : MenuScreen(0x6f) {}

void LoadConfirmScreen::enter(int arg) {
    choice = 2;
    MenuScreen::enter(arg);
}

void LoadConfirmScreen::update(int arg) {
    editorUiBlinkMeter(editorUi, arg);
    MenuScreen::update(arg);
}

void LoadConfirmScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    MenuScreen::makeMenus(a, b);
    b.ptr->addNode(makeTextByName(uiFactory, "CustomDataLoadConfirm", 0xf7000, 0x32000, 1, 2, 1, 0xf2000));
}

void LoadConfirmScreen::makeItems(MenuItems* items, MenuItemLayout* p) {
    p->backScreen = prevScreen;
    p->backFade = 2;
    p->hasBack = 1;
    p->shownCount = 2;
    p->firstY = FX32_CONST(100);
    p->itemStep = FX32_CONST(30);
    items->push_back(MenuItem("YesButtonText", prevScreen, 2, 0));
    items->push_back(MenuItem("NoButtonText", prevScreen, 2, 0));
}

BOOL LoadConfirmScreen::onItemChosen(u32 i) {
    choice = i;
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
    return func_020cf070_name();
}
