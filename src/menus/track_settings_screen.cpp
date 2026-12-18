// 0x020c2230..0x020c4640 (.text), 0x020db5bc..0x020db5d8 (.rodata), 0x020e3c48..0x020e3e18 (.data): one translation
// unit, Thumb code with ARM copies of its inline functions.
//
// TrackSettingsScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x6d), derived from
// MenuScreen (src/unk_020bb914.h): the editor's track settings ("Editor/cell/EditorTop"). Its vf26 makes nine choice
// nodes (ChoiceNode): the challenge type ("RaceMode", "PlatformMode"), the difficulty, the number of laps (2..50)
// and two rows of three arrow nodes, one row for three times (minutes:seconds:hundredths) and one for three counts;
// vf4 moves the times by 0x19a (a tenth of a second) or the counts by one as the arrows are pressed, and vf5 writes
// them back to overlay 2's settings (raceTrack's trackInfo). The copies of its inline functions come first
// (D1, vf23, D0), then its functions in the reverse of their order here.
// The object's last function, after C1, is Unk_Ptr<ChoiceNode>'s destructor (0x020c45f8, ARM; overlay 3 uses it).
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "save_tables.h"
#include <cstdio>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct TrackPiece;
struct EditorGrid;
struct EditorUi;
struct UiSpriteTable;

struct RaceTrack {
    u8 unk_0000[4];
    TrackInfo trackInfo;  // See src/unk_ov002_021134b8.cpp. Was unk_0004.
    u8 unk_0058[0x24a9 - 0x58];
    bool multilap;  // See src/unk_ov002_021134b8.cpp. Was unk_24A9.
    u8 unk_24AA[2];
    u32 lapCount;  // See src/unk_ov002_021134b8.cpp. Was unk_24AC.
};

extern "C" {
extern RaceTrack* raceTrack;
extern EditorGrid* editorGrid;
extern EditorUi* editorUi;
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeEntryNode(UiFactory* self, u32 kind, const Unk_Vec2& pos);
Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(TextNode* text);

TrackPiece* editorGridFindStart(EditorGrid* p);
BOOL trackPieceIsMultilap(TrackPiece* elem);
void editorUiBlinkMeter(EditorUi* self, int frames);  // as src/unk_020c45f8.cpp calls it
}

// ---- the unit ----

// The rows' y positions.
// EVIDENCE: the y of TrackSettingsScreen's rows (vf26: type, difficulty, laps, then the gold/silver/bronze rows). Was
//   data_020db5bc.
static const fx32 trackSettingsRowY[7] = {0x12000, 0x2e000, 0x4b000, 0x6a000, 0x7d000, 0x90000, 0xa0000};

// EVIDENCE: the editor's track settings (state 0x6d, top cells "Editor/cell/EditorTop"):
//   choices "ChallengeType" ("RaceMode"/"PlatformMode"), "DifficultyType" ("DifficultyEasy".."DifficultyExtreme"),
//   "NumberOfLaps" and the medal times or counts, written back to raceTrack's TrackInfo (vf5). TrackEditor re-shows
//   editorUi when it returns. Was Unk_020c4580.
struct TrackSettingsScreen : MenuScreen {
    u8 confirmed;  // EVIDENCE: set by onConfirmNoItem (going back to the editor), cleared by onBack; leave writes the settings back to trackInfo only when set. Was unk_B4.

    Unk_Ptr<ChoiceNode> typeChoice;  // EVIDENCE: "ChallengeType" ("RaceMode"/"PlatformMode"; leave: isPlatform). Was unk_B8.
    Unk_Ptr<ChoiceNode> difficultyChoice;  // EVIDENCE: "DifficultyType" (Practice..Extreme; TrackInfo::difficulty). Was unk_BC.
    Unk_Ptr<ChoiceNode> lapsChoice;  // EVIDENCE: "NumberOfLaps" (2..12; leave: lapCount = choice + 2). Was unk_C0.
    Unk_Ptr<ChoiceNode> goldTimeArrows;  // EVIDENCE: the arrows (row 3, id 6) that move medalTimes[0] by 0x19a in update; shown for race (isPlatform 0). Was unk_C4.
    Unk_Ptr<ChoiceNode> silverTimeArrows;  // EVIDENCE: as goldTimeArrows for medalTimes[1] (row 4, id 7). Was unk_C8.
    Unk_Ptr<ChoiceNode> bronzeTimeArrows;  // EVIDENCE: as goldTimeArrows for medalTimes[2] (row 5, id 8). Was unk_CC.
    Unk_Ptr<ChoiceNode> goldRetriesArrows;  // EVIDENCE: the arrows (row 3, id 3) that move medalRetries[0] by 1; shown for platform (isPlatform 1). Was unk_D0.
    Unk_Ptr<ChoiceNode> silverRetriesArrows;  // EVIDENCE: as goldRetriesArrows for medalRetries[1] (row 4, id 4). Was unk_D4.
    Unk_Ptr<ChoiceNode> bronzeRetriesArrows;  // EVIDENCE: as goldRetriesArrows for medalRetries[2] (row 5, id 5). Was unk_D8.
    Unk_Ptr<MenuNode> goldIcon;  // EVIDENCE: sprite 0x87 (the gold icon) on row 3. Was unk_DC.
    Unk_Ptr<MenuNode> silverIcon;  // EVIDENCE: sprite 0x86 on row 4. Was unk_E0.
    Unk_Ptr<MenuNode> bronzeIcon;  // EVIDENCE: sprite 0x85 on row 5. Was unk_E4.
    Unk_Ptr<TextNode> goldText;  // EVIDENCE: updateMedalTexts writes medalTimes[0] or medalRetries[0] into it. Was unk_E8.
    Unk_Ptr<TextNode> silverText;  // EVIDENCE: as goldText for [1]. Was unk_EC.
    Unk_Ptr<TextNode> bronzeText;  // EVIDENCE: as goldText for [2]. Was unk_F0.
    s32 unk_F4;
    s32 isPlatform;  // EVIDENCE: the challenge type (TrackInfo::isPlatform): 0 times, 1 counts. Was unk_F8.
    fx32 medalTimes[3];  // EVIDENCE: the gold/silver/bronze times (TrackInfo::goldTime..bronzeTime). Was unk_FC.
    u8 medalRetries[3];  // EVIDENCE: the gold/silver/bronze retries (TrackInfo::goldRetries..). Was unk_108.
    u8 multilapStart;  // EVIDENCE: makeMenus: the grid's start piece is a multilap one (trackPieceIsMultilap); without it the laps choice is locked and lapCount is 1. Was unk_10B.

    TrackSettingsScreen();
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual BOOL onBack();
    virtual void onConfirmNoItem();
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);

    void updateMedalTexts();
    void showMedalRows();

    // NOTE: inline for the order of its copies (D1, vf23, D0 at the start of the object;
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions"); their bodies are read
    // at the end of the class, in ARM.
    virtual ~TrackSettingsScreen() {}
    virtual const char* topScreenCells() { return "Editor/cell/EditorTop"; }
#include <nitro/code32.h>
};
#include <nitro/codereset.h>

// REVISIT: the settings' mode and what follows from it, as vf5 and vf26 both write them.
static inline void Unk_020c4580_setMode(u8* p) {
    u8 laps = *p;
    RaceTrack* raceTrack_ = raceTrack;
    raceTrack_->lapCount = laps;
    raceTrack_->multilap = laps != 1;
}

// The three values' texts; both are inlined into updateMedalTexts. They are defined at the end of the file, the counts'
// last: the string pool has "--" and "%d" before "--:--:--", and it is filled in the order the functions are
// compiled, the file's last first.
static void Unk_020c4580_count(u8 count, char* buf);
static void Unk_020c4580_time(fx32 time, char* buf);

TrackSettingsScreen::TrackSettingsScreen() : MenuScreen(0x6d), confirmed(0) {}

void TrackSettingsScreen::leave(int nextState) {
    if (confirmed != 0) {
        TrackInfo* trackInfo = &raceTrack->trackInfo;
        trackInfo->difficulty = difficultyChoice->choice;
        trackInfo->isPlatform = typeChoice->choice;
        trackInfo->goldTime = medalTimes[0];
        trackInfo->silverTime = medalTimes[1];
        trackInfo->bronzeTime = medalTimes[2];
        trackInfo->goldRetries = medalRetries[0];
        trackInfo->silverRetries = medalRetries[1];
        trackInfo->bronzeRetries = medalRetries[2];
        if (multilapStart != 0) {
            u8 lapCount = lapsChoice->choice + 2;
            if (lapCount != trackInfo->lapCount) {
                trackInfo->setAuthorRetries(0xff);
                trackInfo->setAuthorTime(0);
                trackInfo->lapCount = lapCount;
            }
        } else {
            trackInfo->lapCount = 1;
        }
        Unk_020c4580_setMode(&trackInfo->lapCount);
    }
    MenuScreen::leave(nextState);
}

void TrackSettingsScreen::onConfirmNoItem() {
    confirmed = 1;
    goTo(0x56, 2, 0, 0, 1);
}

BOOL TrackSettingsScreen::onBack() {
    confirmed = 0;
    return 1;
}

void TrackSettingsScreen::update(int frames) {
    editorUiBlinkMeter(editorUi, frames);
    MenuScreen::update(frames);
    s32 id;
    // The selected node's id. The node is released right after its pointer was read: the ROM decrements through a
    // second read of the pointer and tests the count through the first (Unk_020ba574_Ptr, src/unk_0208a960.h).
    {
        Unk_Ptr<Menu> menu = getItemMenu();
        Unk_020ba574_Ptr<MenuNode> n = menu.ptr->getSelectedNode();
        id = n.ptr != 0 ? n->id : -1;
    }
    TrackInfo* info = &raceTrack->trackInfo;
    if (id == 0 && isPlatform != typeChoice->choice) {
        showMedalRows();
        updateMedalTexts();
    }
    if (isPlatform == 0 && info->authorTime != 0) {
        s32 min = info->authorTime;
        u32 cC4 = goldTimeArrows->choice;
        if (cC4 > 1) {
            if (medalTimes[0] + 0x19a <= medalTimes[1] - 0x19a) {
                medalTimes[0] += 0x19a;
            } else {
                medalTimes[0] = medalTimes[1] - 0x19a;
            }
            updateMedalTexts();
        } else if (cC4 < 1) {
            if (medalTimes[0] - 0x19a >= min) {
                medalTimes[0] -= 0x19a;
            } else {
                medalTimes[0] = min;
            }
            updateMedalTexts();
        }
        u32 cC8 = silverTimeArrows->choice;
        if (cC8 > 1) {
            if (medalTimes[1] + 0x19a <= medalTimes[2] - 0x19a) {
                medalTimes[1] += 0x19a;
            } else {
                medalTimes[1] = medalTimes[2] - 0x19a;
            }
            updateMedalTexts();
        } else if (cC8 < 1) {
            if (medalTimes[1] - 0x19a >= medalTimes[0] + 0x19a) {
                medalTimes[1] -= 0x19a;
            } else {
                medalTimes[1] = medalTimes[0] + 0x19a;
            }
            updateMedalTexts();
        }
        u32 cCC = bronzeTimeArrows->choice;
        if (cCC > 1) {
            medalTimes[2] += 0x19a;
            updateMedalTexts();
        } else if (cCC < 1) {
            if (medalTimes[2] - 0x19a >= medalTimes[1] + 0x19a) {
                medalTimes[2] -= 0x19a;
            } else {
                medalTimes[2] = medalTimes[1] + 0x19a;
            }
            updateMedalTexts();
        }
    } else if (isPlatform == 1 && info->authorRetries != 0xff) {
        u32 min = info->authorRetries;
        u32 cD0 = goldRetriesArrows->choice;
        if (cD0 > 1) {
            if (medalRetries[0] + 1 <= medalRetries[1]) {
                medalRetries[0] = medalRetries[0] + 1;
            }
            updateMedalTexts();
        } else if (cD0 < 1) {
            if (medalRetries[0] - 1 >= (s32)min) {
                medalRetries[0] = medalRetries[0] - 1;
            }
            updateMedalTexts();
        }
        u32 cD4 = silverRetriesArrows->choice;
        if (cD4 > 1) {
            if (medalRetries[1] + 1 <= medalRetries[2]) {
                medalRetries[1] = medalRetries[1] + 1;
            }
            updateMedalTexts();
        } else if (cD4 < 1) {
            if (medalRetries[1] - 1 >= medalRetries[0]) {
                medalRetries[1] = medalRetries[1] - 1;
            }
            updateMedalTexts();
        }
        u32 cD8 = bronzeRetriesArrows->choice;
        if (cD8 > 1) {
            if (medalRetries[2] + 1 <= 0xfe) {
                medalRetries[2] = medalRetries[2] + 1;
            }
            updateMedalTexts();
        } else if (cD8 < 1) {
            if (medalRetries[2] - 1 >= medalRetries[1]) {
                medalRetries[2] = medalRetries[2] - 1;
            }
            updateMedalTexts();
        }
    }
}

void TrackSettingsScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    layout_->backScreen = 0x56;
    layout_->backFade = 2;
}

// REVISIT: the counted pointer to the node from a choice node's (ARM, as 0x020b06d8 in src/unk_020b00e8.cpp); its
// real form is not known (see toNodePtr).
#include <nitro/code32.h>
// EVIDENCE: Unk_Ptr<MenuNode>(choice) for a ChoiceNode, as toNodePtr; the setup screens add their choices with it.
//   Was func_020c4198.
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice) { return Unk_Ptr<MenuNode>(choice); }
#include <nitro/codereset.h>

void TrackSettingsScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    TrackInfo* info = &raceTrack->trackInfo;
    TrackPiece* start = editorGridFindStart(editorGrid);
    multilapStart = (start != 0 && trackPieceIsMultilap(start)) ? 1 : 0;
    if (multilapStart == 0) {
        info->lapCount = 1;
        Unk_020c4580_setMode(&info->lapCount);
    }
    unk_F4 = 0;
    medalTimes[0] = info->goldTime;
    medalTimes[1] = info->silverTime;
    medalTimes[2] = info->bronzeTime;
    medalRetries[0] = info->goldRetries;
    medalRetries[1] = info->silverRetries;
    medalRetries[2] = info->bronzeRetries;
    isPlatform = info->isPlatform;

    typeChoice = new ChoiceNode(0x80000, trackSettingsRowY[0], 0xd2000, 0, 3, 0, 0x80000);
    typeChoice->setLabelByName("ChallengeType");
    typeChoice->addChoiceByName("RaceMode");
    typeChoice->addChoiceByName("PlatformMode");
    typeChoice->setChoice(isPlatform);
    typeChoice->wraps = 0;
    itemMenu_.ptr->addNode(choiceNodePtr(typeChoice.ptr));

    difficultyChoice = new ChoiceNode(0x80000, trackSettingsRowY[1], 0xd2000, 1, 5, 0, 0x80000);
    difficultyChoice->setLabelByName("DifficultyType");
    difficultyChoice->addChoiceByName("DifficultyPractice");
    difficultyChoice->addChoiceByName("DifficultyEasy");
    difficultyChoice->addChoiceByName("DifficultyMedium");
    difficultyChoice->addChoiceByName("DifficultyHard");
    difficultyChoice->addChoiceByName("DifficultyExtreme");
    difficultyChoice->wraps = 0;
    difficultyChoice->setChoice(info->difficulty);
    itemMenu_.ptr->addNode(choiceNodePtr(difficultyChoice.ptr));

    u32 laps;
    if (info->lapCount < 2) {
        laps = 0;
    } else {
        laps = info->lapCount - 2;
    }
    lapsChoice = new ChoiceNode(0x80000, trackSettingsRowY[2], 0xd2000, 2, 99, 0, 0x80000);
    lapsChoice->setLabelByName("NumberOfLaps");
    lapsChoice->addChoice("2");
    lapsChoice->addChoice("3");
    lapsChoice->addChoice("4");
    lapsChoice->addChoice("5");
    lapsChoice->addChoice("6");
    lapsChoice->addChoice("7");
    lapsChoice->addChoice("8");
    lapsChoice->addChoice("9");
    lapsChoice->addChoice("10");
    lapsChoice->addChoice("11");
    lapsChoice->addChoice("12");
    lapsChoice->addChoice("13");
    lapsChoice->addChoice("14");
    lapsChoice->addChoice("15");
    lapsChoice->addChoice("16");
    lapsChoice->addChoice("17");
    lapsChoice->addChoice("18");
    lapsChoice->addChoice("19");
    lapsChoice->addChoice("20");
    lapsChoice->addChoice("21");
    lapsChoice->addChoice("22");
    lapsChoice->addChoice("23");
    lapsChoice->addChoice("24");
    lapsChoice->addChoice("25");
    lapsChoice->addChoice("26");
    lapsChoice->addChoice("27");
    lapsChoice->addChoice("28");
    lapsChoice->addChoice("29");
    lapsChoice->addChoice("30");
    lapsChoice->addChoice("31");
    lapsChoice->addChoice("32");
    lapsChoice->addChoice("33");
    lapsChoice->addChoice("34");
    lapsChoice->addChoice("35");
    lapsChoice->addChoice("36");
    lapsChoice->addChoice("37");
    lapsChoice->addChoice("38");
    lapsChoice->addChoice("39");
    lapsChoice->addChoice("40");
    lapsChoice->addChoice("41");
    lapsChoice->addChoice("42");
    lapsChoice->addChoice("43");
    lapsChoice->addChoice("44");
    lapsChoice->addChoice("45");
    lapsChoice->addChoice("46");
    lapsChoice->addChoice("47");
    lapsChoice->addChoice("48");
    lapsChoice->addChoice("49");
    lapsChoice->addChoice("50");
    lapsChoice->setChoice(laps);
    lapsChoice->wraps = 1;
    bool locked = multilapStart == 0;
    lapsChoice->setDisabled(locked, locked);
    itemMenu_.ptr->addNode(choiceNodePtr(lapsChoice.ptr));

    goldRetriesArrows = new ChoiceNode(0x80000, trackSettingsRowY[3], 0xd2000, 3, 20, 1, 0x80000);
    goldRetriesArrows->wraps = 1;
    goldRetriesArrows->setDisabled(0, 0);
    goldRetriesArrows->setVisible(isPlatform == 1);
    goldRetriesArrows->addChoice("");
    goldRetriesArrows->addChoice("");
    goldRetriesArrows->addChoice("");
    goldRetriesArrows->setChoice(1);
    itemMenu_.ptr->addNode(choiceNodePtr(goldRetriesArrows.ptr));

    silverRetriesArrows = new ChoiceNode(0x80000, trackSettingsRowY[4], 0xd2000, 4, 20, 1, 0x80000);
    silverRetriesArrows->wraps = 1;
    silverRetriesArrows->setDisabled(0, 0);
    silverRetriesArrows->setVisible(isPlatform == 1);
    silverRetriesArrows->addChoice("");
    silverRetriesArrows->addChoice("");
    silverRetriesArrows->addChoice("");
    silverRetriesArrows->setChoice(1);
    itemMenu_.ptr->addNode(choiceNodePtr(silverRetriesArrows.ptr));

    bronzeRetriesArrows = new ChoiceNode(0x80000, trackSettingsRowY[5], 0xd2000, 5, 20, 1, 0x80000);
    bronzeRetriesArrows->wraps = 1;
    bronzeRetriesArrows->setDisabled(0, 0);
    bronzeRetriesArrows->setVisible(isPlatform == 1);
    bronzeRetriesArrows->addChoice("");
    bronzeRetriesArrows->addChoice("");
    bronzeRetriesArrows->addChoice("");
    bronzeRetriesArrows->setChoice(1);
    itemMenu_.ptr->addNode(choiceNodePtr(bronzeRetriesArrows.ptr));

    goldTimeArrows = new ChoiceNode(0x80000, trackSettingsRowY[3], 0xd2000, 6, 1, 1, 0x80000);
    goldTimeArrows->wraps = 1;
    goldTimeArrows->setDisabled(0, 0);
    goldTimeArrows->setVisible(isPlatform == 0);
    goldTimeArrows->addChoice("");
    goldTimeArrows->addChoice("");
    goldTimeArrows->addChoice("");
    goldTimeArrows->setChoice(1);
    itemMenu_.ptr->addNode(choiceNodePtr(goldTimeArrows.ptr));

    silverTimeArrows = new ChoiceNode(0x80000, trackSettingsRowY[4], 0xd2000, 7, 1, 1, 0x80000);
    silverTimeArrows->wraps = 1;
    silverTimeArrows->setDisabled(0, 0);
    silverTimeArrows->setVisible(isPlatform == 0);
    silverTimeArrows->addChoice("");
    silverTimeArrows->addChoice("");
    silverTimeArrows->addChoice("");
    silverTimeArrows->setChoice(1);
    itemMenu_.ptr->addNode(choiceNodePtr(silverTimeArrows.ptr));

    bronzeTimeArrows = new ChoiceNode(0x80000, trackSettingsRowY[5], 0xd2000, 8, 1, 1, 0x80000);
    bronzeTimeArrows->wraps = 1;
    bronzeTimeArrows->setDisabled(0, 0);
    bronzeTimeArrows->setVisible(isPlatform == 0);
    bronzeTimeArrows->addChoice("");
    bronzeTimeArrows->addChoice("");
    bronzeTimeArrows->addChoice("");
    bronzeTimeArrows->setChoice(1);
    itemMenu_.ptr->addNode(choiceNodePtr(bronzeTimeArrows.ptr));

    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 25));

    UiFactory* factory = uiFactory;
    goldIcon = makeEntryNode(factory, 0x87, Unk_Vec2(0x55000, trackSettingsRowY[3] + 0x11000));
    silverIcon = makeEntryNode(factory, 0x86, Unk_Vec2(0x55000, trackSettingsRowY[4] + 0x11000));
    bronzeIcon = makeEntryNode(factory, 0x85, Unk_Vec2(0x55000, trackSettingsRowY[5] + 0x11000));
    itemMenu_.ptr->addNode(goldIcon);
    itemMenu_.ptr->addNode(silverIcon);
    itemMenu_.ptr->addNode(bronzeIcon);

    Unk_Ptr<Font> font = getFont(factory, 0);
    fx32 lineHeight = font->lineHeight;
    goldText = makeText(factory, "", 0x80000, trackSettingsRowY[3] + lineHeight, 0, 1, 0, 0xfc000);
    silverText = makeText(factory, "", 0x80000, trackSettingsRowY[4] + lineHeight, 0, 1, 0, 0xfc000);
    bronzeText = makeText(factory, "", 0x80000, trackSettingsRowY[5] + lineHeight, 0, 1, 0, 0xfc000);
    itemMenu_.ptr->addNode(toNodePtr(goldText.ptr));
    itemMenu_.ptr->addNode(toNodePtr(silverText.ptr));
    itemMenu_.ptr->addNode(toNodePtr(bronzeText.ptr));
    updateMedalTexts();
    showMedalRows();
}

void TrackSettingsScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    typeChoice = 0;
    difficultyChoice = 0;
    lapsChoice = 0;
    goldRetriesArrows = 0;
    silverRetriesArrows = 0;
    bronzeRetriesArrows = 0;
    goldTimeArrows = 0;
    silverTimeArrows = 0;
    bronzeTimeArrows = 0;
    goldIcon = 0;
    silverIcon = 0;
    bronzeIcon = 0;
    goldText = 0;
    silverText = 0;
    bronzeText = 0;
}

// EVIDENCE: for the challenge type chosen (typeChoice: "RaceMode" 0, "PlatformMode" 1) shows the row of arrows of the
//   three medal times (0) or of the three counts (1) and hides the other; update calls it when the type changes. Was
//   func_020c2b8c.
void TrackSettingsScreen::showMedalRows() {
    isPlatform = typeChoice->choice;
    switch (isPlatform) {
    case 0:
        goldRetriesArrows->setVisible(0);
        goldRetriesArrows->setDisabled(1, 0);
        silverRetriesArrows->setVisible(0);
        silverRetriesArrows->setDisabled(1, 0);
        bronzeRetriesArrows->setVisible(0);
        bronzeRetriesArrows->setDisabled(1, 0);
        goldTimeArrows->setVisible(1);
        goldTimeArrows->hideArrows(0);
        goldTimeArrows->setDisabled(0, 0);
        silverTimeArrows->setVisible(1);
        silverTimeArrows->setDisabled(0, 0);
        silverTimeArrows->hideArrows(0);
        bronzeTimeArrows->setVisible(1);
        bronzeTimeArrows->setDisabled(0, 0);
        bronzeTimeArrows->hideArrows(0);
        break;
    case 1:
        goldRetriesArrows->setVisible(1);
        goldRetriesArrows->setDisabled(0, 0);
        goldRetriesArrows->hideArrows(0);
        silverRetriesArrows->setVisible(1);
        silverRetriesArrows->setDisabled(0, 0);
        silverRetriesArrows->hideArrows(0);
        bronzeRetriesArrows->setVisible(1);
        bronzeRetriesArrows->setDisabled(0, 0);
        bronzeRetriesArrows->hideArrows(0);
        goldTimeArrows->setVisible(0);
        goldTimeArrows->setDisabled(1, 0);
        silverTimeArrows->setVisible(0);
        silverTimeArrows->setDisabled(1, 0);
        bronzeTimeArrows->setVisible(0);
        bronzeTimeArrows->setDisabled(1, 0);
        break;
    }
}

// EVIDENCE: writes the three medal values' texts (gold/silver/bronze times "%.2d:%.2d:%.2d", or the counts) after
//   each arrow press; leave stores the times as the track's goldTime/silverTime/bronzeTime. Was func_020c291c.
void TrackSettingsScreen::updateMedalTexts() {
    char buf[12];
    switch (isPlatform) {
    case 0:
        Unk_020c4580_time(medalTimes[0], buf);
        goldText->setText(buf);
        Unk_020c4580_time(medalTimes[1], buf);
        silverText->setText(buf);
        Unk_020c4580_time(medalTimes[2], buf);
        bronzeText->setText(buf);
        goldTimeArrows->setChoice(1);
        silverTimeArrows->setChoice(1);
        bronzeTimeArrows->setChoice(1);
        break;
    case 1:
        Unk_020c4580_count(medalRetries[0], buf);
        goldText->setText(buf);
        Unk_020c4580_count(medalRetries[1], buf);
        silverText->setText(buf);
        Unk_020c4580_count(medalRetries[2], buf);
        bronzeText->setText(buf);
        goldRetriesArrows->setChoice(1);
        silverRetriesArrows->setChoice(1);
        bronzeRetriesArrows->setChoice(1);
        break;
    }
}

// minutes:seconds:hundredths, as 0x020c4fac (src/unk_020c4f64.cpp) without the sign.
static void Unk_020c4580_time(fx32 time, char* buf) {
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    if (time == 0) {
        snprintf(buf, 10, "--:--:--");
    } else {
        s32 seconds = time >> FX32_SHIFT;
        fx32 frac = time - (seconds << FX32_SHIFT);
        s32 minutes = seconds / 60;
        seconds -= minutes * 60;
        snprintf(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, FX_MulInline(frac, FX32_CONST(100)) >> FX32_SHIFT);
    }
}

static void Unk_020c4580_count(u8 count, char* buf) {
    if (count == 0xff) {
        snprintf(buf, 4, "--");
    } else {
        snprintf(buf, 4, "%d", count);
    }
}

