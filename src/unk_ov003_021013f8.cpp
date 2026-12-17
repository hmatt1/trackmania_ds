// Overlay 3, 0x021013f8..0x021037c0 (.text), 0x02121918..0x02121958 (.init), 0x02121c18..0x02121c1c (.ctor),
// 0x02122688..0x02122c64 (.data), 0x02126de8..0x02126e00 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf10/vf27/vf28 (ARM).
//
// The records screens: ChallengeSelectScreen, an abstract class derived from FrontEndMenuScreen
// (src/unk_ov003_0211fbb0.h), and three classes derived from it, which 0x02042b70 creates (src/unk_02042a10.cpp):
// RaceChallengeSelectScreen (index 100, race: the top background by the environment), PuzzleChallengeSelectScreen (0x65, puzzle)
// and PlatformChallengeSelectScreen (0x66, platform). Its vf25 makes an item per challenge of the menu state's mode,
// difficulty and environment (5, 3 for puzzle and platform, the saved tracks for difficulty 6), named
// "<prefix><difficulty letter><number>" (getChallengeName); a challenge the progression tables call locked leads
// to 0x95 (choosing it shows a message: vf29 for the fifth, which is bought, vf30 for the others, with the medals
// still needed), the others to vf28() with a medal mark from the third save table. vf8 reads the challenges' times
// (readChallengeTimes: the ghosts' times from "ghosts/..." files for race, the progression tables' for puzzle and
// platform) and makes the four medal sprites and texts (makeMedalNodes), which vf22 fills for the current item; onLButton
// and onRButton change the environment and the difficulty.
// The object starts with the copies of the race class's and the base's inline functions, then the derived classes'
// constructors and the base's Thumb functions in the reverse of their order here, then the other derived classes'
// copies.
// See docs/2026-12-10_object_ov003_021013f8_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc58.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeSubtitleByName(UiSpriteTable* p, const char* s);
MenuNode* makeLButton(UiSpriteTable* p, u32 kind);
MenuNode* makeRButton(UiSpriteTable* p, u32 kind);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
// REVISIT: see src/unk_020c70c0.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* p);
void copyString(char* dst, const char* src);

// the progression tables' (src/unk_020bc444.cpp)
void getRequiredMedals(Progression* p, u32* x, u32* y, u32* z, s32 mode, s32 a, s32 b, s32 c);
BOOL isLocked(Progression* p, s32 mode, s32 a, s32 b, s32 c);
void getPuzzleMedalTargets(Progression* t, s32* a, s32* b, s32* c, s32 mode, s32 x, s32 y);
void getPlatformMedalTargets(Progression* t, u32* a, u32* b, u32* c, s32 mode, s32 x, s32 y);

// the names of the environments, difficulties and ghosts (src/unk_02093890.cpp)
const char* getEnvironmentShortNameOf(s32 n);
const char* raceSetupGetDifficultyNameOf(RaceSetup* p, s32 n);
const char* raceSetupGetMedalName(RaceSetup* p, s32 n);

// menuState's functions (overlay 3, ARM)
void menuStateSetTrack(MenuState* o, s32 v);
s32 menuStateGetDifficulty(MenuState* o);
void menuStateSetDifficulty(MenuState* o, int v);
s32 menuStateGetEnvironment(MenuState* o);
void menuStateSetEnvironment(MenuState* o, s32 v);
s32 menuStateGetRaceMode(MenuState* o);
void menuStateSetRaceMode(MenuState* o, s32 v);
BOOL menuStateGetMainMenuItem(MenuState* o);
void menuStateSetMainMenuItem(MenuState* o, int v);

// the message box (overlay 3, Thumb)
void messageScreenSetLine2(const char* s);
void messageScreenSetLine2ByName(const char* name);
void messageScreenShowLine2(int v);
void messageScreenSetLine1(const char* s);
void messageScreenShowLine1(int v);
void messageScreenSetTextByName(const char* name);
void messageScreenShowText(u8 v);
void messageScreenSetTitleByName(const char* s);
void messageScreenShowTitle(int v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known. It draws
// the three counts at the place given.
void drawMedalCounts(FrontEndScreen* p, Unk_Ptr<Menu> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);

// this file's, with C names (the hot seat challenge screen, src/unk_ov003_020ffe00.cpp, and the statistics pages,
// src/unk_ov003_0210c80c.cpp, call them)
s32 getChallengeCount(s32 mode, s32 diff);
void getChallengeName(char* buf, int size, s32 mode, s32 diff, int i, s32 env);
}

// ---- the unit ----

// The times of a challenge (unk_180): the gold, silver and bronze ghosts' and the best (race, read from the ghosts'
// files and the third save table) or the medals' (puzzle and platform, the progression tables'), or the points
// needed and made (mode 8).
// EVIDENCE: as above, one per challenge (readChallengeTimes fills them, onSelectionChanged shows them). Was
//   Unk_ov003_02103314_Rec.
struct ChallengeTimes {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
};

// constructor 0x02103314; vtable 0x0212270c.
// EVIDENCE: ChallengeSelectScreen: the abstract base of the challenge lists 100/0x65/0x66: makeItems adds an item
//   per challenge of the menu state's mode, difficulty and environment, named "<prefix><difficulty letter><number>"
//   (getChallengeName), each leading to 0x5b (StartRaceState) unless locked; title "EnvironmentStadiumTitle"..
//   for race, "PuzzleModeTitle"/"PlatformModeTitle" else; shows the challenges' times. (The overlays survey calls
//   them the records screens.) Was Unk_ov003_02103314.
// EVIDENCE: slots (were vf27..vf30, the derived classes' with them): backScreen vf27 (makeItems' back screen:
//   0x60, 0x5e, 0x5f), itemScreen vf28 (where every unlocked challenge leads, 0x5b), showPurchaseRequiredMessage
//   vf29 (the fifth challenge locked: "LockedGenericMessage", "LockedRequirementPurchase"), showLockedMessage
//   vf30 (the others: the medals needed), both into MessageScreen.
struct ChallengeSelectScreen : FrontEndMenuScreen {
    char unk_E8[5][30];                  // the challenges' names (getChallengeName)
    ChallengeTimes unk_180[5];  // their times (readChallengeTimes)
    Unk_Ptr<MenuNode> unk_234;      // the medal sprites 0x85, 0x86, 0x87 and the player's 0xa0
    Unk_Ptr<MenuNode> unk_238;
    Unk_Ptr<MenuNode> unk_23C;
    Unk_Ptr<MenuNode> unk_240;
    Unk_Ptr<TextNode> unk_244;  // their times
    Unk_Ptr<TextNode> unk_248;
    Unk_Ptr<TextNode> unk_24C;
    Unk_Ptr<TextNode> unk_250;
    Unk_Ptr<TextNode> unk_254;

    ChallengeSelectScreen(u32 index);
    // REVISIT: inline for its ARM copies (D1, D0 near the start of the object).
    virtual ~ChallengeSelectScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void chooseItem(int i);
    virtual void onConfirmNoItem();
    virtual void onLButton();
    virtual void onRButton();
    virtual void onSelectionChanged(int i);
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* p);
    virtual u32 backScreen() = 0;
    virtual u32 itemScreen() { return 0x5b; }
    // REVISIT: declared after vf28 for the order of the ARM copies (vf28's first, as in the ROM).
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void showPurchaseRequiredMessage(u32 text, int i);
    virtual void showLockedMessage();

    void makeMedalNodes(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    void formatTime(fx32 time, char* buf);
    s32 readGhostTime(s32 env, s32 diff, int i, s32 kind);
    void readChallengeTimes();
    const char* difficultyTextName();
    const char* titleTextName();
    void addChallengeItem(FrontEndMenuItems* items, u32 i);
};

#include <nitro/codereset.h>

// The places of the medals' column: mode 8's, the others' (set by __sinit_ov003_02121918), and of an item's medal
// mark.
static Unk_Vec2 data_ov003_02126df8(FX32_CONST(6), FX32_CONST(19));
// REVISIT: two unused statics (dropped by the link) only to steer the size sort of the data items: they give the
// ROM's .bss order de8, df0, df8 (see "The .bss order is the size sort's heapsort" in
// docs/2026-11-30_mwcc_compiler_behaviour.md). What the original had there is not known.
static int data_ov003_021013f8_unused0[4];
static int data_ov003_021013f8_unused1[4];
static Unk_Vec2 data_ov003_02126df0(FX32_CONST(180), FX32_CONST(110));
static Unk_Vec2 data_ov003_02126de8(FX32_CONST(210), FX32_CONST(110));

static inline const char* Unk_ov003_021013f8_text(const char* name) {
    TextTable* t = textTable;
    return textTableGetText(t, textTableFindId(t, name));
}

ChallengeSelectScreen::ChallengeSelectScreen(u32 index) : FrontEndMenuScreen(index) {
    useWidestText = 1;
    unk_244 = 0;
    unk_248 = 0;
    unk_24C = 0;
    unk_250 = 0;
    unk_254 = 0;
    unk_234 = 0;
    unk_238 = 0;
    unk_23C = 0;
    unk_240 = 0;
}

void ChallengeSelectScreen::enter(int arg) {
    MenuState* o = menuState;
    RaceSetup* s = raceSetup;
    if (!menuStateGetMainMenuItem(o)) {
        menuStateSetMainMenuItem(o, 1);
        menuStateSetRaceMode(o, s->mode);
        menuStateSetEnvironment(o, s->environment);
        menuStateSetDifficulty(o, s->difficulty);
    }
    FrontEndMenuScreen::enter(arg);
    onSelectionChanged(selected);
}

void ChallengeSelectScreen::leave(int arg) {
    unk_244 = 0;
    unk_248 = 0;
    unk_24C = 0;
    unk_250 = 0;
    unk_254 = 0;
    unk_234 = 0;
    unk_238 = 0;
    unk_23C = 0;
    unk_240 = 0;
    FrontEndMenuScreen::leave(arg);
}

void ChallengeSelectScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* p) {
    MenuState* o = menuState;
    s32 n = getChallengeCount(menuStateGetRaceMode(o), menuStateGetDifficulty(o));
    for (int i = 0; i < n; i++) {
        addChallengeItem(items, i);
    }
    p->backScreen = backScreen();
    p->hasBack = 1;
    p->backFade = 0;
    p->shownCount = 7;
    p->firstY = FX32_CONST(7);
    p->itemStep = FX32_CONST(26);
    p->wraps = 1;
}

// EVIDENCE: adds challenge i's item: its name (getChallengeName), leading to 0x95 when locked, else to itemScreen
//   with the medal mark of the best medal won (getMedals). Was func_02102eb0.
void ChallengeSelectScreen::addChallengeItem(FrontEndMenuItems* items, u32 i) {
    u32 next = itemScreen();
    MenuState* o = menuState;
    Progression* g = progression;
    // REVISIT: the first name written as the row's offset and the others as rows: the ROM forms the address at each
    // use and shares only the multiply; written alike, the three were one value. What the original had is not known.
    getChallengeName((char*)unk_E8 + i * 30, 30, menuStateGetRaceMode(o), menuStateGetDifficulty(o), i, menuStateGetEnvironment(o));
    if (isLocked(g, menuStateGetRaceMode(o), menuStateGetDifficulty(o), i, menuStateGetEnvironment(o))) {
        items->push_back(FrontEndMenuItem(unk_E8[i], 0x95, 2, 0, 0, 0));
        return;
    }
    FrontEndMenuItem item(unk_E8[i], next, 2, 0, 0, 0);
    SaveTables* q = saveTables;
    ProfileProgress* rec = (ProfileProgress*)q->tables[q->profile * 3 + 2].table;
    u8 r = rec->getMedals(menuStateGetRaceMode(o), menuStateGetEnvironment(o), menuStateGetDifficulty(o), i);
    int m = 0;
    if (r & 1) {
        m = 4;
    } else if (r & 2) {
        m = 3;
    } else if (r & 4) {
        m = 2;
    } else if (r & 8) {
        m = 1;
    }
    if (m == 1) {
        item.sprite = 0x85;
    } else if (m == 2) {
        item.sprite = 0x88;
    } else if (m == 3) {
        item.sprite = 0x89;
    } else if (m == 4) {
        item.sprite = 0x8a;
    }
    item.spritePos.x = data_ov003_02126df8.x;
    item.spritePos.y = data_ov003_02126df8.y;
    items->push_back(item);
}

BOOL ChallengeSelectScreen::onItemChosen(int i) {
    menuStateSetTrack(menuState, i);
    return TRUE;
}

void ChallengeSelectScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    UiSpriteTable* c = uiSpriteTable;
    b.ptr->addNode(makeLButton(c, 0));
    b.ptr->addNode(makeRButton(c, 0));
    MenuState* o = menuState;
    // the table read into a local before each call, as the ROM loads it (passed as is it was loaded after the call)
    UiSpriteTable* c2 = uiSpriteTable;
    Unk_Ptr<MenuNode> title = makeFittedTextByName(c2, titleTextName());
    title->setPos(FX32_CONST(247), FX32_CONST(56));
    a.ptr->addNode(toNodePtr(title.ptr));
    UiSpriteTable* c3 = uiSpriteTable;
    a.ptr->addNode(makeSubtitleByName(c3, difficultyTextName()));
    SaveTables* q = saveTables;
    ProfileProgress* rec = (ProfileProgress*)q->tables[q->profile * 3 + 2].table;
    drawMedalCounts(this, b, rec->getMedalCount(2, menuStateGetRaceMode(o)),
                        rec->getMedalCount(1, menuStateGetRaceMode(o)), rec->getMedalCount(0, menuStateGetRaceMode(o)),
                        &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
    readChallengeTimes();
    makeMedalNodes(a, b);
}

void ChallengeSelectScreen::onSelectionChanged(int i) {
    char buf[12];
    if (menuItems[i].target == 0x95) {
        unk_234->setVisible(0);
        unk_238->setVisible(0);
        unk_23C->setVisible(0);
        unk_240->setVisible(0);
        if (unk_244.ptr != 0) {
            unk_244->setText("");
        }
        if (unk_248.ptr != 0) {
            unk_248->setText("");
        }
        if (unk_24C.ptr != 0) {
            unk_24C->setText("");
        }
        if (unk_250.ptr != 0) {
            unk_250->setText("");
        }
        return;
    }
    unk_234->setVisible(1);
    unk_238->setVisible(1);
    unk_23C->setVisible(1);
    unk_240->setVisible(1);
    MenuState* o = menuState;
    if (menuStateGetRaceMode(o) == 8) {
        if (unk_180[i].unk_1C == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", unk_180[i].unk_1C);
        }
    } else {
        formatTime(unk_180[i].unk_08, buf);
    }
    if (unk_244.ptr != 0) {
        unk_244->setText(buf);
    }
    if (menuStateGetRaceMode(o) == 8) {
        if (unk_180[i].unk_18 == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", unk_180[i].unk_18);
        }
    } else {
        formatTime(unk_180[i].unk_04, buf);
    }
    if (unk_248.ptr != 0) {
        unk_248->setText(buf);
    }
    if (menuStateGetRaceMode(o) == 8) {
        if (unk_180[i].unk_14 == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", unk_180[i].unk_14);
        }
    } else {
        formatTime(unk_180[i].unk_00, buf);
    }
    if (unk_24C.ptr != 0) {
        unk_24C->setText(buf);
    }
    int rank;
    if (menuStateGetRaceMode(o) == 8) {
        if (unk_180[i].unk_20 == 0xff) {
            formatString(buf, 12, "--");
        } else {
            formatString(buf, 12, "%u", unk_180[i].unk_20);
        }
        u32 v = unk_180[i].unk_20;
        if (v == 0xff) {
            rank = 3;
        } else if (v <= unk_180[i].unk_14) {
            rank = 0;
        } else if (v <= unk_180[i].unk_18) {
            rank = 1;
        } else if (v <= unk_180[i].unk_1C) {
            rank = 2;
        } else {
            rank = 3;
        }
    } else {
        formatTime(unk_180[i].unk_0C, buf);
        s32 t = unk_180[i].unk_0C;
        if (t == 0) {
            rank = 3;
        } else if (t < unk_180[i].unk_00) {
            rank = 0;
        } else if (t < unk_180[i].unk_04) {
            rank = 1;
        } else if (t < unk_180[i].unk_08) {
            rank = 2;
        } else {
            rank = 3;
        }
    }
    if (unk_250.ptr != 0) {
        unk_250->setText(buf);
    }
    fx32 x;
    fx32 y;
    if (menuStateGetRaceMode(o) == 8) {
        x = data_ov003_02126de8.x;
        y = data_ov003_02126de8.y;
    } else {
        x = data_ov003_02126df0.x;
        y = data_ov003_02126df0.y;
    }
    if (rank == 0) {
        if (unk_240.ptr != 0) {
            unk_240->moveTo(x, y - FX32_CONST(19), 0);
        }
        if (unk_250.ptr != 0) {
            unk_250->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
        }
        y += FX32_CONST(25);
    }
    unk_23C->moveTo(x, y, 0);
    unk_24C->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
    y += FX32_CONST(25);
    if (rank == 1) {
        if (unk_240.ptr != 0) {
            unk_240->moveTo(x, y - FX32_CONST(19), 0);
        }
        if (unk_250.ptr != 0) {
            unk_250->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
        }
        y += FX32_CONST(25);
    }
    unk_238->moveTo(x, y, 0);
    unk_248->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
    y += FX32_CONST(25);
    if (rank == 2) {
        if (unk_240.ptr != 0) {
            unk_240->moveTo(x, y - FX32_CONST(19), 0);
        }
        if (unk_250.ptr != 0) {
            unk_250->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
        }
        y += FX32_CONST(25);
    }
    unk_234->moveTo(x, y, 0);
    unk_244->moveTo(x + FX32_CONST(24), y - 0x4fff, 0);
    if (rank == 3) {
        if (unk_240.ptr != 0) {
            unk_240->moveTo(x, y + FX32_CONST(6), 0);
        }
        if (unk_250.ptr != 0) {
            unk_250->moveTo(x + FX32_CONST(24), y + 0x14001, 0);
        }
    }
}

void ChallengeSelectScreen::chooseItem(int i) {
    FrontEndMenuScreen::chooseItem(i);
    FrontEndMenuItem* it = &menuItems[i];
    if (it->target == 0x95) {
        if (i == 4) {
            showPurchaseRequiredMessage(it->text, i);
            return;
        }
        showLockedMessage();
    }
}

void ChallengeSelectScreen::onConfirmNoItem() {
    FrontEndMenuItem* it = &menuItems[selected];
    if (it->target == 0x95) {
        if (selected == 4) {
            showPurchaseRequiredMessage(it->text, selected);
            return;
        }
        showLockedMessage();
    }
}

void ChallengeSelectScreen::onRButton() {
    MenuState* o = menuState;
    Progression* g = progression;
    s32 d = menuStateGetDifficulty(o);
    int tries = 0;
    int max = 4;
    if (menuStateGetRaceMode(o) == 1) {
        max = 5;
    }
    do {
        if (++tries > max) {
            d = menuStateGetDifficulty(o);
            break;
        }
        if (++d > max) {
            d = 0;
        }
    } while (isLocked(g, menuStateGetRaceMode(o), d, 0, menuStateGetEnvironment(o)));
    menuStateSetDifficulty(o, d);
    goTo(index, 0, 0, 0, 1);
}

void ChallengeSelectScreen::onLButton() {
    MenuState* o = menuState;
    Progression* g = progression;
    if (menuStateGetRaceMode(o) == 1) {
        s32 env = menuStateGetEnvironment(o);
        int tries = 0;
        do {
            if (++tries > 3) {
                env = menuStateGetEnvironment(o);
                break;
            }
            if (++env >= 3) {
                env = 0;
            }
        } while (isLocked(g, menuStateGetRaceMode(o), menuStateGetDifficulty(o), 0, env));
        menuStateSetEnvironment(o, env);
        goTo(index, 0, 0, 0, 1);
    }
}

void ChallengeSelectScreen::showPurchaseRequiredMessage(u32 text, int i) {
    char msg[100];
    formatString(msg, sizeof(msg), "%s %s", text, Unk_ov003_021013f8_text("LockedGenericMessage"));
    messageScreenSetTitleByName(titleTextName());
    messageScreenSetTextByName(difficultyTextName());
    messageScreenSetLine1(msg);
    messageScreenSetLine2ByName("LockedRequirementPurchase");
    messageScreenShowTitle(1);
    messageScreenShowText(1);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    goTo(0x96, 0, 0, 0, 1);
}

void ChallengeSelectScreen::showLockedMessage() {
    u32 a;
    u32 b;
    u32 c;
    char title[255];
    char need[100];
    char msg[255];
    // REVISIT: declared C style in this order for the stack slots (medals before g, as in the ROM).
    MenuState* o;
    s32 d;
    const char* level;
    const char* locked;
    const char* medals;
    Progression* g;
    g = progression;
    o = menuState;
    d = menuStateGetDifficulty(o);
    if (d == 0) {
        level = "DifficultyPracticeButton";
    } else if (d == 1) {
        level = "DifficultyEasyButton";
    } else if (d == 2) {
        level = "DifficultyMediumButton";
    } else if (d == 3) {
        level = "DifficultyHardButton";
    } else if (d == 4) {
        level = "DifficultyExtremeButton";
    } else if (d == 5) {
        level = "DifficultyInsaneButton";
    }
    getRequiredMedals(g, &a, &b, &c, menuStateGetRaceMode(o), d, 0, 0);
    switch (menuStateGetRaceMode(o)) {
    case 1:
        locked = "LockedRaceMessage";
        break;
    case 7:
        locked = "LockedPuzzleMessage";
        break;
    case 8:
        locked = "LockedPlatformMessage";
        break;
    }
    formatString(title, sizeof(title), "%s %s", Unk_ov003_021013f8_text(level), Unk_ov003_021013f8_text(locked));
    if (a != 0 && b != 0) {
        formatString(need, sizeof(need), Unk_ov003_021013f8_text("LockedRequirementBronzeSilverGold"), c, b, a);
    } else if (b != 0) {
        formatString(need, sizeof(need), Unk_ov003_021013f8_text("LockedRequirementBronzeSilver"), c, b);
    } else {
        formatString(need, sizeof(need), Unk_ov003_021013f8_text("LockedRequirementBronze"), c);
    }
    switch (index) {
    case 100:
        medals = "LockedRequirementRaceMedals";
        break;
    case 0x65:
        medals = "LockedRequirementPuzzleMedals";
        break;
    case 0x66:
        medals = "LockedRequirementPlatformMedals";
        break;
    }
    formatString(msg, sizeof(msg), "%s %s %s", need, Unk_ov003_021013f8_text(medals),
                  Unk_ov003_021013f8_text("LockedRequirementDifficulty"));
    messageScreenSetTitleByName(titleTextName());
    messageScreenSetTextByName(difficultyTextName());
    messageScreenSetLine1(title);
    messageScreenSetLine2(msg);
    messageScreenShowTitle(1);
    messageScreenShowText(1);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    goTo(0x96, 0, 0, 0, 1);
}

// The title: the environment's for race, else the mode's.
// EVIDENCE: returns the text name "EnvironmentStadiumTitle".., "PuzzleModeTitle", "PlatformModeTitle". Was
//   func_02102320.
const char* ChallengeSelectScreen::titleTextName() {
    MenuState* o = menuState;
    if (menuStateGetRaceMode(o) == 1) {
        if (menuStateGetEnvironment(o) == 0) {
            return "EnvironmentStadiumTitle";
        } else if (menuStateGetEnvironment(o) == 1) {
            return "EnvironmentDesertTitle";
        } else if (menuStateGetEnvironment(o) == 2) {
            return "EnvironmentRallyTitle";
        }
    } else if (menuStateGetRaceMode(o) == 7) {
        return "PuzzleModeTitle";
    } else if (menuStateGetRaceMode(o) == 8) {
        return "PlatformModeTitle";
    }
    return "PlatformModeTitle";
}

// The difficulty's name.
// EVIDENCE: returns the text name "DifficultyPracticeButton".."DifficultyCustomButton". Was func_021022a4.
// REVISIT: dont_inline keeps it a call in vf29 (the ROM calls it from its three callers); what the original had is
// not known.
#pragma dont_inline on
const char* ChallengeSelectScreen::difficultyTextName() {
    switch (menuStateGetDifficulty(menuState)) {
    case 0:
        return "DifficultyPracticeButton";
    case 1:
        return "DifficultyEasyButton";
    case 2:
        return "DifficultyMediumButton";
    case 3:
        return "DifficultyHardButton";
    case 4:
        return "DifficultyExtremeButton";
    case 5:
        return "DifficultyInsaneButton";
    case 6:
        return "DifficultyCustomButton";
    default:
        return "DifficultyCustomButton";
    }
}
#pragma dont_inline reset

// How many challenges a mode has at a difficulty: the saved tracks for difficulty 6, 3 for puzzle (7) and platform
// (8), else 5.
// EVIDENCE: as above; makeItems makes that many items. Was func_ov003_02102278.
extern "C" s32 getChallengeCount(s32 mode, s32 diff) {
    if (diff == 6) {
        return savedTracks->savedCount();
    }
    if ((u32)(mode - 7) <= 1) {
        return 3;
    }
    return 5;
}

// A challenge's name: a saved track's for difficulty 6, else "<the environment's or the mode's prefix><the
// difficulty's letter><i + 1>".
// EVIDENCE: as above ("%s%c%d" with "TrackStadiumPrefix".. and 'A' + difficulty). Was func_ov003_021021c4.
extern "C" void getChallengeName(char* buf, int size, s32 mode, s32 diff, int i, s32 env) {
    const char* prefix;
    if (diff == 6) {
        TrackInfo rec;
        savedTracks->getInfo(i, &rec);
        copyString(buf, rec.trackName);
    }
    if (mode == 1 || mode == 2 || (u32)(mode - 4) <= 1) {
        if (env == 0) {
            prefix = "TrackStadiumPrefix";
        } else if (env == 1) {
            prefix = "TrackDesertPrefix";
        } else if (env == 2) {
            prefix = "TrackRallyPrefix";
        }
    } else if (mode == 7) {
        prefix = "TrackPuzzlePrefix";
    } else if (mode == 8) {
        prefix = "TrackPlatformPrefix";
    }
    formatString(buf, size, "%s%c%d", Unk_ov003_021013f8_text(prefix), (char)diff + 'A', i + 1);
}

// EVIDENCE: fills each challenge's ChallengeTimes: the gold/silver/bronze ghosts' times (readGhostTime) and the best
//   time for race, the progression tables' targets for puzzle and platform. Was func_02102000.
void ChallengeSelectScreen::readChallengeTimes() {
    MenuState* o = menuState;
    SaveTables* q = saveTables;
    ProfileProgress* rec = (ProfileProgress*)q->tables[q->profile * 3 + 2].table;
    Progression* g = progression;
    s32 diff = menuStateGetDifficulty(o);
    s32 env = menuStateGetEnvironment(o);
    s32 n = getChallengeCount(menuStateGetRaceMode(o), menuStateGetDifficulty(o));
    for (u32 i = 0; (int)i < n; i++) {
        if (menuStateGetRaceMode(o) == 8) {
            getPlatformMedalTargets(g, &unk_180[i].unk_14, &unk_180[i].unk_18, &unk_180[i].unk_1C, 8, diff, i);
            unk_180[i].unk_20 = rec->getPlatformBestRetries(8, diff, (u8)i);
        } else if (menuStateGetRaceMode(o) == 1) {
            unk_180[i].unk_00 = readGhostTime(env, diff, (u8)i, 2);
            unk_180[i].unk_04 = readGhostTime(env, diff, (u8)i, 1);
            unk_180[i].unk_08 = readGhostTime(env, diff, (u8)i, 0);
            unk_180[i].unk_0C = rec->getRaceBestTime(env, diff, i);
        } else if (menuStateGetRaceMode(o) == 7) {
            getPuzzleMedalTargets(g, &unk_180[i].unk_00, &unk_180[i].unk_04, &unk_180[i].unk_08, 7, diff, (u8)i);
            unk_180[i].unk_0C = rec->getPuzzleBestTime(diff, (u8)i);
        }
    }
}

// A ghost's time (its file's second word, when the first is 4).
// EVIDENCE: reads "ghosts/<env>/<difficulty>/<i>/<medal>.bin". Was func_02101f5c.
// REVISIT: dont_inline keeps it a call in readChallengeTimes, as in the ROM; what the original had is not known.
#pragma dont_inline on
s32 ChallengeSelectScreen::readGhostTime(s32 env, s32 diff, int i, s32 kind) {
    char path[0x60];
    RaceSetup* s = raceSetup;
    snprintf(path, sizeof(path), "ghosts/%s/%s/%d/%s.bin", getEnvironmentShortNameOf(env), raceSetupGetDifficultyNameOf(s, diff), i,
             raceSetupGetMedalName(s, kind));
    s32 time = 0;
    FileStream* f = fileSystem->open(path, 1);
    if (f != 0 && f->isOpen()) {
        f->unk_08 = 0;
        s32 v = 0;
        f->read(&v, 4);
        if (v == 4) {
            f->read(&time, 4);
        }
        f->close();
    }
    delete f;
    return time;
}
#pragma dont_inline reset

// A time as minutes:seconds:hundredths.
// EVIDENCE: formats "%.2d:%.2d:%.2d" ("-- :-- :--" for 0). Was func_02101eb0.
void ChallengeSelectScreen::formatTime(fx32 time, char* buf) {
    BOOL negative = FALSE;
    if (time < 0) {
        time *= -1;
        negative = TRUE;
    }
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    if (time == 0) {
        formatString(buf, 12, "-- :-- :--");
        return;
    }
    s32 seconds = time >> FX32_SHIFT;
    fx32 frac = time - (seconds << FX32_SHIFT);
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    s32 hundredths = FX_MulInline(frac, FX32_CONST(100)) >> FX32_SHIFT;
    if (negative) {
        formatString(buf, 10, "-%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    } else {
        formatString(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    }
}

// EVIDENCE: makes the four medal sprites (entries 0x87, 0x86, 0x85, 0xa0) and their time texts in menu a. Was
//   func_02101a04.
void ChallengeSelectScreen::makeMedalNodes(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    // REVISIT: a struct of one only for the stack slot (after the assignments' temporaries, as in the ROM); as a
    // plain local the pointer took the slot before them. What the original had is not known.
    struct { UiFactory* p; } m;
    m.p = uiFactory;
    fx32 x;
    fx32 y;
    if (menuStateGetRaceMode(menuState) == 8) {
        x = data_ov003_02126de8.x;
        y = data_ov003_02126de8.y;
    } else {
        x = data_ov003_02126df0.x;
        y = data_ov003_02126df0.y;
    }
    unk_23C = makeEntryNode(m.p, 0x87, Unk_Vec2(x, y));
    a.ptr->addNode(unk_23C);
    unk_24C = makeText(m.p, "", x + FX32_CONST(24), y - 0x4fff, 0, 0, 0, FX32_CONST(252));
    a.ptr->addNode(toNodePtr(unk_24C.ptr));
    unk_238 = makeEntryNode(m.p, 0x86, Unk_Vec2(x, y + FX32_CONST(25)));
    a.ptr->addNode(unk_238);
    unk_248 = makeText(m.p, "", x + FX32_CONST(24), y + 0x14001, 0, 0, 0, FX32_CONST(252));
    a.ptr->addNode(toNodePtr(unk_248.ptr));
    unk_234 = makeEntryNode(m.p, 0x85, Unk_Vec2(x, y + FX32_CONST(50)));
    a.ptr->addNode(unk_234);
    unk_244 = makeText(m.p, "", x + FX32_CONST(24), y + 0x2d001, 0, 0, 0, FX32_CONST(252));
    a.ptr->addNode(toNodePtr(unk_244.ptr));
    unk_240 = makeEntryNode(m.p, 0xa0, Unk_Vec2(x, y + FX32_CONST(56)));
    a.ptr->addNode(unk_240);
    unk_250 = makeText(m.p, "", x + FX32_CONST(24), y + 0x46001, 0, 0, 0, FX32_CONST(252));
    a.ptr->addNode(toNodePtr(unk_250.ptr));
}

// The race screen (the top background by the environment).
// EVIDENCE: RaceChallengeSelectScreen: screen 100, ChallengeSelectScreen for race: top background by the
//   environment ("FrontEnd/Screen/StadiumTopBG"/"DesertTopBG"/"RallyTopBG"), back to 0x60
//   (RaceEnvironmentSelectScreen). Was Unk_ov003_021019ec.
struct RaceChallengeSelectScreen : ChallengeSelectScreen {
    RaceChallengeSelectScreen();
    virtual const char* topScreenBackground();
    virtual u32 backScreen();
};

// EVIDENCE: PuzzleChallengeSelectScreen: screen 0x65, ChallengeSelectScreen for puzzle: top
//   "FrontEnd/Screen/PuzzleTopBG", back to 0x5e. Was Unk_ov003_02101990.
struct PuzzleChallengeSelectScreen : ChallengeSelectScreen {
    PuzzleChallengeSelectScreen();
    // REVISIT: vf27 declared first for the order of the ARM copies, as in the ROM.
    virtual u32 backScreen();
    virtual const char* topScreenBackground();
};

// EVIDENCE: PlatformChallengeSelectScreen: screen 0x66, ChallengeSelectScreen for platform: top
//   "FrontEnd/Screen/PlatformTopBG", back to 0x5f. Was Unk_ov003_02101978.
struct PlatformChallengeSelectScreen : ChallengeSelectScreen {
    PlatformChallengeSelectScreen();
    // REVISIT: vf27 declared first for the order of the ARM copies, as in the ROM.
    virtual u32 backScreen();
    virtual const char* topScreenBackground();
};

RaceChallengeSelectScreen::RaceChallengeSelectScreen() : ChallengeSelectScreen(100) {}

const char* RaceChallengeSelectScreen::topScreenBackground() {
    switch (menuStateGetEnvironment(menuState)) {
    case 0:
        return "FrontEnd/Screen/StadiumTopBG";
    case 1:
        return "FrontEnd/Screen/DesertTopBG";
    case 2:
        return "FrontEnd/Screen/RallyTopBG";
    }
    return NULL;
}

PuzzleChallengeSelectScreen::PuzzleChallengeSelectScreen() : ChallengeSelectScreen(0x65) {}
PlatformChallengeSelectScreen::PlatformChallengeSelectScreen() : ChallengeSelectScreen(0x66) {}

#include <nitro/code32.h>
inline u32 RaceChallengeSelectScreen::backScreen() { return 0x60; }
inline u32 PuzzleChallengeSelectScreen::backScreen() { return 0x5e; }
inline const char* PuzzleChallengeSelectScreen::topScreenBackground() { return "FrontEnd/Screen/PuzzleTopBG"; }
inline u32 PlatformChallengeSelectScreen::backScreen() { return 0x5f; }
inline const char* PlatformChallengeSelectScreen::topScreenBackground() { return "FrontEnd/Screen/PlatformTopBG"; }
#include <nitro/codereset.h>
