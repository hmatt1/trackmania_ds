// Overlay 3, 0x02100674..0x02100824 (.text), 0x02121e6c..0x02121f80 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// ShopMenuScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x78), derived from
// FrontEndMenuScreen (src/unk_ov003_0211fbb0.h): the shop menu. Its vf25 makes three items ("ShopSkinsButton" leading
// to 0x7c, "ShopBlocksButton" 0x7b, "ShopTracksButton" 0x7d), three shown, the first at y 7, step 26, back to screen
// 5 (the main menu); its vf8 adds the title "ShopMenuTitle". The object starts with the copies of its inline
// functions (D1, vf10, vf11, D0), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02100674_notes.md. Names are placeholders except where the code shows what a thing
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
}

// ---- the unit ----

// EVIDENCE: ShopMenuScreen: screen 0x78, the shop menu: top "FrontEnd/Screen/ShopTopScreenBG", title
//   "ShopMenuTitle", items "ShopSkinsButton" (0x7c), "ShopBlocksButton" (0x7b), "ShopTracksButton" (0x7d); the main
//   menu's "ShopButton" leads to it. Was Unk_ov003_0210080c.
struct ShopMenuScreen : FrontEndMenuScreen {
    ShopMenuScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~ShopMenuScreen() {}
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ShopTopScreenBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

ShopMenuScreen::ShopMenuScreen() : FrontEndMenuScreen(0x78) {}

void ShopMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "ShopMenuTitle"));
}

void ShopMenuScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("ShopSkinsButton", 0x7c, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ShopBlocksButton", 0x7b, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ShopTracksButton", 0x7d, 0, 0, 0, 0));
    p->unk_04 = 5;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}
