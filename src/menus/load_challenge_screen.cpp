// 0x020c5d20..0x020c6010 (.text), 0x020e4104..0x020e4218 (.data): one translation unit, ARM code then Thumb code.
//
// LoadChallengeScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp), derived from overlay 3's
// FrontEndSavedTrackScreen (src/overlay3/front_end_menu_item.h) with the index 0x68. Its vf10 and vf11 return the names
// "FrontEnd/Screen/SaveLoadChallengeTopBG" and "FrontEnd/Screen/ShopFourButtonBottomBG"; its vf8 adds a node made
// from "LoadChallengeButton"; its vf23 reads record i of savedTracks (its items' unk_10) into menuState; its vf3
// looks for a record whose isValidated is true and shows "LoadChallengeNoTracksTitle" and
// "LoadChallengeNoTracksMsg" when there is none. The object starts with the copies of its inline functions (D1, vf10,
// vf11, D0) and of its bases' (vf16..vf20, vf24, vf9, vf12), then its Thumb functions in the reverse of their order
// here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"
#include "state_machine.h"
#include "race_setup.h"

#include <nitro/code32.h>
#include "overlay3/front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// menuState's functions (overlay 3, ARM)
void menuStateSetTimeOfDay(MenuState* self, s32 timeOfDay);
void menuStateSetTrack(MenuState* self, s32 track);
void menuStateSetDifficulty(MenuState* self, int difficulty);
void menuStateSetEnvironment(MenuState* self, s32 environment);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);
BOOL menuStateGetMainMenuItem(MenuState* self);
void menuStateSetMainMenuItem(MenuState* self, int mainMenuItem);

// the message box (overlay 3, Thumb)
void messageScreenShowLine2(int showLine2);
void messageScreenSetLine1ByName(const char* name);
void messageScreenShowLine1(int showLine1);
void messageScreenShowText(int showText);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowTitle(int showTitle);
void messageScreenSetNext(int next, int flag);
}

// ---- the unit ----

// EVIDENCE: the front end's list of saved tracks to race (state 0x68): "LoadChallengeButton",
//   "FrontEnd/Screen/SaveLoadChallengeTopBG", "LoadChallengeNoTracksTitle" when SavedTracks has none; the one chosen
//   becomes raceSetup->trackNumber. Was Unk_020c5ff8.
struct LoadChallengeScreen : FrontEndSavedTrackScreen {
    LoadChallengeScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~LoadChallengeScreen() {}
    virtual void enter(int prevState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/SaveLoadChallengeTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/ShopFourButtonBottomBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual int itemScreen();
};

#include <nitro/codereset.h>

LoadChallengeScreen::LoadChallengeScreen() : FrontEndSavedTrackScreen(0x68) {}

void LoadChallengeScreen::enter(int prevState) {
    if (prevState == 92) {
        validatedOnly = 1;
    } else {
        validatedOnly = 0;
    }
    MenuState* menuState_ = menuState;
    RaceSetup* raceSetup_ = raceSetup;
    if (!menuStateGetMainMenuItem(menuState_)) {
        menuStateSetMainMenuItem(menuState_, 1);
        menuStateSetRaceMode(menuState_, raceSetup_->mode);
        menuStateSetEnvironment(menuState_, raceSetup_->environment);
        menuStateSetDifficulty(menuState_, 6);
        validatedOnly = 1;
    }
    int i;
    SavedTracks* savedTracks_ = savedTracks;
    BOOL found = FALSE;
    if (validatedOnly != 0) {
        for (i = 0; i < savedTracks_->savedCount(); i++) {
            TrackInfo rec;
            savedTracks_->getInfo(i, &rec);
            if (rec.isValidated()) {
                found = TRUE;
                break;
            }
        }
    } else if (savedTracks_->savedCount() != 0) {
        found = TRUE;
    } else {
        found = FALSE;
    }
    if (validatedOnly != 0 && found == FALSE) {
        messageScreenSetNext(prevState, 0);
        messageScreenSetTitleByName("LoadChallengeNoTracksTitle");
        messageScreenSetLine1ByName("LoadChallengeNoTracksMsg");
        messageScreenShowTitle(1);
        messageScreenShowText(0);
        messageScreenShowLine1(1);
        messageScreenShowLine2(0);
        stateMachine->setNextState(150);
        return;
    }
    FrontEndSavedTrackScreen::enter(prevState);
    if ((prevState != 103 && prevState != 92) || prevState == 104) {
        prevScreen = 92;
        layout.backScreen = prevScreen;
    }
}

void LoadChallengeScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndSavedTrackScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "LoadChallengeButton"));
}

BOOL LoadChallengeScreen::onItemChosen(int itemIndex) {
    FrontEndMenuItem* it = &menuItems[itemIndex];
    raceSetup->trackNumber = it->entryIndex;
    TrackInfo rec;
    savedTracks->getInfo(it->entryIndex, &rec);
    MenuState* menuState_ = menuState;
    menuStateSetDifficulty(menuState_, 6);
    menuStateSetEnvironment(menuState_, rec.environment);
    menuStateSetTimeOfDay(menuState_, rec.timeOfDay);
    menuStateSetTrack(menuState_, it->entryIndex);
    return TRUE;
}

int LoadChallengeScreen::itemScreen() {
    return 0x5b;
}

