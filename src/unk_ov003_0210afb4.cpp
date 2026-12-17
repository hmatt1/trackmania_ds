// Overlay 3, 0x0210afb4..0x0210c0b0 (.text), 0x02124100..0x02124170 (.data): one translation unit, Thumb code but the
// copies of the class's inline destructor and vf25 (ARM).
//
// ScrollingTextScreen (src/unk_ov003_0210c048.h), the base of the credits (src/unk_ov003_0210abf0.cpp): a screen of
// texts that scroll up. vf3 sets the graphics manager's mode 4 (the old one kept in unk_60, put back by vf5) and puts
// three sprites of the cells vf21 names on the screens; vf8 makes the texts (func_ov003_0210b300, through vf15), the
// up and down arrows (nodes 1008 and 1009, when vf16 says so), a third node and the backgrounds vf18..vf20 name;
// vf7 scrolls the texts (faster up or down with the keys 0x40/0x80), puts those that come into view into the tree
// and takes out those that leave it, calls vf25 when the last one has gone by, vf23/vf24 for the arrows, and leaves
// for vf17's state on node 1001; vf9 takes everything down again.
// The object starts with the ARM copies of the inline destructor (D1), vf25 and D0 (those of vf16, vf23 and vf24 are
// the credits' object's, linked first), then its Thumb functions in the reverse of their order here, then the copy of
// Unk_freeVector (0x0210c084, before the share host menu's object).
// See docs/2026-12-10_object_ov003_0210afb4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
#include "unk_02047bfc.h"
#include "unk_020e54c0.h"
#include "unk_020ffc44.h"

#include <nitro/code32.h>
#include "unk_ov003_0210c048.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;

// REVISIT: only what is used here (src/unk_02092e38.cpp creates it; as src/unk_020cf7e8.cpp has it).
struct Unk_027e0bfc_Bg {
    u8 unk_00[0x18];
};

struct Unk_027e0bfc {
    u8 unk_00[0x04];
    Unk_027e0bfc_Bg unk_04;
    Unk_027e0bfc_Bg unk_1C;
};

extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0bfc* data_027e0bfc;

Unk_0208e034* func_02090de8(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);

// data_027e0bfc's functions (overlay 3, ARM)
void func_ov003_021159f8(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg);
}

// ---- the unit ----

// Gives a vector's memory back. REVISIT: as src/unk_020b8b00.cpp's helper (a guess there too); defined here again,
// as a template its copy for the texts' vector is this object's (0x0210c084).
template <class T>
void Unk_freeVector(std::vector<T>& v) {
    std::vector<T>().swap(v);
}

ScrollingTextScreen::ScrollingTextScreen(u32 index) : FrontEndScreen(index), unk_58(0), unk_5C(0), unk_60(-1) {}

void ScrollingTextScreen::enter(int arg) {
    Unk_027e0bfc* o = data_027e0bfc;
    func_ov003_021159f8(o, &o->unk_04);
    func_ov003_021159f8(o, &o->unk_1C);
    GraphicsManagerBase* g = graphicsManager;
    unk_60 = g->vf3();
    if (unk_60 != 4) {
        g->vf2(4);
    }
    FrontEndScreen::enter(arg);
    Unk_H cells(spriteCells());
    g->vf61(1);
    {
        Unk_02091090_Entry* e = func_02091090(data_020ffc08, 0x1c);
        Unk_0203fb84_T<Unk_02070894> s = new (data_020fbef4) Unk_02070894(e->unk_00, cells, 1, 1, e->unk_08);
        s->unk_4C = 1;
        s->unk_10 = 1;
        // REVISIT: vf60's second parameter is a u32 in src/unk_02046e5c.h; here it is a position.
        g->vf60(s, (u32)&Unk_Vec2(0, FX32_CONST(162)), -1);
    }
    {
        Unk_02091090_Entry* e = func_02091090(data_020ffc08, 0x1d);
        Unk_0203fb84_T<Unk_02070894> s = new (data_020fbef4) Unk_02070894(e->unk_00, cells, 1, 1, e->unk_08);
        s->unk_4C = 1;
        s->unk_10 = 1;
        g->vf60(s, (u32)&Unk_Vec2(0, 0), -1);
    }
    {
        Unk_02091090_Entry* e = func_02091090(data_020ffc08, 0x19);
        Unk_0203fb84_T<Unk_02070894> s = new (data_020fbef4) Unk_02070894(e->unk_00, cells, 1, 0, e->unk_08);
        s->unk_4C = 1;
        s->unk_10 = 1;
        g->vf60(s, (u32)&Unk_Vec2(0, FX32_CONST(162)), -1);
    }
    g->setSpritePalette(cells, 0);
    g->setSpritePalette(cells, 1);
    unk_58 = 0;
    unk_5C = 0;
}

void ScrollingTextScreen::leave(int arg) {
    GraphicsManagerBase* g = graphicsManager;
    g->clearSpritePalette(0);
    g->clearSpritePalette(1);
    g->vf61(1);
    FrontEndScreen::leave(arg);
    if (unk_60 != 4) {
        g->vf2(unk_60);
    }
}

void ScrollingTextScreen::updateScreen(int arg) {
    unk_84->func_020901f8();
    func_020d0714()->func_020901f8();
    s32 key = func_020d06f4()->func_020901f8();
    if (unk_58 != 0) {
        if (data_020ffc44->unk_1D == 0) {
            makeTextTree();
            func_02091a58(data_020ffc44, 0x3f, 0x3f, 0x1ec);
            unk_58 = 0;
        }
    } else if (data_020ffc44->unk_1D == 0) {
        Unk_020e54c0* in = data_020e54c0;
        fx32 old = unk_5C;
        if (in->vf2(0x40)) {
            unk_5C -= 0x666c;
        } else if (in->vf2(0x80)) {
            unk_5C += 0x666c;
        } else {
            unk_5C += 0x889;
        }
        unk_84->func_02090820(0, unk_5C);
        if (unk_78.size() != 0 && unk_78.back()->unk_20.y - unk_5C < -FX32_CONST(30)) {
            onScrolledToEnd();
            unk_5C = 0;
        } else if (unk_5C < 0) {
            unk_5C = 0;
        }
        for (u32 i = 0; i < unk_78.size(); i++) {
            // REVISIT: both read through the element before the node is named: the ROM loads unk_5C first, then the
            // node (named first, the registers come out the other way round).
            fx32 now = unk_78[i]->unk_20.y - unk_5C;
            fx32 before = unk_78[i]->unk_20.y - old;
            Unk_0208e034* t = unk_78[i].ptr;
            if (old < unk_5C) {
                if (before >= -FX32_CONST(30) && now < -FX32_CONST(30)) {
                    unk_84->func_020905a8(t);
                }
                if (before >= FX32_CONST(414) && now < FX32_CONST(414)) {
                    unk_84->func_0209073c(unk_78[i]);
                }
            } else {
                if (before <= -FX32_CONST(30) && now > -FX32_CONST(30)) {
                    unk_84->func_0209073c(t);
                }
                if (before <= FX32_CONST(414) && now > FX32_CONST(414)) {
                    unk_84->func_020905a8(unk_78[i]);
                }
            }
        }
        if (key == 1008) {
            onArrowUp();
            return;
        }
        if (key == 1009) {
            onArrowDown();
            return;
        }
        if (key == 1001) {
            Unk_02091090_Entry* e = func_02091090(data_020ffc08, 0x19);
            Unk_0203fb84_T<Unk_02070894> s =
                new (data_020fbef4) Unk_02070894(e->unk_00, Unk_H(spriteCells()), 1, 0, e->unk_0A);
            s->unk_4C = 1;
            s->unk_10 = 1;
            graphicsManager->vf60(s, (u32)&Unk_Vec2(0, FX32_CONST(162)), -1);
            goTo(backScreen(), 2, 0, 0, 1);
        }
    }
}

void ScrollingTextScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffc08* m = data_020ffc08;
    Unk_020ffcac* c = data_020ffcac;
    makeTextTree();
    if (showsArrows()) {
        unk_64 = func_02090de8(m, 0x15, 1008, 0x20, Unk_Vec2(0, FX32_CONST(72)));
        unk_64->unk_50 = 0;
        unk_64->unk_40 = 0x10000000;
        unk_64->unk_70 = m->unk_2C;
        b.ptr->func_0209073c(unk_64);
        unk_68 = func_02090de8(m, 0x16, 1009, 0x10, Unk_Vec2(FX32_CONST(240), FX32_CONST(72)));
        unk_68->unk_50 = 0;
        unk_68->unk_40 = 0x20000000;
        unk_68->unk_70 = m->unk_2C;
        b.ptr->func_0209073c(unk_68);
    }
    Unk_02091090_Entry* e = func_02091090(data_020ffc08, 0x19);
    // REVISIT: the height declared before the node and the node's pointer named: the ROM keeps the height in a stack
    // slot below the node's and stores both through one register (an Unk_Size assignment kept a pointer to unk_30).
    fx32 h;
    Unk_Ptr<Unk_0208e034> n(func_020acd98(c, 0));
    h = (fx32)(0.5 + e->unk_06 * FX32_ONE);
    Unk_0208e034* p = n.ptr;
    p->unk_30.x = (fx32)(0.5 + e->unk_04 * FX32_ONE);
    p->unk_30.y = h;
    b.ptr->func_0209073c(n);
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    unk_70 = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H(topBackground()));
    unk_70->unk_34 = 3;
    layer->func_02057ba4(unk_70);
    unk_6C = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H(overlayBackground()));
    unk_6C->unk_34 = 2;
    layer->func_02057ba4(unk_6C);
    unk_74 = new (data_020fbf2c) Unk_02047bfc(Unk_02047bfc::H(bottomBackground()));
    unk_74->unk_34 = 7;
    layer->func_02057ba4(unk_74);
}

void ScrollingTextScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_0203fb84_T<Layer> layer = data_020f35e0->func_0203dc64(0);
    if (unk_6C.ptr != 0) {
        layer->func_02057a10(unk_6C);
    }
    unk_6C = (Unk_02047bfc*)0;
    if (unk_70.ptr != 0) {
        layer->func_02057a10(unk_70);
    }
    unk_70 = (Unk_02047bfc*)0;
    if (unk_74.ptr != 0) {
        layer->func_02057a10(unk_74);
    }
    unk_74 = (Unk_02047bfc*)0;
    unk_84 = (Unk_02090a08*)0;
    unk_64 = (Unk_0208e034*)0;
    unk_68 = (Unk_0208e034*)0;
    Unk_freeVector(unk_78);
}

void ScrollingTextScreen::makeTextTree() {
    unk_84 = (Unk_02090a08*)0;
    unk_5C = 0;
    unk_78.clear();
    makeTexts(&unk_78);
    unk_84 = new Unk_02090a08(data_020f35e0->func_0203dc64(0), 2);
    for (u32 i = 0; i < unk_78.size(); i++) {
        unk_78[i]->unk_4C = 100;
        Unk_0208e034* t = unk_78[i].ptr;
        if (t->unk_20.y > -FX32_CONST(30) && t->unk_20.y < FX32_CONST(414)) {
            unk_84->func_0209073c(t);
        }
    }
}
