// Overlay 3, 0x0211a4b4..0x0211b4c4 (.text), 0x021218d4..0x021218e8 (.rodata), 0x02126040..0x021263f8 (.data): one
// translation unit, Thumb code but the copies of the inline functions vf10, vf11 and vf15 (ARM).
//
// The hot seat's game setup ("HotseatMenuTitle"): HotSeatSetupScreen (index 0x39), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Its vf8 makes six choice nodes: the game mode (unk_58: tries, time attack), the time
// limit (unk_5C, shown in time attack) or the tries (unk_60, the other mode) on the same row, the environment
// (unk_64), the difficulty (unk_68, made by func_0211a4d4: the difficulties the progression tables do not lock, and
// "custom" when a saved track exists) and the order of the tracks (unk_6C: sorted, random, select). vf5 writes the
// choices to the menu state data_027e0c00 (with the random order's five tracks); vf3 sets the defaults and the
// players' default names, or, coming back from the player count (0x3a), shows the menu state's choices again. Key
// 1000 (vf7) goes on to the player count 0x3a, 1001 back to 0x34.
// The object starts with the copies of the inline functions (vf10, vf11, vf15), then its Thumb functions in the
// reverse of their order here. The network game's setup is src/unk_ov003_02115fec.cpp, with the same difficulty
// helper.
// See docs/2026-12-10_object_ov003_0211a4b4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0203df5c.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"
#include "unk_0208a344.h"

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
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
void func_020af8cc(Unk_020b00a4* p, u32 i, const char* s);

// the progression tables' (src/unk_020bc444.cpp)
BOOL isDifficultyLocked(Progression* p, s32 mode, s32 a);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bca8(Unk_027e0c00* o, int i, s32 v);
s32 func_ov003_0211bcb4(Unk_027e0c00* o, int i);
void func_ov003_0211bcc0(Unk_027e0c00* o, int n);
s32 func_ov003_0211bcd0(Unk_027e0c00* o);
void func_ov003_0211bcd8(Unk_027e0c00* o, s32 v);
fx32 func_ov003_0211bce0(Unk_027e0c00* o);
void func_ov003_0211bce8(Unk_027e0c00* o, fx32 v);
s32 func_ov003_0211bcf0(Unk_027e0c00* o);
void func_ov003_0211bcf8(Unk_027e0c00* o, s32 v);
s32 func_ov003_0211bd00(Unk_027e0c00* o);
void func_ov003_0211bd08(Unk_027e0c00* o, int v);
s32 func_ov003_0211bd10(Unk_027e0c00* o);
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
s32 func_ov003_0211bd20(Unk_027e0c00* o);
void func_ov003_0211bd28(Unk_027e0c00* o, s32 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: HotSeatSetupScreen: screen 0x39, the multiplayer menu's "ButtonHotseat": top
//   "Frontend/Screen/HotSeatTopBG", title "HotseatMenuTitle", mode (tries, time attack), limit, environment,
//   difficulty ("HotseatDifficultyPrefix"..), order; goes on to 0x3a (HotSeatPlayersScreen). Was
//   Unk_ov003_0211b498.
struct HotSeatSetupScreen : FrontEndScreen {
    Unk_Ptr<Unk_0208f1e8> unk_58;  // the game mode (0 tries, 1 time attack)
    Unk_Ptr<Unk_0208f1e8> unk_5C;  // the time limit
    Unk_Ptr<Unk_0208f1e8> unk_60;  // the tries
    Unk_Ptr<Unk_0208f1e8> unk_64;  // the environment
    Unk_Ptr<Unk_0208f1e8> unk_68;  // the difficulty
    Unk_Ptr<Unk_0208f1e8> unk_6C;  // the order of the tracks (0 sorted, 1 random, 2 select)
    s32 unk_70[7];                 // the difficulty of each of unk_68's choices
    s32 unk_8C;                    // how many unk_70 holds
    s32 unk_90;                    // unk_6C's last choice

    HotSeatSetupScreen();
    virtual ~HotSeatSetupScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "Frontend/Screen/HotSeatTopBG"; }
    virtual const char* bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }
    // REVISIT: a slot of its own (no other class of overlay 3 has a 16th); nothing is known to call it.
    virtual s32 vf15() { return 0; }

    void func_0211a4d4(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

// the choice nodes' heights
static const fx32 s_ys[5] = {FX32_CONST(12), FX32_CONST(41), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

// A player's name in the profile.
// REVISIT: the u32 index keeps vf3's loop from strength-reducing the address (as src/unk_ov003_02117010.cpp).
static inline char* Unk_ov003_0211a4b4_name(Unk_020b00a4* p, u32 i) {
    return p->unk_38[i];
}

HotSeatSetupScreen::HotSeatSetupScreen() : FrontEndScreen(0x39), unk_90(0) {}

HotSeatSetupScreen::~HotSeatSetupScreen() {}

void HotSeatSetupScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    if (arg != 0x3a) {
        unk_58->func_0208ea54(1);
        unk_5C->func_0208ea54(2);
        unk_60->func_0208ea54(4);
        unk_64->func_0208ea54(0);
        unk_68->func_0208ea54(unk_68->unk_94.size() > 1);
        unk_6C->func_0208ea54(1);
        // REVISIT: i declared before the profile for the ROM's registers (the profile r4, i r5).
        int i;
        SaveTables* q = saveTables;
        Unk_020b00a4* p = (Unk_020b00a4*)q->tables[q->profile * 3].table;
        func_020af8cc(p, 0, p->unk_2D);
        for (i = 1; i < 8; i++) {
            char name[12];
            if (*(u8*)Unk_ov003_0211a4b4_name(p, i) == 0) {
                Unk_020ffbe0* t = data_020ffbe0;
                func_0208a344(name, sizeof(name), func_0208a4a4(t, func_0208a4c8(t, "HotseatDefault")), i + 1);
                func_020af8cc(p, i, name);
            }
        }
        return;
    }
    Unk_027e0c00* o = data_027e0c00;
    BOOL tries = func_ov003_0211bd20(o) != 5;
    unk_58->func_0208ea54(tries);
    fx32 limit = FX_Div(func_ov003_0211bce0(o), FX32_CONST(60));
    unk_5C->func_0208ea54((limit >> FX32_SHIFT) - 1);
    unk_60->func_0208ea54(func_ov003_0211bcd0(o) - 1);
    unk_64->func_0208ea54(func_ov003_0211bd10(o));
    unk_68->func_0208ea54(0);
    for (int i = 0; i < unk_8C; i++) {
        if (unk_70[i] == func_ov003_0211bd00(o)) {
            unk_68->func_0208ea54(i);
            break;
        }
    }
    unk_6C->func_0208ea54(func_ov003_0211bcf0(o));
}

void HotSeatSetupScreen::leave(int arg) {
    Unk_027e0c00* o = data_027e0c00;
    if (unk_58->unk_A0 == 0) {
        func_ov003_0211bd28(o, 5);
    } else {
        func_ov003_0211bd28(o, 4);
    }
    switch (unk_60->unk_A0) {
    case 0:
        func_ov003_0211bcd8(o, 1);
        break;
    case 1:
        func_ov003_0211bcd8(o, 2);
        break;
    case 2:
        func_ov003_0211bcd8(o, 3);
        break;
    case 3:
        func_ov003_0211bcd8(o, 4);
        break;
    case 4:
        func_ov003_0211bcd8(o, 5);
        break;
    case 5:
        func_ov003_0211bcd8(o, 6);
        break;
    case 6:
        func_ov003_0211bcd8(o, 7);
        break;
    case 7:
        func_ov003_0211bcd8(o, 8);
        break;
    case 8:
        func_ov003_0211bcd8(o, 9);
        break;
    case 9:
        func_ov003_0211bcd8(o, 10);
        break;
    }
    switch (unk_5C->unk_A0) {
    case 0:
        func_ov003_0211bce8(o, FX32_CONST(60));
        break;
    case 1:
        func_ov003_0211bce8(o, FX32_CONST(120));
        break;
    case 2:
        func_ov003_0211bce8(o, FX32_CONST(180));
        break;
    case 3:
        func_ov003_0211bce8(o, FX32_CONST(240));
        break;
    case 4:
        func_ov003_0211bce8(o, FX32_CONST(300));
        break;
    case 5:
        func_ov003_0211bce8(o, FX32_CONST(360));
        break;
    }
    switch (unk_64->unk_A0) {
    case 0:
        func_ov003_0211bd18(o, 0);
        break;
    case 1:
        func_ov003_0211bd18(o, 1);
        break;
    case 2:
        func_ov003_0211bd18(o, 2);
        break;
    }
    func_ov003_0211bd08(o, unk_70[unk_68->unk_A0]);
    switch (unk_6C->unk_A0) {
    case 0:
        func_ov003_0211bcf8(o, 0);
        break;
    case 1:
        func_ov003_0211bcf8(o, 1);
        break;
    case 2:
        func_ov003_0211bcf8(o, 2);
        break;
    }
    if (unk_6C->unk_A0 == 0) {
        func_ov003_0211bcc0(o, 5);
        for (int i = 0; i < 5; i++) {
            func_ov003_0211bca8(o, i, i);
        }
    } else if (unk_6C->unk_A0 == 1) {
        func_ov003_0211bcc0(o, 5);
        for (int i = 0; i < 5; i++) {
            s32 r = data_020f35e0->unk_20.func_0205d2ac() & 0x7fff;
            if (func_ov003_0211bd00(o) == 6) {
                Unk_02042720* t = data_020ffdc8;
                s32 n = t->func_020d1ad8();
                Unk_02093828 rec;
                r %= n;
                t->func_020d199c(r, &rec);
                if (rec.func_020936dc()) {
                    func_ov003_0211bca8(o, i, r);
                } else {
                    i--;
                }
            } else {
                r %= 5;
                BOOL found = FALSE;
                for (int j = 0; j < i; j++) {
                    if (r == func_ov003_0211bcb4(o, j)) {
                        found = TRUE;
                    }
                }
                if (!found) {
                    func_ov003_0211bca8(o, i, r);
                } else {
                    i--;
                }
            }
        }
    }
    FrontEndScreen::leave(arg);
}

void HotSeatSetupScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "HotseatMenuTitle");
    a.ptr->func_0209073c(func_0208f868(title.get()));

    unk_58 = new Unk_0208f1e8(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    unk_58->func_0208f024("HotseatGameModePrefix");
    unk_58->func_0208ef8c("HotseatGameModeTries");
    unk_58->func_0208ef8c("HotseatGameModeTimeAttack");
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

    unk_60 = new Unk_0208f1e8(FX32_CONST(128), s_ys[1], FX32_CONST(240), 2, 6, 0, FX32_CONST(128));
    unk_60->func_0208f024("HotseatTryLimitPrefix");
    unk_60->func_0208ef8c("HotseatTryLimit_1");
    unk_60->func_0208ef8c("HotseatTryLimit_2");
    unk_60->func_0208ef8c("HotseatTryLimit_3");
    unk_60->func_0208ef8c("HotseatTryLimit_4");
    unk_60->func_0208ef8c("HotseatTryLimit_5");
    unk_60->func_0208ef8c("HotseatTryLimit_6");
    unk_60->func_0208ef8c("HotseatTryLimit_7");
    unk_60->func_0208ef8c("HotseatTryLimit_8");
    unk_60->func_0208ef8c("HotseatTryLimit_9");
    unk_60->func_0208ef8c("HotseatTryLimit_10");
    b.ptr->func_0209073c(func_020c4198(unk_60.ptr));

    unk_64 = new Unk_0208f1e8(FX32_CONST(128), s_ys[2], FX32_CONST(240), 3, 3, 0, FX32_CONST(128));
    unk_64->func_0208f024("HotseatEnvironmentPrefix");
    unk_64->func_0208ef8c("HotseatEnvironmentStadium");
    unk_64->func_0208ef8c("HotseatEnvironmentDesert");
    unk_64->func_0208ef8c("HotseatEnvironmentRally");
    b.ptr->func_0209073c(func_020c4198(unk_64.ptr));

    func_0211a4d4(a, b);

    unk_6C = new Unk_0208f1e8(FX32_CONST(128), s_ys[4], FX32_CONST(240), 5, 3, 0, FX32_CONST(128));
    unk_6C->func_0208f024("HotseatOrderPrefix");
    unk_6C->func_0208ef8c("HotseatOrderSorted");
    unk_6C->func_0208ef8c("HotseatOrderRandom");
    unk_6C->func_0208ef8c("HotseatOrderSelect");
    b.ptr->func_0209073c(func_020c4198(unk_6C.ptr));

    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 23));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 25));
}

void HotSeatSetupScreen::updateScreen(int arg) {
    s32 mode = unk_58->unk_A0;
    if (mode == 0) {
        unk_5C->func_0208c4d8(0);
        unk_60->func_0208c4d8(1);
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
        goTo(0x3a, 0, 0, 0, 1);
        break;
    case 1001:
        goTo(0x34, 0, 0, 0, 1);
        break;
    }
    func_ov003_02111908(this);
}

void HotSeatSetupScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_58 = (Unk_0208f1e8*)0;
    unk_5C = (Unk_0208f1e8*)0;
    unk_60 = (Unk_0208f1e8*)0;
    unk_64 = (Unk_0208f1e8*)0;
    unk_68 = (Unk_0208f1e8*)0;
    unk_6C = (Unk_0208f1e8*)0;
}

void HotSeatSetupScreen::func_0211a4d4(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Progression* g = progression;
    unk_8C = 0;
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
    b.ptr->func_0209073c(func_020c4198(unk_68.ptr));
}
