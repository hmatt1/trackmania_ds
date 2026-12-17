// Overlay 3, 0x02117e0c..0x02117fd0 (.text), 0x021253fc..0x02125508 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// Unk_ov003_02117fb8, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0xc), derived from
// FrontEndMenuScreen (src/unk_ov003_0211fbb0.h): the delete data menu. Its vf25 makes two items ("DeleteCustomButton"
// and "DeleteAllButton", both leading to 0xd, the delete data screen), the first at y 7, step 26, back to screen 6
// (the options menu); its vf23 tells screen 0xd what to delete (3 or 4, func_ov003_021177f4); its vf8 adds the title
// "DataMenuTitle". The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb
// functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02117e0c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// REVISIT: overlay 3 (Thumb, the delete data screen's object 0x02117794): stores a and b in screen 0xd (its 0xf0,
// 0xf4) and clears its 0xec.
void func_ov003_021177f4(s32 a, u8 b);
}

// ---- the unit ----

struct Unk_ov003_02117fb8 : FrontEndMenuScreen {
    Unk_ov003_02117fb8();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_ov003_02117fb8() {}
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/DeleteGameDataTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

Unk_ov003_02117fb8::Unk_ov003_02117fb8() : FrontEndMenuScreen(0xc) {}

void Unk_ov003_02117fb8::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("DeleteCustomButton", 0xd, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("DeleteAllButton", 0xd, 0, 0, 0, 0));
    p->unk_04 = 6;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_20 = FX32_CONST(247);
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

void Unk_ov003_02117fb8::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "DataMenuTitle"));
}

BOOL Unk_ov003_02117fb8::onItemChosen(int i) {
    switch (i) {
    case 0:
        func_ov003_021177f4(3, 0xff);
        break;
    case 1:
        func_ov003_021177f4(4, 0xff);
        break;
    }
    return TRUE;
}
