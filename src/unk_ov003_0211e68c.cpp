// Overlay 3, 0x0211e68c..0x0211ec74 (.text), 0x02126b0c..0x02126c74 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The profile select: Unk_ov003_0211ec54 (index 0x90), derived from Unk_ov003_0211113c (src/unk_ov003_0211fbb0.h),
// which 0x02042b70 creates (src/unk_02042a10.cpp). Its vf25 makes an item per profile (func_0211e6ec): a profile in
// use leads to the profile menu (0x91) with its name, its medal counts and its coins on the bottom screen; a free one
// leads to the name entry (8) with "ProfileSelectNewSlot" / "ProfileSelectBlankSlot". vf8 adds the title and places
// each item's three nodes. vf24 refuses to leave on a free profile (a message, screen 0x96). vf5 gives the profile
// menu the profile chosen and, for the name entry, makes it current and gives the name entry the console owner's
// nickname. vf3 keeps the screen it was entered from (unk_3E8, but for 8, 0x90 and 0x91) and, back from the name
// entry with a new name, marks the profile as named and gives it the texts' language.
// The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0211e68c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The console's owner settings (src/unk_0207a998.cpp); vf5 gives the nickname as 8-bit characters.
struct Unk_020f3630 {
    virtual void vf0();
    virtual void vf1();
    virtual u32 vf2() = 0;
    virtual void vf3(u32 language) = 0;
    virtual u16* vf4() = 0;
    virtual u8* vf5() = 0;
};

// The profile menu (src/unk_ov003_0211e1fc.cpp): only the function this unit calls (gives it the profile).
// REVISIT: a one-member stand-in of the class.
struct Unk_ov003_0211e66c {
    static void func_0211e25c(u8 profile);
};

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_020f3630* data_020f3630;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
void func_0209763c(int a, int b, int c, int d);
void func_020b0750(char* s);

// the profile record's (the save tables' first object of a profile, src/unk_020af860.cpp)
void func_020af9a4(Unk_020b00a4* p, u8 v);
void func_020afa38(Unk_020b00a4* p, s32 v);

// the name entry's (src/unk_ov003_0211c938.cpp)
u8 func_ov003_0211cbc8();
void func_ov003_0211cbfc(const char* name);

// the message screen's setters (src/unk_ov003_0211b4c4.cpp)
void func_ov003_0211b6fc(u8 v);
void func_ov003_0211b6c4(const char* name);
void func_ov003_0211b68c(u8 v);
void func_ov003_0211b610(u8 v);
void func_ov003_0211b5d4(const char* name);
void func_ov003_0211b594(u8 v);
void func_ov003_0211b558(const char* name);

// REVISIT: a non-virtual function of Unk_ov003_02112a20 (its object, Thumb); its real form is not known. It draws
// the three counts at the place given.
void func_ov003_02111978(Unk_ov003_02112a20* p, Unk_Ptr<Unk_02090a08> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);
}

// ---- the unit ----

// REVISIT: an element of Unk_ov003_0211113c's vector at 0x70 (an item's nodes), from vf8's reads only.
struct Unk_ov003_0211ec54_Row {
    Unk_0208e034* unk_00;
    Unk_0208e034* unk_04;
    Unk_0208e034* unk_08;
};

struct Unk_ov003_0211ec54 : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58 (the current item at 0x5c, the items' nodes at 0x70 with their
    // count at 0x74), not in its header.
    u8 unk_58[0x5c - 0x58];
    s32 unk_5C;
    u8 unk_60[0x70 - 0x60];
    Unk_ov003_0211ec54_Row* unk_70;
    u32 unk_74;
    u8 unk_78[0xe8 - 0x78];
    // REVISIT: not used by this object's code.
    u8 unk_E8[0x3e8 - 0xe8];
    s32 unk_3E8;  // the screen it was entered from

    Unk_ov003_0211ec54();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_0211ec54() {}
    virtual void vf3(int arg);
    virtual void vf5(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/ProfileTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericThreeButtonBottomBG"; }
    virtual BOOL vf24();
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);

    void func_0211e6ec(u8 profile, Unk_ov003_0211113c_Items* items, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

// The save tables' object i of the current profile.
#define UNK_OV003_0211E68C_REC(q, i) ((q)->unk_04[(q)->unk_02 * 3 + (i)].unk_00)

// n as fx32, through a double.
#define UNK_OV003_0211E68C_FX(n) ((fx32)(0.5 + (double)((n) << FX32_SHIFT)))

Unk_ov003_0211ec54::Unk_ov003_0211ec54() : Unk_ov003_0211113c(0x90), unk_3E8(0x98) {}

void Unk_ov003_0211ec54::vf3(int arg) {
    data_020f361c->unk_01 = 1;
    if (arg == 8 && data_020f361c->func_02041c40() && !func_ov003_0211cbc8()) {
        Unk_020ffbe0* t = data_020ffbe0;
        func_020af9a4((Unk_020b00a4*)UNK_OV003_0211E68C_REC(data_020f361c, 0), 1);
        func_020afa38((Unk_020b00a4*)UNK_OV003_0211E68C_REC(data_020f361c, 0), t->unk_00);
        func_0209763c(0x90, 1, 1, 3);
        return;
    }
    if (arg != 8 && arg != 0x91 && arg != 0x90) {
        unk_3E8 = arg;
    }
    Unk_ov003_0211113c::vf3(arg);
}

void Unk_ov003_0211ec54::vf5(int arg) {
    if (arg == 8) {
        data_020f361c->unk_02 = unk_5C;
        char name[68];
        func_0208a388(name, (char*)data_020f3630->vf5());
        func_020b0750(name);
        func_ov003_0211cbfc(name);
    }
    Unk_ov003_0211e66c::func_0211e25c(unk_5C);
    Unk_ov003_0211113c::vf5(arg);
}

void Unk_ov003_0211ec54::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    for (u8 i = 0; i < 3; i++) {
        func_0211e6ec(i, items, func_020d06f4());
    }
    p->unk_08 = 0;
    p->unk_0C = 0;
    p->unk_20 = FX32_CONST(247);
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(52);
    p->unk_14 = 1;
}

void Unk_ov003_0211ec54::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "ProfileSelectMenuTitle"));
    for (int i = 0; i < unk_74; i++) {
        Unk_0208e034* n0 = unk_70[(u32)i].unk_00;
        n0->unk_30.x = FX32_CONST(256);
        n0->unk_30.y = FX32_CONST(50);
        unk_70[(u32)i].unk_00->func_0208c7bc(0, UNK_OV003_0211E68C_FX(i * 52 + 4));
        fx32 w = unk_70[(u32)i].unk_04->unk_30.x;
        unk_70[(u32)i].unk_04->func_0208c7bc(FX32_CONST(247) - w,
                                             unk_70[(u32)i].unk_04->unk_30.y + UNK_OV003_0211E68C_FX(i * 52));
        unk_70[(u32)i].unk_08->func_0208c7bc(FX32_CONST(219) - w, UNK_OV003_0211E68C_FX(i * 52) + FX32_CONST(9));
    }
}

BOOL Unk_ov003_0211ec54::vf24() {
    if (((Unk_020b00a4*)UNK_OV003_0211E68C_REC(data_020f361c, 0))->unk_2C) {
        return TRUE;
    }
    func_ov003_0211b6c4("ProfileMissingErrorTitle");
    func_ov003_0211b5d4("ProfileMissingErrorMsg1");
    func_ov003_0211b558("ProfileMissingErrorMsg2");
    func_ov003_0211b6fc(1);
    func_ov003_0211b68c(0);
    func_ov003_0211b610(1);
    func_ov003_0211b594(1);
    data_020f3634->func_020429e8(0x96);
    return FALSE;
}

void Unk_ov003_0211ec54::func_0211e6ec(u8 profile, Unk_ov003_0211113c_Items* items, Unk_Ptr<Unk_02090a08> b) {
    Unk_02042600* q = data_020f361c;
    Unk_020ffc08* m = data_020ffc08;
    u8 cur = q->unk_02;
    q->unk_02 = profile;
    Unk_020b00a4* rec = (Unk_020b00a4*)UNK_OV003_0211E68C_REC(q, 0);
    if (!rec->unk_2C) {
        items->push_back(Unk_020d1c4c("ProfileSelectNewSlot", 8, 0, 0, 0, 0));
        b.ptr->func_0209073c(func_02091010(data_020ffc08, "ProfileSelectBlankSlot", FX32_CONST(247),
                                           UNK_OV003_0211E68C_FX((profile + 1) * 52 - 5), 1, 2, 0, FX32_CONST(252)));
    } else {
        items->push_back(Unk_020d1c4c(rec->unk_2D, 0x91, 0, 0, 0, 0));
        Unk_020cc8b0* r = (Unk_020cc8b0*)UNK_OV003_0211E68C_REC(data_020f361c, 2);
        func_ov003_02111978(this, b, r->func_020cc164(2, 9), r->func_020cc164(1, 9), r->func_020cc164(0, 9),
                            &Unk_Vec2(FX32_CONST(141), UNK_OV003_0211E68C_FX((profile + 1) * 52 - 2)));
        char coins[12];
        func_0208a344(coins, 10, "[%uc]", ((Unk_020cc8b0*)UNK_OV003_0211E68C_REC(q, 2))->func_020cc2a4(3));
        b.ptr->func_0209073c(func_02090fa4(m, coins, FX32_CONST(3), UNK_OV003_0211E68C_FX((profile + 1) * 52 - 7), 1, 0, 0,
                                           FX32_CONST(252)));
    }
    q->unk_02 = cur;
}
