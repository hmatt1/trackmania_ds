#include "unk_0208a960.h"

// In the next object (from 0x02090c14): 0x020910a4 gives font i of data_020ffc08, 0x02091090 entry i of a table of
// 16-byte entries (unk_04: a width), 0x02090de8 makes a node of a kind at a position with an id and keys.
extern "C" {
Unk_Ptr<Unk_0208afe0> func_020910a4(Unk_020ffc08* m, int i);
Unk_02091090_Entry* func_02091090(Unk_020ffc08* m, u32 i);
Unk_0208e034* func_02090de8(Unk_020ffc08* m, int kind, u32 id, u32 keys, const Unk_Vec2& pos);
// REVISIT: Unk_0208e034::func_0208c1d4 (src/unk_0208a960.h) under its linked name, returning the other counted
// pointer (src/unk_020065f0.h): vf2 keeps the result in a local whose release does not reload it, which Unk_Ptr's
// does, while the tree (src/unk_0208fe88.cpp) needs Unk_Ptr's. Same as src/unk_020ce8c4.cpp's func_020b9428.
Unk_0203fb84_T<Unk_0208e034> _ZN12Unk_0208e03413func_0208c1d4Ev(Unk_0208e034* self);
}

// REVISIT: 0x0208f868 makes the counted pointer to the node from a text node's (Unk_ptrFrom in src/unk_0208a960.h); it
// is defined here under the plain name the other units call (src/unk_020c4f64.cpp, src/unk_020c6010.cpp, ...). Its
// real form is not known.
extern "C" Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208fd8c* p) {
    return Unk_Ptr<Unk_0208e034>(p);
}

// REVISIT: the line height read through an inline getter: its value then takes the last slot before the font (sp+64)
// as in the ROM; read directly it is slotted with the declared locals.
static inline fx32 Unk_0208f1e8_height(const Unk_Ptr<Unk_0208afe0>& f) { return f->unk_10; }

Unk_0208f1e8::Unk_0208f1e8(fx32 x, fx32 y, fx32 width, u32 id, u32 count, bool compact)
    : Unk_0208e034(x, y, width, 0x20000, id), unk_A0(0), unk_B4(0), unk_B5(0), unk_B6(0), unk_B7(1) {
    unk_94.reserve(count);
    int leftKind;
    int rightKind;
    fx32 arrow;
    Unk_020ffc08* m = data_020ffc08;
    unk_50 = 1;
    unk_51 = 1;
    unk_74 = m->unk_2C;
    Unk_Ptr<Unk_0208afe0> font = func_020910a4(m, 0);
    fx32 lineHeight = Unk_0208f1e8_height(font);
    s32 textX;
    Unk_Vec2 leftPos;
    Unk_Vec2 rightPos;
    if (compact) {
        unk_30.y = 0xf000;
        arrow = (fx32)(0.5 + (double)(func_02091090(m, 20)->unk_04 << 12));
        textX = width / 2 - arrow;
        leftPos.x = -width / 2 + textX;
        leftPos.y = 0x4000;
        rightPos.x = textX * 2;
        rightPos.y = 0x4000;
        leftKind = 19;
        rightKind = 20;
        unk_A4 = new Unk_0208fd8c("", textX, lineHeight, font.ptr, 1, 0, width);
        unk_A8 = new Unk_0208fd8c("", textX, lineHeight, font.ptr, 1, 0, width);
        unk_30.x -= arrow * 2;
    } else {
        // REVISIT: the else branch's arrow as a local of its own: it then keeps the early slot (sp+28), before the
        // temporaries, as in the ROM; one `arrow` for both branches is slotted after them.
        fx32 arrowB = (fx32)(0.5 + (double)(func_02091090(m, 20)->unk_04 << 12));
        textX = width / 2 - arrowB;
        leftPos.x = -width / 2 + textX;
        leftPos.y = 0xa000;
        rightPos.x = textX * 2;
        rightPos.y = 0xa000;
        leftKind = 19;
        rightKind = 20;
        unk_A4 = new Unk_0208fd8c("", textX, lineHeight, font.ptr, 1, 0, width);
        unk_A8 = new Unk_0208fd8c("", textX, lineHeight * 2, font.ptr, 1, 0, width);
        unk_30.x -= arrowB * 2;
    }
    unk_20.x -= textX;
    func_0208dda4(func_0208f868(unk_A4.ptr));
    func_0208dda4(func_0208f868(unk_A8.ptr));
    unk_AC = func_02090de8(m, leftKind, 1008, 0, leftPos);
    unk_AC->unk_50 = 0;
    unk_AC->unk_51 = 0;
    unk_AC->unk_40 = 0x10000000;
    unk_AC->unk_70 = m->unk_2C;
    unk_AC->unk_74 = Unk_02060e30_Name();
    func_0208dda4(unk_AC);
    unk_B0 = func_02090de8(m, rightKind, 1009, 0, rightPos);
    unk_B0->unk_50 = 0;
    unk_B0->unk_51 = 0;
    unk_B0->unk_40 = 0x20000000;
    unk_B0->unk_70 = m->unk_2C;
    unk_B0->unk_74 = Unk_02060e30_Name();
    func_0208dda4(unk_B0);
}

Unk_0208f1e8::~Unk_0208f1e8() {
    for (std::vector<Unk_0208eeec_Entry>::iterator it = unk_94.begin(); it != unk_94.end(); it++) {
        if (it->unk_00 == 0) {
            delete[] (char*)it->unk_04;
        }
    }
}

void Unk_0208f1e8::func_0208f024(const char* name) { unk_A4->func_0208fd64(name); }

void Unk_0208f1e8::func_0208ef8c(const char* name) {
    Unk_0208eeec_Entry e;
    e.unk_00 = 1;
    e.unk_04 = func_0208a4c8(data_020ffbe0, name);
    unk_94.push_back(e);
    if (unk_94.size() == 1) {
        unk_A8->func_0208fd64(name);
    }
}

void Unk_0208f1e8::func_0208eeec(const char* s) {
    u32 len = func_0208a390(s);
    Unk_0208eeec_Entry e;
    e.unk_00 = 0;
    char* c = new char[len + 1];
    e.unk_04 = (u32)c;
    func_0208a388(c, s);
    unk_94.push_back(e);
    if (unk_94.size() == 1) {
        unk_A8->func_0208fbfc(s);
    }
}

s32 Unk_0208f1e8::vf2() {
    unk_B6 = unk_0C == 1;
    s32 result = Unk_0208e034::vf2();
    if (unk_53 == 0) {
        unk_AC->func_0208c4d8(0);
        unk_B0->func_0208c4d8(0);
        return result;
    }
    s32 touched = result;
    Unk_0203fb84_T<Unk_0208e034> selected = _ZN12Unk_0208e03413func_0208c1d4Ev(this);
    bool active = true;
    bool onAny = true;
    bool onThis = true;
    if (selected.ptr != this && selected.ptr != unk_AC.ptr) {
        onThis = false;
    }
    if (!onThis && selected.ptr != unk_B0.ptr) {
        onAny = false;
    }
    if (!onAny && result != (s32)unk_08) {
        active = false;
    }
    if (result == 1008) {
        if (unk_B5 == 0 && unk_94.size() != 0) {
            if (unk_A0 == 0) {
                unk_A0 = unk_94.size() - 1;
            } else {
                unk_A0 = unk_A0 - 1;
            }
            show();
            unk_AC->vf4();
        }
        unk_B4 = 1;
        unk_AC->func_0208baf0();
        active = true;
        unk_B5 = 1;
        result = unk_08;
    } else if (result == 1009) {
        if (unk_B5 == 0 && unk_94.size() != 0) {
            if (unk_A0 == unk_94.size() - 1) {
                unk_A0 = 0;
            } else {
                unk_A0 = unk_A0 + 1;
            }
            show();
            unk_B0->vf4();
        }
        unk_B4 = 0;
        unk_B0->func_0208baf0();
        active = true;
        unk_B5 = 1;
        result = unk_08;
    } else {
        if (unk_B5 != 0) {
            active = true;
            func_0208c2a8(Unk_Ptr<Unk_0208e034>(this));
            unk_B5 = 0;
        }
        unk_B4 = 0;
    }
    if (active) {
        Unk_020e54c0* in = data_020e54c0;
        if (in->vf2(0x20)) {
            unk_AC->func_0208baf0();
        } else if (touched != 1008) {
            unk_AC->func_0208bc50();
        }
        if (in->vf2(0x10)) {
            unk_B0->func_0208baf0();
        } else if (touched != 1009) {
            unk_B0->func_0208bc50();
        }
        unk_AC->func_0208c4d8(1);
        unk_B0->func_0208c4d8(1);
    } else {
        unk_AC->func_0208c4d8(0);
        unk_B0->func_0208c4d8(0);
    }
    return result;
}

void Unk_0208f1e8::vf3(u32 key) {
    if (unk_53 != 0 && key == 0x20) {
        if (unk_94.size() == 0) {
            return;
        }
        if (unk_A0 == 0) {
            unk_A0 = unk_94.size() - 1;
        } else {
            unk_A0 = unk_A0 - 1;
        }
        show();
        unk_AC->vf4();
    } else if (unk_53 != 0 && key == 0x10) {
        if (unk_94.size() == 0) {
            return;
        }
        if (unk_A0 == unk_94.size() - 1) {
            unk_A0 = 0;
        } else {
            unk_A0 = unk_A0 + 1;
        }
        show();
        unk_B0->vf4();
    } else {
        Unk_0208e034::vf3(key);
    }
}

void Unk_0208f1e8::vf4() {
    Unk_0208e034::vf4();
    // REVISIT: the ROM tests unk_B6 after the call and does nothing either way.
    if (unk_B6 != 0) {
        return;
    }
}

void Unk_0208f1e8::func_0208ea54(u32 i) {
    unk_A0 = i;
    show();
}

void Unk_0208f1e8::func_0208e9fc(bool a, u8 b) {
    u8 v = a == 0;
    func_0208c008(v);
    unk_50 = v;
    unk_51 = v;
    if (!a) {
        b = 0;
    }
    unk_B7 = b;
    unk_A4->func_0208c494(unk_B7);
    unk_A8->func_0208c494(unk_B7);
}

void Unk_0208f1e8::func_0208e9e0() {
    unk_AC->func_0208c4d8(0);
    unk_B0->func_0208c4d8(0);
}
