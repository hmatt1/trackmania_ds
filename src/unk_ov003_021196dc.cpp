// Overlay 3, 0x021196dc..0x02119e44 (.text), 0x02125e04..0x02125f50 (.data): one translation unit, all ARM code.
//
// The shop's purchase confirmation: ShopPurchaseConfirmScreen (index 0x79), derived from FrontEndMenuScreen
// (src/unk_ov003_0211fbb0.h). The shop's lists (src/unk_ov003_02117fd0.cpp, vf5) give it the thing to buy
// (func_ov003_021196f4: its number unk_E8, its kind unk_EC (0 a track, 1 a block of the current environment, 2 a skin)
// and its name unk_F0). vf8 shows the environment's title, the list's text and "ShopConfirmPurchase" with the name and
// the price; vf25 makes "YesButtonText" and "NoButtonText", both back to the list (unk_10); vf23 on yes buys: clears
// the thing's flag in the profile's flags (setTrackLock/88/48) and takes the price from its coins (func_020cc1c0).
// vf3, entered from one of the six lists 0x7e..0x83 (unk_1F0), changes the bottom background to
// "FrontEnd/Screen/BlankConfirmScreen_1Bit"; vf7 then makes that list rebuild itself.
// The object is ARM throughout: its functions in the reverse of their order here, the destructor's copies (D0, D1)
// before the constructor.
// See docs/2026-12-10_object_ov003_021196dc_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_020069b8.h"
#include "unk_020ffbe0.h"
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
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// progression's records by number: a track, a block of an environment, a skin
TrackShopEntry* getTrackShopEntry(Progression* s, s32 i);
BlockShopEntry* getBlockShopEntry(Progression* s, s32 env, s32 i);
SkinShopEntry* getSkinShopEntry(Progression* s, s32 i);

// data_027e0c00's functions (overlay 3, ARM)
s32 func_ov003_0211bd10(Unk_027e0c00* o);

// data_027e0bfc's functions (overlay 3, ARM)
void func_ov003_02115b94(Unk_027e0bfc* o, Unk_027e0bfc_Bg* bg, const Unk_020069b8_T<Unk_020f3600>& key, int n);
}

// ---- the unit ----

// EVIDENCE: ShopPurchaseConfirmScreen: screen 0x79: "ShopConfirmPurchase" with the thing's name and price,
//   "YesButtonText"/"NoButtonText"; yes clears the thing's lock flag and takes the coins; ShopListScreen leads to
//   it. Was Unk_ov003_02119e20.
struct ShopPurchaseConfirmScreen : FrontEndMenuScreen {
    s32 unk_E8;        // the thing's number
    u32 unk_EC;        // its kind (the low 3 bits): 0 a track, 1 a block, 2 a skin
    char unk_F0[256];  // its name
    u8 unk_1F0;        // entered from one of the lists 0x7e..0x83

    ShopPurchaseConfirmScreen();
    ~ShopPurchaseConfirmScreen();
    virtual void enter(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* bottomScreenBackground();
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
    void func_ov003_021196f4(s32 a, s32 b, const char* name);
};

// The save tables' records of the current profile: i 1 the flags, 2 the coins.
#define UNK_OV003_021196DC_REC(q, i) ((q)->tables[(q)->profile * 3 + (i)].table)

ShopPurchaseConfirmScreen::ShopPurchaseConfirmScreen() : FrontEndMenuScreen(0x79) {}

ShopPurchaseConfirmScreen::~ShopPurchaseConfirmScreen() {}

void ShopPurchaseConfirmScreen::enter(int arg) {
    if ((u32)(arg - 0x7e) <= 0x83 - 0x7e) {
        unk_1F0 = TRUE;
    } else {
        unk_1F0 = FALSE;
    }
    FrontEndMenuScreen::enter(arg);
    if (unk_1F0) {
        func_ov003_02115b94(data_027e0bfc, &data_027e0bfc->unk_1C,
                            Unk_020069b8_T<Unk_020f3600>("FrontEnd/Screen/BlankConfirmScreen_1Bit"), 6);
    }
}

void ShopPurchaseConfirmScreen::updateScreen(int arg) {
    if (unk_1F0) {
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
    FrontEndMenuScreen::updateScreen(arg);
}

void ShopPurchaseConfirmScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    const char* title;
    u16 price;
    Progression* s = progression;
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
    price = 0;
    u32 kind = unk_EC & 7;
    if (kind == 0) {
        price = getTrackShopEntry(s, unk_E8)->price;
    } else if (kind == 1) {
        price = getBlockShopEntry(s, func_ov003_0211bd10(data_027e0c00), unk_E8)->price;
    } else if (kind == 2) {
        price = getSkinShopEntry(s, unk_E8)->price;
    }
    Unk_020ffbe0* t = data_020ffbe0;
    char buf[100];
    func_0208a344(buf, 100, func_0208a4a4(t, func_0208a4c8(t, "ShopConfirmPurchase")), unk_F0, price);
    b.ptr->func_0209073c(func_02090fa4(data_020ffc08, buf, 0xf7000, 0x1e000, 1, 2, 1, 0xf2000));
}

void ShopPurchaseConfirmScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("YesButtonText", prevScreen, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("NoButtonText", prevScreen, 0, 0, 0, 0));
    p->unk_04 = prevScreen;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 2;
    p->unk_18 = 0x6a000;
    p->unk_1C = 0x1a000;
}

BOOL ShopPurchaseConfirmScreen::onItemChosen(int i) {
    if (i == 0) {
        SaveTables* q = saveTables;
        Unk_020cc8b0* coins = (Unk_020cc8b0*)UNK_OV003_021196DC_REC(q, 2);
        ShopLocks* flags = (ShopLocks*)UNK_OV003_021196DC_REC(q, 1);
        Progression* s = progression;
        u32 kind = unk_EC & 7;
        if (kind == 0) {
            flags->setTrackLock(unk_E8, 0);
            coins->func_020cc1c0((u16)getTrackShopEntry(s, unk_E8)->price);
        } else if (kind == 1) {
            BlockShopEntry* b = getBlockShopEntry(s, func_ov003_0211bd10(data_027e0c00), unk_E8);
            flags->setBlockLock(func_ov003_0211bd10(data_027e0c00), unk_E8, 0);
            coins->func_020cc1c0((u16)b->price);
        } else if (kind == 2) {
            flags->setSkinLock(unk_E8, 0);
            coins->func_020cc1c0((u16)getSkinShopEntry(s, unk_E8)->price);
        }
    }
    return TRUE;
}

void ShopPurchaseConfirmScreen::func_ov003_021196f4(s32 a, s32 b, const char* name) {
    unk_E8 = a;
    unk_EC = b;
    func_0208a388(unk_F0, name);
}

const char* ShopPurchaseConfirmScreen::bottomScreenBackground() {
    return unk_1F0 ? NULL : "FrontEnd/Screen/GenericBlankBottom_1bit";
}

#include <nitro/codereset.h>
