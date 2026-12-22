// 0x020bd5f8..0x020bdbf0 (.text), 0x020e33f0..0x020e3500 (.data): one translation unit, all ARM code.
//
// YesNoQueryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x51), derived from
// MenuScreen (src/menus/menu_screen.h): two texts and two items ("YesButtonText", "NoButtonText") that other code sets
// through the instance 0x02042aa4 holds (the plain functions here). The functions come in the reverse of their order
// here, after the destructor's copies.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "state_machine.h"
#include "menus/string_helpers.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
}

// ---- the unit ----

// EVIDENCE: YesNoQueryScreen: state 0x51, a title and a message other code sets ("CustomDataOverwriteTitle" /
//   "CustomDataDeleteConfirm", "PauseMsg" / "QuitConfirmMsg", ...) over "YesButtonText" and "NoButtonText"; the caller
//   reads the answer back (yesNoQueryAnsweredYes) when entered from 0x51. Was Unk_020bdba4.
struct YesNoQueryScreen : MenuScreen {
    u8 showTitle;  // EVIDENCE: makeMenus adds the title while set (yesNoQueryShowTitle). Was unk_B4.
    char title[0x100];  // EVIDENCE: the title's text name (yesNoQuerySetTitle; makeFittedTextByName). Was unk_B5.
    u8 showMessage;  // EVIDENCE: makeMenus adds the message while set (yesNoQueryShowMessage). Was unk_1B5.
    char message[0x100];  // EVIDENCE: the message's text name (yesNoQuerySetMessage; makeTextByName). Was unk_1B6.
    u8 answeredYes;  // EVIDENCE: onItemChosen: 1 for item 0 ("YesButtonText"); yesNoQueryAnsweredYes. Was unk_2B6.
    // EVIDENCE: "YesButtonText"'s MenuItem::fade is 2 (to white) while set, else 0 (makeItems); yesNoQuerySetFadesWhite's first
    //   argument. Workbench session 20261217-143041 f11310: 1 for Quick Race's pause Quit query; -143328 f14008: 0 for
    //   the hot seat's Drop Out query. Was unk_2B7.
    u8 yesFadesWhite;
    u8 noFadesWhite;  // EVIDENCE: the same for "NoButtonText" and the back key (layout backFade); yesNoQuerySetFadesWhite's second argument. Was unk_2B8.
    s32 yesState;  // EVIDENCE: the state "YesButtonText" leads to (152: back where it came from); yesNoQuerySetTargets. Was unk_2BC.
    s32 noState;  // EVIDENCE: the state "NoButtonText" and back lead to (152: back); yesNoQuerySetTargets. Was unk_2C0.
    u8 editorBackground;  // EVIDENCE: the top screen is the editor's ("Editor/Screen/PauseTopBG", "Editor/Screen/help_all") while set. Was unk_2C4.

    YesNoQueryScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~YesNoQueryScreen() {}
    virtual void enter(int prevState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual const char* bottomScreenBackground();
    virtual const char* bottomScreenPalette();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

// EVIDENCE: getYesNoQueryScreen: stateMachine->getState(0x51). Was Unk_020bdba4_get.
static inline YesNoQueryScreen* getYesNoQueryScreen() {
    return (YesNoQueryScreen*)stateMachine->getState(0x51);
}

extern "C" {
void yesNoQuerySetEditorBackground(u8 editorBackground);
void yesNoQuerySetFadesWhite(u8 yesFadesWhite, u8 noFadesWhite);
u8 yesNoQueryAnsweredYes();
void yesNoQuerySetMessage(const char* text);
void yesNoQueryShowMessage(u8 showMessage);
void yesNoQuerySetTitle(const char* text);
void yesNoQueryShowTitle(u8 showTitle);
void yesNoQuerySetTargets(s32 yesState, s32 noState);
}

YesNoQueryScreen::YesNoQueryScreen() : MenuScreen(0x51) {
    showTitle = 0;
    showMessage = 0;
    answeredYes = 0;
    yesFadesWhite = 0;
    noFadesWhite = 0;
    yesState = 152;
    noState = 152;
    editorBackground = 0;
}

void YesNoQueryScreen::enter(int prevState) {
    if (topScreenBackground() != 0) {
        fadeInAllPlanes = 1;
    } else {
        fadeInAllPlanes = 0;
    }
    MenuScreen::enter(prevState);
    answeredYes = 0;
    selected = 1;
    getItemMenu().ptr->selectNodeById(selected);
}

void YesNoQueryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* uiFactory_ = uiFactory;
    if (showTitle != 0) {
        titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, title));
    }
    if (showMessage != 0) {
        itemMenu_.ptr->addNode(makeTextByName(uiFactory_, message, 0xf7000, 0x23000, 1, 2, 1, 0xf2000));
    }
}

void YesNoQueryScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    s32 yes = yesState;
    if (yes == 152) {
        yes = prevScreen;
    }
    s32 no = noState;
    if (no == 152) {
        no = prevScreen;
    }
    items->push_back(MenuItem("YesButtonText", yes, yesFadesWhite != 0 ? 2 : 0, 0));
    items->push_back(MenuItem("NoButtonText", no, noFadesWhite != 0 ? 2 : 0, 0));
    layout_->backScreen = no;
    layout_->backFade = noFadesWhite != 0 ? 2 : 0;
    layout_->hasBack = 1;
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(85);
    layout_->itemStep = FX32_CONST(26);
}

BOOL YesNoQueryScreen::onItemChosen(u32 itemIndex) {
    if (itemIndex == 0) {
        answeredYes = 1;
    } else {
        answeredYes = 0;
    }
    yesState = 152;
    noState = 152;
    return TRUE;
}

const char* YesNoQueryScreen::topScreenBackground() {
    return editorBackground != 0 ? "Editor/Screen/PauseTopBG" : 0;
}

const char* YesNoQueryScreen::topScreenPalette() {
    return editorBackground != 0 ? "Editor/Screen/help_all" : 0;
}

const char* YesNoQueryScreen::bottomScreenBackground() {
    return "hud/screen/pausebottomscreen";
}

const char* YesNoQueryScreen::bottomScreenPalette() {
    return "hud/screen/hud_palette8bit";
}

// EVIDENCE: the setters of the instance 0x51 (YesNoQueryScreen's fields of the same names); each one's old name is
//   on it.
void yesNoQuerySetTargets(s32 yesState, s32 noState) {  // Was func_020bd768.
    YesNoQueryScreen* yesNoQueryScreen = getYesNoQueryScreen();
    yesNoQueryScreen->yesState = yesState;
    yesNoQueryScreen->noState = noState;
}

void yesNoQueryShowTitle(u8 showTitle) {  // Was func_020bd744.
    getYesNoQueryScreen()->showTitle = showTitle;
}

void yesNoQuerySetTitle(const char* text) {  // Was func_020bd718.
    copyString(getYesNoQueryScreen()->title, text);
}

void yesNoQueryShowMessage(u8 showMessage) {  // Was func_020bd6f4.
    getYesNoQueryScreen()->showMessage = showMessage;
}

void yesNoQuerySetMessage(const char* text) {  // Was func_020bd6c0.
    copyString(getYesNoQueryScreen()->message, text);
}

u8 yesNoQueryAnsweredYes() {  // Was func_020bd698.
    return getYesNoQueryScreen()->answeredYes;
}

// EVIDENCE: sets yesFadesWhite / noFadesWhite (the yes/no items' fade 2 or 0, the layout's backFade); PauseScreen
//   (quit query: yes fades unless restarting, no in mode 7) and OverwriteQueryScreen (1, 1) set it before 0x51. Was
//   func_020bd664.
void yesNoQuerySetFadesWhite(u8 yesFadesWhite, u8 noFadesWhite) {
    YesNoQueryScreen* yesNoQueryScreen = getYesNoQueryScreen();
    yesNoQueryScreen->yesFadesWhite = yesFadesWhite;
    yesNoQueryScreen->noFadesWhite = noFadesWhite;
}

void yesNoQuerySetEditorBackground(u8 editorBackground) {  // Was func_020bd640.
    getYesNoQueryScreen()->editorBackground = editorBackground;
}

