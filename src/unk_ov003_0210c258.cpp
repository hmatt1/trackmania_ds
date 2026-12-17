// Overlay 3, 0x0210c258..0x0210c44c (.text), 0x02121838..0x0212189c (.rodata), 0x02124248..0x02124348 (.data): one
// translation unit, Thumb code but the copies of the inline functions (ARM).
//
// The data share confirmation: DataShareConfirmScreen (index 0x49, src/unk_ov003_0210c434.h), derived from
// FrontEndMenuScreen. The share host menu (src/unk_ov003_0210c0b0.cpp) gives it the track (func_ov003_0210c270: the
// record number, its item's unk_14 and the name). Its vf8 shows "NetConfirmTransferMsg" formatted with the track's
// name and "PlayerNameHere" (a char[100] built from .rodata) on the bottom screen; its vf25 makes "YesButtonText" and
// "NoButtonText", both leading back to unk_10, two rows, y 80, step 36.
// The object starts with the copies of the inline functions (vf10, vf11), then its Thumb functions in the reverse of
// their order here.
// See docs/2026-12-10_object_ov003_0210c258_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_020ffbe0.h"

#include "unk_ov003_0210c434.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

DataShareConfirmScreen::DataShareConfirmScreen() : FrontEndMenuScreen(0x49) {}

DataShareConfirmScreen::~DataShareConfirmScreen() {}

void DataShareConfirmScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    Unk_020ffc08* fonts = data_020ffc08;
    char msg[255];
    char name[100] = "PlayerNameHere";
    Unk_020ffbe0* t = data_020ffbe0;
    func_0208a344(msg, sizeof(msg), func_0208a4a4(t, func_0208a4c8(t, "NetConfirmTransferMsg")), unk_F0, name);
    b.ptr->func_0209073c(func_02090fa4(fonts, msg, FX32_CONST(246), FX32_CONST(35), 1, 2, 1, FX32_CONST(252)));
}

void DataShareConfirmScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("YesButtonText", prevScreen, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("NoButtonText", prevScreen, 0, 0, 0, 0));
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(80);
    p->unk_1C = FX32_CONST(36);
}

BOOL DataShareConfirmScreen::onItemChosen(int i) {
    return TRUE;
}

void DataShareConfirmScreen::func_ov003_0210c270(s32 a, s32 b, const char* name) {
    unk_E8 = a;
    unk_EC = b;
    func_0208a388(unk_F0, name);
}
