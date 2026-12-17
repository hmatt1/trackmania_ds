// Overlay 3, 0x02115fec..0x02117010 (.text), 0x021218bc..0x021218d0 (.rodata), 0x02124de8..0x0212514c (.data): one
// translation unit, Thumb code but the copies of the inline functions (ARM).
//
// The hot seat's game setup ("SetupGameTitle"): NetworkGameSetupScreen (index 0x37), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Its vf8 makes six choice nodes: the game mode (unk_58: rounds, time attack,
// championship), the time limit (unk_5C, shown in time attack) or the points (unk_60, the other modes), the
// environment (unk_64; Desert and Rally only off line, data_020f3618->unk_B8 clear), the difficulty (unk_68, made by
// func_021162f4: the difficulties the progression tables do not lock, and "custom" when a saved track exists) and the
// order of the tracks (unk_6C: sorted, random, select). Key 1000 (vf7) writes the choices to data_020f3618's
// unk_8DC and the menu state (func_02116574) and goes on to 0x5b (or, to select the tracks, to 0x45); 1001 goes back
// to 0x41. In a network game that has changed or ended it goes to 0x3c.
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02115fec_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);

// the progression tables' (src/unk_020bc444.cpp)
BOOL isDifficultyLocked(Progression* p, s32 mode, s32 a);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bca8(Unk_027e0c00* o, int i, s32 v);
s32 func_ov003_0211bcb4(Unk_027e0c00* o, int i);
void func_ov003_0211bcc0(Unk_027e0c00* o, int n);
void func_ov003_0211bcf8(Unk_027e0c00* o, s32 v);
void func_ov003_0211bd08(Unk_027e0c00* o, int v);
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: NetworkGameSetupScreen: screen 0x37: title "SetupGameTitle", top "Frontend/Screen/MultiPlayerTopBG",
//   mode (rounds, time attack, championship), limit, environment (Desert and Rally only off line), difficulty
//   ("HotseatDifficultyPrefix"..), order; writes them to the network game (data_020f3618->unk_8DC); back to 0x41
//   (NetworkWarningScreen). Was Unk_ov003_02116fe4.
struct NetworkGameSetupScreen : FrontEndScreen {
    Unk_Ptr<Unk_0208f1e8> unk_58;  // the game mode (0 rounds, 1 time attack, 2 championship)
    Unk_Ptr<Unk_0208f1e8> unk_5C;  // the time limit
    Unk_Ptr<Unk_0208f1e8> unk_60;  // the points
    Unk_Ptr<Unk_0208f1e8> unk_64;  // the environment
    Unk_Ptr<Unk_0208f1e8> unk_68;  // the difficulty
    Unk_Ptr<Unk_0208f1e8> unk_6C;  // the order of the tracks (0 sorted, 1 random, 2 select)
    s32 unk_70[7];                 // the difficulty of each of unk_68's choices
    s32 unk_8C;                    // how many unk_70 holds
    s32 unk_90;                    // unk_6C's last choice
    u32 unk_94;                    // data_020ffc5c's func_02095428 when vf3 ran

    NetworkGameSetupScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~NetworkGameSetupScreen() {}
    virtual void enter(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "Frontend/Screen/MultiPlayerTopBG"; }
    virtual const char* bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }

    void func_021162f4(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    void func_02116574();
};

#include <nitro/codereset.h>

// the choice nodes' heights
static const fx32 s_ys[5] = {FX32_CONST(12), FX32_CONST(41), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

NetworkGameSetupScreen::NetworkGameSetupScreen() : FrontEndScreen(0x37), unk_90(0) {}

void NetworkGameSetupScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    unk_58->func_0208ea54(1);
    unk_5C->func_0208ea54(2);
    unk_60->func_0208ea54(4);
    unk_64->func_0208ea54(0);
    unk_68->func_0208ea54(unk_68->unk_94.size() > 1);
    unk_6C->func_0208ea54(1);
    unk_94 = data_020ffc5c->func_02095428();
}

void NetworkGameSetupScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    u8 net = data_020f3618->unk_B8;
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "SetupGameTitle"));

    unk_58 = new Unk_0208f1e8(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    unk_58->func_0208f024("HotseatGameModePrefix");
    unk_58->func_0208ef8c("NetRoundMode");
    unk_58->func_0208ef8c("HotseatGameModeTimeAttack");
    unk_58->func_0208ef8c("NetChampMode");
    b.ptr->func_0209073c(func_020c4198(unk_58.ptr));

    unk_5C = new Unk_0208f1e8(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 6, 0, FX32_CONST(128));
    unk_5C->func_0208f024("HotseatTimeLimitPrefix");
    unk_5C->func_0208ef8c("HotseatTimeLimit_1");
    unk_5C->func_0208ef8c("HotseatTimeLimit_2");
    unk_5C->func_0208ef8c("HotseatTimeLimit_3");
    unk_5C->func_0208ef8c("HotseatTimeLimit_4");
    unk_5C->func_0208ef8c("HotseatTimeLimit_5");
    unk_5C->func_0208ef8c("HotseatTimeLimit_6");
    b.ptr->func_0209073c(func_020c4198(unk_5C.ptr));

    unk_60 = new Unk_0208f1e8(FX32_CONST(128), s_ys[1], FX32_CONST(240), 2, 5, 0, FX32_CONST(128));
    unk_60->func_0208f024("NetPoints");
    unk_60->func_0208ef8c("NetPoints10");
    unk_60->func_0208ef8c("NetPoints20");
    unk_60->func_0208ef8c("NetPoints30");
    unk_60->func_0208ef8c("NetPoints40");
    unk_60->func_0208ef8c("NetPoints50");
    unk_60->func_0208ef8c("NetPoints60");
    unk_60->func_0208ef8c("NetPoints70");
    unk_60->func_0208ef8c("NetPoints80");
    unk_60->func_0208ef8c("NetPoints90");
    unk_60->func_0208ef8c("NetPoints100");
    b.ptr->func_0209073c(func_020c4198(unk_60.ptr));

    unk_64 = new Unk_0208f1e8(FX32_CONST(128), s_ys[2], FX32_CONST(240), 3, 3, 0, FX32_CONST(128));
    unk_64->func_0208f024("HotseatEnvironmentPrefix");
    unk_64->func_0208ef8c("HotseatEnvironmentStadium");
    if (net == 0) {
        unk_64->func_0208ef8c("HotseatEnvironmentDesert");
        unk_64->func_0208ef8c("HotseatEnvironmentRally");
    }
    b.ptr->func_0209073c(func_020c4198(unk_64.ptr));

    func_021162f4(a, b);

    unk_6C = new Unk_0208f1e8(FX32_CONST(128), s_ys[4], FX32_CONST(240), 5, 3, 0, FX32_CONST(128));
    unk_6C->func_0208f024("HotseatOrderPrefix");
    unk_6C->func_0208ef8c("HotseatOrderSorted");
    unk_6C->func_0208ef8c("HotseatOrderRandom");
    unk_6C->func_0208ef8c("HotseatOrderSelect");
    b.ptr->func_0209073c(func_020c4198(unk_6C.ptr));

    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 23));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 25));
}

void NetworkGameSetupScreen::updateScreen(int arg) {
    if (!data_020ffc5c->func_02095484() || unk_94 != data_020ffc5c->func_02095428()) {
        data_020ffc5c->func_020953c0(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    s32 mode = unk_58->unk_A0;
    if (mode == 0 || mode == 2) {
        unk_5C->func_0208c4d8(0);
        unk_60->func_0208c4d8(1);
        if (unk_58->unk_A0 == 2) {
            unk_60->func_0208ea54(4);
            unk_60->func_0208e9fc(1, 1);
        } else {
            unk_60->func_0208e9fc(0, 0);
        }
    } else if (mode == 1) {
        unk_5C->func_0208c4d8(1);
        unk_60->func_0208c4d8(0);
    }
    if (unk_70[unk_68->unk_A0] == 6) {
        unk_64->func_0208e9fc(1, 1);
    } else {
        unk_64->func_0208e9fc(0, 0);
    }
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    if (unk_70[unk_68->unk_A0] == 6 && unk_6C->unk_A0 == 0) {
        if (unk_90 == 1) {
            unk_90 = 2;
        } else {
            unk_90 = 1;
        }
        unk_6C->func_0208ea54(unk_90);
    }
    unk_90 = unk_6C->unk_A0;
    switch (key) {
    case 1000:
        func_02116574();
        break;
    case 1001:
        goTo(0x41, 2, 0, 0, 1);
        break;
    }
    func_ov003_02111908(this);
}

void NetworkGameSetupScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_58 = (Unk_0208f1e8*)0;
    unk_5C = (Unk_0208f1e8*)0;
    unk_60 = (Unk_0208f1e8*)0;
    unk_64 = (Unk_0208f1e8*)0;
    unk_68 = (Unk_0208f1e8*)0;
    unk_6C = (Unk_0208f1e8*)0;
}

void NetworkGameSetupScreen::func_02116574() {
    // REVISIT: declared here (used only in the random order's loop) for the ROM's stack slots (found below s).
    BOOL found;
    Unk_020f3618* g = data_020f3618;
    Unk_020f3618_8DC* s = &g->unk_8DC;
    s->unk_04 = data_020ffc5c->func_02095428();
    s->unk_0F = unk_58->unk_A0;
    s->unk_11 = unk_64->unk_A0;
    s->unk_12 = unk_70[unk_68->unk_A0];
    Unk_027e0c00* o = data_027e0c00;
    func_ov003_0211bd18(o, unk_64->unk_A0);
    func_ov003_0211bd08(o, unk_70[unk_68->unk_A0]);
    if (s->unk_0F == 1) {
        s->unk_10 = unk_5C->unk_A0 + 1;
    } else {
        s->unk_10 = unk_60->unk_A0 + 1;
    }
    if (unk_6C->unk_A0 == 0) {
        func_ov003_0211bcf8(o, 0);
        func_ov003_0211bcc0(o, 5);
        for (int i = 0; i < 5; i++) {
            func_ov003_0211bca8(o, i, i);
            s->unk_06[i] = i;
        }
    } else if (unk_6C->unk_A0 == 1) {
        func_ov003_0211bcf8(o, 1);
        func_ov003_0211bcc0(o, 5);
        for (int i = 0; i < 5; i++) {
            s32 r = data_020f35e0->unk_20.func_0205d2ac() & 0x7fff;
            if (s->unk_12 == 6) {
                Unk_02042720* t = data_020ffdc8;
                s32 n = t->func_020d1ad8();
                Unk_02093828 rec;
                r %= n;
                t->func_020d199c(r, &rec);
                if (rec.func_020936dc()) {
                    func_ov003_0211bca8(o, i, r);
                    s->unk_06[i] = r;
                } else {
                    i--;
                }
            } else {
                r %= 5;
                found = FALSE;
                for (int j = 0; j < i; j++) {
                    if (r == func_ov003_0211bcb4(o, j)) {
                        found = TRUE;
                    }
                }
                if (!found) {
                    func_ov003_0211bca8(o, i, r);
                    s->unk_06[i] = r;
                } else {
                    i--;
                }
            }
        }
    } else {
        func_ov003_0211bcf8(o, 2);
        goTo(0x45, 0, 0, 0, 1);
        return;
    }
    g->func_0204006c();
    goTo(0x5b, 2, 0, 0, 1);
}

void NetworkGameSetupScreen::func_021162f4(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Progression* g = progression;
    unk_8C = 0;
    u8 net = data_020f3618->unk_B8;
    unk_68 = new Unk_0208f1e8(FX32_CONST(128), s_ys[3], FX32_CONST(240), 4, 6, 0, FX32_CONST(128));
    unk_68->func_0208f024("HotseatDifficultyPrefix");
    if (!isDifficultyLocked(g, 1, 0)) {
        unk_68->func_0208ef8c("HotseatDifficultyPractice");
        unk_70[unk_8C++] = 0;
    }
    if (!isDifficultyLocked(g, 1, 1)) {
        unk_68->func_0208ef8c("HotseatDifficultyEasy");
        unk_70[unk_8C++] = 1;
    }
    if (net == 0) {
        if (!isDifficultyLocked(g, 1, 2)) {
            unk_68->func_0208ef8c("HotseatDifficultyMedium");
            unk_70[unk_8C++] = 2;
        }
        if (!isDifficultyLocked(g, 1, 3)) {
            unk_68->func_0208ef8c("HotseatDifficultyHard");
            unk_70[unk_8C++] = 3;
        }
        if (!isDifficultyLocked(g, 1, 4)) {
            unk_68->func_0208ef8c("HotseatDifficultyExpert");
            unk_70[unk_8C++] = 4;
        }
        if (!isDifficultyLocked(g, 1, 5)) {
            unk_68->func_0208ef8c("HotseatDifficultyInsane");
            unk_70[unk_8C++] = 5;
        }
        BOOL found;
        Unk_02042720* t = data_020ffdc8;
        s32 n = t->func_020d1ad8();
        found = FALSE;
        for (int i = 0; i < n; i++) {
            Unk_02093828 rec;
            t->func_020d199c(i, &rec);
            if (rec.func_020936dc()) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            unk_68->func_0208ef8c("HotseatDifficultyCustom");
            unk_70[unk_8C++] = 6;
        }
    }
    b.ptr->func_0209073c(func_020c4198(unk_68.ptr));
}
