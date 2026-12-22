// Overlay 3, 0x0211b4c4..0x0211bb2c (.text), 0x02121b2c..0x02121b44 (.init), 0x02121c3c..0x02121c40 (.ctor),
// 0x021263f8..0x02126464 (.data), 0x02126e88..0x02126e90 (.bss): one translation unit, Thumb code but the copies of
// the inline functions (D1, vf11, D0: ARM).
//
// The message screen: MessageScreen (index 0x96), derived from FrontEndScreen (src/overlay3/front_end_menu_item.h).
// Other screens fill it in before going to it through the C functions at the end of this file (each gets the screen
// from stateMachine): a title (showTitle/titleText), a second text on the top screen (showText/text, shown under the
// title, or as a centered text of its own lower down where textCentered is set), two lines on the bottom screen
// (showLine1/line1, showLine2/line2), each a string or a text's name, and the screen keys 1000 and 1001 lead to
// (exitScreen, 0x98: back to unk_10) with a fade to white or none (fadeToWhite). vf5 clears them all when it is left.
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
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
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
    // EVIDENCE: goTo's fade argument is 2 if set (FrontEndScreen::goTo: brightnessFadeToWhite), else 0 (no fade);
    //   messageScreenSetNext's flag. Was unk_45C.
    u8 fadeToWhite;
    s32 exitScreen;  // EVIDENCE: the screen keys 1000 and 1001 go to (0x98: prevScreen). Was unk_460.
    // EVIDENCE: text is drawn as a text of its own centered at s_pos (x 128, halign 1, y 146) instead of as the
    //   subtitle under the title. Was unk_464, then textAlone.
    u8 textCentered;

    MessageScreen();
    virtual ~MessageScreen() {}
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankButtonBG"; }
};

#include <nitro/codereset.h>

// the second text's place when it is a text of its own
static FxVec2 s_pos(FX32_CONST(128), FX32_CONST(146));

static inline MessageScreen* getMessageScreen() {  // Was Unk_ov003_0211b4c4_screen.
    return (MessageScreen*)stateMachine->getState(0x96);
}

MessageScreen::MessageScreen() : FrontEndScreen(0x96) {
    showTitle = 0;
    showText = 0;
    showLine1 = 0;
    showLine2 = 0;
    fadeToWhite = 0;
    exitScreen = 0x98;
    textCentered = 0;
}

void MessageScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    showTitle = 0;
    showText = 0;
    showLine1 = 0;
    showLine2 = 0;
    fadeToWhite = 0;
    exitScreen = 0x98;
    textCentered = 0;
}

void MessageScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Ptr<Menu> bottom = getItemMenu();
    s32 key = bottom->update();
    if ((u32)(key - 1000) <= 1) {
        s32 next = exitScreen;
        if (next == 0x98) {
            next = prevScreen;
        }
        goTo(next, fadeToWhite ? 2 : 0, 0, 0, 1);
        return;
    }
}

void MessageScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    UiFactory* fonts = uiFactory;
    if (showTitle) {
        Ptr<MenuNode> title = makeFittedText(uiSpriteTable_, titleText);
        if (textCentered && showText) {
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
//   fadeToWhite; SetTextAlone: textCentered). The callers fill them in before setNextState(0x96) (NameEntryScreen's
//   "NameEntryDuplicateErrorTitle"/"...Msg1"/"...Msg2" go to title/line1/line2). Were func_ov003_0211b714 (SetNext),
//   b6fc (ShowTitle), b6c4 (SetTitleByName), b6a8 (SetTitle), b68c (ShowText), b650 (SetTextByName), b62c
//   (SetText), b610 (ShowLine1), b5d4 (SetLine1ByName), b5b0 (SetLine1), b594 (ShowLine2), b558 (SetLine2ByName),
//   b534 (SetLine2), b518 (SetTextAlone).
extern "C" {
void messageScreenSetNext(s32 next, u8 flag) {
    MessageScreen* screen = getMessageScreen();
    screen->exitScreen = next;
    screen->fadeToWhite = flag;
}

void messageScreenShowTitle(u8 showTitle) { getMessageScreen()->showTitle = showTitle; }

void messageScreenSetTitleByName(const char* name) {
    MessageScreen* screen = getMessageScreen();
    TextTable* textTable_ = textTable;
    copyString(screen->titleText, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetTitle(const char* text) { copyString(getMessageScreen()->titleText, text); }

void messageScreenShowText(u8 showText) { getMessageScreen()->showText = showText; }

void messageScreenSetTextByName(const char* name) {
    MessageScreen* screen = getMessageScreen();
    TextTable* textTable_ = textTable;
    copyString(screen->text, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetText(const char* text) { copyString(getMessageScreen()->text, text); }

void messageScreenShowLine1(u8 showLine1) { getMessageScreen()->showLine1 = showLine1; }

void messageScreenSetLine1ByName(const char* name) {
    MessageScreen* screen = getMessageScreen();
    TextTable* textTable_ = textTable;
    copyString(screen->line1, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetLine1(const char* text) { copyString(getMessageScreen()->line1, text); }

void messageScreenShowLine2(u8 showLine2) { getMessageScreen()->showLine2 = showLine2; }

void messageScreenSetLine2ByName(const char* name) {
    MessageScreen* screen = getMessageScreen();
    TextTable* textTable_ = textTable;
    copyString(screen->line2, textTableGetText(textTable_, textTableFindId(textTable_, name)));
}

void messageScreenSetLine2(const char* text) { copyString(getMessageScreen()->line2, text); }

void messageScreenSetTextCentered(u8 textCentered) { getMessageScreen()->textCentered = textCentered; }
}

