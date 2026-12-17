// Overlay 3, 0x02117fd0..0x02118458 (.text), 0x02125508..0x02125634 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The shop's lists' base class ShopListScreen (src/unk_ov003_0211fbb0.h), derived from FrontEndMenuScreen: the
// main module's ShopBlockListScreen (src/unk_020cf7e8.cpp) and overlay 3's three lists after this object derive from it. Its
// vf28 adds one thing to buy (kind 0 a track, 1 a block of the current environment, 2 a skin; progression's
// records) as an item with its price ("%dc") leading to 0x79 (buy), 0x7a (too dear) or 0x98 (already owned); its vf25
// sets the layout (four rows, back to 0x78); its vf8 shows the environment's title, vf27's text and the coins
// ("%uc"); its vf5 gives the chosen item to screen 0x79 and keeps which one it was (unk_60).
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02117fd0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"

#define UNK_OV003_02118444_INLINES
#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acd60(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd28(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acaec(Unk_020ffcac* p, const char* s);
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
}

// Screen 0x79 (the object 0x02119694, ARM).
// REVISIT: only the function this unit calls (it stores a and b at 0xe8, 0xec and copies the name to 0xf0).
struct ShopPurchaseConfirmScreen : FrontEndMenuScreen {
    void func_ov003_021196f4(s32 a, s32 b, const char* name);
};

// ---- the unit ----

// The save tables' third record of the current profile (the coins).
static inline Unk_020cc8b0* Unk_ov003_02117fd0_coins() {
    SaveTables* q = saveTables;
    return (Unk_020cc8b0*)q->tables[q->profile * 3 + 2].table;
}

ShopListScreen::ShopListScreen(u32 index) : FrontEndMenuScreen(index) {}

void ShopListScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    Unk_020ffcac* m = data_020ffcac;
    b.ptr->func_0209073c(func_020acd60(m, 0));
    b.ptr->func_0209073c(func_020acd28(m, 0));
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
    m = data_020ffcac;
    a.ptr->func_0209073c(func_020acaec(m, listTitle()));
    char coins[12];
    func_0208a344(coins, 10, "%uc", Unk_ov003_02117fd0_coins()->func_020cc2a4(3));
    b.ptr->func_0209073c(func_02090fa4(data_020ffc08, coins, 0x80000, 0xb8000, 1, 1, 2, 0xfc000));
}

void ShopListScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    p->unk_04 = 0x78;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 4;
    p->unk_20 = 0xf8000;
    p->unk_18 = 0x21000;
    p->unk_1C = 0x1a000;
    p->unk_14 = 0;
    p->unk_38.x = -0x19fff;
    p->unk_38.y = 0x1000;
}

void ShopListScreen::leave(int arg) {
    if (arg == 0x79) {
        unk_60 = selected;
        Unk_020d1c4c* it = &unk_64[selected];
        // REVISIT: the item's text word read as the name.
        ((ShopPurchaseConfirmScreen*)stateMachine->getState(0x79))
            ->func_ov003_021196f4(it->unk_10, it->unk_14, (const char*)it->unk_00);
    } else if (arg == 0x7a) {
        unk_60 = selected;
    } else {
        unk_60 = 0;
    }
    FrontEndMenuScreen::leave(arg);
}

void ShopListScreen::addShopItem(Unk_ov003_0211113c_Items* items, u32 kind, s32 i) {
    Unk_020cc8b0* coins = Unk_ov003_02117fd0_coins();
    Progression* s = progression;
    u32 env = 0;
    u32 price = 0;
    u8 owned = 0;
    const char* name;
    if (kind == 0) {
        env = getTrackShopEntry(s, i)->unk_00;
        price = (u16)getTrackShopEntry(s, i)->price;
        owned = getTrackShopEntry(s, i)->owned;
        name = getTrackShopEntry(s, i)->name;
    } else if (kind == 1) {
        BlockShopEntry* b = getBlockShopEntry(s, func_ov003_0211bd10(data_027e0c00), i);
        env = b->pieceId;
        price = (u16)b->price;
        owned = b->owned;
        name = b->name;
    } else if (kind == 2) {
        if (getSkinShopEntry(s, i)->notInShop == 1) {
            return;
        }
        env = getSkinShopEntry(s, i)->unk_00;
        price = (u16)getSkinShopEntry(s, i)->price;
        owned = getSkinShopEntry(s, i)->owned;
        name = getSkinShopEntry(s, i)->name;
    }
    u32 id = (env << 3) | kind;
    s32 next = 0x79;
    if (owned != 0) {
        next = 0x98;
    } else if (price > coins->func_020cc2a4(3)) {
        next = 0x7a;
    }
    Unk_020d1c4c item(name, next, 0, 0, 0, 0);
    item.unk_10 = i;
    item.unk_14 = id;
    char text[12];
    func_0208a344(text, 10, "%dc", price);
    func_0208a388((char*)item.unk_1D, text);
    item.unk_28.x = 0x5000;
    item.unk_28.y = 0;
    item.unk_1C = 1;
    items->push_back(item);
}
