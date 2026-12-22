// Overlay 3, 0x02104fa8..0x02105194 (.text), 0x02123588..0x02123690 (.data): one translation unit, all ARM code.
//
// The single card play menu ("MultiCardTitle"): MultiCardPlayMenuScreen (index 0x36), derived from FrontEndMenuScreen
// (src/overlay3/front_end_menu_item.h). Its vf25 makes two items, "ButtonCreateGame" and "ButtonJoinGame" (both to screen
// 0x35, each with its unk_30..unk_38 set as the multiplayer menu's third item), back to the multiplayer menu (0x34);
// vf23 tells screen 0x35 which (lobbyMode: 2 create, 1 join) and clears the network layer's unk_00. Like the
// multiplayer menu (src/overlay3/multiplayer_menu.cpp) it declares no destructor: the implicit one's copies (D1, D0) come
// first, then the copies of vf10 and vf11, then its functions in the reverse of their order here (ARM code too).
// See docs/2026-12-10_object_ov003_02104fa8_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "state_machine.h"
#include "network_link.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Only its lobbyMode is used here (as in src/overlay3/multiplayer_menu.cpp).
// EVIDENCE: a view of NetworkLobbyScreen (index 0x35; lobbyMode at 0x5c, src/overlay3/network_lobby.cpp). Was Unk_ov003_02105170_35.
struct NetworkLobbyScreenView {
    u8 unk_00[0x5c];
    s32 lobbyMode;
};

// ---- the unit ----

// EVIDENCE: MultiCardPlayMenuScreen: screen 0x36, the multi-card play menu: title "MultiCardTitle", items
//   "ButtonCreateGame"/"ButtonJoinGame" (both to the lobby 0x35, which it tells which); the multiplayer menu's
//   "ButtonMultiCardPlay" leads to it (the file's header calls it the single card play menu). Was
//   Unk_ov003_02105170.
struct MultiCardPlayMenuScreen : FrontEndMenuScreen {
    MultiCardPlayMenuScreen();
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

MultiCardPlayMenuScreen::MultiCardPlayMenuScreen() : FrontEndMenuScreen(0x36) {}

void MultiCardPlayMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("ButtonCreateGame", 0x35, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ButtonJoinGame", 0x35, 0, 0, 0, 0));
    for (int i = 0; i < items->size(); i++) {
        // REVISIT: as in src/overlay3/multiplayer_menu.cpp (both stored through one pointer to the FxVec2 spritePos).
        FxVec2* spritePos = &(*items)[i].spritePos;
        spritePos->x = 0x5000;
        spritePos->y = 0x2000;
        (*items)[i].sprite = 1;
    }
    TextTable* textTable_ = textTable;
    layout_->title = textTableFindId(textTable_, "MultiCardTitle");
    layout_->backScreen = 0x34;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->wraps = 1;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
}

BOOL MultiCardPlayMenuScreen::onItemChosen(int itemIndex) {
    NetworkLobbyScreenView* lobby = (NetworkLobbyScreenView*)stateMachine->getState(0x35);
    if (itemIndex == 1) {
        lobby->lobbyMode = 1;
    } else if (itemIndex == 0) {
        lobby->lobbyMode = 2;
    }
    networkLink->useWifi = 0;
    return TRUE;
}

inline const char* MultiCardPlayMenuScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericSixButtonBottomBG";
}

inline const char* MultiCardPlayMenuScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

// No codereset: the implicit destructor is made at the end of the file, in the mode there.

