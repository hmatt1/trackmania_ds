// 0x020cd1b0..0x020cdb94 (.text), 0x020e4a2c..0x020e4c68 (.data), 0x020ffda0..0x020ffdc8 (.bss), __sinit 0x020d431c:
// one translation unit, Thumb code except for the
// class's inline functions (ARM: the class is defined between nitro/code32.h and nitro/codereset.h).
//
// OverwriteQueryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x77), derived from
// MenuScreen (src/menus/menu_screen.h). Its vf15 adds two items ("CustomDataDeleteButton", "CustomDataOverwriteButton");
// its vf26 adds the title "CustomDataOverwriteTitle", the texts OverwriteQueryScreen::makeBlockTexts makes ("CustomDataBlocks" with the count
// overlay 2 keeps, "CustomDataAvailableBlocks" with freeSlotCount's count) and, once OverwriteQueryScreen::setEntry has set it up, the
// texts of one saved entry (its "CustomDataBlocks", "CustomDataLastUpdate" with the date and time, and its
// environment and "RaceMode"). vf9 sets the texts of the base object's question ("CustomDataDeleteConfirm",
// "CustomDataOverwriteConfirm"). The copies of its inline functions come first (D1, the inline virtual functions,
// D0), then its functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "state_machine.h"
#include "save_tables.h"
#include "application.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
// Overlay 2's: a count at 0x2170 (taken as a u16).
struct EditorGrid {
    u8 unk_0000[0x2170];
    u32 pieceCount;  // See src/overlay2/ov002_collision_world_base.cpp. Was unk_2170.
};
// Overlay 2's: a name at 0x18.
// EVIDENCE: a view of RaceTrack (raceTrack; a name at 0x18). Was Unk_ov002_0212e598_cd1b0.
struct RaceTrackView {
    u8 unk_00[0x18];
    char name[1];  // Was unk_18. the track's name
};
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern EditorGrid* editorGrid;
extern RaceTrackView* raceTrack;

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
void yesNoQuerySetTitle(const char* text);
void yesNoQueryShowTitle(int showTitle);
void yesNoQuerySetMessage(const char* text);
void yesNoQueryShowMessage(int showMessage);
void yesNoQuerySetTargets(s32 yesState, s32 noState);
void yesNoQuerySetEditorBackground(int editorBackground);
void yesNoQuerySetFadesWhite(int yesFadesWhite, int noFadesWhite);
}

// ---- the unit ----

// The places of the screen's texts, built by the file's __sinit (0x020d431c) in this order.
// REVISIT: the three s_pad_* are unused; only here so mwcc's size sort gives the ROM's .bss order (a0 .. c0). Found
// with a simulator of the sort (no one or two items do it); stand-ins for something the original file had.
static u8 s_pad_020cd1b0_0[12];
static u8 s_pad_020cd1b0_1[12];
// EVIDENCE: OverwriteQueryScreen's blocksText. Was data_020ffda0.
static FxVec2 overwriteQueryBlocksTextPos(0xf7000, 0x91000);
// EVIDENCE: OverwriteQueryScreen's environmentText. Was data_020ffdb0.
static FxVec2 overwriteQueryEnvironmentTextPos(0xf7000, 0xa0000);
// EVIDENCE: OverwriteQueryScreen's dateText. Was data_020ffda8.
static FxVec2 overwriteQueryDateTextPos(0xf7000, 0xaf000);
// EVIDENCE: OverwriteQueryScreen::makeBlockTexts's "CustomDataBlocks" text. Was data_020ffdc0.
static FxVec2 overwriteQueryBlockCountTextPos(0xf7000, 0x41000);
static u8 s_pad_020cd1b0_2[16];
// EVIDENCE: OverwriteQueryScreen::makeBlockTexts's "CustomDataAvailableBlocks" text. Was data_020ffdb8.
static FxVec2 overwriteQueryAvailableTextPos(0xf7000, 0x50000);

#include <nitro/code32.h>

// EVIDENCE: OverwriteQueryScreen: state 0x77, title "CustomDataOverwriteTitle", items "CustomDataDeleteButton" and
//   "CustomDataOverwriteButton" (each asks the yes/no query 0x51: "CustomDataDeleteConfirm",
//   "CustomDataOverwriteConfirm"); the save screens 0x71/0x72 go here with a chosen entry and read getChoice when the
//   query answers yes. Was Unk_020cdb4c.
struct OverwriteQueryScreen : MenuScreen {
    s32 choice;  // EVIDENCE: the item chosen: 0 delete, 1 overwrite (2 from the constructor); getChoice. Was unk_B4.
    u8 confirmOverwrite;  // EVIDENCE: the overwrite item leads to the query 0x51 when set, else to 0x98; setConfirmOverwrite. Was unk_B8.
    s32 entryKind;  // EVIDENCE: setEntry's kind (SavedTrackScreen::chosenKind): 0 a saved track (blocks, date, environment), 1 the environment text only, else none. Was unk_BC.
    s32 entry;  // EVIDENCE: setEntry's saved track (savedTracks->getInfo). Was unk_C0.
    u8 hasEntry;  // EVIDENCE: set by setEntry, cleared by leave; makeMenus shows the entry's texts while set. Was unk_C4.
    Ptr<TextNode> blocksText;  // EVIDENCE: the entry's "%s (%u %s)" with "CustomDataBlocks". Was unk_C8.
    Ptr<TextNode> environmentText;  // EVIDENCE: the entry's "%s >> %s" (environment, "RaceMode"). Was unk_CC.
    Ptr<TextNode> dateText;  // EVIDENCE: the entry's "CustomDataLastUpdate" date. Was unk_D0.

    OverwriteQueryScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~OverwriteQueryScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "hud/screen/pausebottomscreen"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);

    // EVIDENCE: makeBlockTexts: the editor's track with its piece count ("CustomDataBlocks") and the free slots
    //   ("CustomDataAvailableBlocks"), as SaveTrackScreen::makeBlockTexts. Was func_020cd380.
    void makeBlockTexts(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    // EVIDENCE: setEntry: the instance's entryKind and entry, hasEntry set (SaveTrackScreen::onItemChosen). Was
    //   func_020cd4c8.
    static void setEntry(s32 entryKind_, s32 entry_);
    // EVIDENCE: setConfirmOverwrite: confirmOverwrite (SaveGhostScreen 1; SaveTrackScreen for a saved track). Was
    //   func_020cd4f4.
    static void setConfirmOverwrite(u8 confirmOverwrite_);
    // EVIDENCE: getChoice: the instance's choice (0 delete, 1 overwrite), read by the save screens back from 0x51. Was
    //   func_020cd50c.
    static s32 getChoice();
};

#include <nitro/codereset.h>

// A text by its name (textTable's), as src/menus/ui_factory.cpp's makeTextByName reads it.
// Was func_020cdb4c_text: OverwriteQueryScreen::OverwriteQueryScreen's text-by-name helper (textTableGetText).
inline const char* OverwriteQueryScreen_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

OverwriteQueryScreen::OverwriteQueryScreen() : MenuScreen(0x77), choice(2), confirmOverwrite(1), hasEntry(0) {
    fadeInAllPlanes = 1;
}

void OverwriteQueryScreen::enter(int prevState) {
    MenuScreen::enter(prevState);
}

void OverwriteQueryScreen::leave(int nextState) {
    blocksText = 0;
    dateText = 0;
    environmentText = 0;
    hasEntry = 0;
    MenuScreen::leave(nextState);
}

BOOL OverwriteQueryScreen::onItemChosen(u32 itemIndex) {
    choice = itemIndex;
    switch (choice) {
    case 0:
        yesNoQuerySetTitle("CustomDataOverwriteTitle");
        yesNoQueryShowTitle(1);
        yesNoQuerySetMessage("CustomDataDeleteConfirm");
        yesNoQueryShowMessage(1);
        yesNoQuerySetTargets(prevScreen, prevScreen);
        yesNoQuerySetEditorBackground(1);
        yesNoQuerySetFadesWhite(1, 1);
        break;
    case 1:
        yesNoQuerySetTitle("CustomDataOverwriteTitle");
        yesNoQueryShowTitle(1);
        yesNoQuerySetMessage("CustomDataOverwriteConfirm");
        yesNoQueryShowMessage(1);
        yesNoQuerySetTargets(prevScreen, prevScreen);
        yesNoQuerySetEditorBackground(1);
        yesNoQuerySetFadesWhite(1, 1);
        break;
    }
    return TRUE;
}

void OverwriteQueryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    s32 day;
    s32 month;
    UiFactory* uiFactory_;
    const char* mode;
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "CustomDataOverwriteTitle");
    title->setPos(0xf7000, 0x28000);
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    makeBlockTexts(titleMenu_, itemMenu_);
    if (hasEntry != 0) {
        uiFactory_ = uiFactory;
        TextTable* textTable_ = textTable;
        s32 env = 3;
        char blocks[0x100];
        char date[0x100];
        if (entryKind == 0) {
            TrackInfo info;
            savedTracks->getInfo(entry, &info);
            formatString(blocks, 0x100, "%s (%u %s)", info.trackName, info.pieceCount, textTableGetText(textTable_, textTableFindId(textTable_, "CustomDataBlocks")));
            blocksText = makeText(uiFactory_, blocks, overwriteQueryBlocksTextPos.x, overwriteQueryBlocksTextPos.y, 0, 2, 0, 0xfc000);
            env = info.environment;
            day = info.day;
            month = info.month;
            if (application->getRegion() == 1) {
                day = info.month;
                month = info.day;
            }
            formatString(date, 0x100, "%s %02u/%02u/%02u - %02u:%02u",
                          textTableGetText(textTable_, textTableFindId(textTable_, "CustomDataLastUpdate")), day, month, info.year, info.hour,
                          info.minute);
        } else if (entryKind != 1) {
            return;
        }
        const char* envName;
        if (env == 0) {
            envName = "StadiumEnvironment";
        } else if (env == 1) {
            envName = "DesertEnvironment";
        } else {
            envName = "RallyEnvironment";
        }
        // REVISIT: the name in a local gives the ROM's order (its address loaded before textTable_ is passed).
        const char* modeName = "RaceMode";
        char envText[0x100];
        mode = textTableGetText(textTable_, textTableFindId(textTable_, modeName));
        formatString(envText, 0x100, "%s >> %s", textTableGetText(textTable_, textTableFindId(textTable_, envName)), mode);
        dateText = makeText(uiFactory_, date, overwriteQueryDateTextPos.x, overwriteQueryDateTextPos.y, 0, 2, 0, 0xfc000);
        environmentText = makeText(uiFactory_, envText, overwriteQueryEnvironmentTextPos.x, overwriteQueryEnvironmentTextPos.y, 0, 2, 0, 0xfc000);
        if (blocksText.ptr != 0) {
            titleMenu_.ptr->addNode(toNodePtr(blocksText.ptr));
        }
        titleMenu_.ptr->addNode(toNodePtr(dateText.ptr));
        titleMenu_.ptr->addNode(toNodePtr(environmentText.ptr));
    }
}

void OverwriteQueryScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->shownCount = 2;
    layout_->firstY = 0x3b000;
    layout_->itemStep = 0x1a000;
    layout_->backScreen = prevScreen;
    layout_->hasBack = 1;
    layout_->backFade = 2;
    items->push_back(MenuItem("CustomDataDeleteButton", 0x51, 2, 0));
    items->push_back(MenuItem("CustomDataOverwriteButton", confirmOverwrite ? 0x51 : 0x98, 2, 0));
}

s32 OverwriteQueryScreen::getChoice() {
    return ((OverwriteQueryScreen*)stateMachine->getState(0x77))->choice;
}

void OverwriteQueryScreen::setConfirmOverwrite(u8 confirmOverwrite_) {
    ((OverwriteQueryScreen*)stateMachine->getState(0x77))->confirmOverwrite = confirmOverwrite_;
}

void OverwriteQueryScreen::setEntry(s32 entryKind_, s32 entry_) {
    OverwriteQueryScreen* screen = (OverwriteQueryScreen*)stateMachine->getState(0x77);
    screen->entryKind = entryKind_;
    screen->entry = entry_;
    screen->hasEntry = 1;
}

void OverwriteQueryScreen::makeBlockTexts(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    u16 n = editorGrid->pieceCount;
    char blocks[0x100];
    char avail[0x100];
    formatString(blocks, 0x100, "%s (%d %s)", raceTrack->name, n, OverwriteQueryScreen_text("CustomDataBlocks"));
    int count = savedTracks->freeSlotCount();
    formatString(avail, 0x100, "%s %d", OverwriteQueryScreen_text("CustomDataAvailableBlocks"), count);
    titleMenu_.ptr->addNode(makeText(uiFactory, blocks, overwriteQueryBlockCountTextPos.x, overwriteQueryBlockCountTextPos.y, 0, 2, 0, 0xfc000));
    titleMenu_.ptr->addNode(makeText(uiFactory, avail, overwriteQueryAvailableTextPos.x, overwriteQueryAvailableTextPos.y, 0, 2, 0, 0xfc000));
}

