// Overlay 3, 0x020ffe00..0x021004ac (.text), 0x021217ec..0x02121800 (.rodata), 0x02121c60..0x02121d48 (.data): one
// translation unit, Thumb code but the copies of the inline functions (ARM). The first unit of overlay 3 built from
// source (docs/2026-12-10_overlays_survey.md).
//
// MultiplayerChallengeSelectScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x45), derived from
// FrontEndScreen (src/unk_ov003_0211fbb0.h): the hot seat's challenge screen ("MultiplayerChallengeSelectMenuTitle").
// Its vf8 makes five choice nodes (Unk_0208f1e8, "MultiplayerChallengeItemTitle"), each listing the challenges: with
// the menu state's mode 6 (func_ov003_0211bd00) the names of the records of data_020ffdc8 whose func_020936dc is true,
// else func_ov003_02102278's count of names made by func_ov003_021021c4; nodes 1..4 also have
// "MultiplayerChallengeNone" after them. Key 1000 (vf7) confirms (screen 0x5b), 1001 goes back; vf5 then writes the
// chosen challenges to the menu state (and, in a network game, unk_58, to data_020f3618). The functions come in the
// reverse of their order here, after the copies of the inline functions (D1, vf10, vf11, D0); the last one is the
// copy of Unk_Ptr's default constructor that the array's __cxa_vec_ctor takes.
// See docs/2026-12-10_object_ov003_020ffe00_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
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

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bca8(Unk_027e0c00* o, int i, s32 v);
void func_ov003_0211bcc0(Unk_027e0c00* o, int n);
s32 func_ov003_0211bd00(Unk_027e0c00* o);
s32 func_ov003_0211bd10(Unk_027e0c00* o);
s32 func_ov003_0211bd20(Unk_027e0c00* o);

// the records screen's (overlay 3, Thumb): how many challenges a mode has, and the name of one
s32 func_ov003_02102278(s32 a, s32 mode);
void func_ov003_021021c4(char* buf, int size, s32 a, s32 mode, int i, s32 c);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}
// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp).
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: MultiplayerChallengeSelectScreen: screen 0x45, the challenges of a multiplayer (hot seat / network)
//   game: title string "MultiplayerChallengeSelectMenuTitle", item nodes
//   "MultiplayerChallengeItemTitle"/"MultiplayerChallengeNone"; the setups 0x37/0x39 and the player count 0x3a lead
//   to it when the order is "select"; leave writes the chosen challenges to the menu state. Was Unk_ov003_02100468.
struct MultiplayerChallengeSelectScreen : FrontEndScreen {
    u8 unk_58;   // a network game (vf3's argument 0x37)
    u8 unk_59;   // confirmed (key 1000)
    s32 unk_5C;  // how many challenges the nodes list
    u32 unk_60;  // data_020ffc5c's func_02095428 when vf3 ran
    Unk_Ptr<Unk_0208f1e8> unk_64[5];

    MultiplayerChallengeSelectScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~MultiplayerChallengeSelectScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "Frontend/Screen/HotSeatTopBG"; }
    virtual const char* bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }

    void func_020ffe98(Unk_Ptr<Unk_0208f1e8> node);
    void func_020fff60(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    s32 func_021002e0(u32 n);
};

#include <nitro/codereset.h>

MultiplayerChallengeSelectScreen::MultiplayerChallengeSelectScreen() : FrontEndScreen(0x45), unk_58(0) {}

void MultiplayerChallengeSelectScreen::enter(int arg) {
    unk_58 = arg == 0x37;
    if (unk_58 != 0) {
        unk_60 = data_020ffc5c->func_02095428();
    } else {
        unk_60 = 0;
    }
    FrontEndScreen::enter(arg);
}

void MultiplayerChallengeSelectScreen::leave(int arg) {
    if (unk_59 != 0) {
        Unk_020f3618_8DC* s;
        Unk_027e0c00* o = data_027e0c00;
        Unk_020f3618* g = data_020f3618;
        s = &g->unk_8DC;
        int n = 0;
        for (int i = 0; i < 5; i++) {
            if (unk_58 != 0) {
                s->unk_06[i] = -1;
            }
            if (unk_5C != unk_64[i]->unk_A0) {
                s32 v = func_021002e0(unk_64[i]->unk_A0);
                func_ov003_0211bca8(o, n, v);
                if (unk_58 != 0) {
                    s->unk_06[n] = v;
                }
                n++;
            }
        }
        func_ov003_0211bcc0(o, n);
        if (unk_58 != 0) {
            g->func_0204006c();
        }
    }
    FrontEndScreen::leave(arg);
}

s32 MultiplayerChallengeSelectScreen::func_021002e0(u32 n) {
    Unk_02042720* s = data_020ffdc8;
    Unk_027e0c00* o = data_027e0c00;
    if (func_ov003_0211bd00(o) == 6) {
        u32 k = 0;
        Unk_02093828 rec;
        for (int i = 0; i < s->func_020d1ad8(); i++) {
            s->func_020d199c(i, &rec);
            if (rec.func_020936dc()) {
                if (n == k) {
                    return i;
                }
                k++;
            }
        }
    } else {
        s32 count = func_ov003_02102278(func_ov003_0211bd20(o), func_ov003_0211bd00(o));
        u32 k = 0;
        for (int i = 0; i < count; i++) {
            if (k == n) {
                return i;
            }
            k++;
        }
    }
    return -1;
}

void MultiplayerChallengeSelectScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    if (unk_58 != 0 && (!data_020ffc5c->func_02095484() || unk_60 != data_020ffc5c->func_02095428())) {
        data_020ffc5c->func_020953c0(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    switch (key) {
    case 1000:
        unk_59 = 1;
        goTo(0x5b, 2, 0, 0, 1);
        break;
    case 1001:
        unk_59 = 0;
        goTo(prevScreen, 0, 0, 0, 1);
        break;
    }
    func_ov003_02111908(this);
}

void MultiplayerChallengeSelectScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "MultiplayerChallengeSelectMenuTitle"));
    func_020fff60(a, b);
    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 23));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 25));
}

void MultiplayerChallengeSelectScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    for (int i = 0; i < 5; i++) {
        unk_64[i] = (Unk_0208f1e8*)0;
    }
}

static const fx32 s_ys[5] = {FX32_CONST(8), FX32_CONST(38), FX32_CONST(68), FX32_CONST(98), FX32_CONST(128)};

void MultiplayerChallengeSelectScreen::func_020fff60(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    for (int i = 0; i < 5; i++) {
        unk_64[i] = new Unk_0208f1e8(0x80000, s_ys[i], 0xf0000, i, 7, 0, 0x80000);
        unk_64[i]->func_0208f024("MultiplayerChallengeItemTitle");
        func_020ffe98(unk_64[i]);
        if (i != 0) {
            unk_64[i]->func_0208ef8c("MultiplayerChallengeNone");
        }
        if (i < unk_5C) {
            unk_64[i]->func_0208ea54(i);
        } else {
            unk_64[i]->func_0208ea54(unk_5C);
        }
        b.ptr->func_0209073c(func_020c4198(unk_64[i].ptr));
    }
}

void MultiplayerChallengeSelectScreen::func_020ffe98(Unk_Ptr<Unk_0208f1e8> node) {
    Unk_02042720* s = data_020ffdc8;
    Unk_027e0c00* o = data_027e0c00;
    if (func_ov003_0211bd00(o) == 6) {
        s32 n = 0;
        Unk_02093828 rec;
        for (int i = 0; i < s->func_020d1ad8(); i++) {
            s->func_020d199c(i, &rec);
            if (rec.func_020936dc()) {
                node.ptr->func_0208eeec(rec.unk_14);
                n++;
            }
        }
        unk_5C = n;
    } else {
        s32 count = func_ov003_02102278(func_ov003_0211bd20(o), func_ov003_0211bd00(o));
        s32 n = 0;
        char name[32];
        for (int i = 0; i < count; i++) {
            func_ov003_021021c4(name, 30, func_ov003_0211bd20(o), func_ov003_0211bd00(o), i, func_ov003_0211bd10(o));
            node.ptr->func_0208eeec(name);
            n++;
        }
        unk_5C = n;
    }
}
