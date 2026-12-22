// Overlay 3, 0x02117fd0..0x02118458 (.text), 0x02125508..0x02125634 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The shop's lists' base class ShopListScreen (src/overlay3/front_end_menu_item.h), derived from FrontEndMenuScreen: the
// main module's ShopBlockListScreen (src/menus/shop_block_list_screen.cpp) and overlay 3's three lists after this object derive from it. Its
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

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"
#include "state_machine.h"

#define UNK_OV003_02118444_INLINES
#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeLButton(UiSpriteTable* self, u32 kind);
MenuNode* makeRButton(UiSpriteTable* self, u32 kind);
MenuNode* makeSubtitleByName(UiSpriteTable* self, const char* name);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// progression's records by number: a track, a block of an environment, a skin
TrackShopEntry* getTrackShopEntry(Progression* self, s32 trackIndex);
BlockShopEntry* getBlockShopEntry(Progression* self, s32 env, s32 i);
SkinShopEntry* getSkinShopEntry(Progression* self, s32 skinIndex);

// menuState's functions (overlay 3, ARM)
s32 menuStateGetEnvironment(MenuState* self);
}

// Screen 0x79 (the object 0x02119694, ARM).
// REVISIT: only the function this unit calls (it stores a and b at 0xe8, 0xec and copies the name to 0xf0).
struct ShopPurchaseConfirmScreen : FrontEndMenuScreen {
    void setItem(s32 itemNumber_, s32 itemKind_, const char* name);
};

// ---- the unit ----

// The save tables' third record of the current profile (the coins).
static inline ProfileProgress* getCoinsProfileProgress() {
    SaveTables* saveTables_ = saveTables;
    return (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
}

ShopListScreen::ShopListScreen(u32 index_) : FrontEndMenuScreen(index_) {}

void ShopListScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    itemMenu_.ptr->addNode(makeLButton(uiSpriteTable_, 0));
    itemMenu_.ptr->addNode(makeRButton(uiSpriteTable_, 0));
    const char* title;
    switch (menuStateGetEnvironment(menuState)) {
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
    titleMenu_.ptr->addNode(makeTextByName(uiFactory, title, 0xf7000, 0x38000, 4, 2, 2, 0xfc000));
    uiSpriteTable_ = uiSpriteTable;
    titleMenu_.ptr->addNode(makeSubtitleByName(uiSpriteTable_, listTitle()));
    char coins[12];
    formatString(coins, 10, "%uc", getCoinsProfileProgress()->getCoppers(3));
    itemMenu_.ptr->addNode(makeText(uiFactory, coins, 0x80000, 0xb8000, 1, 1, 2, 0xfc000));
}

void ShopListScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    layout_->backScreen = 0x78;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 4;
    layout_->itemRightX = 0xf8000;
    layout_->firstY = 0x21000;
    layout_->itemStep = 0x1a000;
    layout_->wraps = 0;
    layout_->rowSpritePos.x = -0x19fff;
    layout_->rowSpritePos.y = 0x1000;
}

void ShopListScreen::leave(int nextState) {
    if (nextState == 0x79) {
        startItem = selected;
        FrontEndMenuItem* it = &menuItems[selected];
        // REVISIT: the item's text word read as the name.
        ((ShopPurchaseConfirmScreen*)stateMachine->getState(0x79))
            ->setItem(it->entryIndex, it->unk_14, (const char*)it->text);
    } else if (nextState == 0x7a) {
        startItem = selected;
    } else {
        startItem = 0;
    }
    FrontEndMenuScreen::leave(nextState);
}

void ShopListScreen::addShopItem(FrontEndMenuItems* items, u32 kind, s32 entryIndex) {
    ProfileProgress* coins = getCoinsProfileProgress();
    Progression* progression_ = progression;
    u32 env = 0;
    u32 price = 0;
    u8 owned = 0;
    const char* name;
    if (kind == 0) {
        env = getTrackShopEntry(progression_, entryIndex)->unk_00;
        price = (u16)getTrackShopEntry(progression_, entryIndex)->price;
        owned = getTrackShopEntry(progression_, entryIndex)->owned;
        name = getTrackShopEntry(progression_, entryIndex)->name;
    } else if (kind == 1) {
        BlockShopEntry* blockShopEntry = getBlockShopEntry(progression_, menuStateGetEnvironment(menuState), entryIndex);
        env = blockShopEntry->pieceId;
        price = (u16)blockShopEntry->price;
        owned = blockShopEntry->owned;
        name = blockShopEntry->name;
    } else if (kind == 2) {
        if (getSkinShopEntry(progression_, entryIndex)->notInShop == 1) {
            return;
        }
        env = getSkinShopEntry(progression_, entryIndex)->unk_00;
        price = (u16)getSkinShopEntry(progression_, entryIndex)->price;
        owned = getSkinShopEntry(progression_, entryIndex)->owned;
        name = getSkinShopEntry(progression_, entryIndex)->name;
    }
    u32 id = (env << 3) | kind;
    s32 next = 0x79;
    if (owned != 0) {
        next = 0x98;
    } else if (price > coins->getCoppers(3)) {
        next = 0x7a;
    }
    FrontEndMenuItem item(name, next, 0, 0, 0, 0);
    item.entryIndex = entryIndex;
    item.unk_14 = id;
    char text[12];
    formatString(text, 10, "%dc", price);
    copyString((char*)item.extraText, text);
    item.extraTextPos.x = 0x5000;
    item.extraTextPos.y = 0;
    item.hasExtraText = 1;
    items->push_back(item);
}

