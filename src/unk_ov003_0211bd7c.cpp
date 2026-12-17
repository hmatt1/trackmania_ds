// Overlay 3, 0x0211bd7c..0x0211bf74 (.text), 0x02126488..0x021265a8 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The time of day menu ("DaytimeMenuTitle"): TimeOfDayMenuScreen (index 0x69), derived from FrontEndMenuScreen
// (src/unk_ov003_0211fbb0.h). Its vf25 makes three items ("DaytimeSunriseButton", "DaytimeDaytimButton",
// "DaytimeSunsetButton"), each leading to 0x5b, three shown, back to 99 (the last of the environment menus); its vf23
// stores the chosen time (0..2) in the menu state (func_ov003_0211bc90).
// The object starts with the copies of the inline functions (D1, vf11, vf10, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0211bd7c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// data_027e0c00's functions (overlay 3, ARM, src/unk_ov003_0211bc88.cpp)
void func_ov003_0211bc90(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

// EVIDENCE: TimeOfDayMenuScreen: screen 0x69: top "FrontEnd/Screen/SunsetTopBG", title "DaytimeMenuTitle", items
//   "DaytimeSunriseButton"/"DaytimeDaytimButton"/"DaytimeSunsetButton" (to 0x5b), back to 99
//   (EditorEnvironmentSelectScreen). Was Unk_ov003_0211bf5c.
struct TimeOfDayMenuScreen : FrontEndMenuScreen {
    TimeOfDayMenuScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~TimeOfDayMenuScreen() {}
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    // REVISIT: vf11 declared before vf10 for the order of their copies and strings (vf11's first in the ROM).
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/SunsetTopBG"; }
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

TimeOfDayMenuScreen::TimeOfDayMenuScreen() : FrontEndMenuScreen(0x69) {}

void TimeOfDayMenuScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("DaytimeSunriseButton", 0x5b, 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("DaytimeDaytimButton", 0x5b, 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("DaytimeSunsetButton", 0x5b, 2, 0, 0, 0));
    p->unk_04 = 99;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

BOOL TimeOfDayMenuScreen::onItemChosen(int i) {
    Unk_027e0c00* o = data_027e0c00;
    switch (i) {
    case 0:
        func_ov003_0211bc90(o, 0);
        break;
    case 1:
        func_ov003_0211bc90(o, 1);
        break;
    case 2:
        func_ov003_0211bc90(o, 2);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void TimeOfDayMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "DaytimeMenuTitle"));
}
