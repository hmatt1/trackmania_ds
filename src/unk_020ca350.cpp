// 0x020ca350..0x020ca6cc (.text), 0x020e443c..0x020e44d8 (.data): SaveGhostScreen, one of the classes 0x02042b70
// creates (src/unk_02042a10.cpp, its index 0x72), derived from SavedTrackScreen (src/unk_020c846c.h). Its vf26 adds the
// title "CustomDataSaveGhostTitle"; vf9 and vf3 hand the entry chosen to Unk_020cdfa4 (src/unk_020cde64.cpp) and go on
// to the screens 0x77 and 0x73. All ARM code (the whole file is read in ARM mode): the copies of its inline
// destructors first, then its functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_020c846c.h"
#include "unk_02042aa4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
BOOL func_020bd698();
}

// The overwrite screen (src/unk_020cd1b0.cpp) and Unk_020cdfa4 (src/unk_020cde64.cpp): only their static functions.
struct Unk_020cdb4c {
    static void func_020cd4f4(u8 v);
    static s32 func_020cd50c();
};
struct Unk_020cdfa4 {
    static void func_020cdf80(s32 v);
};

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: the save screen titled "CustomDataSaveGhostTitle" (state 0x72): its chosen entry goes to Unk_020cdfa4
//   (state 0x73). Was Unk_020ca698.
struct SaveGhostScreen : SavedTrackScreen {
    SaveGhostScreen();
    virtual ~SaveGhostScreen() {}
    virtual void enter(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual s32 vf29();
};

SaveGhostScreen::SaveGhostScreen() : SavedTrackScreen(0x72) {
    blankSlotState = 0x73;
    itemState = 0x77;
}

void SaveGhostScreen::enter(int arg) {
    SavedTracks* d = savedTracks;
    Unk_020cdfa4::func_020cdf80(-1);
    if (arg == 0x51 && func_020bd698()) {
        switch (Unk_020cdb4c::func_020cd50c()) {
        case 0:
            if (chosenKind == 0) {
                d->deleteTrack(chosenEntry);
            }
            break;
        case 1:
            if (chosenKind == 0) {
                stateMachine->setNextState(0x73);
            } else if (chosenKind == 1) {
                Unk_020cdfa4::func_020cdf80(chosenEntry);
                stateMachine->setNextState(0x73);
            }
            break;
        }
    }
    SavedTrackScreen::enter(arg);
}

BOOL SaveGhostScreen::onItemChosen(u32 i) {
    if (hasBlankSlot != 0 && i == 0) {
        Unk_020cdfa4::func_020cdf80(vf29());
    } else {
        Unk_020cdb4c::func_020cd4f4(1);
        stateMachine->setNextState(0x77);
        return 0;
    }
    return 1;
}

void SaveGhostScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    SavedTrackScreen::makeMenus(a, b);
    a.ptr->addNode(makeFittedTextByName(uiSpriteTable, "CustomDataSaveGhostTitle"));
}

s32 SaveGhostScreen::vf29() {
    return 0;
}
