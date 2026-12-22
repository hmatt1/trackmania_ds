// 0x020ce8c4..0x020ced8c (.text), 0x020e4d30..0x020e4dc0 (.data): one translation unit, Thumb code except for the
// class's inline functions (ARM: the class is defined between nitro/code32.h and nitro/codereset.h).
//
// EditorMessageScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x97), derived from
// MenuScreen (src/menus/menu_screen.h). It keeps four names of 0x100 bytes, each behind a flag (title, subtitle,
// line1, line2); its vf26 adds the first (a node of uiSpriteTable's, with the second under it when its flag is
// set) to the first tree, and the third and fourth as texts to the second. The static functions set the third name
// from a text (setLine1ByName), its flag (setLine1Shown), and nextScreen/fadeToNext, which vf25 passes to vf7. The copies of
// its inline functions come first (D1, the inline virtual functions, D0), then its functions in the reverse of their
// order here.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "state_machine.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct EditorUi;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern EditorUi* editorUi;
void editorUiBlinkMeter(EditorUi* self, int frames);

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeSubtitleByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
}

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: the track editor's message screen (state 0x97, "Editor/cell/EditorTop", blinks editorUi's meter): the
//   editor's save and load buttons (src/overlay2/ov002_editor_ui.cpp) set its line ("CustomDataSaveValidateMsg",
//   "CustomDataNoTracksMsg") and the screen to go to (113, 86), then go to 151 (0x97); A goes on, B back.
//   Was Unk_020ced38.
struct EditorMessageScreen : MenuScreen {
    u8 hasTitle;  // EVIDENCE: makeMenus adds title only when set. Was unk_B4.
    char title[0x100];  // EVIDENCE: the title's text name (makeFittedTextByName). Was unk_B5.
    u8 hasSubtitle;  // EVIDENCE: makeMenus adds subtitle under the title when set. Was unk_1B5.
    char subtitle[0x100];  // EVIDENCE: the node under the title (0x020acaec). Was unk_1B6.
    u8 hasLine1;  // EVIDENCE: makeMenus adds line1 when set (setLine1Shown). Was unk_2B6.
    char line1[0x100];  // EVIDENCE: the first text (y 0x28000), set by setLine1ByName. Was unk_2B7.
    u8 hasLine2;  // EVIDENCE: makeMenus adds line2 when set. Was unk_3B7.
    char line2[0x100];  // EVIDENCE: the second text (y 0x64000). Was unk_3B8.
    u8 fadeToNext;  // EVIDENCE: goTo's fade 2 (else 0) when leaving; set by setNextScreen. Was unk_4B8.
    s32 nextScreen;  // EVIDENCE: where A goes (0x98: back to prevScreen); set by setNextScreen. Was unk_4BC.
    u8 backPressed;  // EVIDENCE: set by onBack, cleared by enter; nothing else reads it. Was unk_4C0.

    EditorMessageScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~EditorMessageScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual BOOL onBack();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_) {}
    virtual const char* topScreenCells() { return "Editor/cell/EditorTop"; }
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);

    static void setLine1ByName(const char* name);
    static void setLine1Shown(u8 hasLine1_);
    static void setNextScreen(s32 nextScreen_, u8 fadeToNext_);
};

#include <nitro/codereset.h>

// A text by its name (textTable's), as src/menus/ui_factory.cpp's makeTextByName reads it.
// Was func_020ced38_text: EditorMessageScreen::EditorMessageScreen's text-by-name helper (textTableGetText).
inline const char* EditorMessageScreen_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// Was func_020ced38_get: EditorMessageScreen::EditorMessageScreen's accessor — the state-0x97 screen cast to EditorMessageScreen.
inline EditorMessageScreen* EditorMessageScreen_get() {
    return (EditorMessageScreen*)stateMachine->getState(0x97);
}

EditorMessageScreen::EditorMessageScreen()
    : MenuScreen(0x97), hasTitle(0), hasSubtitle(0), hasLine1(0), hasLine2(0), fadeToNext(0), nextScreen(0x98), backPressed(0) {
    setCellPalettes = 1;
}

void EditorMessageScreen::enter(int prevState) {
    MenuScreen::enter(prevState);
    backPressed = 0;
}

void EditorMessageScreen::leave(int nextState) {
    MenuScreen::leave(nextState);
    hasTitle = 0;
    hasSubtitle = 0;
    hasLine1 = 0;
    hasLine2 = 0;
    fadeToNext = 0;
    nextScreen = 0x98;
}

BOOL EditorMessageScreen::onBack() {
    backPressed = 1;
    return TRUE;
}

void EditorMessageScreen::update(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::update(frames);
}

void EditorMessageScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Ptr<Menu> itemMenu_ = getItemMenu();
    s32 menuResult = itemMenu_->update();
    if (menuResult == 1000) {
        s32 next = nextScreen;
        if (next == 0x98) {
            next = prevScreen;
        }
        goTo(next, fadeToNext ? 2 : 0, 0, 0, 1);
        return;
    }
    if (menuResult == 1001 && onBack()) {
        goTo(prevScreen, fadeToNext ? 2 : 0, 0, 0, 1);
    }
}

void EditorMessageScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    UiFactory* uiFactory_ = uiFactory;
    if (hasTitle) {
        Ptr<MenuNode> titleNode = makeFittedTextByName(uiSpriteTable_, title);
        if (hasSubtitle) {
            titleNode->setPos(0xf7000, 0x38000);
            titleMenu_.ptr->addNode(makeSubtitleByName(uiSpriteTable, subtitle));
        }
        titleMenu_.ptr->addNode(toNodePtr(titleNode.get()));
    }
    if (hasLine1) {
        itemMenu_.ptr->addNode(makeText(uiFactory_, line1, 0xf7000, 0x28000, 1, 2, 1, 0xf2000));
    }
    if (hasLine2) {
        itemMenu_.ptr->addNode(makeText(uiFactory_, line2, 0xf7000, 0x64000, 1, 2, 1, 0xf2000));
    }
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable_, 23));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable_, 25));
}

// EVIDENCE: sets the state A goes to and the fade (src/overlay2/ov002_editor_ui.cpp: 113, 86). Was func_020ce974.
void EditorMessageScreen::setNextScreen(s32 nextScreen_, u8 fadeToNext_) {
    EditorMessageScreen* screen = EditorMessageScreen_get();
    screen->nextScreen = nextScreen_;
    screen->fadeToNext = fadeToNext_;
}

// EVIDENCE: shows or hides line1. Was func_020ce958.
void EditorMessageScreen::setLine1Shown(u8 hasLine1_) {
    EditorMessageScreen_get()->hasLine1 = hasLine1_;
}

// EVIDENCE: copies the text of a text name ("CustomDataNoTracksMsg") into line1. Was func_020ce91c.
void EditorMessageScreen::setLine1ByName(const char* name) {
    EditorMessageScreen* screen = EditorMessageScreen_get();
    copyString(screen->line1, EditorMessageScreen_text(name));
}

