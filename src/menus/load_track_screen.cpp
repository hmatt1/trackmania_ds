// 0x020cac14..0x020caeec (.text), 0x020e45e0..0x020e46b4 (.data): LoadTrackScreen, one of the classes 0x02042b70
// creates (src/core/state_machine_states.cpp, its index 0x70), derived from SavedTrackScreen (src/menus/saved_track_screen.h). Its items are the
// saved entries; vf9 hands the one chosen to the object at editorUi, vf26 adds the title
// "CustomDataLoadTrackTitle". The class's inline functions are ARM copies first (the class is defined between
// nitro/code32.h and nitro/codereset.h), then its Thumb functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "menus/saved_track_screen.h"

struct UiSpriteTable;

extern "C" {
extern UiSpriteTable* uiSpriteTable;
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
}

#include <nitro/code32.h>

// EVIDENCE: the editor's load screen (state 0x70, title "CustomDataLoadTrackTitle"): lists the saved tracks and puts
//   the one chosen in editorUi->loadSlot, which TrackEditor::enter(0x70) loads. Was Unk_020caecc.
//   Workbench session 20261217-135433: entered f6271 from the editor's load button (openLoadScreen f6252); the saved
//   track chosen f6375 (onItemChosen -> SavedTrackScreen::onItemChosen), left f6393; TrackEditor::enter(0x70)
//   switchMode(1, 0x56) f6396, and after the reload TrackEditor::loadTrack (f6527) loads the slot.
struct LoadTrackScreen : SavedTrackScreen {
    LoadTrackScreen();
    virtual ~LoadTrackScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

#include <nitro/codereset.h>

LoadTrackScreen::LoadTrackScreen() : SavedTrackScreen(0x70) {
    itemState = 0x56;
}

void LoadTrackScreen::enter(int prevState) {
    editorUi->loadSlot = -1;
    SavedTrackScreen::enter(prevState);
}

void LoadTrackScreen::leave(int nextState) {
    SavedTrackScreen::leave(nextState);
}

BOOL LoadTrackScreen::onItemChosen(u32 itemIndex) {
    SavedTrackScreen::onItemChosen(itemIndex);
    editorUi->loadSlot = chosenEntry;
    return 1;
}

void LoadTrackScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    SavedTrackScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "CustomDataLoadTrackTitle"));
}

void LoadTrackScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->shownCount = 3;
    layout_->firstY = 0x2b000;
    layout_->itemStep = 0x23000;
    layout_->backScreen = 0x56;
    layout_->backFade = 2;
    layout_->hasBack = 1;
    s32 n = savedTracks->savedCount();
    for (s32 i = 0; i < n; i++) {
        addEntry(items, 0, i);
    }
    // REVISIT: the items as the std::vector they are (src/menus/menu_screen.h declares them as a struct).
    MenuItemVec& itemList = *(MenuItemVec*)items;
    if (sortOrder == 0) {
        std::sort(itemList.begin(), itemList.end(), compareSavedTracksByName);
    } else if (sortOrder == 1) {
        std::sort(itemList.rbegin(), itemList.rend(), compareSavedTracksByName);
    } else if (sortOrder == 2) {
        std::sort(itemList.begin(), itemList.end(), compareSavedTracksByDate);
    }
}

