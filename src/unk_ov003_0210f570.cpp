// Overlay 3, 0x0210f570..0x02111904 (.text), 0x02121abc..0x02121aec (.init), 0x02121c30..0x02121c34 (.ctor),
// 0x02124ac0..0x02124b64 (.data), 0x02126e60..0x02126e70 (.bss): one translation unit, Thumb code.
//
// FrontEndMenuScreen, the base of overlay 3's list screens (src/unk_ov003_0211fbb0.h), the twin of the second half of
// the main module's MenuScreen (src/unk_020b8b00.cpp; its fields are 0x40 further on there): vf8 fills the items
// (vf25 of the derived class) and makes their nodes (vf26, frontEndMenuScreenMakeItemNode, frontEndMenuScreenAddItemSprites), the arrows and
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
struct UiSpriteTable;
extern UiSpriteTable* uiSpriteTable;
MenuNode* makeFittedText(UiSpriteTable* p, const char* s);
MenuNode* makeDownButton(UiSpriteTable* p, int i);
MenuNode* makeUpButton(UiSpriteTable* p, int i);
MenuNode* makeBButton(UiSpriteTable* p, int i);
MenuNode* makeAButton(UiSpriteTable* p, int i);
Unk_Ptr<Font> getFont(UiFactory* m, int i);
UiSpriteEntry* getSpriteEntry(UiFactory* m, u32 i);
TextNode* makeText(UiFactory* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
void setNodeSpriteEntry(NodeSprite* g, const UiSpriteEntry* e);
// REVISIT: see src/unk_020c70c0.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);

// FrontEndScreen's palette cycle (src/unk_ov003_02111904.cpp).
void func_ov003_02111908(FrontEndScreen* p);

// REVISIT: non-virtual functions of FrontEndMenuScreen with C names (the saved tracks' list,
// src/unk_ov003_0211ec74.cpp, calls the first three); their real form is not known. As the twin's clearItems,
// updateScrollArrows, makeItemNode and addItemSprites.
void frontEndMenuScreenClearItems(FrontEndMenuScreen* p);
void frontEndMenuScreenUpdateScrollArrows(FrontEndMenuScreen* p);
void frontEndMenuScreenUpdateABButtons(FrontEndMenuScreen* p);
FrontEndMenuItemNodes frontEndMenuScreenMakeItemNode(FrontEndMenuScreen* p, u32 i, const Unk_Vec2* pos);
void frontEndMenuScreenAddItemSprites(FrontEndMenuScreen* p, FrontEndMenuItemNodes* r, u32 i);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: a guess at a helper, as in src/unk_020b8b00.cpp.
template <class T>
void Unk_freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

// The text of a name.
static inline const char* Unk_textOf(const char* name) {
    TextTable* t = textTable;
    return textTableGetText(t, textTableFindId(t, name));
}

// The place of an item's second sprite (unk_18), and the default place of the sprite 0x82 every item has (vf8 copies
// it into unk_7C.unk_38). REVISIT: the values round as (fx32)(x * 4096.0 + 0.5), not as FX32_CONST.
static Unk_Vec2 data_ov003_02126e68((fx32)(-28 * 4096.0 + 0.5), FX32_CONST(1));
static Unk_Vec2 data_ov003_02126e60(FX32_CONST(231), (fx32)(-3 * 4096.0 + 0.5));
// REVISIT: unused (the link drops it); it only steers the size sort's heapsort to the ROM's .bss order, 0x02126e60
// before 0x02126e68, which the __sinit builds the other way round (docs/2026-11-30_mwcc_compiler_behaviour.md, "The
// .bss order is the size sort's heapsort"). Any one item here does it.
static int Unk_ov003_0210f570_unused;

FrontEndMenuItem::FrontEndMenuItem(const char* name, u32 a, u32 b, u32 c, u8 d, s32 e)
    : unk_00((u32)Unk_textOf(name)), unk_04((FrontEndMenuItemTarget)a), unk_08(b), unk_0C(d), unk_10(e), unk_14(0),
      unk_18(c), unk_1C(0), unk_28(0, 0), unk_30(0), unk_34(0, 0) {}

FrontEndMenuItem::FrontEndMenuItem(char* name, u32 a, u32 b, u32 c, u8 d, s32 e)
    : unk_00((u32)name), unk_04((FrontEndMenuItemTarget)a), unk_08(b), unk_0C(d), unk_10(e), unk_14(0), unk_18(c),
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
    unk_C0 = (MenuNode*)0;
    unk_C4 = (MenuNode*)0;
    unk_C8 = (MenuNode*)0;
    unk_CC = (MenuNode*)0;
}

// REVISIT: the number of a menu's selected node (-1: none); a helper for the temporary's place on the stack, as in
// src/unk_020b8b00.cpp.
static inline s32 Unk_selectedOf(Menu* m) {
    Unk_020ba574_Ptr<MenuNode> p = m->getSelectedNode();
    return p.ptr != 0 ? (s32)p.ptr->id : -1;
}

void FrontEndMenuScreen::updateScreen(int arg) {
    func_020d0714().ptr->update();
    Unk_Ptr<Menu> t = func_020d06f4();
    s32 old = selected;
    s32 sel = Unk_selectedOf(t.get());
    if (sel >= 0 && sel < unk_64.size()) {
        selected = sel;
    }
    s32 r = t->update();
    switch (r) {
    case 1000:
        if (unk_64.size() == 0) {
            onConfirmNoItem();
        } else {
            FrontEndMenuItem* e = &unk_64[selected];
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
        onLButton();
        break;
    case 1005:
        onRButton();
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
        t->selectNodeById(selected);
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
        t->selectNodeById(selected);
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
        if (sel == unk_70[n - 1].unk_00.ptr->id &&
            unk_70[unk_70.size() - 1].unk_00.ptr->id < unk_64.size() - 1) {
            func_020d06f4().ptr->removeNode(unk_70[0].unk_00);
            for (u32 j = 1; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->moveDelay = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->size.x;
                if (unk_58) {
                    w = unk_D0;
                }
                unk_70[j].unk_00.ptr->moveTo(unk_7C.unk_20 - w, unk_7C.unk_18 + (j - 1) * step, 1);
                unk_70[j - 1] = unk_70[j];
            }
            FrontEndMenuItemNodes e =
                frontEndMenuScreenMakeItemNode(this, unk_70[unk_7C.unk_10 - 2].unk_00.ptr->id + 1,
                                    &Unk_Vec2(unk_7C.unk_20, unk_7C.unk_18 + (unk_7C.unk_10 - 1) * step));
            func_020d06f4().ptr->addNode(e.unk_00);
            unk_70[unk_7C.unk_10 - 1] = e;
            moved = TRUE;
        }
        s32 first = unk_70[0].unk_00.ptr->id;
        if (sel == first && first > 0) {
            func_020d06f4().ptr->removeNode(unk_70[unk_70.size() - 1].unk_00);
            for (int j = unk_70.size() - 2; j >= 0; j--) {
                unk_70[j].unk_00.ptr->moveDelay = 0;
                s32 w = func_0208f868(unk_70[j].unk_04.ptr).ptr->size.x;
                if (unk_58) {
                    w = unk_D0;
                }
                unk_70[j].unk_00.ptr->moveTo(unk_7C.unk_20 - w, unk_7C.unk_18 + (j + 1) * step, 1);
                unk_70[j + 1] = unk_70[j];
            }
            FrontEndMenuItemNodes e = frontEndMenuScreenMakeItemNode(this, unk_70[1].unk_00.ptr->id - 1,
                                                          &Unk_Vec2(unk_7C.unk_20, unk_7C.unk_18));
            func_020d06f4().ptr->addNode(e.unk_00);
            unk_70[0] = e;
            moved = TRUE;
        }
        if (moved) {
            s32 k = 0;
            for (u32 j = 0; j < unk_70.size(); j++) {
                unk_70[j].unk_00.ptr->moveDelay = k;
                k += 4;
            }
        }
    }
    if (old != selected) {
        frontEndMenuScreenUpdateScrollArrows(this);
        onSelectionChanged(selected);
    }
    func_ov003_02111908(this);
}

// EVIDENCE: the twin of MenuScreen::updateScrollArrows (the up/down arrows unk_C8/unk_CC lit or dim by the
//   selection). Was func_ov003_021103a0.
void frontEndMenuScreenUpdateScrollArrows(FrontEndMenuScreen* p) {
    if (p->unk_C8.ptr != 0) {
        if (p->unk_70.size() != 0 && p->selected != 0) {
            setNodeSpriteEntry(&p->unk_C8.ptr->sprites[0], getSpriteEntry(uiFactory, 0x22));
        } else {
            setNodeSpriteEntry(&p->unk_C8.ptr->sprites[0], getSpriteEntry(uiFactory, 0x24));
        }
    }
    if (p->unk_CC.ptr != 0) {
        if (p->unk_70.size() != 0 && p->selected < p->unk_64.size() - 1) {
            setNodeSpriteEntry(&p->unk_CC.ptr->sprites[0], getSpriteEntry(uiFactory, 0x23));
        } else {
            setNodeSpriteEntry(&p->unk_CC.ptr->sprites[0], getSpriteEntry(uiFactory, 0x25));
        }
    }
}

// EVIDENCE: greys out (showDisabledCells, input off) the A button (unk_C0) when there are no items and the B
//   button (unk_C4) when there is no back target, else shows them enabled; makeMenus makes both buttons, then
//   calls it. Was func_ov003_02110324.
void frontEndMenuScreenUpdateABButtons(FrontEndMenuScreen* p) {
    if (p->unk_C0.ptr != 0) {
        if (p->unk_64.size() == 0) {
            p->unk_C0.ptr->showDisabledCells();
            p->unk_C0.ptr->inputEnabled = 0;
        } else {
            p->unk_C0.ptr->showIdleCells();
            p->unk_C0.ptr->inputEnabled = 1;
        }
    }
    if (p->unk_C4.ptr != 0) {
        // REVISIT: the ROM makes a 0/1 of the second test and compares it with 1; this form gives it, the original's
        // is not known.
        if (p->unk_7C.unk_08 == 0 || (p->unk_7C.unk_04 == 0 ? 1 : 0) == 1) {
            p->unk_C4.ptr->showDisabledCells();
            p->unk_C4.ptr->inputEnabled = 0;
        } else {
            p->unk_C4.ptr->showIdleCells();
            p->unk_C4.ptr->inputEnabled = 1;
        }
    }
}

void FrontEndMenuScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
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
    TextTable* t = textTable;
    UiFactory* m;
    UiSpriteTable* c = uiSpriteTable;
    m = uiFactory;
    if (unk_7C.unk_00 != -1) {
        Unk_Ptr<MenuNode> title;
        title = makeFittedText(c, textTableGetText(t, unk_7C.unk_00));
        a.ptr->addNode(title);
    }
    selected = unk_60;
    if (unk_7C.unk_25) {
        unk_BC = 1;
    } else {
        s32 maxH = 0;
        for (i = 0; i < unk_64.size(); i++) {
            Unk_Ptr<TextNode> n = makeText(m, (const char*)unk_64[i].unk_00, unk_7C.unk_30, unk_7C.unk_34,
                                                    unk_BC, unk_7C.unk_2C, 1, 0xd0000);
            if (n.ptr->size.y > maxH) {
                maxH = n.ptr->size.y;
            }
        }
        BOOL big = maxH > getFont(m, unk_BC).ptr->lineHeight * 2;
        if (big) {
            unk_BC = 1;
        }
    }
    if (unk_58) {
        unk_D0 = 0;
        for (i = 0; i < unk_64.size(); i++) {
            Unk_Ptr<TextNode> n = makeText(m, (const char*)unk_64[i].unk_00, unk_7C.unk_30, unk_7C.unk_34,
                                                    unk_BC, 0, 1, 0xd0000);
            if (n.ptr->size.x > unk_D0) {
                unk_D0 = n.ptr->size.x;
            }
        }
    }
    makeItemNodes(a, b);
    if (unk_70.size() != 0 && selected != 0) {
        unk_C8 = makeUpButton(c, 0x22);
    } else {
        unk_C8 = makeUpButton(c, 0x24);
    }
    unk_C8.ptr->selectSound = m->moveSound;
    b.ptr->addNode(unk_C8);
    if (selected < unk_64.size() - 1 && unk_64.size() > unk_7C.unk_10) {
        unk_CC = makeDownButton(c, 0x23);
    } else {
        unk_CC = makeDownButton(c, 0x25);
    }
    unk_CC.ptr->selectSound = m->moveSound;
    b.ptr->addNode(unk_CC);
    if (unk_7C.unk_14 && unk_64.size() <= unk_7C.unk_10) {
        unk_C8.ptr->setVisible(0);
        unk_CC.ptr->setVisible(0);
    }
    // REVISIT: the ROM passes copies (the fields' real type may differ from the parameters'), as in the twin.
    b.ptr->setUpNode(Unk_Ptr<MenuNode>(unk_C8));
    b.ptr->setDownNode(Unk_Ptr<MenuNode>(unk_CC));
    unk_C0 = makeAButton(c, 0x17);
    unk_C0.ptr->moveDelay = 0;
    b.ptr->addNode(unk_C0);
    unk_C4 = makeBButton(c, 0x19);
    unk_C4.ptr->moveDelay = 0;
    b.ptr->addNode(unk_C4);
    frontEndMenuScreenUpdateABButtons(this);
}

void FrontEndMenuScreen::goTo(s32 a, int b, int c, int d, u8 e) {
    if (unk_BC == 3) {
        FrontEndMenuItemNodes* found = 0;
        for (u32 j = 0; j < unk_70.size(); j++) {
            if (selected == unk_70[j].unk_00.ptr->id) {
                found = &unk_70[j];
            }
        }
        if (found) {
            found->unk_04.ptr->setPaletteOffset(0);
        }
    }
    FrontEndScreen::goTo(a, b, c, d, e);
}

void FrontEndMenuScreen::chooseItem(int i) {
    if ((u32)i < unk_64.size()) {
        selected = i;
        FrontEndMenuItem* e = &unk_64.begin()[i];
        if (e->unk_04 != 0x98 && e->unk_04 != 0x95 && onItemChosen(i)) {
            s32 mode = 0;
            if (e->unk_0C != 0) {
                mode = 1;
            }
            goTo(e->unk_04, e->unk_08, 0, mode, 1);
        }
    }
}

// EVIDENCE: the twin of MenuScreen::clearItems (takes the item rows out of the menu, empties both vectors).
//   Was func_ov003_0210fb18.
void frontEndMenuScreenClearItems(FrontEndMenuScreen* p) {
    Unk_Ptr<Menu> t = p->func_020d06f4();
    for (u32 i = 0; i < p->unk_70.size(); i++) {
        t->removeNode(p->unk_70[i].unk_00);
    }
    p->unk_70.clear();
    p->unk_64.clear();
    p->selected = 0;
}

void FrontEndMenuScreen::makeItemNodes(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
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
        FrontEndMenuItemNodes r = frontEndMenuScreenMakeItemNode(this, i, &pos);
        r.unk_00.ptr->moveDelay = k;
        b.ptr->addNode(r.unk_00);
        unk_70.push_back(r);
        y += step;
        k += 4;
    }
    b.ptr->selectNodeById(selected);
}

// EVIDENCE: the twin of MenuScreen::makeItemNode (item i's row node and text at pos). Was func_ov003_0210f76c.
FrontEndMenuItemNodes frontEndMenuScreenMakeItemNode(FrontEndMenuScreen* p, u32 i, const Unk_Vec2* pos) {
    FrontEndMenuItemNodes r;
    FrontEndMenuItem* e = &p->unk_64[i];
    UiFactory* m = uiFactory;
    s32 h = getFont(m, p->unk_BC).ptr->lineHeight;
    r.unk_04 = makeText(m, (const char*)e->unk_00, 0, h / 2, p->unk_BC, 0, 1, 0x100000);
    if (e->unk_04 == 152 || e->unk_04 == 149) {
        r.unk_04.ptr->setPaletteOffset(1);
    }
    s32 w = func_0208f868(r.unk_04.ptr).ptr->size.x;
    if (p->unk_58) {
        w = p->unk_D0;
    }
    r.unk_00 = new MenuNode(pos->x - w, pos->y, w, h + 0x2000, i);
    r.unk_00.ptr->addChild(func_0208f868(r.unk_04.ptr));
    r.unk_00.ptr->navMode = 1;
    r.unk_00.ptr->navAxes = 2;
    r.unk_00.ptr->moveSound = m->moveSound;
    r.unk_00.ptr->selectSound = m->selectSound;
    r.unk_00.ptr->unk_52 = p->unk_64.size() <= p->unk_7C.unk_10 && p->unk_7C.unk_14 == 1;
    frontEndMenuScreenAddItemSprites(p, &r, i);
    return r;
}

// EVIDENCE: the twin of MenuScreen::addItemSprites (the row's entry 0x82 sprite, the item's optional sprites and
//   second text). Was func_ov003_0210f570.
void frontEndMenuScreenAddItemSprites(FrontEndMenuScreen* p, FrontEndMenuItemNodes* r, u32 i) {
    UiFactory* m = uiFactory;
    FrontEndMenuItem* e = &p->unk_64[i];
    s32 half = getFont(m, p->unk_BC).ptr->lineHeight / 2;
    fx32 x0 = r->unk_00.ptr->pos.x;
    r->unk_08 = makeEntryNode(m, 0x82, p->unk_7C.unk_38);
    r->unk_00.ptr->addChild(r->unk_08);
    if (e->unk_30 != 0) {
        r->unk_00.ptr->addChild(makeEntryNode(m, e->unk_30, Unk_Vec2(e->unk_34.x - x0, e->unk_34.y)));
    }
    if (e->unk_18 != 0) {
        r->unk_00.ptr->addChild(
            makeEntryNode(m, e->unk_18, Unk_Vec2(data_ov003_02126e60.x - x0, data_ov003_02126e60.y)));
    }
    if (e->unk_1C) {
        // REVISIT: released as RefPtr does (no reload), not as Unk_Ptr, as in the twin.
        RefPtr<TextNode> t = makeText(uiFactory, (const char*)e->unk_1D, e->unk_28.x - x0,
                                                       half + e->unk_28.y, 1, 0, 1, 0x100000);
        if (e->unk_04 == 152 || e->unk_04 == 149) {
            t.ptr->setPaletteOffset(1);
        }
        r->unk_00.ptr->addChild(func_0208f868(t.ptr));
    }
}
