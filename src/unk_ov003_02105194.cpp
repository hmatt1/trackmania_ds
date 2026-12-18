// Overlay 3, 0x02105194..0x02106f30 (.text), 0x02123690..0x021237b0 (.data): one translation unit, Thumb code but
// the implicit destructor's copies, those of vf10 and vf11 and the vector's template copy (ARM).
//
// The multiplayer records screen: MultiplayerRecordsScreen (index 0x4b), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Top "FE/Screen/ReputationRecordsTopBG", bottom "FE/Screen/GenericBottomBG", title
// "ButtonMultiRecords". For each opponent in opponents it shows the championships and the races won, lost and played,
// the player's name against the opponent's ("Versus"); the arrows (keys 1008, 1009) go through the opponents, 1001
// goes back (0x34). Nothing in the ROM fills opponents: vf8 sets the count to 0 and so always shows "NoMPRec" (the
// unused func_push_standin only gives the string pool its last string).
// The object starts with the implicit destructor's copies and those of vf10 and vf11 (ARM), then its Thumb functions
// in the reverse of their order here, then the vector's template copy (ARM: the file ends in a code32 block).
// See docs/2026-12-10_object_ov003_02105194_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_020f35d0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: soundEffectNames's object (0x68 bytes, src/unk_0203ddb0.cpp), only the part this unit passes on.
struct SoundEffectNames {
    u8 unk_00[0x20];
    u8 unk_20[0x48];
    SoundEffectNames();
};

// A Profile (src/unk_02042600.h; saveTables's entries 3 * profile), only its name (as src/unk_ov003_02100a00.cpp has it).
// EVIDENCE: a view of Profile (name at 0x2d). Was Unk_ov003_02106e70_Profile.
struct ProfileView {
    u8 unk_00[0x2d];
    char name[11];  // See src/unk_02042600.h (Profile). Was unk_2D.
};

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern SoundEffectNames* soundEffectNames;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
}

// ---- the unit ----

// An opponent's record: the name, then the races and the championships won, played and lost.
// REVISIT: only the fields read here; the name's size is a guess.
// EVIDENCE: an opponent's record: the name, races and championships won, played and lost (showOpponent shows them). Was Unk_ov003_02106e70_Rec.
struct OpponentRecord {
    char name[12];  // EVIDENCE: the opponent's name (showOpponent's opponentName). Was unk_00.
    s32 racesWon;  // EVIDENCE: showOpponent's racesWonText (and the opponent's lost). Was unk_0C.
    s32 racesPlayed;  // EVIDENCE: racesPlayedText. Was unk_10.
    s32 racesLost;  // EVIDENCE: racesLostText (and the opponent's won). Was unk_14.
    s32 champsWon;  // EVIDENCE: champsWonText (and the opponent's lost). Was unk_18.
    s32 champsPlayed;  // EVIDENCE: champsPlayedText. Was unk_1C.
    s32 champsLost;  // EVIDENCE: champsLostText (and the opponent's won). Was unk_20.
};

// EVIDENCE: MultiplayerRecordsScreen: screen 0x4b: top "FE/Screen/ReputationRecordsTopBG", title
//   "ButtonMultiRecords", per opponent "Championship", races won/lost/played, "Versus"; "NoMPRec" when there are
//   none. Was Unk_ov003_02106e70.
struct MultiplayerRecordsScreen : FrontEndScreen {
    std::vector<OpponentRecord> opponents;  // EVIDENCE: the records showOpponent shows. Was unk_58.
    s32 shownOpponent;  // EVIDENCE: the one shown (showOpponent's i; the arrows step it). Was unk_64.
    s32 opponentCount;  // EVIDENCE: how many (the arrows wrap at it). Was unk_68.
    Unk_Ptr<TextNode> playerNameText;  // EVIDENCE: the player's name (the profile's name). Was unk_6C.
    Unk_Ptr<TextNode> opponentNameText;  // EVIDENCE: the opponent's (the record's name). Was unk_70.
    Unk_Ptr<TextNode> champsWonText;  // EVIDENCE: championships won by the player (champsWon). Was unk_74.
    Unk_Ptr<TextNode> champsLostText;  // EVIDENCE: lost by the player (champsLost). Was unk_78.
    Unk_Ptr<TextNode> oppChampsWonText;  // EVIDENCE: won by the opponent (champsLost). Was unk_7C.
    Unk_Ptr<TextNode> oppChampsLostText;  // EVIDENCE: lost by the opponent (champsWon). Was unk_80.
    Unk_Ptr<TextNode> racesWonText;  // EVIDENCE: races won by the player (racesWon). Was unk_84.
    Unk_Ptr<TextNode> racesLostText;  // EVIDENCE: lost by the player (racesLost). Was unk_88.
    Unk_Ptr<TextNode> oppRacesWonText;  // EVIDENCE: won by the opponent (racesLost). Was unk_8C.
    Unk_Ptr<TextNode> oppRacesLostText;  // EVIDENCE: lost by the opponent (racesWon). Was unk_90.
    Unk_Ptr<TextNode> racesPlayedText;  // EVIDENCE: races played. Was unk_94.
    Unk_Ptr<TextNode> champsPlayedText;  // EVIDENCE: championships played. Was unk_98.
    Unk_Ptr<MenuNode> leftArrow;  // EVIDENCE: the arrow of key 1008 (left, 0x20). Was unk_9C.
    Unk_Ptr<MenuNode> rightArrow;  // EVIDENCE: the arrow of key 1009 (right, 0x10). Was unk_A0.
    Unk_Ptr<TextNode> titlePlayerName;  // EVIDENCE: the player's name in the title menu. Was unk_A4.
    Unk_Ptr<TextNode> titleOpponentName;  // EVIDENCE: the opponent's in the title menu. Was unk_A8.
    Unk_Ptr<TextNode> unk_AC;  // REVISIT: not used here; its type is a guess

    MultiplayerRecordsScreen();
    // (no destructor declared: the implicit one puts its copies D1, D0 ahead of vf10's and vf11's, as in the ROM)
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    void showOpponent(s32 shownOpponent_);
    void func_push_standin(const OpponentRecord& record);
};

static inline SoundEffectNames* Unk_ov003_02105194_getInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// The player's name.
static inline char* Unk_ov003_02105194_name() {
    SaveTables* saveTables_ = saveTables;
    return ((ProfileView*)saveTables_->tables[saveTables_->profile * 3].table)->name;
}

MultiplayerRecordsScreen::MultiplayerRecordsScreen() : FrontEndScreen(0x4b), shownOpponent(-1), opponentCount(0) {}

void MultiplayerRecordsScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    UiFactory* factory = uiFactory;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "ButtonMultiRecords"));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    opponentCount = 0;
    shownOpponent = -1;
    if (opponentCount > 0) {
        if (opponentCount > 1) {
            leftArrow = makeButton(factory, 0x13, 1008, 0x20, Unk_Vec2(FX32_CONST(4), FX32_CONST(81)));
            leftArrow->unk_50 = 0;
            leftArrow->selectSound = factory->moveSound;
            leftArrow->visitMask = 0x10000000;
            leftArrow->moveDelay = 4;
            itemMenu_.ptr->addNode(leftArrow);
            rightArrow = makeButton(factory, 0x14, 1009, 0x10, Unk_Vec2(FX32_CONST(216), FX32_CONST(81)));
            rightArrow->unk_50 = 0;
            rightArrow->selectSound = factory->moveSound;
            rightArrow->visitMask = 0x20000000;
            rightArrow->moveDelay = 4;
            itemMenu_.ptr->addNode(rightArrow);
        }
        Unk_Ptr<TextNode> text =
            makeTextByName(factory, "Championship", FX32_CONST(128), FX32_CONST(34), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        text = makeTextByName(factory, "WonChampionships", FX32_CONST(4), FX32_CONST(49), 1, 0, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        text = makeTextByName(factory, "LostChampionships", FX32_CONST(4), FX32_CONST(64), 1, 0, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        text = makeTextByName(factory, "PlayedChamps", FX32_CONST(4), FX32_CONST(79), 1, 0, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        champsWonText = makeTextByName(factory, "", FX32_CONST(96), FX32_CONST(49), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(champsWonText.ptr));
        champsLostText = makeTextByName(factory, "", FX32_CONST(96), FX32_CONST(64), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(champsLostText.ptr));
        oppChampsWonText = makeTextByName(factory, "", FX32_CONST(200), FX32_CONST(49), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(oppChampsWonText.ptr));
        oppChampsLostText = makeTextByName(factory, "", FX32_CONST(200), FX32_CONST(64), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(oppChampsLostText.ptr));
        champsPlayedText = makeTextByName(factory, "", FX32_CONST(148), FX32_CONST(79), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(champsPlayedText.ptr));
        text = makeTextByName(factory, "Races", FX32_CONST(128), FX32_CONST(95), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        text = makeTextByName(factory, "WonRaces", FX32_CONST(4), FX32_CONST(114), 1, 0, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        text = makeTextByName(factory, "LostRaces", FX32_CONST(4), FX32_CONST(129), 1, 0, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        text = makeTextByName(factory, "PlayedRaces", FX32_CONST(4), FX32_CONST(144), 1, 0, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
        racesWonText = makeTextByName(factory, "", FX32_CONST(96), FX32_CONST(114), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(racesWonText.ptr));
        racesLostText = makeTextByName(factory, "", FX32_CONST(96), FX32_CONST(129), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(racesLostText.ptr));
        oppRacesWonText = makeTextByName(factory, "", FX32_CONST(200), FX32_CONST(114), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(oppRacesWonText.ptr));
        oppRacesLostText = makeTextByName(factory, "", FX32_CONST(200), FX32_CONST(129), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(oppRacesLostText.ptr));
        racesPlayedText = makeTextByName(factory, "", FX32_CONST(148), FX32_CONST(144), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(racesPlayedText.ptr));
        playerNameText = makeTextByName(factory, "", FX32_CONST(96), FX32_CONST(12), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(playerNameText.ptr));
        opponentNameText = makeTextByName(factory, "", FX32_CONST(186), FX32_CONST(21), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(opponentNameText.ptr));
        text = makeTextByName(factory, "Versus", FX32_CONST(128), FX32_CONST(108), 1, 1, 0, FX32_CONST(252));
        titleMenu_.ptr->addNode(toNodePtr(text.ptr));
        titlePlayerName = makeTextByName(factory, "", FX32_CONST(128), FX32_CONST(62), 1, 1, 0, FX32_CONST(252));
        titleMenu_.ptr->addNode(toNodePtr(titlePlayerName.ptr));
        titleOpponentName = makeTextByName(factory, "", FX32_CONST(128), FX32_CONST(156), 1, 1, 0, FX32_CONST(252));
        titleMenu_.ptr->addNode(toNodePtr(titleOpponentName.ptr));
        showOpponent(0);
    } else {
        // (direct-initialised: copy-initialised, its release reads the pointer again from the slot)
        Unk_Ptr<TextNode> text(
            makeTextByName(factory, "NoMPRec", FX32_CONST(128), FX32_CONST(72), 1, 1, 0, FX32_CONST(252)));
        itemMenu_.ptr->addNode(toNodePtr(text.ptr));
    }
}

void MultiplayerRecordsScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    switch (key) {
    case 1008:
        if (opponentCount > 1) {
            shownOpponent--;
            if (shownOpponent < 0) {
                shownOpponent = opponentCount - 1;
            }
            AudioManager* audioManager_ = audioManager;
            audioManager_->playSound(Unk_ov003_02105194_getInstance()->unk_20);
            showOpponent(shownOpponent);
        }
        break;
    case 1009:
        if (opponentCount > 1) {
            shownOpponent++;
            if (shownOpponent >= opponentCount) {
                shownOpponent = 0;
            }
            AudioManager* audioManager_ = audioManager;
            audioManager_->playSound(Unk_ov003_02105194_getInstance()->unk_20);
            showOpponent(shownOpponent);
        }
        break;
    case 1001:
        goTo(0x34, 0, 0, 0, 1);
        break;
    }
}

void MultiplayerRecordsScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    leftArrow = (MenuNode*)0;
    rightArrow = (MenuNode*)0;
    champsWonText = (TextNode*)0;
    champsLostText = (TextNode*)0;
    oppChampsWonText = (TextNode*)0;
    oppChampsLostText = (TextNode*)0;
    racesWonText = (TextNode*)0;
    racesLostText = (TextNode*)0;
    oppRacesWonText = (TextNode*)0;
    oppRacesLostText = (TextNode*)0;
    playerNameText = (TextNode*)0;
    opponentNameText = (TextNode*)0;
    titlePlayerName = (TextNode*)0;
    titleOpponentName = (TextNode*)0;
    racesPlayedText = (TextNode*)0;
    champsPlayedText = (TextNode*)0;
    opponents.clear();
    std::vector<OpponentRecord> none;
    none.swap(opponents);
}

// EVIDENCE: shows record shownOpponent_ of opponents: the counts against that opponent and the two names (the arrows step shownOpponent_). Was
//   func_0210597c.
void MultiplayerRecordsScreen::showOpponent(s32 shownOpponent_) {
    char* name = Unk_ov003_02105194_name();
    char buf[20];
    shownOpponent = shownOpponent_;
    s32 lost = opponents[shownOpponent].champsLost;
    s32 played = opponents[shownOpponent].champsPlayed;
    sprintf(buf, "%d", opponents[shownOpponent].champsWon);
    champsWonText->setText(buf);
    oppChampsLostText->setText(buf);
    sprintf(buf, "%d", lost);
    champsLostText->setText(buf);
    oppChampsWonText->setText(buf);
    sprintf(buf, "%d", played);
    champsPlayedText->setText(buf);
    lost = opponents[shownOpponent].racesLost;
    played = opponents[shownOpponent].racesPlayed;
    sprintf(buf, "%d", opponents[shownOpponent].racesWon);
    racesWonText->setText(buf);
    oppRacesLostText->setText(buf);
    sprintf(buf, "%d", lost);
    racesLostText->setText(buf);
    oppRacesWonText->setText(buf);
    sprintf(buf, "%d", played);
    racesPlayedText->setText(buf);
    playerNameText->setText(name);
    opponentNameText->setText(opponents[shownOpponent].name);
    titlePlayerName->setText(name);
    titleOpponentName->setText(opponents[shownOpponent].name);
}

// REVISIT: no such function is in the ROM (nothing refers to it, so the link drops it): opponents was filled somewhere,
// and the vector's growth code that needs ends the string pool with "vector length error", as in the ROM.
void MultiplayerRecordsScreen::func_push_standin(const OpponentRecord& record) {
    opponents.push_back(record);
}

#include <nitro/code32.h>

inline const char* MultiplayerRecordsScreen::bottomScreenBackground() {
    return "FE/Screen/GenericBottomBG";
}

inline const char* MultiplayerRecordsScreen::topScreenBackground() {
    return "FE/Screen/ReputationRecordsTopBG";
}
