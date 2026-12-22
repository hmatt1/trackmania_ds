// Overlay 3, 0x02109380..0x0210965c (.text), 0x02121808..0x0212180c (.rodata), 0x02123a30..0x02123a94 (.data): one
// translation unit, Thumb code but the copy of the base's vf11 (ARM).
//
// The network warning screen: NetworkWarningScreen (index 0x41), derived from FrontEndScreen
// (src/overlay3/front_end_menu_item.h). "NetworkWarningTitle", "NetWarning". vf3 keeps the screen it was entered from (returnScreen)
// and the players the network layer has (playerMask); vf7 leaves for the network error screen (0x3c) when they change,
// goes back to returnScreen on 1001 (B) and leaves the network game for 0x34 on 1000 (A).
// The object starts with the implicit destructor's copies (D1, D0) and the base's vf11 copy (ARM; its vf10 copy is
// dropped by the link, the one at 0x02101954 comes first), then its functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02109380_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "network_game.h"
#include "menus/ui_nodes.h"
#include "network_link.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: NetworkWarningScreen: screen 0x41: "NetworkWarningTitle", "NetWarning"; back (1001, B) returns to the
//   screen it was entered from, confirm (1000, A) leaves the network game (0x34). Was Unk_ov003_0210963c.
struct NetworkWarningScreen : FrontEndScreen {
    // EVIDENCE: enter's prevState, the screen goTo returns to on 1001 (the B button, makeBButton). Was unk_58, then
    //   continueScreen.
    s32 returnScreen;
    u32 playerMask;  // EVIDENCE: networkLink->getPlayerMask() at enter; updateScreen leaves for the network error screen when it changes. Was unk_5C.

    NetworkWarningScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

// the text's height
static const fx32 s_ys[1] = {FX32_CONST(82)};

NetworkWarningScreen::NetworkWarningScreen() : FrontEndScreen(0x41), returnScreen(0x41), playerMask(0) {}

void NetworkWarningScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable_, "NetworkWarningTitle"));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable_, 0x19));
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable_, 0x17));
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, "NetWarning", FX32_CONST(128), s_ys[0], 1, 1, 0,
                                       FX32_CONST(252)));
}

void NetworkWarningScreen::enter(int prevState) {
    if (prevState == 0x43) {
        linkIconPos.x = FX32_CONST(120);
        linkIconPos.y = FX32_CONST(148);
    } else {
        linkIconPos.x = FX32_CONST(120);
        linkIconPos.y = FX32_CONST(171);
    }
    FrontEndScreen::enter(prevState);
    playerMask = networkLink->getPlayerMask();
    returnScreen = prevState;
}

void NetworkWarningScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
}

void NetworkWarningScreen::updateScreen(int frames) {
    if (!networkLink->isConnected() || playerMask != networkLink->getPlayerMask()) {
        networkLink->end(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (key == 1001) {
        goTo(returnScreen, 2, 0, 0, 1);
        return;
    }
    if (key == 1000) {
        NetworkGame* networkGame_ = networkGame;
        networkGame_->unk_B3 = 0;
        networkGame_->downloadPlay = 0;
        networkGame_->inNetworkGame = 0;
        networkLink->end(0);
        goTo(0x34, 2, 0, 0, 1);
    }
}

