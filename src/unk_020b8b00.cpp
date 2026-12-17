// Notes: docs/2026-12-08_object_020b8b00_notes.md.
//
// 0x020b8b00..0x020bc444 (.text), .rodata 0x020db554..0x020db574, .data 0x020e3124..0x020e324c, .bss
// 0x020ffd24..0x020ffd2c, __sinit 0x020d41e8: the object of the
// base screen class MenuScreen (src/unk_020bb914.h). Its small virtual functions are ARM copies at the start, then
// its own functions (Thumb, with ARM getters) in the reverse of their order here, then the std::vector copies of its
// two vectors (0x020bba1c..0x020bc444).
// Names are placeholders except where the code shows what a thing is.
#define UNK_020BB914_OWN 1
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_0203df5c.h"
#include "unk_020578d4.h"
#include "unk_02047bfc.h"
#include "unk_0208a960.h"
#include "unk_02042750.h"
#include "unk_020f35d0.h"
#include "unk_020ffc44.h"
#include "unk_020ffc58.h"
#include "unk_02042aa4.h"
#include "unk_020935ac.h"
#include "unk_020ffbe0.h"
#include "unk_02046e5c.h"

struct Unk_020bb9d0;

struct Unk_020bb914_70;  // the second vector's element (src/unk_020bb914.h)

// REVISIT: the full layout, only for this object (src/unk_020bb914.h keeps byte arrays for the derived files).
#define UNK_020BB914_OWN_FIELDS                                                                                      \
    Unk_Ptr<Unk_0208e034> unk_1C;                                                                                    \
    Unk_Ptr<Unk_0208e034> unk_20;                                                                                    \
    Unk_Ptr<Unk_0208e034> unk_24; /* the race result screens hide them (0x0208c4d8) */                               \
    Unk_Ptr<Unk_0208e034> unk_28;                                                                                    \
    Unk_020bb914_15 unk_2C;                                                                                          \
    std::vector<Unk_020bb9d0> unk_64;                                                                                \
    std::vector<Unk_020bb914_70> unk_70;                                                                             \
    u8 unk_7C;                                                                                                       \
    Unk_Ptr<Unk_02090a08> unk_80;                                                                                    \
    Unk_Ptr<Unk_02090a08> unk_84;                                                                                    \
    Unk_0203fb84_T<Unk_02047bfc> unk_88;                                                                             \
    Unk_0203fb84_T<Unk_02047bfc> unk_8C;                                                                             \
    u32 unk_90;                                                                                                      \
    u32 unk_94;                                                                                                      \
    u8 unk_98;                                                                                                       \
    s32 unk_9C;                                                                                                      \
    u32 unk_A0;                                                                                                      \
    u8 unk_A4;                                                                                                       \
    s32 unk_A8;                                                                                                      \
    s32 unk_AC;                                                                                                      \
    Unk_0203fb84_T<Unk_02057d90> unk_B0;                                                                             \
                                                                                                                     \
    void freeBackgrounds();                                                                                            \
    void makeBackgrounds(int side);                                                                                    \
    void func_020b952c(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);                                            \
    Unk_020bb914_70 makeItemNode(u32 i, const Unk_Vec2* pos);                                                       \
    void func_020b8c88(Unk_020bb914_70* r, u32 i);

#include "unk_020bb914.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e598 {
    u8 unk_00[8];
    s32 unk_08;
};

struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_020f35e0* data_020f35e0;

void func_ov002_02116eb4(Unk_ov002_02119484* p, s32 id);
void func_0203da28(Unk_020f35d0* p, s32 id);
void func_0203dae4(Unk_020f35d0* p);
void func_0209763c(s32 a, s32 b, s32 c, s32 d);

struct Unk_020ffcac;
extern Unk_020ffcac* data_020ffcac;
Unk_0208e034* func_020acb1c(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020accc0(Unk_020ffcac* p, int i);
Unk_0208e034* func_020accf4(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
void func_02090c38(Unk_0208b3b8* g, const Unk_02091090_Entry* e);
void func_020b8be4(MenuScreen* p);
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: a guess at a helper; its copies are with the vector's (0x020bba1c, 0x020bba3c).
template <class T>
void Unk_freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

// The colours func_020b8be4 cycles through (.rodata 0x020db554).
static const u16 data_020db554[16] = {0x7c00, 0x7c80, 0x7d00, 0x7d80, 0x7e00, 0x7e80, 0x7f00, 0x7f80,
                                      0x7fe0, 0x7f80, 0x7f00, 0x7e80, 0x7e00, 0x7d80, 0x7d00, 0x7c80};

// The place of a row's kind 130 node (func_020b8c88); built by the file's __sinit (0x020d41e8).
static Unk_Vec2 data_020ffd24(-0x1bfff, 0x1000);

// The text of a name.
static inline const char* Unk_textOf(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

Unk_020bb9d0::Unk_020bb9d0(const char* name, s32 a, s32 b, u8 c)
    : unk_00(Unk_textOf(name)), unk_04((Unk_020bb9d0_04)a), unk_08(b), unk_0C(c),
      unk_10(-1), unk_14(0), unk_18(0), unk_28(0, 0), unk_30(0), unk_34(0, 0), unk_3C(0), unk_40(0, 0) {}

Unk_020bb9d0::Unk_020bb9d0(char* text, s32 a, s32 b, u8 c)
    : unk_00(text), unk_04((Unk_020bb9d0_04)a), unk_08(b), unk_0C(c), unk_10(-1), unk_14(0), unk_18(0), unk_28(0, 0),
      unk_30(0), unk_34(0, 0), unk_3C(0), unk_40(0, 0) {}

MenuScreen::MenuScreen(u32 index)
    : GameState(index, 2), selected(0), prevScreen(0x98), unk_18(0), unk_19(0), unk_1A(0), unk_1B(0), unk_7C(0),
      unk_94(0), unk_98(0), unk_9C(0x98), unk_A0(0), unk_A4(0) {}

MenuScreen::~MenuScreen() {}

void MenuScreen::load(u32 flags) {
    GameState::load(flags);
    if ((flags & 2) && unk_98) {
        makeBackgrounds(0);
        unk_80 = new Unk_02090a08();
        unk_84 = new Unk_02090a08();
        makeMenus(unk_80, unk_84);
    }
}

void MenuScreen::unload(u32 flags) {
    GameState::unload(flags);
    if ((flags & 2) && unk_98) {
        freeMenus(unk_80, unk_84);
        freeBackgrounds();
        unk_80 = (Unk_02090a08*)0;
        unk_84 = (Unk_02090a08*)0;
    }
}

void MenuScreen::enter(int arg) {
    if (arg != 81 && arg != 117) {
        prevScreen = arg;
    }
    if (unk_7C) {
        func_02091a58(data_020ffc44, 63, 63, 246);
    } else {
        func_02091a58(data_020ffc44, 1, 2, 0x4cd);
    }
    unk_B0 = data_020f35e0->func_0203dc64(0);
    if (arg == 86 || unk_18) {
        data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>(topScreenCells()), 1);
        data_020e54c4->vf72(Unk_020069b8_T<Unk_020f3610>(bottomScreenCells()), 0);
    }
    if (unk_98) {
        unk_80.ptr->func_02090508(unk_B0, 0);
        unk_84.ptr->func_02090508(unk_B0, 1);
    } else {
        s32 mode = data_020ffc58->unk_10;
        if (mode == 6 || mode == 7) {
            unk_19 = 1;
            makeBackgrounds(1);
            unk_84 = new Unk_02090a08(unk_B0, 0);
            unk_80 = new Unk_02090a08(unk_B0, 1);
        } else {
            unk_19 = 0;
            makeBackgrounds(0);
            unk_80 = new Unk_02090a08(unk_B0, 0);
            unk_84 = new Unk_02090a08(unk_B0, 1);
        }
        makeMenus(unk_80, unk_84);
    }
    unk_94 = 0;
    unk_9C = 0x98;
    unk_A8 = 0;
    unk_AC = 0;
}

void MenuScreen::leave(int arg) {
    if (unk_98) {
        unk_80.ptr->func_020900b4();
        unk_84.ptr->func_020900b4();
        unk_80.ptr->func_0209046c();
        unk_84.ptr->func_0209046c();
    } else {
        freeMenus(unk_80, unk_84);
        freeBackgrounds();
        unk_80 = (Unk_02090a08*)0;
        unk_84 = (Unk_02090a08*)0;
    }
    unk_64.clear();
    Unk_freeVector(unk_64);
    unk_70.clear();
    Unk_freeVector(unk_70);
    unk_1C = (Unk_0208e034*)0;
    unk_20 = (Unk_0208e034*)0;
    unk_24 = (Unk_0208e034*)0;
    unk_28 = (Unk_0208e034*)0;
    unk_B0 = (Unk_02057d90*)0;
    if (arg == 86) {
        data_020e54c4->vf73(0);
        data_020e54c4->vf73(1);
    }
}

#include <nitro/code32.h>
// Sets an element's second picture and a flag (ARM).
// REVISIT: not inlined in the ROM; auto_inline off keeps it out of line.
#pragma auto_inline off
void func_020baafc(Unk_02047bfc* e, const Unk_02047bfc::H& h) {
    e->unk_40 = h;
    e->unk_6D_4 = 1;
}
#pragma auto_inline reset
#include <nitro/codereset.h>

// EVIDENCE: makeBackgrounds: makes the BG elements named by bottomScreenBackground/Palette and
//   topScreenBackground/Palette (BG layers 6 and 2, swapped when side is 1). Was func_020ba8c8.
void MenuScreen::makeBackgrounds(int side) {
    if (unk_88.ptr == 0 && bottomScreenBackground() && bottomScreenPalette()) {
        Unk_02047bfc::H h;
        unk_88 = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H(bottomScreenBackground()));
        func_020baafc(unk_88.ptr, Unk_02047bfc::H(bottomScreenPalette()));
        if (side == 0) {
            unk_88.ptr->unk_34 = 6;
        } else {
            unk_88.ptr->unk_34 = 2;
        }
        unk_88.ptr->func_02070a04(0, 1);
        unk_88.ptr->unk_10 = 1;
        unk_B0.ptr->func_02057ba4(unk_88.ptr);
    }
    if (unk_8C.ptr == 0 && topScreenBackground() && topScreenPalette()) {
        Unk_02047bfc::H h;
        unk_8C = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H(topScreenBackground()));
        func_020baafc(unk_8C.ptr, Unk_02047bfc::H(topScreenPalette()));
        if (side == 0) {
            unk_8C.ptr->unk_34 = 2;
        } else {
            unk_8C.ptr->unk_34 = 6;
        }
        unk_8C.ptr->func_02070a04(0, 1);
        unk_8C.ptr->unk_10 = 1;
        unk_B0.ptr->func_02057ba4(unk_8C.ptr);
    }
}

// EVIDENCE: freeBackgrounds: takes the two BG elements out of the layer. Was func_020ba7d4.
void MenuScreen::freeBackgrounds() {
    Unk_0203fb84_T<Unk_02057d90> layer = data_020f35e0->func_0203dc64(0);
    if (unk_88.ptr != 0) {
        layer.ptr->func_02057a10(unk_88.ptr);
    }
    unk_88 = (Unk_02047bfc*)0;
    if (unk_8C.ptr != 0) {
        layer.ptr->func_02057a10(unk_8C.ptr);
    }
    unk_8C = (Unk_02047bfc*)0;
}

// REVISIT: the save's track read first (a one-pass loop makes it a load the compiler places before the other side of
// the comparison; docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object").
static inline s32 Unk_020ffc58_getUnk20() {
    for (int i = 0; i < 1; i++) {
        return data_020ffc58->unk_20;
    }
    return 0;
}

void MenuScreen::update(int arg) {
    Unk_020f35d0* g = data_020f35d0;
    func_0203dae4(g);
    switch (unk_94) {
    case 0:
        updateScreen(arg);
        return;
    case 1:
        break;
    default:
        return;
    }
    unk_80.ptr->func_020901f8();
    unk_84.ptr->func_020901f8();
    // REVISIT: the two fades' "running" words (0x1C, 0x28) through the header's byte arrays.
    if (data_020ffc44->unk_1D != 0 || *(s32*)&g->unk_14[8] != 0 || *(s32*)&g->unk_20[8] != 0 ||
        unk_80.ptr->unk_08.ptr->func_0208c558() || unk_84.ptr->unk_08.ptr->func_0208c558()) {
        return;
    }
    switch (unk_A0) {
    case 0:
        stateMachine->setNextState(unk_9C);
        break;
    case 1: {
        // REVISIT: four flags set up front and cleared one after the other (an || chain gives other code).
        BOOL d = TRUE;
        BOOL c = TRUE;
        BOOL b = TRUE;
        BOOL a = TRUE;
        s32 mode;
        if (Unk_020ffc58_getUnk20() == data_ov002_0212e598->unk_08 && unk_9C != 89) {
            a = FALSE;
        }
        if (!a && unk_9C != 39) {
            b = FALSE;
        }
        if (!b && unk_9C != 86) {
            c = FALSE;
        }
        if (!c && unk_9C != 90) {
            d = FALSE;
        }
        data_020f35d0->unk_2C[1] = d;
        mode = 1;
        if (unk_9C == 62) {
            mode = 3;
            data_020f35d0->unk_2C[1] = 1;
        }
        if (unk_1A) {
            unk_1A = 0;
            func_0209763c(unk_9C, 1, 1, mode);
        } else {
            func_020935ac(mode, unk_9C, 1);
        }
        break;
    }
    case 2:
        data_020f35d0->unk_2C[1] = 1;
        if (unk_1A) {
            unk_1A = 0;
            func_0209763c(unk_9C, 1, 1, 0);
        } else {
            func_020935ac(0, unk_9C, 1);
        }
        break;
    }
}

void MenuScreen::goTo(u32 a, s32 b, s32 c, s32 d, s32 e) {
    if (b == 2) {
        func_02091a18(data_020ffc44, 63, 63, 246);
    } else if (b == 1) {
        func_02091a38(data_020ffc44, 63, 63, 246);
    }
    if (c != 0 || (b == 2 && d == 1 && (a == 86 || a == 90 || a == 39))) {
        if (data_ov002_0212e5bc == 0) {
            data_ov002_0212e5bc = new Unk_ov002_02119484();
        }
        func_ov002_02116eb4(data_ov002_0212e5bc, 0x333);
        func_0203da28(data_020f35d0, 0x333);
    }
    unk_9C = a;
    unk_A0 = d;
    unk_94 = 1;
}

// REVISIT: the number of a menu's selected node (-1: none); a helper for the temporary's place on the stack.
static inline s32 Unk_selectedOf(Unk_02090a08* m) {
    Unk_020ba574_Ptr<Unk_0208e034> p = m->func_020ba574();
    return p.ptr != 0 ? (s32)p.ptr->unk_08 : -1;
}

void MenuScreen::updateScreen(int arg) {
    func_020ba594().ptr->func_020901f8();
    Unk_Ptr<Unk_02090a08> t = func_020b9428();
    u32 old = selected;
    s32 sel = Unk_selectedOf(t.get());
    if (sel >= 0 && sel < unk_64.size()) {
        selected = sel;
    }
    s32 r = t->func_020901f8();
    switch (r) {
    case 1000:
        if (unk_64.size() == 0) {
            onConfirmNoItem();
        } else {
            Unk_020bb9d0* e = &unk_64[selected];
            if (e->unk_04 != 152) {
                if (!onItemChosen(selected)) {
                    break;
                }
                s32 kind = 0;
                if (e->unk_0C) {
                    switch (e->unk_04) {
                    case 5:
                    case 100:
                    case 101:
                    case 102:
                    case 104:
                        kind = 2;
                        break;
                    default:
                        kind = 1;
                        break;
                    }
                }
                goTo(e->unk_04, e->unk_08, 0, kind, 1);
                return;
            } else {
                onConfirmNoItem();
            }
        }
        break;
    case 1001:
        if (onBack()) {
            goTo(unk_2C.unk_04, unk_2C.unk_0C, 0, 0, 1);
        }
        break;
    case 1006:
        selected--;
        if ((s32)selected < 0) {
            selected = unk_64.size() - 1;
        }
        t->func_020900a8(selected);
        break;
    case 1007:
        selected++;
        if (selected >= unk_64.size()) {
            selected = 0;
        }
        t->func_020900a8(selected);
        break;
    default:
        if (r >= 0 && r < unk_64.size()) {
            chooseItem(r);
        } else {
            onButton(r);
        }
        break;
    }
    u32 n = unk_2C.unk_10;
    if (unk_64.size() > n) {
        BOOL moved = FALSE;
        fx32 step = (0x90000 - unk_2C.unk_18) / n;
        if (unk_2C.unk_1C != 0) {
            step = unk_2C.unk_1C;
        }
        if (sel == unk_70[n - 1].unk_00.ptr->unk_08 &&
            unk_70[unk_70.size() - 1].unk_00.ptr->unk_08 < unk_64.size() - 1) {
            func_020b9428().ptr->func_020905a8(unk_70[0].unk_00);
            for (u32 j = 1; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->unk_68 = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->unk_30.x;
                unk_70[j].unk_00.ptr->func_0208c7ec(unk_2C.unk_20 - w, unk_2C.unk_18 + (j - 1) * step, 4);
                unk_70[j - 1] = unk_70[j];
                unk_70[j - 1].unk_08.ptr->func_0208c4d8(1);
            }
            Unk_020bb914_70 e = makeItemNode(unk_70[unk_2C.unk_10 - 2].unk_00.ptr->unk_08 + 1,
                                              &Unk_Vec2(unk_2C.unk_20, unk_2C.unk_18 + (unk_2C.unk_10 - 1) * step));
            e.unk_08.ptr->func_0208c4d8(0);
            func_020b9428().ptr->func_0209073c(e.unk_00);
            unk_70[unk_2C.unk_10 - 1] = e;
            moved = TRUE;
        }
        s32 first = unk_70[0].unk_00.ptr->unk_08;
        if (sel == first && first > 0) {
            func_020b9428().ptr->func_020905a8(unk_70[unk_70.size() - 1].unk_00);
            for (int j = unk_70.size() - 2; j >= 0; j--) {
                unk_70[j].unk_00.ptr->unk_68 = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->unk_30.x;
                unk_70[j].unk_00.ptr->func_0208c7ec(unk_2C.unk_20 - w, unk_2C.unk_18 + (j + 1) * step, 4);
                unk_70[j + 1] = unk_70[j];
                unk_70[j + 1].unk_08.ptr->func_0208c4d8(1);
            }
            unk_70[unk_70.size() - 1].unk_08.ptr->func_0208c4d8(0);
            Unk_020bb914_70 e = makeItemNode(unk_70[1].unk_00.ptr->unk_08 - 1, &Unk_Vec2(unk_2C.unk_20, unk_2C.unk_18));
            func_020b9428().ptr->func_0209073c(e.unk_00);
            unk_70[0] = e;
            moved = TRUE;
        }
        if (moved) {
            s32 k = 0;
            for (u32 j = 0; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->unk_68 = k;
                k += 4;
            }
        }
    }
    if (old != selected) {
        updateScrollArrows();
        onSelectionChanged(selected);
    }
    func_020b8be4(this);
}

void MenuScreen::updateScrollArrows() {
    if (unk_1C.ptr != 0) {
        if (unk_70.size() != 0 && selected != 0) {
            func_02090c38(&unk_1C.ptr->unk_88[0], func_02091090(data_020ffc08, 38));
        } else {
            func_02090c38(&unk_1C.ptr->unk_88[0], func_02091090(data_020ffc08, 40));
        }
    }
    if (unk_20.ptr != 0) {
        if (unk_70.size() != 0 && selected < unk_64.size() - 1) {
            func_02090c38(&unk_20.ptr->unk_88[0], func_02091090(data_020ffc08, 39));
        } else {
            func_02090c38(&unk_20.ptr->unk_88[0], func_02091090(data_020ffc08, 41));
        }
    }
}

void MenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_2C.unk_00 = -1;
    unk_2C.unk_04 = 152;
    unk_2C.unk_08 = 0;
    unk_2C.unk_0C = 0;
    unk_2C.unk_10 = 4;
    unk_2C.unk_14 = 1;
    unk_2C.unk_18 = 0x14000;
    unk_2C.unk_1C = 0;
    unk_2C.unk_20 = 0xf7000;
    unk_2C.unk_28 = 0;
    unk_2C.unk_2C = 2;
    unk_2C.unk_30 = 0;
    unk_2C.unk_34 = 0;
    unk_2C.unk_24 = 1;
    unk_2C.unk_25 = 0;
    unk_64.clear();
    makeItems(&unk_64, &unk_2C);
    Unk_020ffbe0* t = data_020ffbe0;
    Unk_020ffc08* m;
    Unk_020ffcac* c = data_020ffcac;
    m = data_020ffc08;
    if (unk_2C.unk_00 != -1) {
        a.ptr->func_0209073c(func_020acb1c(c, func_0208a4a4(t, unk_2C.unk_00)));
    }
    if (unk_2C.unk_25) {
        unk_90 = 1;
    } else {
        unk_90 = 1;
        s32 maxH = 0;
        for (u32 i = 0; i < unk_64.size(); i++) {
            Unk_Ptr<Unk_0208fd8c> n = func_02090fa4(m, unk_64[i].unk_00, unk_2C.unk_30, unk_2C.unk_34, unk_90,
                                                    unk_2C.unk_2C, 1, 0xd0000);
            if (n.ptr->unk_30.y > maxH) {
                maxH = n.ptr->unk_30.y;
            }
        }
        BOOL big = maxH > func_020910a4(m, unk_90).ptr->unk_10 * 2;
        if (big) {
            unk_90 = 1;
        }
    }
    func_020b952c(a, b);
    onItemsMade();
    makeItemNodes(a, b);
    if (unk_70.size() != 0 && selected != 0) {
        unk_1C = func_020accf4(c, 38);
    } else {
        unk_1C = func_020accf4(c, 40);
    }
    unk_1C.ptr->func_0208c7bc(0x78000, 0x12000);
    unk_1C.ptr->unk_70 = m->unk_2C;
    b.ptr->func_0209073c(unk_1C);
    if (selected < unk_64.size() - 1 && unk_64.size() > unk_2C.unk_10) {
        unk_20 = func_020accc0(c, 39);
    } else {
        unk_20 = func_020accc0(c, 41);
    }
    unk_20.ptr->func_0208c7bc(0x78000, 0x94000);
    unk_20.ptr->unk_70 = m->unk_2C;
    b.ptr->func_0209073c(unk_20);
    if (unk_2C.unk_14 && unk_64.size() <= unk_2C.unk_10) {
        unk_1C.ptr->func_0208c4d8(0);
        unk_20.ptr->func_0208c4d8(0);
    }
    // REVISIT: the ROM passes copies (the fields' real type may differ from the parameters').
    b.ptr->func_0208fff8(Unk_Ptr<Unk_0208e034>(unk_1C));
    b.ptr->func_0208ff9c(Unk_Ptr<Unk_0208e034>(unk_20));
    selected = 0;
}

void MenuScreen::func_020b952c(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffcac* c = data_020ffcac;
    Unk_020ffc58* s = data_020ffc58;
    switch (s->unk_10) {
    case 6:
    case 7:
        if (unk_1B) {
            unk_24 = func_020acddc(c, 24);
        } else {
            unk_24 = func_020acddc(c, 23);
        }
        break;
    default:
        unk_24 = func_020acddc(c, 140);
        break;
    }
    b.ptr->func_0209073c(unk_24);
    if (unk_2C.unk_08 && unk_2C.unk_04 != 152) {
        switch (s->unk_10) {
        case 6:
        case 7:
            unk_28 = func_020acd98(c, 25);
            break;
        default:
            unk_28 = func_020acd98(c, 141);
            break;
        }
        b.ptr->func_0209073c(unk_28);
    }
}

// 0x020b9448 is std::vector<Unk_020bb9d0>::push_back: the derived classes' vf15 call it, and the link keeps this
// object's copy for all of them.
// REVISIT: nothing in this object's code in the ROM calls push_back, so this unused function stands in for whatever
// made the copy here (it places the copy and its helpers, 0x020b9448..0x020b9528, between the neighbours). The link
// drops it, as the ROM's link would have dropped an unused function of the original, so it is not in the ROM.
void func_020b9448_standin(Unk_020bb914_Items* items, const Unk_020bb9d0* item) {
    items->push_back(*item);
}


void MenuScreen::clearItems() {
    Unk_Ptr<Unk_02090a08> t = func_020b9428();
    for (u32 i = 0; i < unk_70.size(); i++) {
        t->func_020905a8(unk_70[i].unk_00);
        unk_70[i].unk_00 = 0;
        unk_70[i].unk_04 = 0;
        unk_70[i].unk_08 = 0;
    }
    unk_70.clear();
    unk_64.clear();
    selected = 0;
}

void MenuScreen::makeItemNodes(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    u32 n;
    fx32 y = unk_2C.unk_18;
    s32 k = 0;
    n = unk_2C.unk_10;
    if (unk_64.size() <= n) {
        n = unk_64.size();
    }
    unk_70.reserve(n);
    fx32 step = (0x90000 - unk_2C.unk_18) / unk_2C.unk_10;
    if (unk_2C.unk_1C != 0) {
        step = unk_2C.unk_1C;
    }
    for (u32 i = 0; i < n; i++) {
        Unk_Vec2 pos;
        pos.x = unk_2C.unk_20;
        pos.y = y;
        Unk_020bb914_70 r = makeItemNode(i, &pos);
        r.unk_00.ptr->unk_68 = k;
        b.ptr->func_0209073c(r.unk_00);
        unk_70.push_back(r);
        if (i == n - 1) {
            r.unk_08.ptr->func_0208c4d8(0);
        }
        y += step;
        k += 4;
    }
}

// EVIDENCE: makeItemNode: makes item i's node, text and sprites at pos (makeItemNodes and the scrolling in
//   updateScreen). Was func_020b8f50.
Unk_020bb914_70 MenuScreen::makeItemNode(u32 i, const Unk_Vec2* pos) {
    Unk_020bb914_70 r;
    Unk_020bb9d0* e = &unk_64[i];
    Unk_020ffc08* m = data_020ffc08;
    s32 h = func_020910a4(m, unk_90).ptr->unk_10;
    r.unk_04 = func_02090fa4(m, e->unk_00, 0, h / 2, unk_90, 0, 1, 0x100000);
    if (e->unk_04 == 152 || e->unk_04 == 149) {
        r.unk_04.ptr->func_0208c494(1);
    }
    s32 w = func_0208f868(r.unk_04.ptr).ptr->unk_30.x;
    r.unk_00 = new Unk_0208e034(pos->x - w, pos->y, w, h + 0x2000, i);
    r.unk_00.ptr->func_0208dda4(func_0208f868(r.unk_04.ptr));
    r.unk_00.ptr->unk_14 = 1;
    r.unk_00.ptr->unk_18 = 2;
    r.unk_00.ptr->unk_74 = m->unk_2C;
    r.unk_00.ptr->unk_70 = m->unk_24;
    r.unk_00.ptr->unk_52 = unk_64.size() <= unk_2C.unk_10 && unk_2C.unk_14 == 1;
    func_020b8c88(&r, i);
    return r;
}

void MenuScreen::func_020b8c88(Unk_020bb914_70* r, u32 i) {
    s32 half;
    fx32 y;
    fx32 x0;
    Unk_020ffc08* m = data_020ffc08;
    Unk_020bb9d0* e = &unk_64[i];
    half = func_020910a4(m, unk_90).ptr->unk_10 / 2;
    x0 = r->unk_00.ptr->unk_20.x;
    y = unk_2C.unk_1C - (unk_2C.unk_1C - func_020910a4(data_020ffc08, unk_90).ptr->unk_10) / 2 - 0x1000;
    s32 w = r->unk_00.ptr->unk_30.x;
    r->unk_08 = func_02090e0c(
        data_020ffc08, 148,
        Unk_Vec2((0x100000 - unk_2C.unk_20) + (w - (fx32)((func_02091090(data_020ffc08, 148)->unk_04 << 12) + 0.5)), y));
    r->unk_00.ptr->func_0208dda4(r->unk_08);
    r->unk_00.ptr->func_0208dda4(func_02090e0c(m, 130, data_020ffd24));
    if (e->unk_30 != 0) {
        r->unk_00.ptr->func_0208dda4(
            func_02090e0c(m, e->unk_30, Unk_Vec2(e->unk_34.x - r->unk_00.ptr->getPos().x, e->unk_34.y)));
    }
    if (e->unk_3C != 0) {
        r->unk_00.ptr->func_0208dda4(
            func_02090e0c(m, e->unk_3C, Unk_Vec2(e->unk_40.x - r->unk_00.ptr->getPos().x, e->unk_40.y)));
    }
    if (e->unk_18) {
        // REVISIT: released as Unk_0203fb84_T does (no reload), not as Unk_Ptr.
        Unk_0203fb84_T<Unk_0208fd8c> t =
            func_02090fa4(data_020ffc08, e->unk_19, e->unk_28.x - x0, half + e->unk_28.y, 1, 0, 1, 0x100000);
        if (e->unk_04 == 152 || e->unk_04 == 149) {
            t.ptr->func_0208c494(1);
        }
        r->unk_00.ptr->func_0208dda4(func_0208f868(t.ptr));
    }
}

// 0x020b8be4: every fourth call steps the cycle (unk_AC, 0..15) and writes three of its colours to the BG palette
// (sub screen when unk_19 is set).
void func_020b8be4(MenuScreen* p) {
    p->unk_A8++;
    if (p->unk_A8 >= 4) {
        p->unk_AC++;
        if (p->unk_AC >= 16) {
            p->unk_AC = 0;
        }
        s32 a = p->unk_AC;
        s32 b = a;
        for (int i = 0; i < 3; i++) {
            if (--a < 0) {
                a = 15;
            }
            if (++b >= 16) {
                b = 0;
            }
        }
        u16* pal = p->unk_19 != 0 ? (u16*)0x5000200 : (u16*)0x5000600;
        pal[0xda / 2] = data_020db554[b];
        pal[0xdc / 2] = data_020db554[p->unk_AC];
        pal[0xde / 2] = data_020db554[a];
        p->unk_A8 = 0;
    }
}

void MenuScreen::chooseItem(u32 i) {
    if (i < unk_64.size()) {
        selected = i;
        Unk_020bb9d0* e = &unk_64.begin()[i];
        if (e->unk_04 != 0x98 && onItemChosen(i)) {
            s32 mode = 0;
            if (e->unk_0C != 0) {
                switch (e->unk_04) {
                case 5:
                case 100:
                case 101:
                case 102:
                case 104:
                    mode = 2;
                    break;
                default:
                    mode = 1;
                    break;
                }
            }
            goTo(e->unk_04, e->unk_08, 0, mode, 1);
        }
    }
}
