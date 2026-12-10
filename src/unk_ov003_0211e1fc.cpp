// Overlay 3, 0x0211e1fc..0x0211e68c (.text), 0x02121b5c..0x02121b74 (.init), 0x021269f8..0x02126b0c (.data),
// 0x02126e98..0x02126ea0 (.bss): one translation unit, Thumb code but the copies of the inline functions (ARM).
//
// The profile menu: Unk_ov003_0211e66c (index 0x91), derived from Unk_ov003_0211113c (src/unk_ov003_0211fbb0.h), which
// 0x02042b70 creates (src/unk_02042a10.cpp). The profile select (0x0211ec74's object) gives it the profile
// (func_0211e25c, unk_E8). Its vf25 makes three items: "ProfilePlayButton" (screen 5), "ProfileBackupButton" (0x90,
// or 0x98 when no profile is free) and "ProfileEraseButton" (0xd), back to 0x90; vf8 shows the profile's name, its
// coins ("[%uc]") and its medal counts (func_ov003_02111978 at data_ov003_02126e98); vf23 on play makes the profile
// the current one (with its language), on backup copies it to the first free profile (func_02042568), on erase tells
// the delete data screen which profile (func_ov003_021177f4). vf3 entered from the name entry (8) marks the profile
// as named and gives it the texts' language.
// The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0211e1fc_notes.md. Names are placeholders except where the code shows what a thing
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

extern "C" {
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
void func_0209763c(int a, int b, int c, int d);

// the profile record's (the save tables' first object of a profile, src/unk_020af860.cpp)
void func_020af9a4(Unk_020b00a4* p, u8 v);
void func_020afa38(Unk_020b00a4* p, s32 v);

// REVISIT: overlay 3 (Thumb, the delete data screen's object 0x02117794): stores a and b in screen 0xd.
void func_ov003_021177f4(s32 a, u8 b);

// the name entry's (src/unk_ov003_0211c938.cpp)
u8 func_ov003_0211cbc8();

// REVISIT: a non-virtual function of Unk_ov003_02112a20 (its object, Thumb); its real form is not known. It draws
// the three counts at the place given.
void func_ov003_02111978(Unk_ov003_02112a20* p, Unk_Ptr<Unk_02090a08> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);
}

// ---- the unit ----

struct Unk_ov003_0211e66c : Unk_ov003_0211113c {
    // REVISIT: Unk_ov003_0211113c's fields from 0x58, not in its header; the other classes derived from it pad the
    // same way.
    u8 unk_58[0xe8 - 0x58];
    u8 unk_E8;  // the profile shown

    Unk_ov003_0211e66c();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_0211e66c() {}
    virtual void vf3(int arg);
    virtual void vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* vf10() { return "FrontEnd/Screen/ProfileTopBG"; }
    virtual const char* vf11() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL vf23(int i);
    virtual void vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);

    static void func_0211e25c(u8 profile);
};

#include <nitro/codereset.h>

// The place of the medal counts (set by __sinit_ov003_02121b5c).
static Unk_Vec2 data_ov003_02126e98(FX32_CONST(140), FX32_CONST(70));

// The save tables' object i of the current profile.
#define UNK_OV003_0211E1FC_REC(q, i) ((q)->unk_04[(q)->unk_02 * 3 + (i)].unk_00)

// The first profile not in use (its record's unk_2C clear), or -1.
static inline s32 Unk_ov003_0211e1fc_free(Unk_02042600* q) {
    // REVISIT: found declared first and set after cur, for the ROM's registers and order.
    s32 found;
    u8 i;
    u8 cur = q->unk_02;
    found = -1;
    for (i = 0; i < 3; i++) {
        q->unk_02 = i;
        if (!((Unk_020b00a4*)UNK_OV003_0211E1FC_REC(q, 0))->unk_2C) {
            found = i;
            break;
        }
    }
    q->unk_02 = cur;
    return found;
}

Unk_ov003_0211e66c::Unk_ov003_0211e66c() : Unk_ov003_0211113c(0x91), unk_E8(0) {}

void Unk_ov003_0211e66c::vf3(int arg) {
    Unk_ov003_0211113c::vf3(arg);
    if (arg == 8 && data_020f361c->func_02041c40() && !func_ov003_0211cbc8()) {
        Unk_020ffbe0* t = data_020ffbe0;
        func_020af9a4((Unk_020b00a4*)UNK_OV003_0211E1FC_REC(data_020f361c, 0), 1);
        func_020afa38((Unk_020b00a4*)UNK_OV003_0211E1FC_REC(data_020f361c, 0), t->unk_00);
        func_0209763c(0x91, 1, 1, 3);
    }
}

void Unk_ov003_0211e66c::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    s32 free = Unk_ov003_0211e1fc_free(data_020f361c);
    items->push_back(Unk_020d1c4c("ProfilePlayButton", 5, 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ProfileBackupButton", free != -1 ? 0x90 : 0x98, 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ProfileEraseButton", 0xd, 0, 0, 0, 0));
    p->unk_04 = 0x90;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_20 = FX32_CONST(247);
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

BOOL Unk_ov003_0211e66c::vf23(int i) {
    Unk_02042600* q = data_020f361c;
    switch (i) {
    case 0: {
        q->unk_02 = unk_E8;
        Unk_020b00a4* rec = (Unk_020b00a4*)UNK_OV003_0211E1FC_REC(q, 0);
        s32 lang = rec->unk_08;
        if (lang == -1) {
            lang = data_020ffbe0->unk_00;
            func_020afa38(rec, lang);
        }
        func_0208a6dc(data_020ffbe0, lang);
        data_020f3634->func_020429e8(1);
        return FALSE;
    }
    case 1: {
        s32 free = Unk_ov003_0211e1fc_free(q);
        if (free != -1) {
            q->func_02042568((u8)free, unk_E8);
            func_0209763c(0x90, 1, 1, 3);
            return FALSE;
        }
        break;
    }
    case 2:
        func_ov003_021177f4(1, unk_E8);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void Unk_ov003_0211e66c::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    Unk_02042600* q = data_020f361c;
    u8 cur = q->unk_02;
    q->unk_02 = unk_E8;
    char name[12];
    func_0208a388(name, ((Unk_020b00a4*)UNK_OV003_0211E1FC_REC(q, 0))->unk_2D);
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, name, FX32_CONST(247), FX32_CONST(35), 1, 2, 0, FX32_CONST(252)));
    char coins[10];
    func_0208a344(coins, 10, "[%uc]", ((Unk_020cc8b0*)UNK_OV003_0211E1FC_REC(q, 2))->func_020cc2a4(3));
    a.ptr->func_0209073c(func_02090fa4(data_020ffc08, coins, FX32_CONST(3), FX32_CONST(70), 1, 0, 0, FX32_CONST(252)));
    Unk_020cc8b0* rec = (Unk_020cc8b0*)UNK_OV003_0211E1FC_REC(data_020f361c, 2);
    func_ov003_02111978(this, a, rec->func_020cc164(2, 9), rec->func_020cc164(1, 9), rec->func_020cc164(0, 9),
                        &Unk_Vec2(data_ov003_02126e98));
    q->unk_02 = cur;
}

void Unk_ov003_0211e66c::func_0211e25c(u8 profile) {
    ((Unk_ov003_0211e66c*)data_020f3634->func_020429f4(0x91))->unk_E8 = profile;
}
