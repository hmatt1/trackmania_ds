// Overlay 3, 0x02119e44..0x0211a4b4 (.text), 0x02125f50..0x02126040 (.data): one translation unit, all ARM code.
//
// The shop's "not enough coins" screen: ShopInsufficientFundsScreen (index 0x7a), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). The shop's lists (src/unk_ov003_02117fd0.cpp) lead to it for a thing dearer than the
// coins. vf8 shows the environment's title, the list's text (the list is screen unk_10) and "ShopInsufficentFunds",
// and two buttons (makeAButton 0x17, makeBButton 0x19); vf7 goes back to the list on either (keys 1000, 1001).
// As the purchase confirmation (src/unk_ov003_021196dc.cpp), vf3 sets fromShopList when entered from one of the lists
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

struct UiSpriteTable;
struct MenuState;

// REVISIT: as src/unk_020cf7e8.cpp has it.
struct BackgroundFaderScreen {
    u8 unk_00[0x08];
    s32 fadeLeft;  // See src/unk_ov003_02115570.cpp. Was unk_08.
    u8 unk_0C[0x18 - 0x0C];
};

struct BackgroundFader {
    u8 unk_00[0x04];
    BackgroundFaderScreen screens[2];  // See src/unk_ov003_02115570.cpp. Was unk_04, unk_1C.
    u8 unk_34[0x38 - 0x34];
};

// The lists 0x7e..0x80 (src/unk_020cf7e8.cpp): only the function this unit calls (rebuilds the list).
struct ShopBlockListScreen {
    void updateBlockModel();
};

// The lists 0x81..0x83 (overlay 3's 0x02118bf0, 0x02118df8, 0x02119000): their base's function this unit calls
// (shows the skin asked for and turns the camera, src/unk_ov003_0211d3f4.cpp).
// REVISIT: only that function; the class is src/unk_ov003_0211e1b0.h, not included here (it would bring <string> and
// <vector> into this unit).
struct ShopSkinListScreen {
    void updateSkinView();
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
    u8 fromShopList;  // EVIDENCE: enter's argument is one of the shop lists 0x7e..0x83, as ShopPurchaseConfirmScreen's. Was unk_58.

    ShopInsufficientFundsScreen();
    ~ShopInsufficientFundsScreen();
    virtual void enter(int prevState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* bottomScreenBackground();
};

ShopInsufficientFundsScreen::ShopInsufficientFundsScreen() : FrontEndScreen(0x7a) {}

ShopInsufficientFundsScreen::~ShopInsufficientFundsScreen() {}

void ShopInsufficientFundsScreen::enter(int prevState) {
    if ((u32)(prevState - 0x7e) <= 0x83 - 0x7e) {
        fromShopList = TRUE;
    } else {
        fromShopList = FALSE;
    }
    FrontEndScreen::enter(prevState);
    if (fromShopList) {
        showBackground(backgroundFader, &backgroundFader->screens[1],
                            NameId<MapNames>("FrontEnd/Screen/GenericBlankButtonBG_1bit"), 6);
    }
}

void ShopInsufficientFundsScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    Unk_Ptr<Menu> bottom = getItemMenu();
    s32 key = bottom->update();
    if ((u32)(key - 1000) <= 1001 - 1000) {
        goTo(prevScreen, 0, 0, 0, 1);
    }
    if (fromShopList) {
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

void ShopInsufficientFundsScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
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
    return fromShopList ? NULL : "FrontEnd/Screen/GenericBlankButtonBG";
}

#include <nitro/codereset.h>
