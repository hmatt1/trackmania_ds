// Overlay 3, 0x0210435c..0x02104afc (.text), 0x021219fc..0x02121a88 (.init), 0x02121c24..0x02121c28 (.ctor),
// 0x0212324c..0x02123394 (.data), DTCM .bss 0x027e0bbc..0x027e0bfc: one translation unit, Thumb code but the copies
// of the inline functions (ARM).
//
// The language select screen: LanguageSelectScreen (index 7), derived from FrontEndScreen
// (src/overlay3/front_end_menu_item.h). language is the language chosen, as the screen's index (0 English, 1 French, 2 German,
// 3 Italian, 4 Spanish; the US region offers English, French and Spanish), from the current profile's language
// (Profile::language) or else the texts' (currentLanguageIndex). vf8 adds the buttons (makeButton, kind 0x84) at the
// places in DTCM (the US region's three, the others' five), vf7 follows the selected one, shows its language's top
// background (vf10) and, on 1000 (confirm), sets the language (applyLanguage) and leaves.
// See docs/2026-12-10_object_ov003_0210435c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "application.h"
#include "save_tables.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: only what is used here (src/core/front_end_mode.cpp creates it), as in src/menus/shop_block_list_screen.cpp.
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 fadeLeft;  // See src/overlay3/background_crossfader.cpp. Was unk_08.
    u8 unk_0C[0x18 - 0x0C];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen screens[2];  // See src/overlay3/background_crossfader.cpp. Was unk_04, unk_1C.
    u8 unk_34[0x38 - 0x34];
};

struct UiSpriteTable;
struct UiFactory;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern UiFactory* uiFactory;
extern BackgroundFader* backgroundFader;

MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
void profileSetLanguage(Profile* self, s32 language);

// backgroundFader's (overlay 3, ARM)
void fadeToBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int frames);
}

// ---- the unit ----

// EVIDENCE: LanguageSelectScreen: screen 7, the language select: bottom "FrontEnd/Screen/LanguageSelectBottomBG"
//   ("...USBottomBG" in the US), top background per language ("FrontEnd/Screen/EnglishUSTopBG", "FrenchTopBG",
//   ...), confirm sets the language; the options' "OptionsLangSelectButton" leads to it. Was Unk_ov003_02104ae0.
struct LanguageSelectScreen : FrontEndScreen {
    s32 language;  // EVIDENCE: the language chosen, as the button ids (0 English, 1 French, 2 German, 3 Italian, 4 Spanish): topScreenBackground's top background, applyLanguage on confirm. Was unk_58.
    s32 padDisabledFrames;  // EVIDENCE: showLanguage disables the bottom menu's pad and sets 6; updateScreen enables it again when it counts down to 0. Was unk_5C.
    s32 enteredFrom;  // EVIDENCE: enter's argument (as prevScreen); makeMenus leaves out the B button when it is 1. Was unk_60.

    LanguageSelectScreen();
    virtual ~LanguageSelectScreen();
    virtual void enter(int prevState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
    // REVISIT: a slot of this class's own (FrontEndScreen has 15); what it is is not known.
    virtual BOOL vf15() { return FALSE; }

    BOOL applyLanguage(int language_);
    void showLanguage();
    s32 currentLanguageIndex();
};

#include <nitro/codereset.h>

// The buttons' places: the US region's (English, French, Spanish) and the others' (English, French, German,
// Italian, Spanish), in DTCM.
// REVISIT: arrays, for their order (the others' are constructed first, but placed after the US region's).
#include <nitro/dtcm_begin.h>
// EVIDENCE: LanguageSelectScreen's five language buttons for region 0. Was data_027e0bd4.
static FxVec2 languageButtonPos[5] = {
    FxVec2(FX32_CONST(16), FX32_CONST(30)),   FxVec2(FX32_CONST(100), FX32_CONST(30)),
    FxVec2(FX32_CONST(58), FX32_CONST(91)),  FxVec2(FX32_CONST(184), FX32_CONST(30)),
    FxVec2(FX32_CONST(142), FX32_CONST(91)),
};
// EVIDENCE: LanguageSelectScreen's three language buttons for region 1 (English, French, Spanish). Was data_027e0bbc.
static FxVec2 usLanguageButtonPos[3] = {
    FxVec2(FX32_CONST(16), FX32_CONST(40)),
    FxVec2(FX32_CONST(100), FX32_CONST(78)),
    FxVec2(FX32_CONST(184), FX32_CONST(40)),
};
#include <nitro/dtcm_end.h>

// The selected node's id (-1: none), the node released at once (as in src/menus/track_settings_screen.cpp).
// REVISIT: an inline helper (vf7's only call), for the node's stack place (after vf7's temporaries); its real form
// is not known.
static inline s32 getSelectedNodeId(Menu* tree) {  // Was Unk_ov003_0210435c_id, then getSelectedId.
    MenuNodeSelectedPtr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

// Shows the chosen language on the bottom screen's tree and its top background (unless a background is still
// loading), and hides the bottom screen's buttons for six frames (vf7 shows them again).
// REVISIT: inline (vf7 and vf8 end the same way); its name and real form are not known.
inline void LanguageSelectScreen::showLanguage() {
    getItemMenu()->selectNodeById(language);
    if (backgroundFader->screens[0].fadeLeft <= 0 && backgroundFader->screens[1].fadeLeft <= 0) {
        fadeToBackground(backgroundFader, &backgroundFader->screens[0], NameId<MapNames>(topScreenBackground()), 6);
    }
    padDisabledFrames = 6;
    getItemMenu()->setPadEnabled(0);
}

LanguageSelectScreen::LanguageSelectScreen() : FrontEndScreen(7) {
    language = -1;
}

LanguageSelectScreen::~LanguageSelectScreen() {}

void LanguageSelectScreen::enter(int prevState) {
    enteredFrom = prevState;
    language = currentLanguageIndex();
    FrontEndScreen::enter(prevState);
}

void LanguageSelectScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndScreen::makeMenus(titleMenu_, itemMenu_);
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    if (enteredFrom != 1) {
        itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    }
    switch (application->getRegion()) {
    case 1:
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 0, 0, usLanguageButtonPos[0]));
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 1, 0, usLanguageButtonPos[1]));
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 4, 0, usLanguageButtonPos[2]));
        break;
    case 0:
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 0, 0, languageButtonPos[0]));
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 1, 0, languageButtonPos[1]));
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 2, 0, languageButtonPos[2]));
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 3, 0, languageButtonPos[3]));
        itemMenu_.ptr->addNode(makeButton(uiFactory, 0x84, 4, 0, languageButtonPos[4]));
        break;
    }
    itemMenu_.ptr->selectNodeById(language);
    showLanguage();
}

void LanguageSelectScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Ptr<Menu> itemMenu_ = getItemMenu();
    if (padDisabledFrames != 0 && --padDisabledFrames == 0) {
        itemMenu_->setPadEnabled(1);
    }
    s32 old = language;
    s32 id = getSelectedNodeId(itemMenu_.ptr);
    if (id >= 0 && id < 5) {
        language = id;
    }
    if (language != old) {
        showLanguage();
    }
    switch (itemMenu_->update()) {
    case 1000:
        applyLanguage(language);
        goTo(prevScreen, 2, textTable->language != textTable->loadedLanguage, 0, 1);
        break;
    case 1001:
        goTo(prevScreen, 0, 0, 0, 1);
        break;
    }
}

const char* LanguageSelectScreen::topScreenBackground() {
    if (application->getRegion() == 1) {
        switch (language) {
        case 0:
            return "FrontEnd/Screen/EnglishUSTopBG";
        case 1:
            return "FrontEnd/Screen/FrenchTopBG";
        case 4:
            return "FrontEnd/Screen/SpanishTopBG";
        }
        return "FrontEnd/Screen/EnglishUKTopBG";
    }
    switch (language) {
    case 0:
        return "FrontEnd/Screen/EnglishUKTopBG";
    case 1:
        return "FrontEnd/Screen/FrenchTopBG";
    case 2:
        return "FrontEnd/Screen/GermanTopBG";
    case 3:
        return "FrontEnd/Screen/ItalianTopBG";
    case 4:
        return "FrontEnd/Screen/SpanishTopBG";
    }
    return "FrontEnd/Screen/EnglishUKTopBG";
}

const char* LanguageSelectScreen::bottomScreenBackground() {
    if (application->getRegion() == 1) {
        return "FrontEnd/Screen/LanguageSelectUSBottomBG";
    }
    return "FrontEnd/Screen/LanguageSelectBottomBG";
}

// Sets the language for the screen's index language (the texts' and the current profile's).
// EVIDENCE: maps the screen's index to a language and sets it (textTableSetLanguage); key 1000 calls it. Was
//   func_021043cc.
BOOL LanguageSelectScreen::applyLanguage(int language_) {
    s32 lang;
    switch (language_) {
    case 0:
        if (application->getRegion() == 1) {
            lang = 1;
        } else {
            lang = 0;
        }
        break;
    case 1:
        lang = 2;
        break;
    case 3:
        lang = 3;
        break;
    case 2:
        lang = 4;
        break;
    case 4:
        lang = 5;
        break;
    default:
        lang = 0;
        break;
    }
    textTableSetLanguage(textTable, lang);
    SaveTables* saveTables_ = saveTables;
    if (saveTables_->hasProfile != 0) {
        profileSetLanguage((Profile*)saveTables_->tables[saveTables_->profile * 3].table, lang);
    }
    return TRUE;
}

// The screen's index of the current profile's language, or else the texts'.
// REVISIT: kept out of vf3 (its only caller here) with dont_inline; the original perhaps had another caller.
#pragma dont_inline on
// EVIDENCE: the screen's index of the current profile's language (else the texts'); vf3 starts the selection on it.
//   Was func_02104364.
s32 LanguageSelectScreen::currentLanguageIndex() {
    s32 lang = -1;
    SaveTables* saveTables_ = saveTables;
    if (saveTables_->hasProfile != 0) {
        lang = ((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->language;
    }
    if (lang < 0) {
        lang = textTable->language;
    }
    if (lang < 0) {
        lang = 0;
    }
    switch (lang) {
    case 0:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 3:
        return 3;
    case 5:
        return 4;
    }
    return 0;
}
#pragma dont_inline reset

