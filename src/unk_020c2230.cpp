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

#include "unk_020bb914.h"
#include "unk_02042600.h"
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

MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
Unk_Ptr<Font> getFont(UiFactory* m, int i);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeBButton(UiSpriteTable* p, int i);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<MenuNode> toNodePtr(TextNode* p);

TrackPiece* editorGridFindStart(EditorGrid* p);
BOOL trackPieceIsMultilap(TrackPiece* elem);
void editorUiBlinkMeter(EditorUi* p, int arg);  // as src/unk_020c45f8.cpp calls it
}

// ---- the unit ----

// The rows' y positions.
static const fx32 data_020db5bc[7] = {0x12000, 0x2e000, 0x4b000, 0x6a000, 0x7d000, 0x90000, 0xa0000};

// EVIDENCE: the editor's track settings (state 0x6d, top cells "Editor/cell/EditorTop"):
//   choices "ChallengeType" ("RaceMode"/"PlatformMode"), "DifficultyType" ("DifficultyEasy".."DifficultyExtreme"),
//   "NumberOfLaps" and the medal times or counts, written back to raceTrack's TrackInfo (vf5). TrackEditor re-shows
//   editorUi when it returns. Was Unk_020c4580.
struct TrackSettingsScreen : MenuScreen {
    u8 unk_B4;
    Unk_Ptr<ChoiceNode> typeChoice;  // EVIDENCE: "ChallengeType" ("RaceMode"/"PlatformMode"; leave: isPlatform). Was unk_B8.
    Unk_Ptr<ChoiceNode> difficultyChoice;  // EVIDENCE: "DifficultyType" (Practice..Extreme; TrackInfo::difficulty). Was unk_BC.
    Unk_Ptr<ChoiceNode> lapsChoice;  // EVIDENCE: "NumberOfLaps" (2..12; leave: lapCount = choice + 2). Was unk_C0.
    Unk_Ptr<ChoiceNode> unk_C4;  // the arrows of the three times
    Unk_Ptr<ChoiceNode> unk_C8;
    Unk_Ptr<ChoiceNode> unk_CC;
    Unk_Ptr<ChoiceNode> unk_D0;  // the arrows of the three counts
    Unk_Ptr<ChoiceNode> unk_D4;
    Unk_Ptr<ChoiceNode> unk_D8;
    Unk_Ptr<MenuNode> unk_DC;
    Unk_Ptr<MenuNode> unk_E0;
    Unk_Ptr<MenuNode> unk_E4;
    Unk_Ptr<TextNode> unk_E8;  // the three values' texts
    Unk_Ptr<TextNode> unk_EC;
    Unk_Ptr<TextNode> unk_F0;
    s32 unk_F4;
    s32 isPlatform;  // EVIDENCE: the challenge type (TrackInfo::isPlatform): 0 times, 1 counts. Was unk_F8.
    fx32 medalTimes[3];  // EVIDENCE: the gold/silver/bronze times (TrackInfo::goldTime..bronzeTime). Was unk_FC.
    u8 medalRetries[3];  // EVIDENCE: the gold/silver/bronze retries (TrackInfo::goldRetries..). Was unk_108.
    u8 unk_10B;

    TrackSettingsScreen();
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual BOOL onBack();
    virtual void onConfirmNoItem();
    virtual void makeItems(MenuItems* items, MenuItemLayout* p);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);

    void updateMedalTexts();
    void showMedalRows();

    // REVISIT: inline for the order of its copies (D1, vf23, D0 at the start of the object); their bodies are read
    // at the end of the class, in ARM.
    virtual ~TrackSettingsScreen() {}
    virtual const char* topScreenCells() { return "Editor/cell/EditorTop"; }
#include <nitro/code32.h>
};
#include <nitro/codereset.h>

// REVISIT: the settings' mode and what follows from it, as vf5 and vf26 both write them.
static inline void Unk_020c4580_setMode(u8* p) {
    u8 b = *p;
    RaceTrack* g = raceTrack;
    g->lapCount = b;
    g->multilap = b != 1;
}

// The three values' texts; both are inlined into updateMedalTexts. They are defined at the end of the file, the counts'
// last: the string pool has "--" and "%d" before "--:--:--", and it is filled in the order the functions are
// compiled, the file's last first.
static void Unk_020c4580_count(u8 n, char* buf);
static void Unk_020c4580_time(fx32 time, char* buf);

TrackSettingsScreen::TrackSettingsScreen() : MenuScreen(0x6d), unk_B4(0) {}

void TrackSettingsScreen::leave(int arg) {
    if (unk_B4 != 0) {
        TrackInfo* s = &raceTrack->trackInfo;
        s->difficulty = difficultyChoice->choice;
        s->isPlatform = typeChoice->choice;
        s->goldTime = medalTimes[0];
        s->silverTime = medalTimes[1];
        s->bronzeTime = medalTimes[2];
        s->goldRetries = medalRetries[0];
        s->silverRetries = medalRetries[1];
        s->bronzeRetries = medalRetries[2];
        if (unk_10B != 0) {
            u8 v = lapsChoice->choice + 2;
            if (v != s->lapCount) {
                s->setAuthorRetries(0xff);
                s->setAuthorTime(0);
                s->lapCount = v;
            }
        } else {
            s->lapCount = 1;
        }
        Unk_020c4580_setMode(&s->lapCount);
    }
    MenuScreen::leave(arg);
}

void TrackSettingsScreen::onConfirmNoItem() {
    unk_B4 = 1;
    goTo(0x56, 2, 0, 0, 1);
}

BOOL TrackSettingsScreen::onBack() {
    unk_B4 = 0;
    return 1;
}

void TrackSettingsScreen::update(int arg) {
    editorUiBlinkMeter(editorUi, arg);
    MenuScreen::update(arg);
    s32 id;
    // The selected node's id. The node is released right after its pointer was read: the ROM decrements through a
    // second read of the pointer and tests the count through the first (Unk_020ba574_Ptr, src/unk_0208a960.h).
    {
        Unk_Ptr<Menu> t = getItemMenu();
        Unk_020ba574_Ptr<MenuNode> n = t.ptr->getSelectedNode();
        id = n.ptr != 0 ? n->id : -1;
    }
    TrackInfo* g = &raceTrack->trackInfo;
    if (id == 0 && isPlatform != typeChoice->choice) {
        showMedalRows();
        updateMedalTexts();
    }
    if (isPlatform == 0 && g->authorTime != 0) {
        s32 min = g->authorTime;
        u32 cC4 = unk_C4->choice;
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
        u32 cC8 = unk_C8->choice;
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
        u32 cCC = unk_CC->choice;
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
    } else if (isPlatform == 1 && g->authorRetries != 0xff) {
        u32 min = g->authorRetries;
        u32 cD0 = unk_D0->choice;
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
        u32 cD4 = unk_D4->choice;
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
        u32 cD8 = unk_D8->choice;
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

void TrackSettingsScreen::makeItems(MenuItems* items, MenuItemLayout* p) {
    p->backScreen = 0x56;
    p->backFade = 2;
}

// REVISIT: the counted pointer to the node from a choice node's (ARM, as 0x020b06d8 in src/unk_020b00e8.cpp); its
// real form is not known (see toNodePtr).
#include <nitro/code32.h>
// EVIDENCE: Unk_Ptr<MenuNode>(p) for a ChoiceNode, as toNodePtr; the setup screens add their choices with it.
//   Was func_020c4198.
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* p) { return Unk_Ptr<MenuNode>(p); }
#include <nitro/codereset.h>

void TrackSettingsScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    MenuScreen::makeMenus(a, b);
    TrackInfo* g = &raceTrack->trackInfo;
    TrackPiece* e = editorGridFindStart(editorGrid);
    unk_10B = (e != 0 && trackPieceIsMultilap(e)) ? 1 : 0;
    if (unk_10B == 0) {
        g->lapCount = 1;
        Unk_020c4580_setMode(&g->lapCount);
    }
    unk_F4 = 0;
    medalTimes[0] = g->goldTime;
    medalTimes[1] = g->silverTime;
    medalTimes[2] = g->bronzeTime;
    medalRetries[0] = g->goldRetries;
    medalRetries[1] = g->silverRetries;
    medalRetries[2] = g->bronzeRetries;
    isPlatform = g->isPlatform;

    typeChoice = new ChoiceNode(0x80000, data_020db5bc[0], 0xd2000, 0, 3, 0, 0x80000);
    typeChoice->setLabelByName("ChallengeType");
    typeChoice->addChoiceByName("RaceMode");
    typeChoice->addChoiceByName("PlatformMode");
    typeChoice->setChoice(isPlatform);
    typeChoice->wraps = 0;
    b.ptr->addNode(choiceNodePtr(typeChoice.ptr));

    difficultyChoice = new ChoiceNode(0x80000, data_020db5bc[1], 0xd2000, 1, 5, 0, 0x80000);
    difficultyChoice->setLabelByName("DifficultyType");
    difficultyChoice->addChoiceByName("DifficultyPractice");
    difficultyChoice->addChoiceByName("DifficultyEasy");
    difficultyChoice->addChoiceByName("DifficultyMedium");
    difficultyChoice->addChoiceByName("DifficultyHard");
    difficultyChoice->addChoiceByName("DifficultyExtreme");
    difficultyChoice->wraps = 0;
    difficultyChoice->setChoice(g->difficulty);
    b.ptr->addNode(choiceNodePtr(difficultyChoice.ptr));

    u32 laps;
    if (g->lapCount < 2) {
        laps = 0;
    } else {
        laps = g->lapCount - 2;
    }
    lapsChoice = new ChoiceNode(0x80000, data_020db5bc[2], 0xd2000, 2, 99, 0, 0x80000);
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
    bool locked = unk_10B == 0;
    lapsChoice->func_0208e9fc(locked, locked);
    b.ptr->addNode(choiceNodePtr(lapsChoice.ptr));

    unk_D0 = new ChoiceNode(0x80000, data_020db5bc[3], 0xd2000, 3, 20, 1, 0x80000);
    unk_D0->wraps = 1;
    unk_D0->func_0208e9fc(0, 0);
    unk_D0->setVisible(isPlatform == 1);
    unk_D0->addChoice("");
    unk_D0->addChoice("");
    unk_D0->addChoice("");
    unk_D0->setChoice(1);
    b.ptr->addNode(choiceNodePtr(unk_D0.ptr));

    unk_D4 = new ChoiceNode(0x80000, data_020db5bc[4], 0xd2000, 4, 20, 1, 0x80000);
    unk_D4->wraps = 1;
    unk_D4->func_0208e9fc(0, 0);
    unk_D4->setVisible(isPlatform == 1);
    unk_D4->addChoice("");
    unk_D4->addChoice("");
    unk_D4->addChoice("");
    unk_D4->setChoice(1);
    b.ptr->addNode(choiceNodePtr(unk_D4.ptr));

    unk_D8 = new ChoiceNode(0x80000, data_020db5bc[5], 0xd2000, 5, 20, 1, 0x80000);
    unk_D8->wraps = 1;
    unk_D8->func_0208e9fc(0, 0);
    unk_D8->setVisible(isPlatform == 1);
    unk_D8->addChoice("");
    unk_D8->addChoice("");
    unk_D8->addChoice("");
    unk_D8->setChoice(1);
    b.ptr->addNode(choiceNodePtr(unk_D8.ptr));

    unk_C4 = new ChoiceNode(0x80000, data_020db5bc[3], 0xd2000, 6, 1, 1, 0x80000);
    unk_C4->wraps = 1;
    unk_C4->func_0208e9fc(0, 0);
    unk_C4->setVisible(isPlatform == 0);
    unk_C4->addChoice("");
    unk_C4->addChoice("");
    unk_C4->addChoice("");
    unk_C4->setChoice(1);
    b.ptr->addNode(choiceNodePtr(unk_C4.ptr));

    unk_C8 = new ChoiceNode(0x80000, data_020db5bc[4], 0xd2000, 7, 1, 1, 0x80000);
    unk_C8->wraps = 1;
    unk_C8->func_0208e9fc(0, 0);
    unk_C8->setVisible(isPlatform == 0);
    unk_C8->addChoice("");
    unk_C8->addChoice("");
    unk_C8->addChoice("");
    unk_C8->setChoice(1);
    b.ptr->addNode(choiceNodePtr(unk_C8.ptr));

    unk_CC = new ChoiceNode(0x80000, data_020db5bc[5], 0xd2000, 8, 1, 1, 0x80000);
    unk_CC->wraps = 1;
    unk_CC->func_0208e9fc(0, 0);
    unk_CC->setVisible(isPlatform == 0);
    unk_CC->addChoice("");
    unk_CC->addChoice("");
    unk_CC->addChoice("");
    unk_CC->setChoice(1);
    b.ptr->addNode(choiceNodePtr(unk_CC.ptr));

    b.ptr->addNode(makeBButton(uiSpriteTable, 25));

    UiFactory* m = uiFactory;
    unk_DC = makeEntryNode(m, 0x87, Unk_Vec2(0x55000, data_020db5bc[3] + 0x11000));
    unk_E0 = makeEntryNode(m, 0x86, Unk_Vec2(0x55000, data_020db5bc[4] + 0x11000));
    unk_E4 = makeEntryNode(m, 0x85, Unk_Vec2(0x55000, data_020db5bc[5] + 0x11000));
    b.ptr->addNode(unk_DC);
    b.ptr->addNode(unk_E0);
    b.ptr->addNode(unk_E4);

    Unk_Ptr<Font> font = getFont(m, 0);
    fx32 h = font->lineHeight;
    unk_E8 = makeText(m, "", 0x80000, data_020db5bc[3] + h, 0, 1, 0, 0xfc000);
    unk_EC = makeText(m, "", 0x80000, data_020db5bc[4] + h, 0, 1, 0, 0xfc000);
    unk_F0 = makeText(m, "", 0x80000, data_020db5bc[5] + h, 0, 1, 0, 0xfc000);
    b.ptr->addNode(toNodePtr(unk_E8.ptr));
    b.ptr->addNode(toNodePtr(unk_EC.ptr));
    b.ptr->addNode(toNodePtr(unk_F0.ptr));
    updateMedalTexts();
    showMedalRows();
}

void TrackSettingsScreen::freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    typeChoice = 0;
    difficultyChoice = 0;
    lapsChoice = 0;
    unk_D0 = 0;
    unk_D4 = 0;
    unk_D8 = 0;
    unk_C4 = 0;
    unk_C8 = 0;
    unk_CC = 0;
    unk_DC = 0;
    unk_E0 = 0;
    unk_E4 = 0;
    unk_E8 = 0;
    unk_EC = 0;
    unk_F0 = 0;
}

// EVIDENCE: for the challenge type chosen (unk_B8: "RaceMode" 0, "PlatformMode" 1) shows the row of arrows of the
//   three medal times (0) or of the three counts (1) and hides the other; vf4 calls it when the type changes. Was
//   func_020c2b8c.
void TrackSettingsScreen::showMedalRows() {
    isPlatform = typeChoice->choice;
    switch (isPlatform) {
    case 0:
        unk_D0->setVisible(0);
        unk_D0->func_0208e9fc(1, 0);
        unk_D4->setVisible(0);
        unk_D4->func_0208e9fc(1, 0);
        unk_D8->setVisible(0);
        unk_D8->func_0208e9fc(1, 0);
        unk_C4->setVisible(1);
        unk_C4->hideArrows(0);
        unk_C4->func_0208e9fc(0, 0);
        unk_C8->setVisible(1);
        unk_C8->func_0208e9fc(0, 0);
        unk_C8->hideArrows(0);
        unk_CC->setVisible(1);
        unk_CC->func_0208e9fc(0, 0);
        unk_CC->hideArrows(0);
        break;
    case 1:
        unk_D0->setVisible(1);
        unk_D0->func_0208e9fc(0, 0);
        unk_D0->hideArrows(0);
        unk_D4->setVisible(1);
        unk_D4->func_0208e9fc(0, 0);
        unk_D4->hideArrows(0);
        unk_D8->setVisible(1);
        unk_D8->func_0208e9fc(0, 0);
        unk_D8->hideArrows(0);
        unk_C4->setVisible(0);
        unk_C4->func_0208e9fc(1, 0);
        unk_C8->setVisible(0);
        unk_C8->func_0208e9fc(1, 0);
        unk_CC->setVisible(0);
        unk_CC->func_0208e9fc(1, 0);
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
        unk_E8->setText(buf);
        Unk_020c4580_time(medalTimes[1], buf);
        unk_EC->setText(buf);
        Unk_020c4580_time(medalTimes[2], buf);
        unk_F0->setText(buf);
        unk_C4->setChoice(1);
        unk_C8->setChoice(1);
        unk_CC->setChoice(1);
        break;
    case 1:
        Unk_020c4580_count(medalRetries[0], buf);
        unk_E8->setText(buf);
        Unk_020c4580_count(medalRetries[1], buf);
        unk_EC->setText(buf);
        Unk_020c4580_count(medalRetries[2], buf);
        unk_F0->setText(buf);
        unk_D0->setChoice(1);
        unk_D4->setChoice(1);
        unk_D8->setChoice(1);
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

static void Unk_020c4580_count(u8 n, char* buf) {
    if (n == 0xff) {
        snprintf(buf, 4, "--");
    } else {
        snprintf(buf, 4, "%d", n);
    }
}
