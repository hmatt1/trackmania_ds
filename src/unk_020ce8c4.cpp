// 0x020ce8c4..0x020ced8c (.text), 0x020e4d30..0x020e4dc0 (.data): one translation unit, Thumb code except for the
// class's inline functions (ARM: the class is defined between nitro/code32.h and nitro/codereset.h).
//
// Unk_020ced38, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x97), derived from
// Unk_020bb914 (src/unk_020bb914.h). It keeps four names of 0x100 bytes, each behind a flag (unk_B5, unk_1B6,
// unk_2B7, unk_3B8); its vf26 adds the first (a node of data_020ffcac's, with the second under it when its flag is
// set) to the first tree, and the third and fourth as texts to the second. The static functions set the third name
// from a text (func_020ce91c), its flag (func_020ce958), and unk_4BC/unk_4B8, which vf25 passes to vf7. The copies of
// its inline functions come first (D1, the inline virtual functions, D0), then its functions in the reverse of their
// order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_ov002_0212e240;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_ov002_0212e240* data_ov002_0212e240;
void func_ov002_02105bac(Unk_ov002_0212e240* p, int arg);

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acaec(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, int i);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
// REVISIT: Unk_020bb914::func_020b9428 (src/unk_020bb914.h) under its linked name, returning the other counted pointer
// (src/unk_020065f0.h): vf25 keeps the result in a local whose release does not reload it, which Unk_Ptr's does,
// while the other classes' vf25 need Unk_Ptr; the real type is not known.
Unk_0203fb84_T<Unk_02090a08> _ZN12Unk_020bb91413func_020b9428Ev(Unk_020bb914* self);
}

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_020ced38 : Unk_020bb914 {
    u8 unk_B4;
    char unk_B5[0x100];
    u8 unk_1B5;
    char unk_1B6[0x100];
    u8 unk_2B6;
    char unk_2B7[0x100];
    u8 unk_3B7;
    char unk_3B8[0x100];
    u8 unk_4B8;
    s32 unk_4BC;
    u8 unk_4C0;

    Unk_020ced38();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_020ced38() {}
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual BOOL vf10();
    virtual void vf15(Unk_020bb914_Items* items, Unk_020bb914_15* p) {}
    virtual const char* vf23() { return "Editor/cell/EditorTop"; }
    virtual void vf25(int arg);
    virtual void vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);

    static void func_020ce91c(const char* name);
    static void func_020ce958(u8 v);
    static void func_020ce974(s32 a, u8 b);
};

#include <nitro/codereset.h>

// A text by its name (data_020ffbe0's), as src/unk_02090c14.cpp's func_02091010 reads it.
inline const char* func_020ced38_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

inline Unk_020ced38* func_020ced38_get() {
    return (Unk_020ced38*)data_020f3634->func_020429f4(0x97);
}

Unk_020ced38::Unk_020ced38()
    : Unk_020bb914(0x97), unk_B4(0), unk_1B5(0), unk_2B6(0), unk_3B7(0), unk_4B8(0), unk_4BC(0x98), unk_4C0(0) {
    unk_18[0] = 1;
}

void Unk_020ced38::vf3(int arg) {
    Unk_020bb914::vf3(arg);
    unk_4C0 = 0;
}

void Unk_020ced38::vf5(int arg) {
    Unk_020bb914::vf5(arg);
    unk_B4 = 0;
    unk_1B5 = 0;
    unk_2B6 = 0;
    unk_3B7 = 0;
    unk_4B8 = 0;
    unk_4BC = 0x98;
}

BOOL Unk_020ced38::vf10() {
    unk_4C0 = 1;
    return TRUE;
}

void Unk_020ced38::vf4(int arg) {
    func_ov002_02105bac(data_ov002_0212e240, arg);
    Unk_020bb914::vf4(arg);
}

void Unk_020ced38::vf25(int arg) {
    func_020ba594().ptr->func_020901f8();
    Unk_0203fb84_T<Unk_02090a08> p = _ZN12Unk_020bb91413func_020b9428Ev(this);
    s32 r = p.ptr->func_020901f8();
    if (r == 1000) {
        s32 next = unk_4BC;
        if (next == 0x98) {
            next = unk_14;
        }
        vf7(next, unk_4B8 ? 2 : 0, 0, 0, 1);
        return;
    }
    if (r == 1001 && vf10()) {
        vf7(unk_14, unk_4B8 ? 2 : 0, 0, 0, 1);
    }
}

void Unk_020ced38::vf26(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffcac* c = data_020ffcac;
    Unk_020ffc08* m = data_020ffc08;
    if (unk_B4) {
        // REVISIT: the title is held by the other counted pointer (src/unk_020065f0.h): its release does not reload it.
        Unk_0203fb84_T<Unk_0208e034> title = func_020acbd8(c, unk_B5);
        if (unk_1B5) {
            title.ptr->func_0208c7bc(0xf7000, 0x38000);
            a.ptr->func_0209073c(func_020acaec(data_020ffcac, unk_1B6));
        }
        a.ptr->func_0209073c(func_0208f868(title.ptr));
    }
    if (unk_2B6) {
        b.ptr->func_0209073c(func_02090fa4(m, unk_2B7, 0xf7000, 0x28000, 1, 2, 1, 0xf2000));
    }
    if (unk_3B7) {
        b.ptr->func_0209073c(func_02090fa4(m, unk_3B8, 0xf7000, 0x64000, 1, 2, 1, 0xf2000));
    }
    b.ptr->func_0209073c(func_020acddc(c, 23));
    b.ptr->func_0209073c(func_020acd98(c, 25));
}

void Unk_020ced38::func_020ce974(s32 a, u8 b) {
    Unk_020ced38* p = func_020ced38_get();
    p->unk_4BC = a;
    p->unk_4B8 = b;
}

void Unk_020ced38::func_020ce958(u8 v) {
    func_020ced38_get()->unk_2B6 = v;
}

void Unk_020ced38::func_020ce91c(const char* name) {
    Unk_020ced38* p = func_020ced38_get();
    func_0208a388(p->unk_2B7, func_020ced38_text(name));
}
