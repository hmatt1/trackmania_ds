// Overlay 3, 0x02104d2c..0x02104fa8 (.text), 0x021234c0..0x02123588 (.data): one translation unit, Thumb code but the
// copies of vf10 and vf11 (ARM).
//
// The network error screen: NetworkErrorScreen (index 0x3c), derived from FrontEndScreen
// (src/overlay3/front_end_menu_item.h). Its vf8 shows "NetworkErrorTitle" and, while the wireless layer's isMultiBootChild is set,
// "NetError"; otherwise "NetErrorOkWifi" (the network layer on its second backend) or "NetErrorOk" and the OK button
// (makeAButton(.., 0x17)), on which vf7 clears three of the network game's flags and goes back to the multiplayer
// menu (0x34). Like the multiplayer menu (src/overlay3/multiplayer_menu.cpp) it declares no destructor: the implicit one's
// copies (D1, D0, Thumb) come first, then the copies of vf10 and vf11 (ARM, inline functions defined out of the class
// in an ARM block at the end, vf11 first), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02104d2c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "network_game.h"
#include "network_link.h"
#include "wireless_layer.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct UiFactory;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern UiFactory* uiFactory;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: NetworkErrorScreen: screen 0x3c: "NetworkErrorTitle", "NetError"/"NetErrorOk"/"NetErrorOkWifi"; the
//   network screens go to it when the connection is lost; OK goes back to 0x34. Was Unk_ov003_02104f90.
struct NetworkErrorScreen : FrontEndScreen {
    NetworkErrorScreen();
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

NetworkErrorScreen::NetworkErrorScreen() : FrontEndScreen(0x3c) {}

void NetworkErrorScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable_, "NetworkErrorTitle"));
    if (wirelessLayer->isMultiBootChild()) {
        itemMenu_.ptr->addNode(
            makeTextByName(uiFactory, "NetError", FX32_CONST(128), FX32_CONST(78), 1, 1, 0, FX32_CONST(252)));
    } else {
        const char* ok = networkLink->useWifi != 0 ? "NetErrorOkWifi" : "NetErrorOk";
        itemMenu_.ptr->addNode(
            makeTextByName(uiFactory, ok, FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252)));
        itemMenu_.ptr->addNode(makeAButton(uiSpriteTable_, 0x17));
    }
}

void NetworkErrorScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 menuResult = getItemMenu().ptr->update();
    if (!wirelessLayer->isMultiBootChild() && menuResult == 1000) {
        NetworkGame* networkGame_ = networkGame;
        networkGame_->unk_B3 = 0;
        networkGame_->downloadPlay = 0;
        networkGame_->inNetworkGame = 0;
        goTo(0x34, 0, 0, 0, 1);
    }
}

#include <nitro/code32.h>

inline const char* NetworkErrorScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* NetworkErrorScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>

