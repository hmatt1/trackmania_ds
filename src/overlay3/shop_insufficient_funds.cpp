// Overlay 3, 0x02119e44..0x0211a4b4 (.text), 0x02125f50..0x02126040 (.data): one translation unit, all ARM code.
//
// The shop's "not enough coins" screen: ShopInsufficientFundsScreen (index 0x7a), derived from FrontEndScreen
// (src/overlay3/front_end_menu_item.h). The shop's lists (src/overlay3/shop_lists_base.cpp) lead to it for a thing dearer than the
// coins. vf8 shows the environment's title, the list's text (the list is screen unk_10) and "ShopInsufficentFunds",
// and two buttons (makeAButton 0x17, makeBButton 0x19); vf7 goes back to the list on either (keys 1000, 1001).
// As the purchase confirmation (src/overlay3/shop_purchase_confirm.cpp), vf3 sets from3dShopList when entered from one of the lists
// with a 3D view, 0x7e..0x83 (blocks, skins; not the track lists 0x84..0x86), and changes the bottom background
// ("FrontEnd/Screen/GenericBlankButtonBG_1bit"), vf11 is then NULL, and vf7 keeps that list's 3D view running
// (updateBlockModel / updateSkinView).
// The object is ARM throughout: its functions in the reverse of their order here, the destructor's copies (D0, D1)
// before the constructor.
// See docs/2026-12-10_object_ov003_02119e44_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "name_table.h"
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
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// menuState's functions (overlay 3, ARM)
s32 menuStateGetEnvironment(MenuState* self);

// backgroundFader's functions (overlay 3, ARM)
void showBackground(BackgroundFader* self, BackgroundFaderScreen* bg, const NameId<MapNames>& key, int layer);
}

// ---- the unit ----

// EVIDENCE: ShopInsufficientFundsScreen: screen 0x7a: "ShopInsufficentFunds" (sic); ShopListScreen leads to it for
//   a thing dearer than the coins. Was Unk_ov003_0211a490.
struct ShopInsufficientFundsScreen : FrontEndScreen {
    // EVIDENCE: enter's argument is one of the shop lists with a 3D view, 0x7e..0x83 (not the track lists
    //   0x84..0x86), as ShopPurchaseConfirmScreen's. Was unk_58, then fromShopList.
    u8 from3dShopList;

    ShopInsufficientFundsScreen();
    ~ShopInsufficientFundsScreen();
    virtual void enter(int prevState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* bottomScreenBackground();
};

ShopInsufficientFundsScreen::ShopInsufficientFundsScreen() : FrontEndScreen(0x7a) {}

ShopInsufficientFundsScreen::~ShopInsufficientFundsScreen() {}

void ShopInsufficientFundsScreen::enter(int prevState) {
    if ((u32)(prevState - 0x7e) <= 0x83 - 0x7e) {
        from3dShopList = TRUE;
    } else {
        from3dShopList = FALSE;
    }
    FrontEndScreen::enter(prevState);
    if (from3dShopList) {
        showBackground(backgroundFader, &backgroundFader->screens[1],
                            NameId<MapNames>("FrontEnd/Screen/GenericBlankButtonBG_1bit"), 6);
    }
}

void ShopInsufficientFundsScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Ptr<Menu> bottom = getItemMenu();
    s32 key = bottom->update();
    if ((u32)(key - 1000) <= 1001 - 1000) {
        goTo(prevScreen, 0, 0, 0, 1);
    }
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
}

void ShopInsufficientFundsScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndScreen::makeMenus(titleMenu_, itemMenu_);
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
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    titleMenu_.ptr->addNode(
        makeSubtitleByName(uiSpriteTable_, ((ShopListScreen*)stateMachine->getState(prevScreen))->listTitle()));
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, "ShopInsufficentFunds", 0x80000, 0x3c000, 1, 1, 1, 0xf2000));
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
}

const char* ShopInsufficientFundsScreen::bottomScreenBackground() {
    return from3dShopList ? NULL : "FrontEnd/Screen/GenericBlankButtonBG";
}

#include <nitro/codereset.h>

