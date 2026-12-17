// Overlay 3, 0x0210c654..0x0210c80c (.text), 0x0212444c..0x02124598 (.data): one translation unit, Thumb code but the
// two background names (ARM).
//
// StatisticsMenuScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x88), derived from
// FrontEndMenuScreen (src/unk_ov003_0211fbb0.h): the statistics (results) menu. Its vf25 makes four items
// ("StatisticsRaceButton" leading to 0x89, "StatisticsPlatformButton" 0x8a, "StatisticsPuzzleButton" 0x8b,
// "StatisticsMultiplayerButton" 0x8c), four shown, the first at y 7, step 26, back to screen 0x87 (the profile menu);
// its vf8 adds the title "StatisticsMenuTitle". Unlike the main, shop, editor and profile menus, it declares no
// destructor: the implicit one's copies (D1, D0, Thumb, the class being read in Thumb mode) come first, then the
// copies of vf10 and vf11 (ARM: inline functions defined out of the class in an ARM block at the end, vf11 first for
// the order of their strings), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0210c654_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
}

// ---- the unit ----

// EVIDENCE: StatisticsMenuScreen: screen 0x88, the profile menu's "ProfileStatisticsButton": top
//   "FrontEnd/Screen/ResultsTopBG", title "StatisticsMenuTitle", items "StatisticsRaceButton" (0x89),
//   "StatisticsPlatformButton" (0x8a), "StatisticsPuzzleButton" (0x8b), "StatisticsMultiplayerButton" (0x8c). Was
//   Unk_ov003_0210c7f4.
struct StatisticsMenuScreen : FrontEndMenuScreen {
    StatisticsMenuScreen();
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

StatisticsMenuScreen::StatisticsMenuScreen() : FrontEndMenuScreen(0x88) {}

void StatisticsMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "StatisticsMenuTitle"));
}

void StatisticsMenuScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("StatisticsRaceButton", 0x89, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("StatisticsPlatformButton", 0x8a, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("StatisticsPuzzleButton", 0x8b, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("StatisticsMultiplayerButton", 0x8c, 0, 0, 0, 0));
    p->unk_04 = 0x87;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 4;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

#include <nitro/code32.h>

inline const char* StatisticsMenuScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericSixButtonBottomBG";
}

inline const char* StatisticsMenuScreen::topScreenBackground() {
    return "FrontEnd/Screen/ResultsTopBG";
}

#include <nitro/codereset.h>
