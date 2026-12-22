// 0x020ca350..0x020ca6cc (.text), 0x020e443c..0x020e44d8 (.data): SaveGhostScreen, one of the classes 0x02042b70
// creates (src/core/state_machine_states.cpp, its index 0x72), derived from SavedTrackScreen (src/menus/saved_track_screen.h). Its vf26 adds the
// title "CustomDataSaveGhostTitle"; vf9 and vf3 hand the entry chosen to SaveGhostQueryScreen (src/menus/save_ghost_query_screen.cpp) and go on
// to the screens 0x77 and 0x73. All ARM code (the whole file is read in ARM mode): the copies of its inline
// destructors first, then its functions in the reverse of their order here.
#include <nitro/types.h>

#include "menus/saved_track_screen.h"
#include "state_machine.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
BOOL yesNoQueryAnsweredYes();
}

// The overwrite screen (src/menus/overwrite_query_screen.cpp) and SaveGhostQueryScreen (src/menus/save_ghost_query_screen.cpp): only their static functions.
struct OverwriteQueryScreen {
    static void setConfirmOverwrite(u8 confirmOverwrite_);
    static s32 getChoice();
};
struct SaveGhostQueryScreen {
    static void setEntry(s32 entry_);
};

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: the save screen titled "CustomDataSaveGhostTitle" (state 0x72): its chosen entry goes to SaveGhostQueryScreen
//   (state 0x73). Was Unk_020ca698.
struct SaveGhostScreen : SavedTrackScreen {
    SaveGhostScreen();
    virtual ~SaveGhostScreen() {}
    virtual void enter(int prevState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual s32 blankSlotEntry();
};

SaveGhostScreen::SaveGhostScreen() : SavedTrackScreen(0x72) {
    blankSlotState = 0x73;
    itemState = 0x77;
}

void SaveGhostScreen::enter(int prevState) {
    SavedTracks* savedTracks_ = savedTracks;
    SaveGhostQueryScreen::setEntry(-1);
    if (prevState == 0x51 && yesNoQueryAnsweredYes()) {
        switch (OverwriteQueryScreen::getChoice()) {
        case 0:
            if (chosenKind == 0) {
                savedTracks_->deleteTrack(chosenEntry);
            }
            break;
        case 1:
            if (chosenKind == 0) {
                stateMachine->setNextState(0x73);
            } else if (chosenKind == 1) {
                SaveGhostQueryScreen::setEntry(chosenEntry);
                stateMachine->setNextState(0x73);
            }
            break;
        }
    }
    SavedTrackScreen::enter(prevState);
}

BOOL SaveGhostScreen::onItemChosen(u32 itemIndex) {
    if (hasBlankSlot != 0 && itemIndex == 0) {
        SaveGhostQueryScreen::setEntry(blankSlotEntry());
    } else {
        OverwriteQueryScreen::setConfirmOverwrite(1);
        stateMachine->setNextState(0x77);
        return 0;
    }
    return 1;
}

void SaveGhostScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    SavedTrackScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "CustomDataSaveGhostTitle"));
}

s32 SaveGhostScreen::blankSlotEntry() {
    return 0;
}

