// Overlay 3, 0x020ffe00..0x021004ac (.text), 0x021217ec..0x02121800 (.rodata), 0x02121c60..0x02121d48 (.data): one
// translation unit, Thumb code but the copies of the inline functions (ARM). The first unit of overlay 3 built from
// source (docs/2026-12-10_overlays_survey.md).
//
// MultiplayerChallengeSelectScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x45), derived from
// FrontEndScreen (src/overlay3/front_end_menu_item.h): the hot seat's challenge screen ("MultiplayerChallengeSelectMenuTitle").
// Its vf8 makes five choice nodes (ChoiceNode, "MultiplayerChallengeItemTitle"), each listing the challenges: with
// the menu state's mode 6 (menuStateGetDifficulty) the names of the records of savedTracks whose isValidated is true,
// else getChallengeCount's count of names made by getChallengeName; nodes 1..4 also have
// "MultiplayerChallengeNone" after them. Key 1000 (vf7) confirms (screen 0x5b), 1001 goes back; vf5 then writes the
// chosen challenges to the menu state (and, in a network game, isNetworkGame, to networkGame). The functions come in the
// reverse of their order here, after the copies of the inline functions (D1, vf10, vf11, D0); the last one is the
// copy of Ptr's default constructor that the array's __cxa_vec_ctor takes.
// See docs/2026-12-10_object_ov003_020ffe00_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "network_game.h"
#include "network_link.h"
#include "save_tables.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);

// menuState's functions (overlay 3, ARM)
void menuStateSetListTrack(MenuState* self, int trackIndex, s32 track);
void menuStateSetTrackCount(MenuState* self, int trackCount);
s32 menuStateGetDifficulty(MenuState* self);
s32 menuStateGetEnvironment(MenuState* self);
s32 menuStateGetRaceMode(MenuState* self);

// the records screen's (overlay 3, Thumb): how many challenges a mode has, and the name of one
s32 getChallengeCount(s32 a, s32 mode);
void getChallengeName(char* buf, int size, s32 a, s32 mode, int challenge, s32 env);

// NOTE: see the REVISIT at frontEndCyclePalette in src/overlay3/front_end_screen.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}
// The counted pointer to the node from a choice node's (ARM, src/menus/track_settings_screen.cpp).
Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: MultiplayerChallengeSelectScreen: screen 0x45, the challenges of a multiplayer (hot seat / network)
//   game: title string "MultiplayerChallengeSelectMenuTitle", item nodes
//   "MultiplayerChallengeItemTitle"/"MultiplayerChallengeNone"; the setups 0x37/0x39 and the player count 0x3a lead
//   to it when the order is "select"; leave writes the chosen challenges to the menu state. Was Unk_ov003_02100468.
struct MultiplayerChallengeSelectScreen : FrontEndScreen {
    u8 isNetworkGame;  // EVIDENCE: enter's argument is 0x37; leave then also writes the tracks to networkGame's settings and sendSettings. Was unk_58.
    u8 confirmed;  // EVIDENCE: set on key 1000 (cleared on 1001); leave then writes the chosen challenges. Was unk_59.
    s32 challengeCount;  // EVIDENCE: how many challenges the choice nodes list; the choice equal to it is none (leave skips it). Was unk_5C.
    u32 playerMask;  // EVIDENCE: networkLink->getPlayerMask() at enter in a network game (else 0); updateScreen leaves when it changes. Was unk_60.
    // EVIDENCE: the five "MultiplayerChallengeItemTitle" choice nodes (addTrackChoices fills them with the tracks;
    //   leave reads each choice through trackIndexOfChoice into the menu state). Was unk_64.
    Ptr<ChoiceNode> trackChoices[5];

    MultiplayerChallengeSelectScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~MultiplayerChallengeSelectScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "Frontend/Screen/HotSeatTopBG"; }
    virtual const char* bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }

    void addTrackChoices(Ptr<ChoiceNode> node);
    void makeTrackChoices(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    s32 trackIndexOfChoice(u32 choice);
};

#include <nitro/codereset.h>

MultiplayerChallengeSelectScreen::MultiplayerChallengeSelectScreen() : FrontEndScreen(0x45), isNetworkGame(0) {}

void MultiplayerChallengeSelectScreen::enter(int prevState) {
    isNetworkGame = prevState == 0x37;
    if (isNetworkGame != 0) {
        playerMask = networkLink->getPlayerMask();
    } else {
        playerMask = 0;
    }
    FrontEndScreen::enter(prevState);
}

void MultiplayerChallengeSelectScreen::leave(int nextState) {
    if (confirmed != 0) {
        NetworkGameSettings* settings;
        MenuState* menuState_ = menuState;
        NetworkGame* networkGame_ = networkGame;
        settings = &networkGame_->settings;
        int n = 0;
        for (int i = 0; i < 5; i++) {
            if (isNetworkGame != 0) {
                settings->tracks[i] = -1;
            }
            if (challengeCount != trackChoices[i]->choice) {
                s32 trackIndex = trackIndexOfChoice(trackChoices[i]->choice);
                menuStateSetListTrack(menuState_, n, trackIndex);
                if (isNetworkGame != 0) {
                    settings->tracks[n] = trackIndex;
                }
                n++;
            }
        }
        menuStateSetTrackCount(menuState_, n);
        if (isNetworkGame != 0) {
            networkGame_->sendSettings();
        }
    }
    FrontEndScreen::leave(nextState);
}

// EVIDENCE: the saved track of the given choice (the choice-th validated one) in the custom difficulty (6); leave writes it to
//   the menu state's and the network settings' track list. Was func_021002e0.
s32 MultiplayerChallengeSelectScreen::trackIndexOfChoice(u32 choice) {
    SavedTracks* savedTracks_ = savedTracks;
    MenuState* menuState_ = menuState;
    if (menuStateGetDifficulty(menuState_) == 6) {
        u32 k = 0;
        TrackInfo rec;
        for (int i = 0; i < savedTracks_->savedCount(); i++) {
            savedTracks_->getInfo(i, &rec);
            if (rec.isValidated()) {
                if (choice == k) {
                    return i;
                }
                k++;
            }
        }
    } else {
        s32 count = getChallengeCount(menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_));
        u32 k = 0;
        for (int i = 0; i < count; i++) {
            if (k == choice) {
                return i;
            }
            k++;
        }
    }
    return -1;
}

void MultiplayerChallengeSelectScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (isNetworkGame != 0 && (!networkLink->isConnected() || playerMask != networkLink->getPlayerMask())) {
        networkLink->end(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    switch (key) {
    case 1000:
        confirmed = 1;
        goTo(0x5b, 2, 0, 0, 1);
        break;
    case 1001:
        confirmed = 0;
        goTo(prevScreen, 0, 0, 0, 1);
        break;
    }
    frontEndCyclePalette(this);
}

void MultiplayerChallengeSelectScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "MultiplayerChallengeSelectMenuTitle"));
    makeTrackChoices(titleMenu_, itemMenu_);
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 23));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 25));
}

void MultiplayerChallengeSelectScreen::freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    for (int i = 0; i < 5; i++) {
        trackChoices[i] = (ChoiceNode*)0;
    }
}

static const fx32 s_ys[5] = {FX32_CONST(8), FX32_CONST(38), FX32_CONST(68), FX32_CONST(98), FX32_CONST(128)};

// EVIDENCE: makes the five ChoiceNodes "MultiplayerChallengeItemTitle" (each with the tracks, addTrackChoices, the
//   later ones also "MultiplayerChallengeNone"). Was func_020fff60.
void MultiplayerChallengeSelectScreen::makeTrackChoices(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    for (int i = 0; i < 5; i++) {
        trackChoices[i] = new ChoiceNode(0x80000, s_ys[i], 0xf0000, i, 7, 0, 0x80000);
        trackChoices[i]->setLabelByName("MultiplayerChallengeItemTitle");
        addTrackChoices(trackChoices[i]);
        if (i != 0) {
            trackChoices[i]->addChoiceByName("MultiplayerChallengeNone");
        }
        if (i < challengeCount) {
            trackChoices[i]->setChoice(i);
        } else {
            trackChoices[i]->setChoice(challengeCount);
        }
        itemMenu_.ptr->addNode(choiceNodePtr(trackChoices[i].ptr));
    }
}

// EVIDENCE: adds the tracks to choose from to node: the validated saved tracks' names (difficulty 6) or the
//   challenges' names (getChallengeName); keeps their count in challengeCount. Was func_020ffe98.
void MultiplayerChallengeSelectScreen::addTrackChoices(Ptr<ChoiceNode> node) {
    SavedTracks* savedTracks_ = savedTracks;
    MenuState* menuState_ = menuState;
    if (menuStateGetDifficulty(menuState_) == 6) {
        s32 n = 0;
        TrackInfo rec;
        for (int i = 0; i < savedTracks_->savedCount(); i++) {
            savedTracks_->getInfo(i, &rec);
            if (rec.isValidated()) {
                node.ptr->addChoice(rec.trackName);
                n++;
            }
        }
        challengeCount = n;
    } else {
        s32 count = getChallengeCount(menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_));
        s32 n = 0;
        char name[32];
        for (int i = 0; i < count; i++) {
            getChallengeName(name, 30, menuStateGetRaceMode(menuState_), menuStateGetDifficulty(menuState_), i, menuStateGetEnvironment(menuState_));
            node.ptr->addChoice(name);
            n++;
        }
        challengeCount = n;
    }
}

