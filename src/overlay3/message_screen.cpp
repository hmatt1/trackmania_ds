// Overlay 3, 0x0211b4c4..0x0211bb2c (.text), 0x02121b2c..0x02121b44 (.init), 0x02121c3c..0x02121c40 (.ctor),
// 0x021263f8..0x02126464 (.data), 0x02126e88..0x02126e90 (.bss): one translation unit, Thumb code but the copies of
// the inline functions (D1, vf11, D0: ARM).
//
// The message screen: MessageScreen (index 0x96), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h).
// Other screens fill it in before going to it through the C functions at the end of this file (each gets the screen
// from stateMachine): a title (showTitle/titleText), a second text on the top screen (showText/text, shown under the
// title, or as a text of its own where textAlone is set), two lines on the bottom screen (showLine1/line1,
// showLine2/line2), each a string or a text's name, and the screen keys 1000 and 1001 lead to (exitScreen, 0x98: back to
// unk_10) with its vf13 argument (unk_45C). vf5 clears them all when it is left.
// The object starts with the copies of the inline functions (D1, vf11, D0), then its Thumb functions in the reverse
// of their order here.
// See docs/2026-12-10_object_ov003_0211b4c4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "state_machine.h"
#include "menus/text_table.h"
#include "menus/string_helpers.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedText(UiSpriteTable* self, const char* text_);
MenuNode* makeSubtitle(UiSpriteTable* self, const char* text_);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: MessageScreen: screen 0x96: a title, a top text and two bottom lines that the fourteen C setters after
//   it fill in before goTo(0x96) (the locked-item messages, "ProfileMissingErrorTitle", ...), keys 1000/1001 lead
//   to the screen set (exitScreen) or back. Was Unk_ov003_0211badc.
struct MessageScreen : FrontEndScreen {
    u8 showTitle;           // EVIDENCE: makeMenus shows titleText if set. Was unk_58.
    char titleText[0x100];  // EVIDENCE: the title (makeFittedText). Was unk_59.
    u8 showText;            // EVIDENCE: makeMenus shows text if set. Was unk_159.
    char text[0x100];       // EVIDENCE: the second top text (under the title, or alone). Was unk_15A.
    u8 showLine1;           // EVIDENCE: makeMenus shows line1 if set. Was unk_25A.
    char line1[0x100];      // EVIDENCE: the first bottom line (y 40). Was unk_25B.
    u8 showLine2;           // EVIDENCE: makeMenus shows line2 if set. Was unk_35B.
    char line2[0x100];      // EVIDENCE: the second bottom line (y 100). Was unk_35C.
    // NOTE: goTo's second argument (2 if set, else 0: picks FrontEndScreen::goTo's fade); messageScreenSetNext's flag.
    u8 unk_45C;
    s32 exitScreen;  // EVIDENCE: the screen keys 1000 and 1001 go to (0x98: prevScreen). Was unk_460.
    u8 textAlone;    // EVIDENCE: text is drawn on its own at s_pos (not under the title). Was unk_464.

    MessageScreen();
    virtual ~MessageScreen() {}
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankButtonBG"; }
};

#include <nitro/codereset.h>

// the second text's place when it is a text of its own
static Unk_Vec2 s_pos(FX32_CONST(128), FX32_CONST(146));

static inline MessageScreen* Unk_ov003_0211b4c4_screen() {
    return (MessageScreen*)stateMachine->getState(0x96);
}

MessageScreen::MessageScreen() : FrontEndScreen(0x96) {
    showTitle = 0;
    showText = 0;
    showLine1 = 0;
    showLine2 = 0;
    unk_45C = 0;
    exitScreen = 0x98;
    textAlone = 0;
}

void MessageScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    showTitle = 0;
    showText = 0;
    showLine1 = 0;
    showLine2 = 0;
    unk_45C = 0;
    exitScreen = 0x98;
    textAlone = 0;
}

void MessageScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Unk_Ptr<Menu> bottom = getItemMenu();
    s32 key = bottom->update();
    if ((u32)(key - 1000) <= 1) {
        s32 next = exitScreen;
        if (next == 0x98) {
            next = prevScreen;
        }
        goTo(next, unk_45C ? 2 : 0, 0, 0, 1);
        return;
    }
}

void MessageScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    UiFactory* fonts = uiFactory;
    if (showTitle) {
        Unk_Ptr<MenuNode> title = makeFittedText(uiSpriteTable_, titleText);
        if (textAlone && showText) {
            titleMenu_.ptr->addNode(makeText(uiFactory, text, s_pos.x, s_pos.y, 2, 1, 0, FX32_CONST(252)));
        } else if (showText) {
            title->setPos(FX32_CONST(247), FX32_CONST(56));
            titleMenu_.ptr->addNode(makeSubtitle(uiSpriteTable, text));
        }
        titleMenu_.ptr->addNode(toNodePtr(title.get()));
    }
    if (showLine1) {
        itemMenu_.ptr->addNode(makeText(fonts, line1, FX32_CONST(128), FX32_CONST(40), 1, 1, 1, FX32_CONST(256)));
    }
    if (showLine2) {
        itemMenu_.ptr->addNode(makeText(fonts, line2, FX32_CONST(128), FX32_CONST(100), 1, 1, 1, FX32_CONST(256)));
    }
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable_, 23));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable_, 25));
}

// REVISIT: probably the class's static member functions; C functions here because the units that call them declare
// them so (each with the types it uses).
// EVIDENCE: the fourteen setters of the message screen (getState(0x96)), each writing the field it is named after
//   (Show*: the flag, Set*: the string, Set*ByName: the text of that name from textTable; SetNext: exitScreen and
//   unk_45C; SetTextAlone: textAlone). The callers fill them in before setNextState(0x96) (NameEntryScreen's
//   "NameEntryDuplicateErrorTitle"/"...Msg1"/"...Msg2" go to title/line1/line2). Were func_ov003_0211b714 (SetNext),
//   b6fc (ShowTitle), b6c4 (SetTitleByName), b6a8 (SetTitle), b68c (ShowText), b650 (SetTextByName), b62c
//   (SetText), b610 (ShowLine1), b5d4 (SetLine1ByName), b5b0 (SetLine1), b594 (ShowLine2), b558 (SetLine2ByName),
//   b534 (SetLine2), b518 (SetTextAlone).
extern "C" {
void messageScreenSetNext(s32 next, u8 flag) {
    MessageScreen* screen = Unk_ov003_0211b4c4_screen();
    screen->exitScreen = next;
    screen->unk_45C = flag;
}

void messageScreenShowTitle(u8 showTitle) { Unk_ov003_0211b4c4_screen()->showTitle = showTitle; }

void messageScreenSetTitleByName(const char* name) {
    MessageScreen* screen = Unk_ov003_0211b4c4_screen();
    TextTable* textTable_ = textTable;
    copyString(screen->titleText, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetTitle(const char* text) { copyString(Unk_ov003_0211b4c4_screen()->titleText, text); }

void messageScreenShowText(u8 showText) { Unk_ov003_0211b4c4_screen()->showText = showText; }

void messageScreenSetTextByName(const char* name) {
    MessageScreen* screen = Unk_ov003_0211b4c4_screen();
    TextTable* textTable_ = textTable;
    copyString(screen->text, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetText(const char* text) { copyString(Unk_ov003_0211b4c4_screen()->text, text); }

void messageScreenShowLine1(u8 showLine1) { Unk_ov003_0211b4c4_screen()->showLine1 = showLine1; }

void messageScreenSetLine1ByName(const char* name) {
    MessageScreen* screen = Unk_ov003_0211b4c4_screen();
    TextTable* textTable_ = textTable;
    copyString(screen->line1, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetLine1(const char* text) { copyString(Unk_ov003_0211b4c4_screen()->line1, text); }

void messageScreenShowLine2(u8 showLine2) { Unk_ov003_0211b4c4_screen()->showLine2 = showLine2; }

void messageScreenSetLine2ByName(const char* name) {
    MessageScreen* screen = Unk_ov003_0211b4c4_screen();
    TextTable* textTable_ = textTable;
    copyString(screen->line2, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetLine2(const char* text) { copyString(Unk_ov003_0211b4c4_screen()->line2, text); }

void messageScreenSetTextAlone(u8 textAlone) { Unk_ov003_0211b4c4_screen()->textAlone = textAlone; }
}

