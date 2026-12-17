// Overlay 3, 0x02117794..0x02117e0c (.text), 0x02125284..0x021253fc (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The delete data screen: DeleteDataScreen (index 0xd), derived from FrontEndMenuScreen (src/unk_ov003_0211fbb0.h),
// which asks twice ("DataDelete...Msg1", then "...Msg2") before deleting what func_ov003_021177f4 told it: a profile
// (1, 2: the profile unk_F4), the custom tracks (3) or all (4: the three profiles and the custom tracks). Its two
// items are "DeleteDataNo" (back to the screen it came from, unk_E8) and "DeleteDataYes" (0xd again for the second
// question). After deleting it shows a message (func_0209763c) and goes to 0x55.
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02117794_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
void func_0209763c(int a, int b, int c, int d);
void func_020af8b4(Unk_020b00a4* p, u8 v);
void func_020af948(Unk_020b00a4* p, const char* s);
}

// ---- the unit ----

// EVIDENCE: DeleteDataScreen: screen 0xd: top "FrontEnd/Screen/DeleteGameDataTopBG", title "DataMenuTitle", asks
//   "DataDeleteAllMsg1".. twice ("DeleteDataNo"/"DeleteDataYes") then deletes a profile, the custom tracks or all.
//   Was Unk_ov003_02117dd8.
struct DeleteDataScreen : FrontEndMenuScreen {
    s32 unk_E8;  // the screen to go back to
    u8 unk_EC;   // the first question was answered
    s32 unk_F0;  // what to delete: 1, 2 the profile unk_F4, 3 the custom tracks, 4 all
    u8 unk_F4;

    DeleteDataScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~DeleteDataScreen() {}
    virtual void enter(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/DeleteGameDataTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankBottom_1bit"; }
    virtual BOOL onItemChosen(int i);
    virtual BOOL onBack();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

// Clears the save tables' three objects of profile k (the profile's name with them).
static inline void Unk_ov003_02117794_clear(u8 k) {
    SaveTables* q = saveTables;
    u8 cur = q->profile;
    q->profile = k;
    q->tables[q->profile * 3].table->reset();
    q->tables[q->profile * 3 + 1].table->reset();
    q->tables[q->profile * 3 + 2].table->reset();
    char name[11] = {0};
    func_020af948((Unk_020b00a4*)q->tables[q->profile * 3].table, name);
    func_020af8b4((Unk_020b00a4*)q->tables[q->profile * 3].table, 1);
    q->profile = cur;
}

DeleteDataScreen::DeleteDataScreen() : FrontEndMenuScreen(0xd), unk_E8(0x98), unk_EC(0), unk_F0(0), unk_F4(0xff) {}

void DeleteDataScreen::enter(int arg) {
    if (arg != 0xd) {
        unk_E8 = arg;
    }
    FrontEndMenuScreen::enter(arg);
}

void DeleteDataScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("DeleteDataNo", unk_E8, 0, 0, 0, 0));
    if (unk_EC != 0) {
        items->push_back(Unk_020d1c4c("DeleteDataYes", unk_E8, 0, 0, 0, 0));
    } else {
        items->push_back(Unk_020d1c4c("DeleteDataYes", 0xd, 0, 0, 0, 0));
    }
    p->unk_30 = FX32_CONST(150);
    p->unk_34 = FX32_CONST(11);
    p->unk_04 = unk_E8;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(106);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

void DeleteDataScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "DataMenuTitle");
    a.ptr->func_0209073c(func_0208f868(title.get()));
    const char* msg;
    if (unk_EC == 0) {
        switch (unk_F0) {
        case 4:
            msg = "DataDeleteAllMsg1";
            break;
        case 3:
            msg = "DataDeleteCustomMsg1";
            break;
        case 1:
        case 2:
            msg = "DataDeleteProfileMsg1";
            break;
        }
    } else {
        switch (unk_F0) {
        case 4:
            msg = "DataDeleteAllMsg2";
            break;
        case 3:
            msg = "DataDeleteCustomMsg2";
            break;
        case 1:
        case 2:
            msg = "DataDeleteProfileMsg2";
            break;
        }
    }
    b.ptr->func_0209073c(func_02091010(data_020ffc08, msg, FX32_CONST(128), FX32_CONST(40), 1, 1, 0, FX32_CONST(252)));
}

BOOL DeleteDataScreen::onItemChosen(int i) {
    if (i == 0) {
        unk_EC = 0;
        unk_F0 = 0;
        unk_F4 = 0xff;
    } else if (unk_EC == 0) {
        unk_EC = 1;
    } else {
        switch (unk_F0) {
        case 1:
            Unk_ov003_02117794_clear(unk_F4);
            unk_EC = 0;
            unk_F0 = 0;
            unk_F4 = 0xff;
            func_0209763c(0x90, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        case 2:
            for (u8 k = 0; k < 3; k++) {
                Unk_ov003_02117794_clear(k);
            }
            unk_EC = 0;
            unk_F0 = 0;
            unk_F4 = 0xff;
            func_0209763c(unk_E8, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        case 3:
            for (int k = data_020ffdc8->func_020d1ad8() - 1; k >= 0; k--) {
                data_020ffdc8->func_020d145c(k);
            }
            unk_EC = 0;
            unk_F0 = 0;
            unk_F4 = 0xff;
            func_0209763c(unk_E8, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        case 4:
            for (u8 k = 0; k < 3; k++) {
                Unk_ov003_02117794_clear(k);
            }
            for (int k = data_020ffdc8->func_020d1ad8() - 1; k >= 0; k--) {
                data_020ffdc8->func_020d145c(k);
            }
            unk_EC = 0;
            unk_F0 = 0;
            unk_F4 = 0xff;
            func_0209763c(unk_E8, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        }
    }
    return TRUE;
}

BOOL DeleteDataScreen::onBack() {
    unk_EC = 0;
    unk_F0 = 0;
    unk_F4 = 0xff;
    return TRUE;
}

// Tells the delete data screen (0xd) what to delete (unk_F0) and which profile (unk_F4).
extern "C" void func_ov003_021177f4(s32 what, u8 profile) {
    DeleteDataScreen* s = (DeleteDataScreen*)stateMachine->getState(0xd);
    s->unk_F0 = what;
    s->unk_F4 = profile;
    s->unk_EC = 0;
}
