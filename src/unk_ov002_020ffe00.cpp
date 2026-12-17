// Overlay 2, 0x020ffe00..0x021019d8 (.text), 0x0212c740..0x0212c870 (.data): one translation unit, all ARM code.
//
// Unk_ov002_0210199c, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x50), derived from
// MenuScreen (src/unk_020bb914.h): the pause screen. Its items depend on the game mode (data_020ffc58->unk_10):
// "ResumeMsg", "RetireMsg", "DropOutMsg", "RestartRaceMsg", "EditorMsg", "ChangeTrackMsg", "SkipTrackMsg",
// "QuitMsg" (which asks "QuitConfirmMsg" on screen 0x51 first). In a network race (data_020f3618->unk_B7) the
// players' pauses are kept in step. The functions come in the reverse of their order here, after the destructor's
// copies. See docs/2026-12-10_object_ov002_020ffe00_notes.md. Names are placeholders except where the code shows
// what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_020ffc58.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042aa4.h"
#include "unk_020f35d0.h"
#include "unk_020935ac.h"
#include "unk_020f35ec.h"
#include "unk_020ffc44.h"
#include "unk_020e54c0.h"
#include "unk_020ded30.h"
#include "unk_02046e5c.h"
#include "unk_0203df5c.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's singleton data_ov002_0212e5bc (0x318 bytes, constructor 0x02119484), as src/unk_020bdbf0.cpp has it.
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// Overlay 2's race object data_ov002_0212e598; nothing of it is read here.
struct Unk_ov002_0212e598;

// data_020ffca4 (0x48 bytes, constructor 0x020a79ac), as src/unk_020bdbf0.cpp has it.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// Two of the classes 0x02042b70 creates (src/unk_02042a10.cpp): only the functions this file calls.
struct Unk_020a85ec {
    void func_020a7a5c();
};
struct Unk_020b39f4 {
    void func_020b28b8();
};

// The object of index 0x56 (one of the classes 0x02042b70 creates); only the two bytes used here are known.
// REVISIT: src/unk_020bdbf0.cpp has the same class as Unk_020bdbf0_56 (unk_E6 only); not joined in a header.
struct Unk_ov002_0210199c_56 {
    u8 unk_00[0xe5];
    u8 unk_E5;
    u8 unk_E6;
};

struct Unk_020ffcac;

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_020a79ac* data_020ffca4;
extern Unk_020ffcac* data_020ffcac;
extern Unk_020f35d8* data_020f35d8;

BOOL func_02093b8c(Unk_020ffc58* p);
void func_020a76c8(Unk_020a79ac* p);
void func_0203da28(Unk_020f35d0* p, s32 id);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
// REVISIT: as in src/unk_020bdbf0.cpp (src/unk_0208a960.h, Unk_ptrFrom); its real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);

void func_020bd640(u8 a);
void func_020bd664(u8 a, u8 b);
u8 func_020bd698();
void func_020bd6c0(const char* s);
void func_020bd6f4(u8 a);
void func_020bd718(const char* s);
void func_020bd744(u8 a);

void func_ov002_02115c18(Unk_ov002_0212e598* p);
void func_ov002_02115bac(Unk_ov002_0212e598* p);
void func_ov002_021144d8(Unk_ov002_0212e598* p, int a);
void func_ov002_0211b66c(Unk_0212e5c0* p);
void func_ov002_0211b3b0(Unk_0212e5c0* p);
void func_ov002_0211b50c(Unk_0212e5c0* p);
void func_ov002_0211b320(Unk_0212e5c0* p);
void func_ov002_0211b860(Unk_0212e5c0* p);
void func_ov002_0211ab18(Unk_0212e5c0* p, int a, int b, int c);
void func_ov002_02116eb4(Unk_ov002_02119484* p, int a);
void func_ov002_02116ee4(Unk_ov002_02119484* p, int a);
}

// ---- the unit ----

struct Unk_ov002_0210199c : MenuScreen {
    u32 unk_B4;  // the item chosen (vf9)
    u8 unk_B8;   // from the object of index 0x56 (mode 7)
    u8 unk_B9;   // set by vf10
    u8 unk_BA;   // data_ov002_0212e5c0's 0x6f0 and 0x6f1 when the screen opened
    u8 unk_BB;
    u8 unk_BC;
    u8 unk_BD;  // the network game was left

    Unk_ov002_0210199c();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_020ced8c.cpp.
    virtual ~Unk_ov002_0210199c() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual BOOL onBack();
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    void func_ov002_020ffe90();
    void func_ov002_020fff9c();
    void func_ov002_02100268();
    void func_ov002_021004ac(u32 i);
    void func_ov002_02100884(u32 i);

    // Leaves the pause screen for screen `next` (0x020935ac).
    // EVIDENCE: exitPause: renamed so as not to hide GameState::leave (vf5), the slot's new name. Was leave.
    void exitPause(s32 next) {
        if (prevScreen == 0x56) {
            stateMachine->getState(prevScreen)->leave(5);
        }
        data_020f35d0->unk_2C[1] = 1;
        func_020935ac(0, next, 1);
    }

    // FALSE while another player's pause is still on (a network race).
    BOOL ready() {
        BOOL ok = TRUE;
        Unk_020f3618* g = data_020f3618;
        if (g->unk_B7) {
            if (unk_BC || !g->unk_B4) {
                g->func_020410d0();
            } else {
                ok = FALSE;
            }
        }
        return ok;
    }
};

Unk_ov002_0210199c::Unk_ov002_0210199c() : MenuScreen(0x50) {
    unk_B4 = 0;
    unk_B9 = 0;
    unk_BA = 0;
    unk_BB = 0;
    unk_BD = 0;
}

void Unk_ov002_0210199c::enter(int arg) {
    data_020e54c4->vf78(1);
    unk_18 = 0;
    if (arg == 0x51) {
        if (func_020bd698()) {
            func_ov002_021004ac(unk_B4);
            return;
        }
    } else {
        Unk_0212e5c0* r = data_ov002_0212e5c0;
        unk_BA = r->unk_6F0;
        unk_BB = r->unk_6F1;
        func_ov002_0211b50c(r);
        func_ov002_0211b320(r);
        data_020e54c4->unk_04 = 1;
        if (data_ov002_0212e5bc == 0) {
            data_ov002_0212e5bc = new Unk_ov002_02119484();
        }
        func_ov002_02116eb4(data_ov002_0212e5bc, 30);
        if (data_020ffca4 == 0) {
            data_020ffca4 = new Unk_020a79ac();
        }
        func_020a76c8(data_020ffca4);
        if (data_020ffc58->unk_10 == 7) {
            unk_B8 = ((Unk_ov002_0210199c_56*)stateMachine->getState(0x56))->unk_E5;
            unk_18 = 1;
        }
        unk_BC = 0;
    }
    func_ov002_0211ab18(data_ov002_0212e5c0, 1, 0, 1);
    MenuScreen::enter(arg);
    unk_B4 = 0;
    unk_BD = 0;
    unk_B9 = 0;
}

void Unk_ov002_0210199c::leave(int arg) {
    if (arg == 0x51) {
        func_020bd718("PauseMsg");
        func_020bd744(1);
        func_020bd6c0("QuitConfirmMsg");
        func_020bd6f4(1);
        func_020bd640(0);
        BOOL restart = (prevScreen == 0x29 && unk_B4 == 1) || (prevScreen == 0x27 && unk_B4 == 1);
        func_020bd664(!restart, data_020ffc58->unk_10 == 7);
    } else {
        if (arg == 0x56) {
            func_ov002_0211ab18(data_ov002_0212e5c0, 0, 1, 0);
        } else {
            func_ov002_0211ab18(data_ov002_0212e5c0, 0, 0, 1);
        }
        data_020e54c4->unk_04 = 0;
        if (data_ov002_0212e5bc == 0) {
            data_ov002_0212e5bc = new Unk_ov002_02119484();
        }
        func_ov002_02116ee4(data_ov002_0212e5bc, 30);
    }
    MenuScreen::leave(arg);
    data_020e54c4->vf78(0);
}

void Unk_ov002_0210199c::updateScreen(int arg) {
    BOOL check;
    Unk_020f3618* g = data_020f3618;
    if (g->unk_B7) {
        g->func_02040f70(arg);
        g->func_02040f28(arg);
        func_ov002_0211b860(data_ov002_0212e5c0);
        if (!unk_BC && !g->unk_B4) {
            func_ov002_02100268();
            goTo(prevScreen, 0, 0, 0, 1);
        }
        if (!data_020ffc5c->func_02095484()) {
            func_02091a18(data_020ffc44, 63, 63, 246);
            func_0203da28(data_020f35d0, 0xc00);
            unk_BD = 1;
        }
        check = unk_BC;
    } else {
        check = TRUE;
    }
    if (unk_BD) {
        if (!data_020ffc44->unk_1D) {
            Unk_020f3618* g = data_020f3618;
            g->unk_B3 = 0;
            g->unk_B8 = 0;
            g->unk_B7 = 0;
            data_020ffc5c->func_020953c0(0);
            data_020f35d0->unk_2C[1] = 1;
            func_020935ac(0, 60, 1);
        }
        return;
    }
    MenuScreen::updateScreen(arg);
    if (check && (data_020e54c0->vf4(8) || data_020e54c0->vf4(2) || unk_B9)) {
        data_020f35d8->vf8(data_020ffc08->unk_24);
        func_ov002_02100268();
        goTo(prevScreen, 0, 0, 0, 1);
    }
    unk_B9 = 0;
}

void Unk_ov002_0210199c::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    Unk_0203fb84_T<Unk_0208e034> t = func_020acbd8(data_020ffcac, "PauseMsg");
    a.ptr->func_0209073c(func_0208f868(t.ptr));
    BOOL show = TRUE;
    Unk_020ffc58* s = data_020ffc58;
    if (data_020f3618->unk_B7 && !unk_BC) {
        show = FALSE;
    }
    if (show) {
        if (s->unk_10 != 7 && s->unk_10 != 6) {
            func_020b9428().ptr->func_0209073c(func_020acd98(data_020ffcac, 141));
        } else {
            func_020b9428().ptr->func_0209073c(func_020acd98(data_020ffcac, 25));
        }
    } else if (unk_28) {
        unk_28->func_0208c4d8(0);
    }
}

void Unk_ov002_0210199c::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    s32 resume;
    s32 next;
    Unk_020f3618* g = data_020f3618;
    if (g->unk_B7) {
        if (!g->unk_B4 || unk_BC) {
            resume = prevScreen;
            selected = 0;
            unk_BC = 1;
            g->func_020410e4();
        } else {
            selected = 2;
            unk_BC = 0;
            resume = 0x98;
        }
    }
    switch (data_020ffc58->unk_10) {
    case 2:
        items->push_back(Unk_020bb9d0("ResumeMsg", resume, 0, 0));
        items->push_back(Unk_020bb9d0("RetireMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 3;
        p->unk_18 = FX32_CONST(26);
        p->unk_1C = FX32_CONST(36);
        break;
    case 4:
    case 5:
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("DropOutMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 3;
        p->unk_18 = FX32_CONST(26);
        p->unk_1C = FX32_CONST(36);
        break;
    case 6:
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("EditorMsg", prevScreen, 0, 0));
        p->unk_10 = 3;
        p->unk_18 = FX32_CONST(26);
        p->unk_1C = FX32_CONST(36);
        break;
    case 7:
        if (unk_B8) {
            items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
            items->push_back(Unk_020bb9d0("RestartRaceMsg", prevScreen, 0, 0));
            items->push_back(Unk_020bb9d0("EditorMsg", prevScreen, 2, 0));
            items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 2, 0));
            items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 2, 0));
        } else {
            items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
            items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 2, 0));
            items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 2, 0));
        }
        p->unk_10 = 5;
        p->unk_18 = FX32_CONST(18);
        p->unk_1C = FX32_CONST(30);
        break;
    case 1:
        next = data_020ffc58->unk_28 == 6 ? 0x57 : 0x58;
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", next, 0, 0));
        items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 4;
        p->unk_18 = FX32_CONST(24);
        p->unk_1C = FX32_CONST(37);
        break;
    case 3:
        next = 0x98;
        if (func_02093b8c(data_020ffc58)) {
            next = 0x51;
        }
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", 0x58, 0, 0));
        items->push_back(Unk_020bb9d0("SkipTrackMsg", next, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 4;
        p->unk_18 = FX32_CONST(24);
        p->unk_1C = FX32_CONST(37);
        break;
    case 8:
    default:
        items->push_back(Unk_020bb9d0("ResumeMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("RestartRaceMsg", prevScreen, 0, 0));
        items->push_back(Unk_020bb9d0("ChangeTrackMsg", 0x51, 0, 0));
        items->push_back(Unk_020bb9d0("QuitMsg", 0x51, 0, 0));
        p->unk_10 = 4;
        p->unk_18 = FX32_CONST(24);
        p->unk_1C = FX32_CONST(37);
        break;
    }
}

BOOL Unk_ov002_0210199c::onItemChosen(u32 i) {
    unk_B4 = i;
    func_ov002_02100884(i);
    return 1;
}

BOOL Unk_ov002_0210199c::onBack() {
    unk_B9 = 1;
    return 0;
}

void Unk_ov002_0210199c::func_ov002_02100884(u32 i) {
    switch (data_020ffc58->unk_10) {
    case 2:
        if (i == 0) {
            func_ov002_02100268();
        }
        break;
    case 4:
    case 5:
        if (i == 0) {
            func_ov002_02100268();
        }
        break;
    case 6:
        if (i == 0) {
            func_ov002_02100268();
        } else if (i == 1) {
            func_ov002_020fff9c();
        } else if (i == 2) {
            ((Unk_ov002_0210199c_56*)stateMachine->getState(0x56))->unk_E6 = 1;
            goTo(0x56, 2, 0, 0, 1);
        }
        break;
    case 7:
        if (i == 0) {
            func_ov002_02100268();
        } else if (unk_B8 && i == 1) {
            func_ov002_020fff9c();
        } else if (unk_B8 && i == 2) {
            ((Unk_ov002_0210199c_56*)stateMachine->getState(0x56))->unk_E6 = 1;
            goTo(0x56, 2, 0, 0, 1);
        }
        break;
    case 8:
    default:
        if (i == 0) {
            func_ov002_02100268();
        } else if (i == 1) {
            func_ov002_020fff9c();
        }
        break;
    }
}

void Unk_ov002_0210199c::func_ov002_021004ac(u32 i) {
    switch (data_020ffc58->unk_10) {
    case 2:
        if (i == 1) {
            func_ov002_020ffe90();
        } else if (i == 2) {
            Unk_020f3618* g = data_020f3618;
            g->unk_B3 = 0;
            g->unk_B8 = 0;
            g->unk_B7 = 0;
            s32 next = 5;
            data_020ffc5c->func_020953c0(0);
            if (data_020f35ec->vf6()) {
                next = 63;
            }
            exitPause(next);
        }
        break;
    case 4:
    case 5:
        if (i == 1) {
            Unk_020b39f4* s = (Unk_020b39f4*)stateMachine->getState(0x29);
            if (s) {
                s->func_020b28b8();
            }
            func_ov002_02100268();
            stateMachine->setNextState(prevScreen);
        } else if (i == 2) {
            exitPause(5);
        }
        break;
    case 6:
        if (i == 3) {
            exitPause(5);
        }
        break;
    case 7:
        if (unk_B8) {
            if (i == 3) {
                func_ov002_020ffe90();
            } else if (i == 4) {
                exitPause(5);
            }
        } else {
            if (i == 1) {
                func_ov002_020ffe90();
            } else if (i == 2) {
                exitPause(5);
            }
        }
        break;
    case 3:
        if (i == 2) {
            data_020f35d0->unk_2C[1] = 1;
            func_020935ac(1, 0x59, 1);
        }
        if (i == 3) {
            exitPause(5);
        }
        break;
    case 8:
    default:
        if (i == 2) {
            func_ov002_020ffe90();
        } else if (i == 3) {
            exitPause(5);
        }
        break;
    }
}

void Unk_ov002_0210199c::func_ov002_02100268() {
    if (!ready()) {
        return;
    }
    if (func_020ba594().ptr) {
        func_020ba594().ptr->func_0209059c();
    }
    if (func_020b9428().ptr) {
        func_020b9428().ptr->func_0209059c();
    }
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    Unk_0212e5c0* r = data_ov002_0212e5c0;
    if (unk_BA) {
        func_ov002_0211b66c(r);
    }
    if (unk_BB) {
        func_ov002_0211b3b0(r);
    }
    unk_BC = 0;
}

void Unk_ov002_0210199c::func_ov002_020fff9c() {
    if (!ready()) {
        return;
    }
    func_ov002_02115c18(data_ov002_0212e598);
    func_ov002_021144d8(data_ov002_0212e598, 1);
    if (func_020ba594().ptr) {
        func_020ba594().ptr->func_0209059c();
    }
    if (func_020b9428().ptr) {
        func_020b9428().ptr->func_0209059c();
    }
    s32 mode = data_020ffc58->unk_10;
    if (mode == 1 || mode == 3) {
        if (data_020ffc58->unk_28 == 6) {
            Unk_0212e5c0* r = data_ov002_0212e5c0;
            func_ov002_0211b66c(r);
            func_ov002_0211b3b0(r);
            func_ov002_02115bac(data_ov002_0212e598);
        }
        return;
    }
    if (mode != 6) {
        func_ov002_02115bac(data_ov002_0212e598);
    }
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    Unk_0212e5c0* r = data_ov002_0212e5c0;
    if (unk_BA) {
        func_ov002_0211b66c(r);
    }
    if (unk_BB) {
        func_ov002_0211b3b0(r);
    }
}

void Unk_ov002_0210199c::func_ov002_020ffe90() {
    s32 next;
    Unk_020ffc58* s = data_020ffc58;
    s32 mode = s->unk_10;
    s32 kind = s->unk_28;
    switch (mode) {
    case 1:
        next = kind == 6 ? 104 : 100;
        break;
    case 7:
        next = 101;
        break;
    case 8:
        next = kind == 6 ? 104 : 102;
        break;
    case 2: {
        func_ov002_02100268();
        stateMachine->setNextState(prevScreen);
        Unk_020a85ec* r = (Unk_020a85ec*)stateMachine->getState(0x27);
        if (r) {
            r->func_020a7a5c();
        }
        return;
    }
    default:
        next = 5;
        break;
    }
    exitPause(next);
}

const char* Unk_ov002_0210199c::topScreenBackground() {
    return data_020ffc58->unk_10 == 6 ? "Editor/Screen/PauseTopBG" : 0;
}

const char* Unk_ov002_0210199c::topScreenPalette() {
    return data_020ffc58->unk_10 == 6 ? "Editor/Screen/help_all" : 0;
}
