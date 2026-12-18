// Overlay 3, 0x021097d4..0x02109ad4 (.text), 0x02123b50..0x02123cc4 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The options menu (OptionsMenuScreen, 0xec bytes, screen 6): its vf25 makes six items ("OptionsLangSelectButton"
// leading to 7, "OptionsControlOptionsButton" 10, "OptionsDisplayOptionsButton" 0xb, "OptionsSoundButton" 9,
// "OptionsCreditsButton" 0x53, "DeleteCustomButton" 0xd), six shown, the first at y 7, step 26, back to screen 5 (the
// main menu); its vf8 adds the title "OptionsMenuTitle"; its vf24 refuses to leave while the save tables' isDirty
// is true, as the profile menu's. Leaving for the language select (7) it keeps the language (languageBefore); leaving for the
// delete data screen (0xd) it tells it what to delete. The object starts with the copies of its inline functions (D1,
// vf10, vf11, D0), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_021097d4_notes.md.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"
#include "graphics_manager.h"
#include "race_state_machine.h"
#include "audio_manager.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// EVIDENCE: OptionsMenuScreen: screen 6, the options menu: top "FrontEnd/Screen/OptionsTopScreenBG", title
//   "OptionsMenuTitle", items "OptionsLangSelectButton" (7), "OptionsControlOptionsButton" (10),
//   "OptionsDisplayOptionsButton" (0xb), "OptionsSoundButton" (9), "OptionsCreditsButton" (0x53),
//   "DeleteCustomButton" (0xd); the main menu's "OptionsButton" leads to it. Was Unk_ov003_02109ab4.
struct OptionsMenuScreen : FrontEndMenuScreen {
    s32 languageBefore;  // EVIDENCE: textTable->language kept when leaving for the language select (7); coming back with another one starts the save screen (-1: none). Was unk_E8.

    OptionsMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~OptionsMenuScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/OptionsTopScreenBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onBack();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

void audioManagerPlayMusic(AudioManager* self, s32 track, fx32 fadeSeconds);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
void saveScreenStart(int a, int b, int c, int d);

// REVISIT: overlay 3 (Thumb, the delete data screen's object 0x02117794): stores a and b in screen 0xd (its 0xf0,
// 0xf4) and clears its 0xec.
void deleteDataScreenSetTarget(s32 a, u8 b);
}

// ---- the unit ----

OptionsMenuScreen::OptionsMenuScreen() : FrontEndMenuScreen(6), languageBefore(-1) {}

void OptionsMenuScreen::enter(int prevState) {
    graphicsManager->releaseAllMaps();
    FrontEndMenuScreen::enter(prevState);
    if (prevState == 0x23) {
        audioManagerPlayMusic(audioManager, 1, FX32_CONST(0.75));
    } else if (prevState == 0x55) {
        switchMode(0, 6, 1);
    } else if (prevState == 7) {
        // REVISIT: volatile load forces MWCC to load textTable->language into r1 before languageBefore into r0 (`cmp r0, r1`).
        s32 lang = *(volatile s32*)&textTable->language;
        if (languageBefore != lang) {
            saveScreenStart(6, 1, 1, 3);
        }
    }
}

void OptionsMenuScreen::leave(int nextState) {
    FrontEndMenuScreen::leave(nextState);
    if (nextState == 7) {
        languageBefore = textTable->language;
    } else if (nextState == 0xd) {
        deleteDataScreenSetTarget(3, 0xff);
    }
}

void OptionsMenuScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "OptionsMenuTitle"));
}

void OptionsMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("OptionsLangSelectButton", 7, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("OptionsControlOptionsButton", 10, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("OptionsDisplayOptionsButton", 0xb, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("OptionsSoundButton", 9, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("OptionsCreditsButton", 0x53, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("DeleteCustomButton", 0xd, 0, 0, 0, 0));
    layout_->backScreen = 5;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 6;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

BOOL OptionsMenuScreen::onBack() {
    if (saveTables->isDirty()) {
        saveScreenStart(5, 1, 0, 3);
        goTo(0x55, 2, 0, 0, 1);
        return FALSE;
    }
    return TRUE;
}

