// Overlay 3, 0x02119374..0x021196dc (.text), 0x02125b38..0x02125e04 (.data): one translation unit, Thumb code but the
// copies of the inline functions of the base class and the derived classes' vf27..vf29 (ARM).
//
// The environment menu of the shop (title "RaceEnviromentSelectMenuTitle"): ShopEnvironmentSelectScreen, an abstract class
// derived from FrontEndMenuScreen (src/unk_ov003_0211fbb0.h), and three classes derived from it, which 0x02042b70
// creates (src/unk_02042a10.cpp): ShopTracksEnvironmentScreen (index 0x7d), ShopBlocksEnvironmentScreen (0x7b) and ShopSkinsEnvironmentScreen
// (0x7c). They differ only in vf27..vf29, the screens its three items ("EnvironmentStadiumButton",
// "EnvironmentDesertButton", "EnvironmentRallyButton") lead to; back to 0x78 (the shop). vf5 stores the chosen
// environment in the menu state (func_ov003_0211bd18); vf3, entered from one of the nine screens 0x7e..0x86, goes
// straight back to its own screen (func_0209763c).
// The object starts with the copies of the base's inline functions (D1, vf10, vf11, D0), then the derived classes'
// constructors and the base's Thumb functions in the reverse of their order here, then the derived classes' copies
// (each class's D1/D0, then their vf27..vf29).
// See docs/2026-12-10_object_ov003_02119374_notes.md. Names are placeholders except where the code shows what a thing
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
void func_0209763c(int a, int b, int c, int d);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

// REVISIT: named after its vtable (its constructor is inline in the three derived classes' constructors).
// EVIDENCE: ShopEnvironmentSelectScreen: the abstract base of the shop's environment menus 0x7b..0x7d: top
//   "FrontEnd/Screen/EnvironmentTopBG", title "RaceEnviromentSelectMenuTitle", items
//   "EnvironmentStadiumButton"/"EnvironmentDesertButton"/"EnvironmentRallyButton" leading to vf27..vf29, back to
//   0x78 (ShopMenuScreen). Was Unk_ov003_02125b38.
// EVIDENCE: slots (were vf27..vf29, the derived classes' with them): stadiumScreen vf27, desertScreen vf28,
//   rallyScreen vf29: the screens "EnvironmentStadiumButton", "EnvironmentDesertButton" and
//   "EnvironmentRallyButton" lead to (0x84/0x7e/0x81, 0x85/0x7f/0x82, 0x86/0x80/0x83).
struct ShopEnvironmentSelectScreen : FrontEndMenuScreen {
    ShopEnvironmentSelectScreen(u32 index) : FrontEndMenuScreen(index) {}
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~ShopEnvironmentSelectScreen() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/EnvironmentTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    // the screens the three environments lead to
    virtual u32 stadiumScreen() = 0;
    virtual u32 desertScreen() = 0;
    virtual u32 rallyScreen() = 0;
};

#include <nitro/codereset.h>

void ShopEnvironmentSelectScreen::enter(int arg) {
    // the nine screens 0x7e..0x86 (vf27..vf29 of the three classes)
    if ((u32)(arg - 0x7e) <= 0x86 - 0x7e) {
        func_0209763c(index, 1, 1, 3);
        return;
    }
    FrontEndMenuScreen::enter(arg);
}

void ShopEnvironmentSelectScreen::leave(int arg) {
    func_ov003_0211bd18(data_027e0c00, selected);
    FrontEndMenuScreen::leave(arg);
}

void ShopEnvironmentSelectScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "RaceEnviromentSelectMenuTitle"));
}

void ShopEnvironmentSelectScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("EnvironmentStadiumButton", stadiumScreen(), 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("EnvironmentDesertButton", desertScreen(), 2, 0, 0, 0));
    items->push_back(Unk_020d1c4c("EnvironmentRallyButton", rallyScreen(), 2, 0, 0, 0));
    p->unk_04 = 0x78;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

// EVIDENCE: ShopTracksEnvironmentScreen: screen 0x7d (the shop menu's "ShopTracksButton"): its items lead to the
//   track lists 0x84..0x86. Was Unk_ov003_02119414.
struct ShopTracksEnvironmentScreen : ShopEnvironmentSelectScreen {
    ShopTracksEnvironmentScreen();
    virtual u32 stadiumScreen();
    virtual u32 desertScreen();
    virtual u32 rallyScreen();
};

// EVIDENCE: ShopBlocksEnvironmentScreen: screen 0x7b (the shop menu's "ShopBlocksButton"): its items lead to the
//   block lists 0x7e..0x80. Was Unk_ov003_021193f4.
struct ShopBlocksEnvironmentScreen : ShopEnvironmentSelectScreen {
    ShopBlocksEnvironmentScreen();
    virtual u32 stadiumScreen();
    virtual u32 desertScreen();
    virtual u32 rallyScreen();
};

// EVIDENCE: ShopSkinsEnvironmentScreen: screen 0x7c (the shop menu's "ShopSkinsButton"): its items lead to the skin
//   lists 0x81..0x83. Was Unk_ov003_021193d4.
struct ShopSkinsEnvironmentScreen : ShopEnvironmentSelectScreen {
    ShopSkinsEnvironmentScreen();
    virtual u32 stadiumScreen();
    virtual u32 desertScreen();
    virtual u32 rallyScreen();
};

ShopTracksEnvironmentScreen::ShopTracksEnvironmentScreen() : ShopEnvironmentSelectScreen(0x7d) {}
ShopBlocksEnvironmentScreen::ShopBlocksEnvironmentScreen() : ShopEnvironmentSelectScreen(0x7b) {}
ShopSkinsEnvironmentScreen::ShopSkinsEnvironmentScreen() : ShopEnvironmentSelectScreen(0x7c) {}

#include <nitro/code32.h>
inline u32 ShopTracksEnvironmentScreen::stadiumScreen() { return 0x84; }
inline u32 ShopTracksEnvironmentScreen::desertScreen() { return 0x85; }
inline u32 ShopTracksEnvironmentScreen::rallyScreen() { return 0x86; }
inline u32 ShopBlocksEnvironmentScreen::stadiumScreen() { return 0x7e; }
inline u32 ShopBlocksEnvironmentScreen::desertScreen() { return 0x7f; }
inline u32 ShopBlocksEnvironmentScreen::rallyScreen() { return 0x80; }
inline u32 ShopSkinsEnvironmentScreen::stadiumScreen() { return 0x81; }
inline u32 ShopSkinsEnvironmentScreen::desertScreen() { return 0x82; }
inline u32 ShopSkinsEnvironmentScreen::rallyScreen() { return 0x83; }
#include <nitro/codereset.h>
