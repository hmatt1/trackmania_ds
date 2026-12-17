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

// REVISIT: data_020f35dc's object (0x68 bytes, src/unk_0203ddb0.cpp), only the part this unit passes on.
struct Unk_0203ddb0 {
    u8 unk_00[0x20];
    u8 unk_20[0x48];
    Unk_0203ddb0();
};

// REVISIT: a profile (saveTables's entries), only its name (as src/unk_ov003_02100a00.cpp has it).
struct Unk_ov003_02106e70_Profile {
    u8 unk_00[0x2d];
    char unk_2D[11];
};

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_0203ddb0* data_020f35dc;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090de8(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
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
    Unk_Ptr<Unk_0208fd8c> unk_6C;  // the player's name (top)
    Unk_Ptr<Unk_0208fd8c> unk_70;  // the opponent's
    Unk_Ptr<Unk_0208fd8c> unk_74;  // championships won by the player
    Unk_Ptr<Unk_0208fd8c> unk_78;  // lost by the player
    Unk_Ptr<Unk_0208fd8c> unk_7C;  // won by the opponent
    Unk_Ptr<Unk_0208fd8c> unk_80;  // lost by the opponent
    Unk_Ptr<Unk_0208fd8c> unk_84;  // races won by the player
    Unk_Ptr<Unk_0208fd8c> unk_88;  // lost by the player
    Unk_Ptr<Unk_0208fd8c> unk_8C;  // won by the opponent
    Unk_Ptr<Unk_0208fd8c> unk_90;  // lost by the opponent
    Unk_Ptr<Unk_0208fd8c> unk_94;  // races played
    Unk_Ptr<Unk_0208fd8c> unk_98;  // championships played
    Unk_Ptr<Unk_0208e034> unk_9C;  // the arrows (keys 1008, 1009)
    Unk_Ptr<Unk_0208e034> unk_A0;
    Unk_Ptr<Unk_0208fd8c> unk_A4;  // the player's name (bottom)
    Unk_Ptr<Unk_0208fd8c> unk_A8;  // the opponent's
    Unk_Ptr<Unk_0208fd8c> unk_AC;  // REVISIT: not used here; its type is a guess

    MultiplayerRecordsScreen();
    // (no destructor declared: the implicit one puts its copies D1, D0 ahead of vf10's and vf11's, as in the ROM)
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    void func_0210597c(s32 i);
    void func_push_standin(const Unk_ov003_02106e70_Rec& r);
};

static inline Unk_0203ddb0* Unk_ov003_02105194_getInstance() {
    if (data_020f35dc == 0) {
        data_020f35dc = new Unk_0203ddb0();
    }
    return data_020f35dc;
}

// The player's name.
static inline char* Unk_ov003_02105194_name() {
    SaveTables* q = saveTables;
    return ((Unk_ov003_02106e70_Profile*)q->tables[q->profile * 3].table)->unk_2D;
}

MultiplayerRecordsScreen::MultiplayerRecordsScreen() : FrontEndScreen(0x4b), unk_64(-1), unk_68(0) {}

void MultiplayerRecordsScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffc08* m = data_020ffc08;
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "ButtonMultiRecords"));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
    unk_68 = 0;
    unk_64 = -1;
    if (unk_68 > 0) {
        if (unk_68 > 1) {
            unk_9C = func_02090de8(m, 0x13, 1008, 0x20, Unk_Vec2(FX32_CONST(4), FX32_CONST(81)));
            unk_9C->unk_50 = 0;
            unk_9C->unk_70 = m->unk_2C;
            unk_9C->unk_40 = 0x10000000;
            unk_9C->unk_68 = 4;
            b.ptr->func_0209073c(unk_9C);
            unk_A0 = func_02090de8(m, 0x14, 1009, 0x10, Unk_Vec2(FX32_CONST(216), FX32_CONST(81)));
            unk_A0->unk_50 = 0;
            unk_A0->unk_70 = m->unk_2C;
            unk_A0->unk_40 = 0x20000000;
            unk_A0->unk_68 = 4;
            b.ptr->func_0209073c(unk_A0);
        }
        Unk_Ptr<Unk_0208fd8c> t =
            func_02091010(m, "Championship", FX32_CONST(128), FX32_CONST(34), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        t = func_02091010(m, "WonChampionships", FX32_CONST(4), FX32_CONST(49), 1, 0, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        t = func_02091010(m, "LostChampionships", FX32_CONST(4), FX32_CONST(64), 1, 0, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        t = func_02091010(m, "PlayedChamps", FX32_CONST(4), FX32_CONST(79), 1, 0, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        unk_74 = func_02091010(m, "", FX32_CONST(96), FX32_CONST(49), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_74.ptr));
        unk_78 = func_02091010(m, "", FX32_CONST(96), FX32_CONST(64), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_78.ptr));
        unk_7C = func_02091010(m, "", FX32_CONST(200), FX32_CONST(49), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_7C.ptr));
        unk_80 = func_02091010(m, "", FX32_CONST(200), FX32_CONST(64), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_80.ptr));
        unk_98 = func_02091010(m, "", FX32_CONST(148), FX32_CONST(79), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_98.ptr));
        t = func_02091010(m, "Races", FX32_CONST(128), FX32_CONST(95), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        t = func_02091010(m, "WonRaces", FX32_CONST(4), FX32_CONST(114), 1, 0, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        t = func_02091010(m, "LostRaces", FX32_CONST(4), FX32_CONST(129), 1, 0, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        t = func_02091010(m, "PlayedRaces", FX32_CONST(4), FX32_CONST(144), 1, 0, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
        unk_84 = func_02091010(m, "", FX32_CONST(96), FX32_CONST(114), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_84.ptr));
        unk_88 = func_02091010(m, "", FX32_CONST(96), FX32_CONST(129), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_88.ptr));
        unk_8C = func_02091010(m, "", FX32_CONST(200), FX32_CONST(114), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_8C.ptr));
        unk_90 = func_02091010(m, "", FX32_CONST(200), FX32_CONST(129), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_90.ptr));
        unk_94 = func_02091010(m, "", FX32_CONST(148), FX32_CONST(144), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_94.ptr));
        unk_6C = func_02091010(m, "", FX32_CONST(96), FX32_CONST(12), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_6C.ptr));
        unk_70 = func_02091010(m, "", FX32_CONST(186), FX32_CONST(21), 1, 1, 0, FX32_CONST(252));
        b.ptr->func_0209073c(func_0208f868(unk_70.ptr));
        t = func_02091010(m, "Versus", FX32_CONST(128), FX32_CONST(108), 1, 1, 0, FX32_CONST(252));
        a.ptr->func_0209073c(func_0208f868(t.ptr));
        unk_A4 = func_02091010(m, "", FX32_CONST(128), FX32_CONST(62), 1, 1, 0, FX32_CONST(252));
        a.ptr->func_0209073c(func_0208f868(unk_A4.ptr));
        unk_A8 = func_02091010(m, "", FX32_CONST(128), FX32_CONST(156), 1, 1, 0, FX32_CONST(252));
        a.ptr->func_0209073c(func_0208f868(unk_A8.ptr));
        func_0210597c(0);
    } else {
        // (direct-initialised: copy-initialised, its release reads the pointer again from the slot)
        Unk_Ptr<Unk_0208fd8c> t(
            func_02091010(m, "NoMPRec", FX32_CONST(128), FX32_CONST(72), 1, 1, 0, FX32_CONST(252)));
        b.ptr->func_0209073c(func_0208f868(t.ptr));
    }
}

void MultiplayerRecordsScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    switch (key) {
    case 1008:
        if (unk_68 > 1) {
            unk_64--;
            if (unk_64 < 0) {
                unk_64 = unk_68 - 1;
            }
            Unk_020f35d0* o = data_020f35d0;
            o->func_0203d16c(Unk_ov003_02105194_getInstance()->unk_20);
            func_0210597c(unk_64);
        }
        break;
    case 1009:
        if (unk_68 > 1) {
            unk_64++;
            if (unk_64 >= unk_68) {
                unk_64 = 0;
            }
            Unk_020f35d0* o = data_020f35d0;
            o->func_0203d16c(Unk_ov003_02105194_getInstance()->unk_20);
            func_0210597c(unk_64);
        }
        break;
    case 1001:
        goTo(0x34, 0, 0, 0, 1);
        break;
    }
}

void MultiplayerRecordsScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_9C = (Unk_0208e034*)0;
    unk_A0 = (Unk_0208e034*)0;
    unk_74 = (Unk_0208fd8c*)0;
    unk_78 = (Unk_0208fd8c*)0;
    unk_7C = (Unk_0208fd8c*)0;
    unk_80 = (Unk_0208fd8c*)0;
    unk_84 = (Unk_0208fd8c*)0;
    unk_88 = (Unk_0208fd8c*)0;
    unk_8C = (Unk_0208fd8c*)0;
    unk_90 = (Unk_0208fd8c*)0;
    unk_6C = (Unk_0208fd8c*)0;
    unk_70 = (Unk_0208fd8c*)0;
    unk_A4 = (Unk_0208fd8c*)0;
    unk_A8 = (Unk_0208fd8c*)0;
    unk_94 = (Unk_0208fd8c*)0;
    unk_98 = (Unk_0208fd8c*)0;
    unk_58.clear();
    std::vector<Unk_ov003_02106e70_Rec> none;
    none.swap(unk_58);
}

void MultiplayerRecordsScreen::func_0210597c(s32 i) {
    char* name = Unk_ov003_02105194_name();
    char buf[20];
    unk_64 = i;
    s32 lost = unk_58[unk_64].unk_20;
    s32 played = unk_58[unk_64].unk_1C;
    sprintf(buf, "%d", unk_58[unk_64].unk_18);
    unk_74->func_0208fbfc(buf);
    unk_80->func_0208fbfc(buf);
    sprintf(buf, "%d", lost);
    unk_78->func_0208fbfc(buf);
    unk_7C->func_0208fbfc(buf);
    sprintf(buf, "%d", played);
    unk_98->func_0208fbfc(buf);
    lost = unk_58[unk_64].unk_14;
    played = unk_58[unk_64].unk_10;
    sprintf(buf, "%d", unk_58[unk_64].unk_0C);
    unk_84->func_0208fbfc(buf);
    unk_90->func_0208fbfc(buf);
    sprintf(buf, "%d", lost);
    unk_88->func_0208fbfc(buf);
    unk_8C->func_0208fbfc(buf);
    sprintf(buf, "%d", played);
    unk_94->func_0208fbfc(buf);
    unk_6C->func_0208fbfc(name);
    unk_70->func_0208fbfc(unk_58[unk_64].unk_00);
    unk_A4->func_0208fbfc(name);
    unk_A8->func_0208fbfc(unk_58[unk_64].unk_00);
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
