// The texts' classes: the text objects from 0x0208a960 (A and B are drafts in docs/drafts; the text node and the
// tree are linked) and the font set (src/unk_02090c14.cpp).
#ifndef UNK_0208A960_H
#define UNK_0208A960_H
#include <nitro.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <new>

#include "unk_020065f0.h"
#include "unk_0203df5c.h"
#include "unk_020069b8.h"
#include "unk_02070894.h"
#include "unk_020dd5b8.h"
#include "unk_020ded30.h"
#include "unk_020e54c0.h"
#include "unk_020ffbe0.h"
#include "unk_0208a344.h"

extern "C" {
u32 func_0208a390(const char* s);
}

typedef Unk_020069b8_T<Unk_020f3610> Unk_H;

// A font (vtable 0x020e10d8): two resources, the width of each character (plus one) and the cell of each character
// (0xff: none).
struct Unk_0208afe0 : Unk_020065f0 {
    Unk_H unk_08;
    Unk_H unk_0C;
    fx32 unk_10;
    u8 unk_14[0x100];
    u8 unk_114[0x100];

    // upper: a bool (the constructor reads a byte, 0x0208b03a); src/unk_02090c14.cpp passes getBool's bool on as it
    // is.
    Unk_0208afe0(const Unk_H& a, const Unk_H& b, u32 c, fx32 space, bool upper, const u8* widths, const u8* cells);
    virtual ~Unk_0208afe0() {}
    void copy(int to, int from) {
        unk_114[to] = unk_114[from];
        unk_14[to] = unk_14[from];
    }
};

// A 2D vector (fx32).
struct Unk_Vec2 {
    fx32 x;
    fx32 y;
    Unk_Vec2() {}
    Unk_Vec2(fx32 x_, fx32 y_) : x(x_), y(y_) {}
    Unk_Vec2(const Unk_Vec2& o) : x(o.x), y(o.y) {}
    Unk_Vec2& operator=(const Unk_Vec2& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// A size (copied as a whole).
struct Unk_Size {
    fx32 x;
    fx32 y;
    Unk_Size() {}
    Unk_Size(fx32 x_, fx32 y_) : x(x_), y(y_) {}
};

// One character of a text (24 bytes).
struct Unk_0208b3b8 {
    Unk_Vec2 unk_00;
    Unk_H unk_08;
    Unk_0203fb84_T<Unk_02070894> unk_0C;
    s8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
};

// REVISIT: names the glyph vector before the node's members do: its out-of-class members are then instantiated, and
// emitted, before the children vector's, as in the ROM (0x0208e2ec..0x0208e3c8 before 0x0208e404..). What in the
// original header did that is not known.
enum { Unk_0208b3b8_vecSize = sizeof(std::vector<Unk_0208b3b8>) };

// REVISIT: a counted pointer to the nodes whose count changes go through two compact inline functions: the walks
// inlined into themselves (0x0208bdb0) call them out of line one level down (0x0208c000, 0x0208bfe0) and the pointer's
// own constructor and destructor (0x0208bfc8, 0x0208bfa4) a level further. Its real name and home are not known.
template <class T>
inline void Unk_addRef(T* p) {
    p->refCount++;
}
template <class T>
inline void Unk_release(T* p) {
    p->refCount--;
    if (p->refCount == 0) {
        // Through the base: deleting the derived class would make each unit emit its inline destructors (the
        // choice node's object, linked before the text node's, would keep its copies).
        delete static_cast<Unk_020065f0*>(p);
    }
}
template <class T>
struct Unk_Ptr {
    T* ptr;
    Unk_Ptr() : ptr(0) {}
    Unk_Ptr(T* p) : ptr(p) {
        if (ptr != 0) {
            Unk_addRef(ptr);
        }
    }
    Unk_Ptr(const Unk_Ptr& o) : ptr(o.ptr) {
        if (ptr != 0) {
            Unk_addRef(ptr);
        }
    }
    ~Unk_Ptr() {
        if (ptr != 0) {
            Unk_release(ptr);
        }
    }
    Unk_Ptr& operator=(const Unk_Ptr& o) {
        if (ptr != o.ptr) {
            if (ptr != 0) {
                Unk_release(ptr);
            }
            ptr = o.ptr;
            if (ptr != 0) {
                Unk_addRef(ptr);
            }
        }
        return *this;
    }
    Unk_Ptr& operator=(T* p) {
        if (ptr != p) {
            if (ptr != 0) {
                Unk_release(ptr);
            }
            ptr = p;
            if (ptr != 0) {
                Unk_addRef(ptr);
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    // A named local read only through `.ptr` is released with the pointer re-read from its slot; one read at least once
    // through an inline member (operator->, get) keeps it in a register (docs/2026-11-30_mwcc_compiler_behaviour.md).
    T* get() const { return ptr; }
    bool operator==(const Unk_Ptr& o) const { return ptr == o.ptr; }
};

// REVISIT: what Unk_02090a08::func_020ba574 returns (the node the pad is on): a counted pointer whose destructor
// decrements the count through the pointer's slot read again as a base pointer, and tests it (and deletes the object)
// through the value passed in. Both callers (the base screen's vf25 0x020b9ca4, the editor's settings' vf4
// 0x020c41f6) read the node's id and release it at once, and there the ROM tests and counts through the first read
// of the pointer and decrements through a second. Unk_Ptr's own release reads the pointer once there; no way of
// writing it with the pointer's own type gives the ROM's two reads, the cast does. As Unk_Ptr's destructor the same
// release loses the ROM's code where a temporary is released after a call (0x020b8c88), so it is a type of its own.
// What the original had (a base class holding a Unk_020065f0*, a helper taking the slot) is not known.
template <class T>
inline void Unk_release(T* p, Unk_020065f0** slot) {
    (*slot)->refCount--;
    if (p->refCount == 0) {
        delete static_cast<Unk_020065f0*>(p);
    }
}
template <class T>
struct Unk_020ba574_Ptr {
    T* ptr;
    Unk_020ba574_Ptr(const Unk_Ptr<T>& o) : ptr(o.ptr) {
        if (ptr != 0) {
            Unk_addRef(ptr);
        }
    }
    ~Unk_020ba574_Ptr() {
        if (ptr != 0) {
            Unk_release(ptr, (Unk_020065f0**)&ptr);
        }
    }
    T* operator->() const { return ptr; }
};

// REVISIT: 0x0208f868 makes a counted pointer from a pointer to a derived class (the choice node's constructor
// adds its text nodes so); not a constructor, as it does not return the object. Its real form is not known.
// The linked copy is func_0208f868 in src/unk_0208e9e0.cpp (C linkage, the name the other units call).
template <class T, class U>
Unk_Ptr<T> Unk_ptrFrom(U* p) {
    return Unk_Ptr<T>(p);
}

// One entry of the table the font set keeps (16 bytes): a sprite resource, its size in pixels, four cells and a
// depth (src/unk_02090c14.cpp copies them into a character).
struct Unk_02091090_Entry {
    Unk_H unk_00;
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    u8 unk_0C;
    s8 unk_0D;
    u8 unk_0E[2];
};

// The font set behind data_020ffc08 (src/unk_02090c14.cpp; NitroMain creates it): a sprite resource, five fonts
// read from a script, the table of entries, and three sound names (src/unk_0203d16c.cpp sets them); unk_20 says
// whether sounds are played, unk_2C is the name of the sound the choice node's parts play.
struct Unk_020ffc08 {
    Unk_H unk_00;
    Unk_Ptr<Unk_0208afe0> unk_04[5];
    Unk_02091090_Entry* unk_18;
    u32 unk_1C;
    u8 unk_20;
    Unk_020069b8_T<Unk_020f360c> unk_24;
    Unk_020069b8_T<Unk_020f360c> unk_28;
    Unk_020069b8_T<Unk_020f360c> unk_2C;

    Unk_020ffc08();
};
extern Unk_020ffc08* data_020ffc08;

// The children vector's element: a counted pointer (0x0208dda4 counts the child it adds); the walks inlined into
// themselves call its operator-> one level down (0x0208bf94, after the iterator's operator* 0x0208bf98).
struct Unk_0208e034;
typedef Unk_Ptr<Unk_0208e034> Unk_0208e034_Link;

// The four directions of the pad: down, right, left, up (y grows down the screen).

// A node of the texts' tree (vtable 0x020e1174).
struct Unk_0208e034 : Unk_020065f0 {
    u32 unk_08;
    s32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    Unk_0208e034* unk_1C;
    Unk_Vec2 unk_20;
    fx32 unk_28;
    fx32 unk_2C;
    Unk_Size unk_30;
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    Unk_0203fb84_T<Unk_02057d90> unk_44;
    u32 unk_48;
    s8 unk_4C;
    u8 unk_4D;
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50;
    u8 unk_51;
    u8 unk_52;
    u8 unk_53;
    u8 unk_54;
    u8 unk_55;
    u8 unk_56;
    fx32 unk_58;
    fx32 unk_5C;
    fx32 unk_60;
    fx32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    Unk_02060e30_Name unk_70;
    Unk_02060e30_Name unk_74;
    s32 unk_78;
    std::vector<Unk_0208e034_Link> unk_7C;
    std::vector<Unk_0208b3b8> unk_88;

    Unk_0208e034(fx32 x, fx32 y, u32 c, u32 d, u32 e);
    virtual ~Unk_0208e034();
    virtual s32 vf2();
    virtual void vf3(u32 key);
    virtual void vf4();
    virtual void vf5() {}
    void func_0208b8f0(int s);
    void func_0208b974();
    void func_0208baf0();
    void func_0208bba0();
    void func_0208bc50();
    void func_0208bd00();
    bool func_0208bdb0(u32 mask, struct Unk_0208bdb0_V* v);
    void func_0208c008(u8 v);
    Unk_Ptr<Unk_0208e034> func_0208c0fc(u32 id);
    Unk_Ptr<Unk_0208e034> func_0208c1d4();
    bool func_0208c2a8(Unk_Ptr<Unk_0208e034> target);
    bool func_0208c328(u32 id);
    // v: a byte. 0x0208c494 stores it twice with no truncation of its own, so the callers truncate (a u8 parameter).
    // REVISIT: the HUD's callers pass `x ? 4 : 0` with no truncation, which a u8 parameter gives only for
    // `x ? (u8)4 : (u8)0`; a one-byte enum (#pragma enumsalwaysint off) with enumerators for 4 and 0 gives the same
    // code in callee and callers, but nothing else in the game shows such enums.
    void func_0208c494(u8 v);
    void func_0208c4d8(u8 v);
    // Moving (0x0208c6b4, out of line in the walk).
    bool isMoving() const { return unk_58 != 0 || unk_5C != 0; }
    // const: the copies after it in the ROM (0x0208c680..0x0208c6d0) are the const vector's and const_iterator's.
    bool func_0208c558() const;
    void func_0208c6d4();
    void func_0208c7bc(fx32 x, fx32 y);
    void func_0208c7ec(fx32 x, fx32 y, int time);
    // Can be moved to with the pad (0x0208c898).
    bool isSelectable() const { return unk_4F != 0 && unk_50 != 0 && unk_51 != 0 && unk_53 != 0; }
    void func_0208c898(u32 key);
    void func_0208ce90(u32 key);
    Unk_Vec2 getPos() const { return Unk_Vec2(unk_20.x, unk_20.y); }
    void func_0208d81c(Unk_0203fb84_T<Unk_02057d90> layer);
    void func_0208d99c(Unk_0203fb84_T<Unk_02057d90> layer, s32 a, u8 b);
    void func_0208db68(const Unk_0208b3b8& g);
    void func_0208dc98();
    void func_0208dd30(Unk_Ptr<Unk_0208e034> child);
    void func_0208dda4(Unk_Ptr<Unk_0208e034> child);
};

// A visitor of the tree's nodes (0x0208bdb0): false from vf2 stops the walk.
struct Unk_0208bdb0_V {
    virtual ~Unk_0208bdb0_V() {}
    virtual bool vf2(Unk_Ptr<Unk_0208e034> node) = 0;
};

// The two visitors leave their destructors implicit: declared `virtual ~X() {}` the copies at the end of
// src/unk_0208fe88.o come out class by class (base D1, D0, then each class's vf2 and D0), not the ROM's D0, D0, base
// D1, D0, vf2, vf2.
// Moves each node it visits by (unk_04, unk_08) over unk_0C frames (vtable 0x020e1264).
struct Unk_02090bcc_V : Unk_0208bdb0_V {
    fx32 unk_04;
    fx32 unk_08;
    int unk_0C;
    Unk_02090bcc_V(fx32 x, fx32 y, int time) : unk_04(x), unk_08(y), unk_0C(time) {}
    virtual bool vf2(Unk_Ptr<Unk_0208e034> node) {
        node->func_0208c7ec(node->unk_20.x + unk_04, node->unk_20.y + unk_08, unk_0C);
        return true;
    }
};

// Puts each node it visits at (unk_04, unk_08) from where it is and moves it back over unk_0C frames (vtable
// 0x020e1250).
struct Unk_02090be8_V : Unk_0208bdb0_V {
    fx32 unk_04;
    fx32 unk_08;
    int unk_0C;
    Unk_02090be8_V(fx32 x, fx32 y, int time) : unk_04(x), unk_08(y), unk_0C(time) {}
    virtual bool vf2(Unk_Ptr<Unk_0208e034> node) {
        fx32 y = node->unk_20.y;
        fx32 x = node->unk_20.x;
        node->func_0208c7bc(x + unk_04, y + unk_08);
        node->func_0208c7ec(x, y, unk_0C);
        return true;
    }
};

// The texts' tree with its input (vtable 0x020e1240): unk_08 the root, unk_0C the layer, unk_14 the node the pad is
// on, unk_1C the key held and unk_20 its repeat count, unk_24 the node touched; unk_28..unk_34 the nodes shown for
// the keys 0x20, 0x10, 0x40 and 0x80.
struct Unk_02090a08 : Unk_020065f0 {
    Unk_Ptr<Unk_0208e034> unk_08;
    Unk_0203fb84_T<Unk_02057d90> unk_0C;
    s32 unk_10;
    Unk_Ptr<Unk_0208e034> unk_14;
    u8 unk_18;
    u8 unk_19;
    u32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    Unk_Ptr<Unk_0208e034> unk_28;
    Unk_Ptr<Unk_0208e034> unk_2C;
    Unk_Ptr<Unk_0208e034> unk_30;
    Unk_Ptr<Unk_0208e034> unk_34;

    Unk_02090a08(Unk_0203fb84_T<Unk_02057d90> layer, s32 mode);
    Unk_02090a08();
    virtual ~Unk_02090a08();
    void func_0208fe88(Unk_Ptr<Unk_0208e034> node);
    void func_0208ff9c(const Unk_Ptr<Unk_0208e034>& node);
    void func_0208fff8(const Unk_Ptr<Unk_0208e034>& node);
    void func_02090054(u8 v);
    Unk_Ptr<Unk_0208e034> func_02090060(u32 id);
    void func_0209006c(Unk_Ptr<Unk_0208e034> node);
    bool func_020900a8(u32 id);
    void func_020900b4();
    void func_02090120(int time);
    void func_02090190(int time);
    s32 func_020901f8();
    void func_02090460(u8 v);
    void func_0209046c();
    void func_02090508(Unk_0203fb84_T<Unk_02057d90> layer, s32 mode);
    void func_0209059c();
    void func_020905a8(Unk_Ptr<Unk_0208e034> node);
    void func_0209073c(Unk_Ptr<Unk_0208e034> node);
    void func_02090820(fx32 x, fx32 y);
#ifdef UNK_020BB914_OWN
    // REVISIT: an ARM copy in the base screen's object (0x020ba574); in-class there only, under code32.
#include <nitro/code32.h>
    Unk_020ba574_Ptr<Unk_0208e034> func_020ba574() { return unk_14; }
#else
    Unk_020ba574_Ptr<Unk_0208e034> func_020ba574();
#endif
};
#ifdef UNK_020BB914_OWN
#include <nitro/codereset.h>
#endif

extern "C" s32 func_0208a960(Unk_0208afe0* f, const char* s);
extern "C" void func_0208a9fc(Unk_Size* size, Unk_0208afe0* f, const char* s, std::vector<Unk_0208b3b8>& glyphs,
                              fx32 x0, fx32 y0, int halign, int valign, fx32 width);

// A text node (vtable 0x020e1220): the text laid out with the font unk_94, aligned by unk_98/unk_9C, wrapped at unk_A0.
struct Unk_0208fd8c : Unk_0208e034 {
    Unk_Ptr<Unk_0208afe0> unk_94;
    s32 unk_98;
    s32 unk_9C;
    fx32 unk_A0;

    Unk_0208fd8c(const char* s, fx32 x, fx32 y, const Unk_Ptr<Unk_0208afe0>& font, s32 halign, s32 valign,
                 fx32 width);
    virtual ~Unk_0208fd8c() {}
    void func_0208fbfc(const char* s);
    void func_0208fd64(const char* name);
};

// One choice of a choice node: a string of its own (deleted with the node) or a text number of data_020ffbe0.
struct Unk_0208eeec_Entry {
    u8 unk_00;
    u32 unk_04;
};

// A node to choose one of several texts with the pad's left and right (vtable 0x020e11c4): the choices unk_94, the
// one shown unk_A0 (drawn by the text node unk_A8; unk_A4 a second text node), the arrows unk_AC (left) and unk_B0
// (right).
struct Unk_0208f1e8 : Unk_0208e034 {
    std::vector<Unk_0208eeec_Entry> unk_94;
    u32 unk_A0;
    Unk_Ptr<Unk_0208fd8c> unk_A4;
    Unk_Ptr<Unk_0208fd8c> unk_A8;
    Unk_Ptr<Unk_0208e034> unk_AC;
    Unk_Ptr<Unk_0208e034> unk_B0;
    u8 unk_B4;
    u8 unk_B5;
    u8 unk_B6;
    u8 unk_B7;

    // REVISIT: the editor (src/unk_020c2230.cpp) passes a seventh value (its x again) that the constructor does not
    // read.
    Unk_0208f1e8(fx32 x, fx32 y, fx32 width, u32 id, u32 count, bool compact, fx32 unused);
    virtual ~Unk_0208f1e8();
    virtual s32 vf2();
    virtual void vf3(u32 key);
    virtual void vf4();
    const char* getText() const {
        const Unk_0208eeec_Entry& e = unk_94[unk_A0];
        const char* s = (const char*)e.unk_04;
        if (e.unk_00 != 0) {
            s = func_0208a4a4(data_020ffbe0, e.unk_04);
        }
        return s;
    }
    void show() {
        const char* t = getText();
        unk_A8->func_0208fbfc(t);
        unk_A8->func_0208c494(unk_53 != 0 ? 0 : unk_B7);
    }
    // REVISIT: the editor (src/unk_020c2230.cpp) passes it a 0 it does not read.
    void func_0208e9e0(int unused);
    void func_0208e9fc(bool a, u8 b);
    void func_0208ea54(u32 i);
    void func_0208eeec(const char* s);
    void func_0208ef8c(const char* name);
    void func_0208f024(const char* name);
};

#endif
