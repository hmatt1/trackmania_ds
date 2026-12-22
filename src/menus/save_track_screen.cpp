// 0x020ca6cc..0x020cac14 (.text), 0x020e44d8..0x020e45e4 (.data), 0x020ffd88..0x020ffd98 (.bss), __sinit 0x020d42dc:
// SaveTrackScreen, one of the classes 0x02042b70
// creates (src/core/state_machine_states.cpp, its index 0x71), derived from SavedTrackScreen (src/menus/saved_track_screen.h). Its vf26 adds the
// title "CustomDataSaveTrackTitle" and the texts makeBlockTexts makes ("CustomDataBlocks" with the count overlay 2
// keeps, "CustomDataAvailableBlocks" with freeSlotCount's count), as OverwriteQueryScreen (src/menus/overwrite_query_screen.cpp) does; enter
// goes on from the screens 0x74 (FileNameEntryScreen, src/menus/file_name_entry_screen.cpp) and 0x51. The class's inline functions are ARM
// copies first (the class is defined between nitro/code32.h and nitro/codereset.h), then its Thumb functions in the
// reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/saved_track_screen.h"
#include "state_machine.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
// Overlay 2's: a count at 0x2170 (taken as a u16).
// EVIDENCE: a view of EditorGrid (editorGrid; pieceCount at 0x2170). Was Unk_ov002_0212e674_ca6cc.
struct EditorGridView {
    u8 unk_0000[0x2170];
    u32 pieceCount;  // See src/overlay2/ov002_collision_world_base.cpp. Was unk_2170.
};
// Overlay 2's: a name at 0x18.
// EVIDENCE: a view of RaceTrack (raceTrack; a name at 0x18). Was Unk_ov002_0212e598_ca6cc.
struct RaceTrackView {
    u8 unk_00[0x18];
    char name[1];  // Was unk_18. the track's name
};
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern EditorGridView* editorGrid;
extern RaceTrackView* raceTrack;

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
BOOL yesNoQueryAnsweredYes();
void editorUiSetTrackName(EditorUiView* self, char* name);
}

// The name entry screen (src/menus/file_name_entry_screen.cpp) and the overwrite screen (src/menus/overwrite_query_screen.cpp): only their static
// functions.
struct FileNameEntryScreen {
    static u8 wasNameCancelled();
    static char* getName();
    static void setAllowOldName(u8 allowOldName_);
    static void setName(const char* name);
};
struct OverwriteQueryScreen {
    static void setEntry(s32 entryKind_, s32 entry_);
    static void setConfirmOverwrite(u8 confirmOverwrite_);
    static s32 getChoice();
};

// ---- the unit ----

// The places of makeBlockTexts's two texts, built by the file's __sinit (0x020d42dc).
// EVIDENCE: SaveTrackScreen::makeBlockTexts's "CustomDataBlocks" text. Was data_020ffd88.
static FxVec2 saveTrackBlockCountTextPos(0xf7000, 0x41000);
// EVIDENCE: SaveTrackScreen::makeBlockTexts's "CustomDataAvailableBlocks" text. Was data_020ffd90.
static FxVec2 saveTrackAvailableTextPos(0xf7000, 0x50000);

#include <nitro/code32.h>

// EVIDENCE: the editor's save screen (state 0x71, title "CustomDataSaveTrackTitle"): TrackEditor's save button goes
//   here; a blank slot or an entry leads to the name entry 0x74 (FileNameEntryScreen) or the overwrite query 0x77,
//   then editorUi->saveSlot gets the slot and TrackEditor::saveTrack saves. Was Unk_020cabfc.
//   Workbench session 20261217-135433 (editor, no cheats): entered f5692 from the save button; NEW SLOT chosen f5796
//   (onItemChosen -> SavedTrackScreen::onItemChosen -> blankSlotEntry, FileNameEntryScreen::setName); the name entry
//   0x74 f5815..5907; entered again f5908 (FileNameEntryScreen::wasNameCancelled, getName), left f5909 to the editor,
//   whose enter(0x71) calls saveTrack (SavedTracks::storeTrack, then SaveTables::save f5944).
struct SaveTrackScreen : SavedTrackScreen {
    SaveTrackScreen();
    virtual ~SaveTrackScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual s32 blankSlotEntry();

    void makeBlockTexts(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    static u8 wasCancelled();
};

#include <nitro/codereset.h>

// A text by its name (textTable's).
// Was func_020cabfc_text: SaveTrackScreen::SaveTrackScreen's text-by-name helper (textTableGetText).
inline const char* SaveTrackScreen_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

SaveTrackScreen::SaveTrackScreen() : SavedTrackScreen(0x71) {}

void SaveTrackScreen::enter(int prevState) {
    EditorUiView* editorUi_ = editorUi;
    SavedTracks* savedTracks_ = savedTracks;
    editorUi_->saveSlot = -1;
    if (prevState == 0x74) {
        if (FileNameEntryScreen::wasNameCancelled() == 0) {
            if (chosenKind == 0) {
                editorUiSetTrackName(editorUi_, FileNameEntryScreen::getName());
                editorUi_->saveSlot = chosenEntry;
                stateMachine->setNextState(0x56);
                FileNameEntryScreen::setName("");
                return;
            }
            if (chosenKind == 1) {
                return;
            }
            editorUiSetTrackName(editorUi_, FileNameEntryScreen::getName());
            editorUi_->saveSlot = chosenEntry;
            stateMachine->setNextState(0x56);
            FileNameEntryScreen::setName("");
            return;
        }
    } else if (prevState == 0x51 && yesNoQueryAnsweredYes()) {
        switch (OverwriteQueryScreen::getChoice()) {
        case 0:
            if (chosenKind == 0) {
                savedTracks_->deleteTrack(chosenEntry);
            }
            break;
        case 1:
            FileNameEntryScreen::setAllowOldName(1);
            TrackInfo rec;
            savedTracks_->getInfo(chosenEntry, &rec);
            FileNameEntryScreen::setName(rec.trackName);
            stateMachine->setNextState(0x74);
            return;
        }
    }
    hasBlankSlot = savedTracks_->hasFreeSlot();
    SavedTrackScreen::enter(prevState);
}

void SaveTrackScreen::leave(int nextState) {
    SavedTrackScreen::leave(nextState);
}

BOOL SaveTrackScreen::onItemChosen(u32 itemIndex) {
    SavedTrackScreen::onItemChosen(itemIndex);
    if (hasBlankSlot != 0 && itemIndex == 0) {
        FileNameEntryScreen::setName(raceTrack->name);
        return 1;
    }
    u8 none = FALSE;
    if (chosenKind == 0) {
        none = TRUE;
    }
    // REVISIT: the ROM reads chosenKind again for the call; a volatile read stands for whatever kept it from being reused.
    OverwriteQueryScreen::setEntry(*(volatile s32*)&chosenKind, chosenEntry);
    OverwriteQueryScreen::setConfirmOverwrite(none);
    goTo(0x77, 2, 0, 0, 1);
    return 0;
}

void SaveTrackScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    SavedTrackScreen::makeMenus(titleMenu_, itemMenu_);
    Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "CustomDataSaveTrackTitle");
    title->setPos(0xf7000, 0x28000);
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    makeBlockTexts(titleMenu_, itemMenu_);
}

// EVIDENCE: the two texts: the track's name with its piece count ("%s (%d %s)", "CustomDataBlocks") and the free slots
//   ("CustomDataAvailableBlocks", SavedTracks::freeSlotCount). Was func_020ca7e8.
void SaveTrackScreen::makeBlockTexts(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    u16 n = editorGrid->pieceCount;
    char blocks[0x100];
    char avail[0x100];
    formatString(blocks, 0x100, "%s (%d %s)", raceTrack->name, n, SaveTrackScreen_text("CustomDataBlocks"));
    int count = savedTracks->freeSlotCount();
    formatString(avail, 0x100, "%s %d", SaveTrackScreen_text("CustomDataAvailableBlocks"), count);
    titleMenu_.ptr->addNode(makeText(uiFactory, blocks, saveTrackBlockCountTextPos.x, saveTrackBlockCountTextPos.y, 0, 2, 0, 0xfc000));
    titleMenu_.ptr->addNode(makeText(uiFactory, avail, saveTrackAvailableTextPos.x, saveTrackAvailableTextPos.y, 0, 2, 0, 0xfc000));
}

s32 SaveTrackScreen::blankSlotEntry() {
    return savedTracks->savedCount();
}

// EVIDENCE: the save screen's cancelled flag (onBack); TrackEditor::enter(0x71) goes back to the quit query when it
//   is set. Was func_020ca7bc.
u8 SaveTrackScreen::wasCancelled() {
    return ((SaveTrackScreen*)stateMachine->getState(0x71))->cancelled;
}

