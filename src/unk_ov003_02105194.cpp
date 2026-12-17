// Overlay 3, 0x02105194..0x02106f30 (.text), 0x02123690..0x021237b0 (.data): one translation unit, Thumb code but
// the implicit destructor's copies, those of vf10 and vf11 and the vector's template copy (ARM).
//
// The multiplayer records screen: MultiplayerRecordsScreen (index 0x4b), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Top "FE/Screen/ReputationRecordsTopBG", bottom "FE/Screen/GenericBottomBG", title
// "ButtonMultiRecords". For each opponent in unk_58 it shows the championships and the races won, lost and played,
// the player's name against the opponent's ("Versus"); the arrows (keys 1008, 1009) go through the opponents, 1001
// goes back (0x34). Nothing in the ROM fills unk_58: vf8 sets the count to 0 and so always shows "NoMPRec" (the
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

// REVISIT: a profile (saveTables's entries), only its name (as src/unk_ov003_02100a00.cpp has it).
struct Unk_ov003_02106e70_Profile {
    u8 unk_00[0x2d];
    char name[11];  // See src/unk_02042600.h (Profile). Was unk_2D.
};

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern SoundEffectNames* soundEffectNames;

MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeButton(UiFactory* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);
}

// ---- the unit ----

// An opponent's record: the name, then the races and the championships won, played and lost.
// REVISIT: only the fields read here; the name's size is a guess.
struct Unk_ov003_02106e70_Rec {
    char unk_00[12];
    s32 unk_0C;  // races won
    s32 unk_10;  // races played
    s32 unk_14;  // races lost
    s32 unk_18;  // championships won
    s32 unk_1C;  // championships played
    s32 unk_20;  // championships lost
};

// EVIDENCE: MultiplayerRecordsScreen: screen 0x4b: top "FE/Screen/ReputationRecordsTopBG", title
//   "ButtonMultiRecords", per opponent "Championship", races won/lost/played, "Versus"; "NoMPRec" when there are
//   none. Was Unk_ov003_02106e70.
struct MultiplayerRecordsScreen : FrontEndScreen {
    std::vector<Unk_ov003_02106e70_Rec> unk_58;  // the opponents
    s32 unk_64;                                  // the one shown
    s32 unk_68;                                  // how many
    Unk_Ptr<TextNode> unk_6C;  // the player's name (top)
    Unk_Ptr<TextNode> unk_70;  // the opponent's
    Unk_Ptr<TextNode> unk_74;  // championships won by the player
    Unk_Ptr<TextNode> unk_78;  // lost by the player
    Unk_Ptr<TextNode> unk_7C;  // won by the opponent
    Unk_Ptr<TextNode> unk_80;  // lost by the opponent
    Unk_Ptr<TextNode> unk_84;  // races won by the player
    Unk_Ptr<TextNode> unk_88;  // lost by the player
    Unk_Ptr<TextNode> unk_8C;  // won by the opponent
    Unk_Ptr<TextNode> unk_90;  // lost by the opponent
    Unk_Ptr<TextNode> unk_94;  // races played
    Unk_Ptr<TextNode> unk_98;  // championships played
    Unk_Ptr<MenuNode> unk_9C;  // the arrows (keys 1008, 1009)
    Unk_Ptr<MenuNode> unk_A0;
    Unk_Ptr<TextNode> unk_A4;  // the player's name (bottom)
    Unk_Ptr<TextNode> unk_A8;  // the opponent's
    Unk_Ptr<TextNode> unk_AC;  // REVISIT: not used here; its type is a guess

    MultiplayerRecordsScreen();
    // (no destructor declared: the implicit one puts its copies D1, D0 ahead of vf10's and vf11's, as in the ROM)
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    void showOpponent(s32 i);
    void func_push_standin(const Unk_ov003_02106e70_Rec& r);
};

static inline SoundEffectNames* Unk_ov003_02105194_getInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// The player's name.
static inline char* Unk_ov003_02105194_name() {
    SaveTables* q = saveTables;
    return ((Unk_ov003_02106e70_Profile*)q->tables[q->profile * 3].table)->name;
}

MultiplayerRecordsScreen::MultiplayerRecordsScreen() : FrontEndScreen(0x4b), unk_64(-1), unk_68(0) {}

void MultiplayerRecordsScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    UiFactory* m = uiFactory;
    a.ptr->addNode(makeFittedTextByName(uiSpriteTable, "ButtonMultiRecords"));
    b.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    unk_68 = 0;
    unk_64 = -1;
    if (unk_68 > 0) {
        if (unk_68 > 1) {
            unk_9C = makeButton(m, 0x13, 1008, 0x20, Unk_Vec2(FX32_CONST(4), FX32_CONST(81)));
            unk_9C->unk_50 = 0;
            unk_9C->selectSound = m->moveSound;
            unk_9C->visitMask = 0x10000000;
            unk_9C->moveDelay = 4;
            b.ptr->addNode(unk_9C);
            unk_A0 = makeButton(m, 0x14, 1009, 0x10, Unk_Vec2(FX32_CONST(216), FX32_CONST(81)));
            unk_A0->unk_50 = 0;
            unk_A0->selectSound = m->moveSound;
            unk_A0->visitMask = 0x20000000;
            unk_A0->moveDelay = 4;
            b.ptr->addNode(unk_A0);
        }
        Unk_Ptr<TextNode> t =
            makeTextByName(m, "Championship", FX32_CONST(128), FX32_CONST(34), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        t = makeTextByName(m, "WonChampionships", FX32_CONST(4), FX32_CONST(49), 1, 0, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        t = makeTextByName(m, "LostChampionships", FX32_CONST(4), FX32_CONST(64), 1, 0, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        t = makeTextByName(m, "PlayedChamps", FX32_CONST(4), FX32_CONST(79), 1, 0, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        unk_74 = makeTextByName(m, "", FX32_CONST(96), FX32_CONST(49), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_74.ptr));
        unk_78 = makeTextByName(m, "", FX32_CONST(96), FX32_CONST(64), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_78.ptr));
        unk_7C = makeTextByName(m, "", FX32_CONST(200), FX32_CONST(49), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_7C.ptr));
        unk_80 = makeTextByName(m, "", FX32_CONST(200), FX32_CONST(64), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_80.ptr));
        unk_98 = makeTextByName(m, "", FX32_CONST(148), FX32_CONST(79), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_98.ptr));
        t = makeTextByName(m, "Races", FX32_CONST(128), FX32_CONST(95), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        t = makeTextByName(m, "WonRaces", FX32_CONST(4), FX32_CONST(114), 1, 0, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        t = makeTextByName(m, "LostRaces", FX32_CONST(4), FX32_CONST(129), 1, 0, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        t = makeTextByName(m, "PlayedRaces", FX32_CONST(4), FX32_CONST(144), 1, 0, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(t.ptr));
        unk_84 = makeTextByName(m, "", FX32_CONST(96), FX32_CONST(114), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_84.ptr));
        unk_88 = makeTextByName(m, "", FX32_CONST(96), FX32_CONST(129), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_88.ptr));
        unk_8C = makeTextByName(m, "", FX32_CONST(200), FX32_CONST(114), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_8C.ptr));
        unk_90 = makeTextByName(m, "", FX32_CONST(200), FX32_CONST(129), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_90.ptr));
        unk_94 = makeTextByName(m, "", FX32_CONST(148), FX32_CONST(144), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_94.ptr));
        unk_6C = makeTextByName(m, "", FX32_CONST(96), FX32_CONST(12), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_6C.ptr));
        unk_70 = makeTextByName(m, "", FX32_CONST(186), FX32_CONST(21), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_70.ptr));
        t = makeTextByName(m, "Versus", FX32_CONST(128), FX32_CONST(108), 1, 1, 0, FX32_CONST(252));
        a.ptr->addNode(func_0208f868(t.ptr));
        unk_A4 = makeTextByName(m, "", FX32_CONST(128), FX32_CONST(62), 1, 1, 0, FX32_CONST(252));
        a.ptr->addNode(func_0208f868(unk_A4.ptr));
        unk_A8 = makeTextByName(m, "", FX32_CONST(128), FX32_CONST(156), 1, 1, 0, FX32_CONST(252));
        a.ptr->addNode(func_0208f868(unk_A8.ptr));
        showOpponent(0);
    } else {
        // (direct-initialised: copy-initialised, its release reads the pointer again from the slot)
        Unk_Ptr<TextNode> t(
            makeTextByName(m, "NoMPRec", FX32_CONST(128), FX32_CONST(72), 1, 1, 0, FX32_CONST(252)));
        b.ptr->addNode(func_0208f868(t.ptr));
    }
}

void MultiplayerRecordsScreen::updateScreen(int arg) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    switch (key) {
    case 1008:
        if (unk_68 > 1) {
            unk_64--;
            if (unk_64 < 0) {
                unk_64 = unk_68 - 1;
            }
            AudioManager* o = audioManager;
            o->playSound(Unk_ov003_02105194_getInstance()->unk_20);
            showOpponent(unk_64);
        }
        break;
    case 1009:
        if (unk_68 > 1) {
            unk_64++;
            if (unk_64 >= unk_68) {
                unk_64 = 0;
            }
            AudioManager* o = audioManager;
            o->playSound(Unk_ov003_02105194_getInstance()->unk_20);
            showOpponent(unk_64);
        }
        break;
    case 1001:
        goTo(0x34, 0, 0, 0, 1);
        break;
    }
}

void MultiplayerRecordsScreen::freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    unk_9C = (MenuNode*)0;
    unk_A0 = (MenuNode*)0;
    unk_74 = (TextNode*)0;
    unk_78 = (TextNode*)0;
    unk_7C = (TextNode*)0;
    unk_80 = (TextNode*)0;
    unk_84 = (TextNode*)0;
    unk_88 = (TextNode*)0;
    unk_8C = (TextNode*)0;
    unk_90 = (TextNode*)0;
    unk_6C = (TextNode*)0;
    unk_70 = (TextNode*)0;
    unk_A4 = (TextNode*)0;
    unk_A8 = (TextNode*)0;
    unk_94 = (TextNode*)0;
    unk_98 = (TextNode*)0;
    unk_58.clear();
    std::vector<Unk_ov003_02106e70_Rec> none;
    none.swap(unk_58);
}

// EVIDENCE: shows record i of unk_58: the counts against that opponent and the two names (the arrows step i). Was
//   func_0210597c.
void MultiplayerRecordsScreen::showOpponent(s32 i) {
    char* name = Unk_ov003_02105194_name();
    char buf[20];
    unk_64 = i;
    s32 lost = unk_58[unk_64].unk_20;
    s32 played = unk_58[unk_64].unk_1C;
    sprintf(buf, "%d", unk_58[unk_64].unk_18);
    unk_74->setText(buf);
    unk_80->setText(buf);
    sprintf(buf, "%d", lost);
    unk_78->setText(buf);
    unk_7C->setText(buf);
    sprintf(buf, "%d", played);
    unk_98->setText(buf);
    lost = unk_58[unk_64].unk_14;
    played = unk_58[unk_64].unk_10;
    sprintf(buf, "%d", unk_58[unk_64].unk_0C);
    unk_84->setText(buf);
    unk_90->setText(buf);
    sprintf(buf, "%d", lost);
    unk_88->setText(buf);
    unk_8C->setText(buf);
    sprintf(buf, "%d", played);
    unk_94->setText(buf);
    unk_6C->setText(name);
    unk_70->setText(unk_58[unk_64].unk_00);
    unk_A4->setText(name);
    unk_A8->setText(unk_58[unk_64].unk_00);
}

// REVISIT: no such function is in the ROM (nothing refers to it, so the link drops it): unk_58 was filled somewhere,
// and the vector's growth code that needs ends the string pool with "vector length error", as in the ROM.
void MultiplayerRecordsScreen::func_push_standin(const Unk_ov003_02106e70_Rec& r) {
    unk_58.push_back(r);
}

#include <nitro/code32.h>

inline const char* MultiplayerRecordsScreen::bottomScreenBackground() {
    return "FE/Screen/GenericBottomBG";
}

inline const char* MultiplayerRecordsScreen::topScreenBackground() {
    return "FE/Screen/ReputationRecordsTopBG";
}
