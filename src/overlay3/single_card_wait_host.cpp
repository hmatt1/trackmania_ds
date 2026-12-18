// Overlay 3, 0x02109098..0x02109380 (.text), 0x02121800..0x02121808 (.rodata), 0x02123984..0x02123a30 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The single card play's waiting screen: HostSettingsWaitScreen (index 0x3b), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). It shows "MultiCardTitle", the host's name and "NetWaitFor" until the wireless layer
// (wirelessLayer) brings the host's settings (message 2): they go to networkGame's settings, the challenge mode and
// the chosen challenges to the menu state (menuState), and it goes on to 0x5b. When the network layer loses the
// connection it goes to the network error screen (0x3c).
// The object starts with the implicit destructor's copies and those of vf10 and vf11 (ARM), then its other functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02109098_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "network_game.h"
#include "menus/ui_nodes.h"
#include "network_link.h"
#include "wireless_layer.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// menuState's functions (src/unk_ov003_0211bc88.cpp)
void menuStateSetMainMenuItem(MenuState* self, s32 mainMenuItem);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);
void menuStateSetListTrack(MenuState* self, int trackIndex, s32 track);
void menuStateSetTrackCount(MenuState* self, s32 trackCount);
}

// ---- the unit ----

// EVIDENCE: HostSettingsWaitScreen: screen 0x3b: title "MultiCardTitle", the host's name and "NetWaitFor" until the
//   wireless layer brings the host's settings (message 2), then 0x5b; the lobby (0x35) goes to it. Was
//   Unk_ov003_02109368.
struct HostSettingsWaitScreen : FrontEndScreen {
    HostSettingsWaitScreen();
    // (no destructor declared: the implicit one puts its copies D1, D0 ahead of vf10's and vf11's, as in the ROM)
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    void receiveSettings();
};

// the texts' heights
static const fx32 s_ys[2] = {FX32_CONST(50), FX32_CONST(86)};

HostSettingsWaitScreen::HostSettingsWaitScreen() : FrontEndScreen(0x3b) {}

void HostSettingsWaitScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    UiFactory* uiFactory_ = uiFactory;
    hasWaitIcon = 1;
    waitIconVisible = 1;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "MultiCardTitle"));
    itemMenu_.ptr->addNode(makeText(uiFactory_, networkGame->getPlayerName(0)->unk_00, FX32_CONST(128), s_ys[1], 1, 1, 0,
                                       FX32_CONST(252)));
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "NetWaitFor", FX32_CONST(128), s_ys[0], 0, 1, 0, FX32_CONST(252)));
}

void HostSettingsWaitScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    getItemMenu().ptr->update();
    if (!networkLink->isConnected()) {
        networkLink->end(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    receiveSettings();
}

void HostSettingsWaitScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {}

// Takes the host's settings (message 2) from the wireless layer, at most one a frame.
// EVIDENCE: see the line above (message 2 into networkGame->settings, the tracks into the menu state, then 0x5b).
//   Was func_021090e0.
void HostSettingsWaitScreen::receiveSettings() {
    BOOL done = FALSE;
    u32 from;
    s32* msg = (s32*)wirelessLayer->receive(&from);
    while (msg != 0) {
        if (*msg == 2) {
            NetworkGameSettings* settings = &networkGame->settings;
            memcpy(settings, msg, sizeof(*settings));
            done = TRUE;
            MenuState* st = menuState;
            menuStateSetMainMenuItem(st, 3);
            menuStateSetRaceMode(st, 2);
            int n = 0;
            for (int i = 0; i < 5; i++) {
                if (settings->tracks[i] != -1) {
                    menuStateSetListTrack(st, n, settings->tracks[i]);
                    n++;
                }
            }
            menuStateSetTrackCount(st, n);
            goTo(0x5b, 2, 0, 0, 1);
        }
        wirelessLayer->releaseReceived();
        if (done) {
            break;
        }
        msg = (s32*)wirelessLayer->receive(&from);
    }
}

#include <nitro/code32.h>

inline const char* HostSettingsWaitScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* HostSettingsWaitScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>

