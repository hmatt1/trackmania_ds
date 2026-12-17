// Overlay 3, 0x02119e44..0x0211a4b4 (.text), 0x02125f50..0x02126040 (.data): one translation unit, all ARM code.
//
// The shop's "not enough coins" screen: ShopInsufficientFundsScreen (index 0x7a), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). The shop's lists (src/unk_ov003_02117fd0.cpp) lead to it for a thing dearer than the
// coins. vf8 shows the environment's title, the list's text (the list is screen unk_10) and "ShopInsufficentFunds",
// and two buttons (func_020acddc 0x17, func_020acd98 0x19); vf7 goes back to the list on either (keys 1000, 1001).
// As the purchase confirmation (src/unk_ov003_021196dc.cpp), vf3 sets unk_58 when entered from one of the lists
// 0x7e..0x83 and changes the bottom background ("FrontEnd/Screen/GenericBlankButtonBG_1bit"), vf11 is then NULL, and
// vf7 makes that list rebuild itself.
// The object is ARM throughout: its functions in the reverse of their order here, the destructor's copies (D0, D1)
// before the constructor.
// See docs/2026-12-10_object_ov003_02119e44_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_020069b8.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;

// REVISIT: as src/unk_020cf7e8.cpp has it.
struct Unk_027e0bfc_Bg {
    u8 unk_00[0x08];
    s32 unk_08;
    u8 unk_0C[0x18 - 0x0C];
};

struct Unk_027e0bfc {
    u8 unk_00[0x04];
    Unk_027e0bfc_Bg unk_04;
    Unk_027e0bfc_Bg unk_1C;
    u8 unk_34[0x38 - 0x34];
};

// The lists 0x7e..0x80 (src/unk_020cf7e8.cpp): only the function this unit calls (rebuilds the list).
struct ShopBlockListScreen {
    void func_020cfb40();
};

// The lists 0x81..0x83 (overlay 3's 0x02118bf0, 0x02118df8, 0x02119000): their base's function this unit calls
// (shows the skin asked for and turns the camera, src/unk_ov003_0211d3f4.cpp).
// REVISIT: only that function; the class is src/unk_ov003_0211e1b0.h, not included here (it would bring <string> and
// <vector> into this unit).
struct ShopSkinListScreen {
    void func_0211d634();
};

extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;
extern Unk_027e0bfc* data_027e0bfc;

Unk_0208fd8c* func_020acaec(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// data_027e0c00's functions (overlay 3, ARM)
s32 func_ov003_0211bd10(Unk_027e0c00* o);

// data_027e0bfc's functions (overlay 3, ARM)
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_020069b8_T<Unk_020f3600>& key, int n);
}

// ---- the unit ----

// EVIDENCE: ShopInsufficientFundsScreen: screen 0x7a: "ShopInsufficentFunds" (sic); ShopListScreen leads to it for
//   a thing dearer than the coins. Was Unk_ov003_0211a490.
struct ShopInsufficientFundsScreen : FrontEndScreen {
    u8 unk_58;  // entered from one of the lists 0x7e..0x83

    ShopInsufficientFundsScreen();
    ~ShopInsufficientFundsScreen();
    virtual void enter(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* bottomScreenBackground();
};

ShopInsufficientFundsScreen::ShopInsufficientFundsScreen() : FrontEndScreen(0x7a) {}

ShopInsufficientFundsScreen::~ShopInsufficientFundsScreen() {}

void ShopInsufficientFundsScreen::enter(int arg) {
    if ((u32)(arg - 0x7e) <= 0x83 - 0x7e) {
        unk_58 = TRUE;
    } else {
        unk_58 = FALSE;
    }
    FrontEndScreen::enter(arg);
    if (unk_58) {
        func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_1C,
                            Unk_020069b8_T<Unk_020f3600>("FrontEnd/Screen/GenericBlankButtonBG_1bit"), 6);
    }
}

void ShopInsufficientFundsScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    Unk_Ptr<Unk_02090a08> bottom = func_020d06f4();
    s32 key = bottom->func_020901f8();
    if ((u32)(key - 1000) <= 1001 - 1000) {
        goTo(prevScreen, 0, 0, 0, 1);
    }
    if (unk_58) {
        s32 back = prevScreen;
        if (back == 0x81) {
            ((ShopSkinListScreen*)stateMachine->getState(0x81))->func_0211d634();
        } else if (back == 0x82) {
            ((ShopSkinListScreen*)stateMachine->getState(0x82))->func_0211d634();
        } else if (back == 0x83) {
            ((ShopSkinListScreen*)stateMachine->getState(0x83))->func_0211d634();
        } else if (back == 0x7e) {
            ((ShopBlockListScreen*)stateMachine->getState(0x7e))->func_020cfb40();
        } else if (back == 0x7f) {
            ((ShopBlockListScreen*)stateMachine->getState(0x7f))->func_020cfb40();
        } else if (back == 0x80) {
            ((ShopBlockListScreen*)stateMachine->getState(0x80))->func_020cfb40();
        }
    }
}

void ShopInsufficientFundsScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndScreen::makeMenus(a, b);
    const char* title;
    switch (func_ov003_0211bd10(data_027e0c00)) {
    case 0:
        title = "EnvironmentStadiumTitle";
        break;
    case 1:
        title = "EnvironmentDesertTitle";
        break;
    case 2:
        title = "EnvironmentRallyTitle";
        break;
    }
    a.ptr->func_0209073c(func_02091010(data_020ffc08, title, 0xf7000, 0x38000, 4, 2, 2, 0xfc000));
    Unk_020ffcac* m = data_020ffcac;
    a.ptr->func_0209073c(
        func_020acaec(m, ((ShopListScreen*)stateMachine->getState(prevScreen))->listTitle()));
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "ShopInsufficentFunds", 0x80000, 0x3c000, 1, 1, 1, 0xf2000));
    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 0x17));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
}

const char* ShopInsufficientFundsScreen::bottomScreenBackground() {
    return unk_58 ? NULL : "FrontEnd/Screen/GenericBlankButtonBG";
}

#include <nitro/codereset.h>
