// Overlay 3, 0x0210f570..0x02111904 (.text), 0x02121abc..0x02121aec (.init), 0x02121c30..0x02121c34 (.ctor),
// 0x02124ac0..0x02124b64 (.data), 0x02126e60..0x02126e70 (.bss): one translation unit, Thumb code.
//
// FrontEndMenuScreen, the base of overlay 3's list screens (src/unk_ov003_0211fbb0.h), the twin of the second half of
// the main module's MenuScreen (src/unk_020b8b00.cpp; its fields are 0x40 further on there): vf8 fills the items
// (vf25 of the derived class) and makes their nodes (vf26, func_ov003_0210f76c, func_ov003_0210f570), the arrows and
// two sprites; vf7 follows the pad, scrolls the nodes when the current item leaves the ones shown and calls vf13 for
// the chosen item; vf5 frees what vf8 made. The object's functions come out in the reverse of their order here, then
// the copies of the two vectors' templates. See docs/2026-12-10_object_ov003_0210f570_notes.md. Names are
// placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042aa4.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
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
// REVISIT: see src/unk_020c70c0.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);

// FrontEndScreen's palette cycle (src/unk_ov003_02111904.cpp).
void func_ov003_02111908(FrontEndScreen* p);

// REVISIT: non-virtual functions of FrontEndMenuScreen with C names (the saved tracks' list,
// src/unk_ov003_0211ec74.cpp, calls the first three); their real form is not known. As the twin's clearItems,
// updateScrollArrows, makeItemNode and func_020b8c88.
void func_ov003_0210fb18(FrontEndMenuScreen* p);
void func_ov003_021103a0(FrontEndMenuScreen* p);
void func_ov003_02110324(FrontEndMenuScreen* p);
Unk_ov003_0211113c_70 func_ov003_0210f76c(FrontEndMenuScreen* p, u32 i, const Unk_Vec2* pos);
void func_ov003_0210f570(FrontEndMenuScreen* p, Unk_ov003_0211113c_70* r, u32 i);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: a guess at a helper, as in src/unk_020b8b00.cpp.
template <class T>
void Unk_freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

// The text of a name.
static inline const char* Unk_textOf(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// The place of an item's second sprite (unk_18), and the default place of the sprite 0x82 every item has (vf8 copies
// it into unk_7C.unk_38). REVISIT: the values round as (fx32)(x * 4096.0 + 0.5), not as FX32_CONST.
static Unk_Vec2 data_ov003_02126e68((fx32)(-28 * 4096.0 + 0.5), FX32_CONST(1));
static Unk_Vec2 data_ov003_02126e60(FX32_CONST(231), (fx32)(-3 * 4096.0 + 0.5));
// REVISIT: unused (the link drops it); it only steers the size sort's heapsort to the ROM's .bss order, 0x02126e60
// before 0x02126e68, which the __sinit builds the other way round (docs/2026-11-30_mwcc_compiler_behaviour.md, "The
// .bss order is the size sort's heapsort"). Any one item here does it.
static int Unk_ov003_0210f570_unused;

Unk_020d1c4c::Unk_020d1c4c(const char* name, u32 a, u32 b, u32 c, u8 d, s32 e)
    : unk_00((u32)Unk_textOf(name)), unk_04((Unk_020d1c4c_04)a), unk_08(b), unk_0C(d), unk_10(e), unk_14(0),
      unk_18(c), unk_1C(0), unk_28(0, 0), unk_30(0), unk_34(0, 0) {}

Unk_020d1c4c::Unk_020d1c4c(char* name, u32 a, u32 b, u32 c, u8 d, s32 e)
    : unk_00((u32)name), unk_04((Unk_020d1c4c_04)a), unk_08(b), unk_0C(d), unk_10(e), unk_14(0), unk_18(c),
      unk_1C(0), unk_28(0, 0), unk_30(0), unk_34(0, 0) {}

FrontEndMenuScreen::FrontEndMenuScreen(u32 index)
    : FrontEndScreen(index), unk_58(0), selected(0), unk_60(0), unk_BC(1), unk_D0(0), unk_D4(0), unk_D8(0),
      unk_DC(0), unk_E0(0), unk_E4(0) {}

FrontEndMenuScreen::~FrontEndMenuScreen() {}

void FrontEndMenuScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    unk_D4 = 0;
    unk_D8 = 0;
    unk_DC = 1;
    unk_E0 = 0;
    unk_E4 = 0;
}

void FrontEndMenuScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
    unk_64.clear();
    Unk_freeVector(unk_64);
    unk_70.clear();
    Unk_freeVector(unk_70);
    unk_C0 = (Unk_0208e034*)0;
    unk_C4 = (Unk_0208e034*)0;
    unk_C8 = (Unk_0208e034*)0;
    unk_CC = (Unk_0208e034*)0;
}

// REVISIT: the number of a menu's selected node (-1: none); a helper for the temporary's place on the stack, as in
// src/unk_020b8b00.cpp.
static inline s32 Unk_selectedOf(Unk_02090a08* m) {
    Unk_020ba574_Ptr<Unk_0208e034> p = m->func_020ba574();
    return p.ptr != 0 ? (s32)p.ptr->unk_08 : -1;
}

void FrontEndMenuScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    Unk_Ptr<Unk_02090a08> t = func_020d06f4();
    s32 old = selected;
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
            Unk_020d1c4c* e = &unk_64[selected];
            if (e->unk_04 != 152 && e->unk_04 != 149) {
                if (!onItemChosen(selected)) {
                    break;
                }
                s32 mode = 0;
                if (e->unk_0C) {
                    mode = 1;
                }
                goTo(e->unk_04, e->unk_08, 0, mode, 1);
                return;
            } else {
                onConfirmNoItem();
            }
        }
        break;
    case 1001:
        if (onBack()) {
            goTo(unk_7C.unk_04, unk_7C.unk_0C, 0, 0, 1);
        }
        break;
    case 1002:
        vf19();
        break;
    case 1003:
        vf20();
        break;
    case 1004:
        vf17();
        break;
    case 1005:
        vf18();
        break;
    case 1006:
        selected--;
        if (unk_7C.unk_14 == 1) {
            if (selected < 0) {
                selected = unk_64.size() - 1;
            }
        } else if (selected < 0) {
            selected = 0;
        }
        t->func_020900a8(selected);
        break;
    case 1007:
        selected++;
        if (unk_7C.unk_14 == 1) {
            if (selected >= unk_64.size()) {
                selected = 0;
            }
        } else if (selected >= unk_64.size()) {
            selected = unk_64.size() - 1;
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
    u32 n = unk_7C.unk_10;
    if (unk_64.size() > n) {
        BOOL moved = FALSE;
        fx32 step = (0x90000 - unk_7C.unk_18) / n;
        if (unk_7C.unk_1C != 0) {
            step = unk_7C.unk_1C;
        }
        if (sel == unk_70[n - 1].unk_00.ptr->unk_08 &&
            unk_70[unk_70.size() - 1].unk_00.ptr->unk_08 < unk_64.size() - 1) {
            func_020d06f4().ptr->func_020905a8(unk_70[0].unk_00);
            for (u32 j = 1; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->unk_68 = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->unk_30.x;
                if (unk_58) {
                    w = unk_D0;
                }
                unk_70[j].unk_00.ptr->func_0208c7ec(unk_7C.unk_20 - w, unk_7C.unk_18 + (j - 1) * step, 1);
                unk_70[j - 1] = unk_70[j];
            }
            Unk_ov003_0211113c_70 e =
                func_ov003_0210f76c(this, unk_70[unk_7C.unk_10 - 2].unk_00.ptr->unk_08 + 1,
                                    &Unk_Vec2(unk_7C.unk_20, unk_7C.unk_18 + (unk_7C.unk_10 - 1) * step));
            func_020d06f4().ptr->func_0209073c(e.unk_00);
            unk_70[unk_7C.unk_10 - 1] = e;
            moved = TRUE;
        }
        s32 first = unk_70[0].unk_00.ptr->unk_08;
        if (sel == first && first > 0) {
            func_020d06f4().ptr->func_020905a8(unk_70[unk_70.size() - 1].unk_00);
            for (int j = unk_70.size() - 2; j >= 0; j--) {
                unk_70[j].unk_00.ptr->unk_68 = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->unk_30.x;
                if (unk_58) {
                    w = unk_D0;
                }
                unk_70[j].unk_00.ptr->func_0208c7ec(unk_7C.unk_20 - w, unk_7C.unk_18 + (j + 1) * step, 1);
                unk_70[j + 1] = unk_70[j];
            }
            Unk_ov003_0211113c_70 e = func_ov003_0210f76c(this, unk_70[1].unk_00.ptr->unk_08 - 1,
                                                          &Unk_Vec2(unk_7C.unk_20, unk_7C.unk_18));
            func_020d06f4().ptr->func_0209073c(e.unk_00);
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
        func_ov003_021103a0(this);
        onSelectionChanged(selected);
    }
    func_ov003_02111908(this);
}

void func_ov003_021103a0(FrontEndMenuScreen* p) {
    if (p->unk_C8.ptr != 0) {
        if (p->unk_70.size() != 0 && p->selected != 0) {
            func_02090c38(&p->unk_C8.ptr->unk_88[0], func_02091090(data_020ffc08, 0x22));
        } else {
            func_02090c38(&p->unk_C8.ptr->unk_88[0], func_02091090(data_020ffc08, 0x24));
        }
    }
    if (p->unk_CC.ptr != 0) {
        if (p->unk_70.size() != 0 && p->selected < p->unk_64.size() - 1) {
            func_02090c38(&p->unk_CC.ptr->unk_88[0], func_02091090(data_020ffc08, 0x23));
        } else {
            func_02090c38(&p->unk_CC.ptr->unk_88[0], func_02091090(data_020ffc08, 0x25));
        }
    }
}

void func_ov003_02110324(FrontEndMenuScreen* p) {
    if (p->unk_C0.ptr != 0) {
        if (p->unk_64.size() == 0) {
            p->unk_C0.ptr->func_0208bd00();
            p->unk_C0.ptr->unk_53 = 0;
        } else {
            p->unk_C0.ptr->func_0208bc50();
            p->unk_C0.ptr->unk_53 = 1;
        }
    }
    if (p->unk_C4.ptr != 0) {
        // REVISIT: the ROM makes a 0/1 of the second test and compares it with 1; this form gives it, the original's
        // is not known.
        if (p->unk_7C.unk_08 == 0 || (p->unk_7C.unk_04 == 0 ? 1 : 0) == 1) {
            p->unk_C4.ptr->func_0208bd00();
            p->unk_C4.ptr->unk_53 = 0;
        } else {
            p->unk_C4.ptr->func_0208bc50();
            p->unk_C4.ptr->unk_53 = 1;
        }
    }
}

void FrontEndMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_7C.unk_00 = -1;
    unk_7C.unk_04 = prevScreen;
    unk_7C.unk_08 = 0;
    unk_7C.unk_0C = 0;
    unk_7C.unk_10 = 4;
    unk_7C.unk_14 = 1;
    unk_7C.unk_18 = 0x14000;
    unk_7C.unk_1C = 0;
    unk_7C.unk_20 = 0xf7000;
    unk_7C.unk_28 = 0;
    unk_7C.unk_2C = 2;
    unk_7C.unk_30 = 0;
    unk_7C.unk_34 = 0;
    unk_7C.unk_24 = 1;
    unk_7C.unk_25 = 0;
    unk_7C.unk_38 = data_ov003_02126e68;
    unk_64.clear();
    makeItems(&unk_64, &unk_7C);
    u32 i;
    Unk_020ffbe0* t = data_020ffbe0;
    Unk_020ffc08* m;
    Unk_020ffcac* c = data_020ffcac;
    m = data_020ffc08;
    if (unk_7C.unk_00 != -1) {
        Unk_Ptr<Unk_0208e034> title;
        title = func_020acb1c(c, func_0208a4a4(t, unk_7C.unk_00));
        a.ptr->func_0209073c(title);
    }
    selected = unk_60;
    if (unk_7C.unk_25) {
        unk_BC = 1;
    } else {
        s32 maxH = 0;
        for (i = 0; i < unk_64.size(); i++) {
            Unk_Ptr<Unk_0208fd8c> n = func_02090fa4(m, (const char*)unk_64[i].unk_00, unk_7C.unk_30, unk_7C.unk_34,
                                                    unk_BC, unk_7C.unk_2C, 1, 0xd0000);
            if (n.ptr->unk_30.y > maxH) {
                maxH = n.ptr->unk_30.y;
            }
        }
        BOOL big = maxH > func_020910a4(m, unk_BC).ptr->unk_10 * 2;
        if (big) {
            unk_BC = 1;
        }
    }
    if (unk_58) {
        unk_D0 = 0;
        for (i = 0; i < unk_64.size(); i++) {
            Unk_Ptr<Unk_0208fd8c> n = func_02090fa4(m, (const char*)unk_64[i].unk_00, unk_7C.unk_30, unk_7C.unk_34,
                                                    unk_BC, 0, 1, 0xd0000);
            if (n.ptr->unk_30.x > unk_D0) {
                unk_D0 = n.ptr->unk_30.x;
            }
        }
    }
    makeItemNodes(a, b);
    if (unk_70.size() != 0 && selected != 0) {
        unk_C8 = func_020accf4(c, 0x22);
    } else {
        unk_C8 = func_020accf4(c, 0x24);
    }
    unk_C8.ptr->unk_70 = m->unk_2C;
    b.ptr->func_0209073c(unk_C8);
    if (selected < unk_64.size() - 1 && unk_64.size() > unk_7C.unk_10) {
        unk_CC = func_020accc0(c, 0x23);
    } else {
        unk_CC = func_020accc0(c, 0x25);
    }
    unk_CC.ptr->unk_70 = m->unk_2C;
    b.ptr->func_0209073c(unk_CC);
    if (unk_7C.unk_14 && unk_64.size() <= unk_7C.unk_10) {
        unk_C8.ptr->func_0208c4d8(0);
        unk_CC.ptr->func_0208c4d8(0);
    }
    // REVISIT: the ROM passes copies (the fields' real type may differ from the parameters'), as in the twin.
    b.ptr->func_0208fff8(Unk_Ptr<Unk_0208e034>(unk_C8));
    b.ptr->func_0208ff9c(Unk_Ptr<Unk_0208e034>(unk_CC));
    unk_C0 = func_020acddc(c, 0x17);
    unk_C0.ptr->unk_68 = 0;
    b.ptr->func_0209073c(unk_C0);
    unk_C4 = func_020acd98(c, 0x19);
    unk_C4.ptr->unk_68 = 0;
    b.ptr->func_0209073c(unk_C4);
    func_ov003_02110324(this);
}

void FrontEndMenuScreen::goTo(s32 a, int b, int c, int d, u8 e) {
    if (unk_BC == 3) {
        Unk_ov003_0211113c_70* found = 0;
        for (u32 j = 0; j < unk_70.size(); j++) {
            if (selected == unk_70[j].unk_00.ptr->unk_08) {
                found = &unk_70[j];
            }
        }
        if (found) {
            found->unk_04.ptr->func_0208c494(0);
        }
    }
    FrontEndScreen::goTo(a, b, c, d, e);
}

void FrontEndMenuScreen::chooseItem(int i) {
    if ((u32)i < unk_64.size()) {
        selected = i;
        Unk_020d1c4c* e = &unk_64.begin()[i];
        if (e->unk_04 != 0x98 && e->unk_04 != 0x95 && onItemChosen(i)) {
            s32 mode = 0;
            if (e->unk_0C != 0) {
                mode = 1;
            }
            goTo(e->unk_04, e->unk_08, 0, mode, 1);
        }
    }
}

void func_ov003_0210fb18(FrontEndMenuScreen* p) {
    Unk_Ptr<Unk_02090a08> t = p->func_020d06f4();
    for (u32 i = 0; i < p->unk_70.size(); i++) {
        t->func_020905a8(p->unk_70[i].unk_00);
    }
    p->unk_70.clear();
    p->unk_64.clear();
    p->selected = 0;
}

void FrontEndMenuScreen::makeItemNodes(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    u32 n = unk_7C.unk_10;
    if (unk_64.size() <= n) {
        n = unk_64.size();
    }
    unk_70.reserve(n);
    fx32 y = unk_7C.unk_18;
    s32 k = 0;
    fx32 step = (0x90000 - unk_7C.unk_18) / unk_7C.unk_10;
    if (unk_7C.unk_1C != 0) {
        step = unk_7C.unk_1C;
    }
    u32 start = 0;
    if (unk_64.size() > unk_7C.unk_10 && selected > n - 2) {
        start = unk_64.size() - n;
        if (selected <= start + 1) {
            start = selected - 1;
        }
    }
    u32 end = start + n;
    for (u32 i = start; i < end; i++) {
        Unk_Vec2 pos;
        pos.x = unk_7C.unk_20;
        pos.y = y;
        Unk_ov003_0211113c_70 r = func_ov003_0210f76c(this, i, &pos);
        r.unk_00.ptr->unk_68 = k;
        b.ptr->func_0209073c(r.unk_00);
        unk_70.push_back(r);
        y += step;
        k += 4;
    }
    b.ptr->func_020900a8(selected);
}

Unk_ov003_0211113c_70 func_ov003_0210f76c(FrontEndMenuScreen* p, u32 i, const Unk_Vec2* pos) {
    Unk_ov003_0211113c_70 r;
    Unk_020d1c4c* e = &p->unk_64[i];
    Unk_020ffc08* m = data_020ffc08;
    s32 h = func_020910a4(m, p->unk_BC).ptr->unk_10;
    r.unk_04 = func_02090fa4(m, (const char*)e->unk_00, 0, h / 2, p->unk_BC, 0, 1, 0x100000);
    if (e->unk_04 == 152 || e->unk_04 == 149) {
        r.unk_04.ptr->func_0208c494(1);
    }
    s32 w = func_0208f868(r.unk_04.ptr).ptr->unk_30.x;
    if (p->unk_58) {
        w = p->unk_D0;
    }
    r.unk_00 = new Unk_0208e034(pos->x - w, pos->y, w, h + 0x2000, i);
    r.unk_00.ptr->func_0208dda4(func_0208f868(r.unk_04.ptr));
    r.unk_00.ptr->unk_14 = 1;
    r.unk_00.ptr->unk_18 = 2;
    r.unk_00.ptr->unk_74 = m->unk_2C;
    r.unk_00.ptr->unk_70 = m->unk_24;
    r.unk_00.ptr->unk_52 = p->unk_64.size() <= p->unk_7C.unk_10 && p->unk_7C.unk_14 == 1;
    func_ov003_0210f570(p, &r, i);
    return r;
}

void func_ov003_0210f570(FrontEndMenuScreen* p, Unk_ov003_0211113c_70* r, u32 i) {
    Unk_020ffc08* m = data_020ffc08;
    Unk_020d1c4c* e = &p->unk_64[i];
    s32 half = func_020910a4(m, p->unk_BC).ptr->unk_10 / 2;
    fx32 x0 = r->unk_00.ptr->unk_20.x;
    r->unk_08 = func_02090e0c(m, 0x82, p->unk_7C.unk_38);
    r->unk_00.ptr->func_0208dda4(r->unk_08);
    if (e->unk_30 != 0) {
        r->unk_00.ptr->func_0208dda4(func_02090e0c(m, e->unk_30, Unk_Vec2(e->unk_34.x - x0, e->unk_34.y)));
    }
    if (e->unk_18 != 0) {
        r->unk_00.ptr->func_0208dda4(
            func_02090e0c(m, e->unk_18, Unk_Vec2(data_ov003_02126e60.x - x0, data_ov003_02126e60.y)));
    }
    if (e->unk_1C) {
        // REVISIT: released as Unk_0203fb84_T does (no reload), not as Unk_Ptr, as in the twin.
        Unk_0203fb84_T<Unk_0208fd8c> t = func_02090fa4(data_020ffc08, (const char*)e->unk_1D, e->unk_28.x - x0,
                                                       half + e->unk_28.y, 1, 0, 1, 0x100000);
        if (e->unk_04 == 152 || e->unk_04 == 149) {
            t.ptr->func_0208c494(1);
        }
        r->unk_00.ptr->func_0208dda4(func_0208f868(t.ptr));
    }
}
