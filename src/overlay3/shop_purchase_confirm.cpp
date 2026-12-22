// Overlay 3, 0x021196dc..0x02119e44 (.text), 0x02125e04..0x02125f50 (.data): one translation unit, all ARM code.
//
// The shop's purchase confirmation: ShopPurchaseConfirmScreen (index 0x79), derived from FrontEndMenuScreen
// (src/overlay3/front_end_menu_item.h). The shop's lists (src/overlay3/shop_lists_base.cpp, vf5) give it the thing to buy
// (setItem: its number itemNumber, its kind itemKind (0 a track, 1 a block of the current environment, 2 a skin)
// and its name itemName). vf8 shows the environment's title, the list's text and "ShopConfirmPurchase" with the name and
// the price; vf25 makes "YesButtonText" and "NoButtonText", both back to the list (unk_10); vf23 on yes buys: clears
// the thing's flag in the profile's flags (setTrackLock/88/48) and takes the price from its coins (spendCoppers).
// vf3, entered from one of the six lists with a 3D view, 0x7e..0x83 (the blocks' and skins'; not the tracks' 0x84..0x86)
// (from3dShopList), changes the bottom background to "FrontEnd/Screen/BlankConfirmScreen_1Bit"; vf7 then keeps that
// list's 3D view running (updateBlockModel / updateSkinView).
// The object is ARM throughout: its functions in the reverse of their order here, the destructor's copies (D0, D1)
// before the constructor.
// See docs/2026-12-10_object_ov003_021196dc_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "name_table.h"
#include "menus/text_table.h"
#include "save_tables.h"
#include "state_machine.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
// The lists 0x81..0x83 (overlay 3's 0x02118bf0, 0x02118df8, 0x02119000): their base's updateSkinView (shows the
// skin asked for and turns the camera) is the one function of it this unit calls.
#include "shop_skin_viewer.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;

// REVISIT: as src/menus/shop_block_list_screen.cpp has it.
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 fadeLeft;  // See src/overlay3/background_crossfader.cpp. Was unk_08.
    u8 unk_0C[0x18 - 0x0C];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen screens[2];  // See src/overlay3/background_crossfader.cpp. Was unk_04, unk_1C.
    u8 unk_34[0x38 - 0x34];
};

// The lists 0x7e..0x80 (src/menus/shop_block_list_screen.cpp): only the function this unit calls (updates the block's
// 3D model: loads it after a fade, turns it).
struct ShopBlockListScreen {
    void updateBlockModel();
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;
extern BackgroundFader* backgroundFader;

TextNode* makeSubtitleByName(UiSpriteTable* self, const char* name);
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

// backgroundFader's functions (overlay 3, ARM)
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}

// ---- the unit ----

// EVIDENCE: ShopPurchaseConfirmScreen: screen 0x79: "ShopConfirmPurchase" with the thing's name and price,
//   "YesButtonText"/"NoButtonText"; yes clears the thing's lock flag and takes the coins; ShopListScreen leads to
//   it. Was Unk_ov003_02119e20.
struct ShopPurchaseConfirmScreen : FrontEndMenuScreen {
    s32 itemNumber;  // EVIDENCE: setItem's a: the track / block / skin number whose shop entry gives the price (getTrackShopEntry, ...) and is unlocked when bought. Was unk_E8.
    u32 itemKind;  // EVIDENCE: setItem's b: its low 3 bits pick the shop table (0 track, 1 block, 2 skin). Was unk_EC.
    char itemName[256];  // EVIDENCE: setItem's name (copyString), shown in "ShopConfirmPurchase" with the price. Was unk_F0.
    // EVIDENCE: enter's argument is one of the shop lists with a 3D view, 0x7e..0x83 (blocks, skins; not the track
    //   lists 0x84..0x86); the confirm background then goes on the shown list and updateScreen keeps the list's model
    //   / skin view running. Was unk_1F0, then fromShopList.
    u8 from3dShopList;

    ShopPurchaseConfirmScreen();
    ~ShopPurchaseConfirmScreen();
    virtual void enter(int prevState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* bottomScreenBackground();
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
    void setItem(s32 itemNumber_, s32 itemKind_, const char* name);
};

// The save tables' records of the current profile: i 1 the flags, 2 the coins.
#define UNK_OV003_021196DC_REC(q, i) ((q)->tables[(q)->profile * 3 + (i)].table)

ShopPurchaseConfirmScreen::ShopPurchaseConfirmScreen() : FrontEndMenuScreen(0x79) {}

ShopPurchaseConfirmScreen::~ShopPurchaseConfirmScreen() {}

void ShopPurchaseConfirmScreen::enter(int prevState) {
    if ((u32)(prevState - 0x7e) <= 0x83 - 0x7e) {
        from3dShopList = TRUE;
    } else {
        from3dShopList = FALSE;
    }
    FrontEndMenuScreen::enter(prevState);
    if (from3dShopList) {
        showBackground(backgroundFader, &backgroundFader->screens[1],
                            NameId<MapNames>("FrontEnd/Screen/BlankConfirmScreen_1Bit"), 6);
    }
}

void ShopPurchaseConfirmScreen::updateScreen(int frames) {
    if (from3dShopList) {
        s32 back = prevScreen;
        if (back == 0x81) {
            ((ShopSkinListScreen*)stateMachine->getState(0x81))->updateSkinView();
        } else if (back == 0x82) {
            ((ShopSkinListScreen*)stateMachine->getState(0x82))->updateSkinView();
        } else if (back == 0x83) {
            ((ShopSkinListScreen*)stateMachine->getState(0x83))->updateSkinView();
        } else if (back == 0x7e) {
            ((ShopBlockListScreen*)stateMachine->getState(0x7e))->updateBlockModel();
        } else if (back == 0x7f) {
            ((ShopBlockListScreen*)stateMachine->getState(0x7f))->updateBlockModel();
        } else if (back == 0x80) {
            ((ShopBlockListScreen*)stateMachine->getState(0x80))->updateBlockModel();
        }
    }
    FrontEndMenuScreen::updateScreen(frames);
}

void ShopPurchaseConfirmScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    const char* title;
    u16 price;
    Progression* progression_ = progression;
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
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    titleMenu_.ptr->addNode(
        makeSubtitleByName(uiSpriteTable_, ((ShopListScreen*)stateMachine->getState(prevScreen))->listTitle()));
    price = 0;
    u32 kind = itemKind & 7;
    if (kind == 0) {
        price = getTrackShopEntry(progression_, itemNumber)->price;
    } else if (kind == 1) {
        price = getBlockShopEntry(progression_, menuStateGetEnvironment(menuState), itemNumber)->price;
    } else if (kind == 2) {
        price = getSkinShopEntry(progression_, itemNumber)->price;
    }
    TextTable* textTable_ = textTable;
    char buf[100];
    formatString(buf, 100, textTableGetText(textTable_, textTableFindId(textTable_, "ShopConfirmPurchase")), itemName, price);
    itemMenu_.ptr->addNode(makeText(uiFactory, buf, 0xf7000, 0x1e000, 1, 2, 1, 0xf2000));
}

void ShopPurchaseConfirmScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("YesButtonText", prevScreen, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("NoButtonText", prevScreen, 0, 0, 0, 0));
    layout_->backScreen = prevScreen;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 2;
    layout_->firstY = 0x6a000;
    layout_->itemStep = 0x1a000;
}

BOOL ShopPurchaseConfirmScreen::onItemChosen(int itemIndex) {
    if (itemIndex == 0) {
        SaveTables* saveTables_ = saveTables;
        ProfileProgress* coins = (ProfileProgress*)UNK_OV003_021196DC_REC(saveTables_, 2);
        ShopLocks* flags = (ShopLocks*)UNK_OV003_021196DC_REC(saveTables_, 1);
        Progression* progression_ = progression;
        u32 kind = itemKind & 7;
        if (kind == 0) {
            flags->setTrackLock(itemNumber, 0);
            coins->spendCoppers((u16)getTrackShopEntry(progression_, itemNumber)->price);
        } else if (kind == 1) {
            BlockShopEntry* blockShopEntry = getBlockShopEntry(progression_, menuStateGetEnvironment(menuState), itemNumber);
            flags->setBlockLock(menuStateGetEnvironment(menuState), itemNumber, 0);
            coins->spendCoppers((u16)blockShopEntry->price);
        } else if (kind == 2) {
            flags->setSkinLock(itemNumber, 0);
            coins->spendCoppers((u16)getSkinShopEntry(progression_, itemNumber)->price);
        }
    }
    return TRUE;
}

// EVIDENCE: the item to buy: its number (itemNumber), kind (itemKind: track, block, skin) and name; the shop lists
//   call it with the chosen entry before opening the screen. Was func_ov003_021196f4.
void ShopPurchaseConfirmScreen::setItem(s32 itemNumber_, s32 itemKind_, const char* name) {
    itemNumber = itemNumber_;
    itemKind = itemKind_;
    copyString(itemName, name);
}

const char* ShopPurchaseConfirmScreen::bottomScreenBackground() {
    return from3dShopList ? NULL : "FrontEnd/Screen/GenericBlankBottom_1bit";
}

#include <nitro/codereset.h>

