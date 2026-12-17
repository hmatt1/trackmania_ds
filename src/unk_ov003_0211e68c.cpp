// Overlay 3, 0x0211e68c..0x0211ec74 (.text), 0x02126b0c..0x02126c74 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The profile select: ProfileSelectScreen (index 0x90), derived from FrontEndMenuScreen (src/unk_ov003_0211fbb0.h),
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
struct ProfileSlotMenuScreen {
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

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known. It draws
// the three counts at the place given.
void func_ov003_02111978(FrontEndScreen* p, Unk_Ptr<Unk_02090a08> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);
}

// ---- the unit ----

// EVIDENCE: ProfileSelectScreen: screen 0x90, the profile menu's "ProfileSwitchButton": title
//   "ProfileSelectMenuTitle", an item per profile (in use: to 0x91; free:
//   "ProfileSelectNewSlot"/"ProfileSelectBlankSlot" to the name entry 8). Was Unk_ov003_0211ec54.
struct ProfileSelectScreen : FrontEndMenuScreen {
    // REVISIT: not used by this object's code.
    u8 unk_E8[0x3e8 - 0xe8];
    s32 unk_3E8;  // the screen it was entered from

    ProfileSelectScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~ProfileSelectScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ProfileTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericThreeButtonBottomBG"; }
    virtual BOOL onBack();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);

    void func_0211e6ec(u8 profile, Unk_ov003_0211113c_Items* items, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

// The save tables' object i of the current profile.
#define UNK_OV003_0211E68C_REC(q, i) ((q)->tables[(q)->profile * 3 + (i)].table)

// n as fx32, through a double.
#define UNK_OV003_0211E68C_FX(n) ((fx32)(0.5 + (double)((n) << FX32_SHIFT)))

ProfileSelectScreen::ProfileSelectScreen() : FrontEndMenuScreen(0x90), unk_3E8(0x98) {}

void ProfileSelectScreen::enter(int arg) {
    saveTables->unk_01 = 1;
    if (arg == 8 && saveTables->isDirty() && !func_ov003_0211cbc8()) {
        Unk_020ffbe0* t = data_020ffbe0;
        func_020af9a4((Unk_020b00a4*)UNK_OV003_0211E68C_REC(saveTables, 0), 1);
        func_020afa38((Unk_020b00a4*)UNK_OV003_0211E68C_REC(saveTables, 0), t->unk_00);
        func_0209763c(0x90, 1, 1, 3);
        return;
    }
    if (arg != 8 && arg != 0x91 && arg != 0x90) {
        unk_3E8 = arg;
    }
    FrontEndMenuScreen::enter(arg);
}

void ProfileSelectScreen::leave(int arg) {
    if (arg == 8) {
        saveTables->profile = selected;
        char name[68];
        func_0208a388(name, (char*)data_020f3630->vf5());
        func_020b0750(name);
        func_ov003_0211cbfc(name);
    }
    ProfileSlotMenuScreen::func_0211e25c(selected);
    FrontEndMenuScreen::leave(arg);
}

void ProfileSelectScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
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

void ProfileSelectScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "ProfileSelectMenuTitle"));
    for (int i = 0; i < unk_70.size(); i++) {
        Unk_0208e034* n0 = unk_70[(u32)i].unk_00.ptr;
        n0->unk_30.x = FX32_CONST(256);
        n0->unk_30.y = FX32_CONST(50);
        unk_70[(u32)i].unk_00->func_0208c7bc(0, UNK_OV003_0211E68C_FX(i * 52 + 4));
        fx32 w = unk_70[(u32)i].unk_04->unk_30.x;
        fx32 y = unk_70[(u32)i].unk_04->unk_30.y;
        unk_70[(u32)i].unk_04->func_0208c7bc(FX32_CONST(247) - w, y + UNK_OV003_0211E68C_FX(i * 52));
        unk_70[(u32)i].unk_08->func_0208c7bc(FX32_CONST(219) - w, UNK_OV003_0211E68C_FX(i * 52) + FX32_CONST(9));
    }
}

BOOL ProfileSelectScreen::onBack() {
    if (((Unk_020b00a4*)UNK_OV003_0211E68C_REC(saveTables, 0))->unk_2C) {
        return TRUE;
    }
    func_ov003_0211b6c4("ProfileMissingErrorTitle");
    func_ov003_0211b5d4("ProfileMissingErrorMsg1");
    func_ov003_0211b558("ProfileMissingErrorMsg2");
    func_ov003_0211b6fc(1);
    func_ov003_0211b68c(0);
    func_ov003_0211b610(1);
    func_ov003_0211b594(1);
    stateMachine->setNextState(0x96);
    return FALSE;
}

void ProfileSelectScreen::func_0211e6ec(u8 profile, Unk_ov003_0211113c_Items* items, Unk_Ptr<Unk_02090a08> b) {
    SaveTables* q = saveTables;
    Unk_020ffc08* m = data_020ffc08;
    u8 cur = q->profile;
    q->profile = profile;
    Unk_020b00a4* rec = (Unk_020b00a4*)UNK_OV003_0211E68C_REC(q, 0);
    if (!rec->unk_2C) {
        items->push_back(Unk_020d1c4c("ProfileSelectNewSlot", 8, 0, 0, 0, 0));
        b.ptr->func_0209073c(func_02091010(data_020ffc08, "ProfileSelectBlankSlot", FX32_CONST(247),
                                           UNK_OV003_0211E68C_FX((profile + 1) * 52 - 5), 1, 2, 0, FX32_CONST(252)));
    } else {
        items->push_back(Unk_020d1c4c(rec->unk_2D, 0x91, 0, 0, 0, 0));
        Unk_020cc8b0* r = (Unk_020cc8b0*)UNK_OV003_0211E68C_REC(saveTables, 2);
        func_ov003_02111978(this, b, r->func_020cc164(2, 9), r->func_020cc164(1, 9), r->func_020cc164(0, 9),
                            &Unk_Vec2(FX32_CONST(141), UNK_OV003_0211E68C_FX((profile + 1) * 52 - 2)));
        char coins[12];
        func_0208a344(coins, 10, "[%uc]", ((Unk_020cc8b0*)UNK_OV003_0211E68C_REC(q, 2))->func_020cc2a4(3));
        b.ptr->func_0209073c(func_02090fa4(m, coins, FX32_CONST(3), UNK_OV003_0211E68C_FX((profile + 1) * 52 - 7), 1, 0, 0,
                                           FX32_CONST(252)));
    }
    q->profile = cur;
}
