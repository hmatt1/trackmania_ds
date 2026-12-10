// Overlay 3, 0x021097d4..0x02109a40 (.text), 0x02123b50..0x02123cc4 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM). The first part of the options menu's object (src/unk_ov003_02109ab4.h): the
// constructor is src/unk_ov003_02109ab4.cpp, and vf3 (0x02109a40) between them is still the ROM's code (its draft,
// one row off, is docs/drafts/unk_ov003_021097d4_vf3.cpp.txt).
//
// The options menu: its vf25 makes six items ("OptionsLangSelectButton" leading to 7, "OptionsControlOptionsButton" 10,
// "OptionsDisplayOptionsButton" 0xb, "OptionsSoundButton" 9, "OptionsCreditsButton" 0x53, "DeleteCustomButton" 0xd),
// six shown, the first at y 7, step 26, back to screen 5 (the main menu); its vf8 adds the title "OptionsMenuTitle";
// its vf24 refuses to leave while the save tables' func_02041c40 is true, as the profile menu's. Leaving for the
// language select (7) it keeps the language (unk_E8); leaving for the delete data screen (0xd) it tells it what to
// delete. The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in
// the reverse of their order here.
// See docs/2026-12-10_object_ov003_021097d4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"

#include "unk_ov003_02109ab4.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
void func_0209763c(int a, int b, int c, int d);

// REVISIT: overlay 3 (Thumb, the delete data screen's object 0x02117794): stores a and b in screen 0xd (its 0xf0,
// 0xf4) and clears its 0xec.
void func_ov003_021177f4(s32 a, u8 b);
}

// ---- the unit ----

void Unk_ov003_02109ab4::vf5(int arg) {
    Unk_ov003_0211113c::vf5(arg);
    if (arg == 7) {
        unk_E8 = data_020ffbe0->unk_00;
    } else if (arg == 0xd) {
        func_ov003_021177f4(3, 0xff);
    }
}

void Unk_ov003_02109ab4::vf8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_ov003_0211113c::vf8(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "OptionsMenuTitle"));
}

void Unk_ov003_02109ab4::vf25(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("OptionsLangSelectButton", 7, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("OptionsControlOptionsButton", 10, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("OptionsDisplayOptionsButton", 0xb, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("OptionsSoundButton", 9, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("OptionsCreditsButton", 0x53, 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("DeleteCustomButton", 0xd, 0, 0, 0, 0));
    p->unk_04 = 5;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 6;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

BOOL Unk_ov003_02109ab4::vf24() {
    if (data_020f361c->func_02041c40()) {
        func_0209763c(5, 1, 0, 3);
        vf13(0x55, 2, 0, 0, 1);
        return FALSE;
    }
    return TRUE;
}
