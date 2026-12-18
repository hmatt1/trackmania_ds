// Overlay 3, 0x02112d68..0x02115570 (.text), 0x02121b18..0x02121b2c (.init), 0x02121c38..0x02121c3c (.ctor),
// 0x02124c4c..0x02124de0 (.data), 0x02126e80..0x02126e88 (.bss): one translation unit, Thumb code but the copies of
// vf10 and vf11 (ARM).
//
// The multiplayer lobby / Download Play screen: NetworkLobbyScreen (index 0x35), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h).
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>
#include <string.h>

#include "menus/ui_nodes.h"
#include "menus/text_table.h"
#include "application.h"
#include "network_game.h"
#include "network_link.h"
#include "save_tables.h"
#include "graphics_manager.h"
#include "wireless_layer.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
struct MenuState;

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

void profileSetCarSkin(Profile* self, u32 environment, s32 skin);
u32 profileGetCarSkins(Profile* self);
void keyboardFilterText(char* text);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const Unk_Vec2& pos);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);

void frontEndCyclePalette(FrontEndScreen* self);
void menuStateSetRaceMode(MenuState* self, s32 raceMode);


// ---- stand-in for string pool order (matches ROM at 0x02124c4c) ----
// The compiler's size-based sort with unstable heapsort doesn't produce the ROM's
// string order. This array (never read, dropped by the link) references the
// strings in the exact ROM order to force the correct .data layout.
// The pointers are defined in the order that gives the ROM's order of them in .data.
// The leading empty string "" inserts a padding byte (0x00) at the start of the
// string pool block to match the ROM's alignment (ROM has 1 byte padding at 0x90
// before "NetDownloadDesc"; our build starts the block at 0x90 without padding).
static const char* s_strings_standin[] = {
    "",
    "NetDownloadDesc",
    "NetDownloadTitle",
    "NetWaitStart",
    "NetWaitConnect",
    "download.srl",
    "downloadus.srl",
    "NetChooseGame",
    "NetWaitChoose",
    "NetWaitPlayers",
    "JoinGameTitle",
    "CreateGameTitle",
    "basic_string: out_of_range",
    "basic_string: length_error",
    "basic_string::reserve length_error",
};
}

// ---- the unit ----

// REVISIT: built by the file's __sinit (0x02121b18) and read by nothing in the ROM.
static Unk_Vec2 data_ov003_02126e80(FX32_CONST(222), 0);

// EVIDENCE: NetworkLobbyScreen: screen 0x35, where "ButtonCreateGame"/"ButtonJoinGame" and "ButtonSingleCardPlay"
//   lead: titles "CreateGameTitle"/"JoinGameTitle", "NetChooseGame", "NetWaitChoose", "NetWaitPlayers",
//   "NetWaitConnect", "NetWaitStart", Download Play ("NetDownloadTitle", "NetDownloadDesc"). Was
//   Unk_ov003_021154b8.
struct NetworkLobbyScreen : FrontEndScreen {
    s32 step;  // EVIDENCE: updateScreen's switch: 2 hosting, 3 choosing a game, 4 connecting, 5 waiting for the start, 6..8 starting. Was unk_58.
    s32 lobbyMode;  // EVIDENCE: set by the menus before 0x35: 1 join ("JoinGameTitle", startJoin), 2 create (startHost), 3 single card play (startHost with Download Play). Was unk_5C.
    u8 hostName[0x40];  // EVIDENCE: the chosen parent's name (getParentName), shown in hostNameText. Was unk_60.
    Unk_Ptr<MenuNode> aButton;  // EVIDENCE: makeAButton (0x17); shown when the host can start or a game is selected. Was unk_A0.
    Unk_Ptr<MenuNode> bButton;  // EVIDENCE: makeBButton (0x19). Was unk_A4.
    Unk_Ptr<MenuNode> gameButtons[4];  // EVIDENCE: the found games' rows (ids 0..3, updateGameList). Was unk_A8.
    Unk_Ptr<MenuNode> unk_B8[4];  // NOTE: only reset by freeMenus; nothing makes or reads them; never changed in the R4 lobby sessions (20261217-180351..182354).
    Unk_Ptr<TextNode> gameNameTexts[4];  // EVIDENCE: each row's parent name (updateGameList). Was unk_C8.
    Unk_Ptr<TextNode> playerNameTexts[4];  // EVIDENCE: the host's list of players (the profile name first, updatePlayerNames). Was unk_D8.
    Unk_Ptr<TextNode> waitText;  // EVIDENCE: "NetWaitPlayers", then "NetWaitConnect" / "NetWaitStart". Was unk_E8.
    Unk_Ptr<TextNode> chooseGameText;  // EVIDENCE: "NetChooseGame", shown while games are found. Was unk_EC.
    Unk_Ptr<TextNode> waitChooseText;  // EVIDENCE: "NetWaitChoose", shown while no game is found. Was unk_F0.
    Unk_Ptr<TextNode> hostNameText;  // EVIDENCE: shows hostName while connecting/waiting. Was unk_F4.
    u32 playerInfoMask;  // EVIDENCE: a bit per player whose message 3 (name, car) arrived; the host starts when it covers getPlayerMask. Was unk_F8.
    s32 choice;  // EVIDENCE: the bottom menu's result (1000 A, 1001 B, a row's id), -1 when taken. Was unk_FC.
    s32 unk_100;  // NOTE: only cleared (constructor, enter); nothing reads it; no other change in the R4 lobby sessions.
    s32 timeout;  // EVIDENCE: frames left (180 or 720) before the lobby gives up and goes to 0x3c (180 counted down while starting or joining: sessions 20261217-181048 f53766.., -181050 f38340..38547). Was unk_104.
    u8 unk_108;  // NOTE: only cleared at enter (session 20261217-181512 f5623); nothing reads it.
    u8 unk_109[0x0B];
    u8 unk_114[0x60];  // NOTE: only cleared at enter (session 20261217-181512 f5623, every byte 0); nothing reads it.
    u16 seenPlayers;  // EVIDENCE: a bit per player once seen (updatePlayerNames reports one that left). Was unk_174.
    u8 isDownloadPlay;  // EVIDENCE: startHost/startJoin's dlPlay, copied to networkGame->downloadPlay. Was unk_176.
    u8 slidingOut;  // EVIDENCE: set with the two menus' slideOut; the step's action runs once they stop moving. Was unk_177.
    u8 canStart;  // EVIDENCE: the A button may show (cleared once requestStart succeeded). Was unk_178.
    s32 rowParent[4];  // EVIDENCE: each row's parent index for getParentName/selectParent (updateGameList). Was unk_17C.

    NetworkLobbyScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    // EVIDENCE: handleMessages: reads the wireless messages: 1 start (step 8), 3 a player's name and car. Every lobby
    //   frame on both consoles (session 20261217-181048 f52892..53766, 869 calls; the joiner's name f53263). Was
    //   func_ov003_02113604.
    void handleMessages();
    // EVIDENCE: leaveLobby: clears downloadPlay/inNetworkGame, ends the link and goes back (0x3c, 0x34 or 0x36). Session
    //   20261217-181947 f103855 (B out of Single-Card Play: downloadPlay 1 -> 0). Was func_ov003_0211355c.
    void leaveLobby();
    // EVIDENCE: startHost: wirelessLayer->startParent (Download Play: "download.srl"), player 0 is the profile. Sessions
    //   20261217-181048 f52892 (Create Game), -181947 f99735 (Single-Card Play: downloadPlay 1, setDownloadRomPath). Was
    //   func_ov003_02113428.
    void startHost(BOOL dlPlay);
    // EVIDENCE: startJoin: wirelessLayer->startChild, shows "NetChooseGame", step 3 (or 4 to rejoin). Sessions
    //   20261217-181050 f38340, -181512 f5623 (Join Game). Was func_ov003_02113368.
    void startJoin(BOOL dlPlay);
    // EVIDENCE: updateGameList: fills the rows from getParentName (up to four). Each frame while choosing (session
    //   20261217-181050 f38340..38515). Was func_ov003_021130d4.
    void updateGameList();
    // EVIDENCE: updatePlayerNames: the host's player rows from getParentName; returns whether a seen player left.
    //   Host only, each lobby frame (session 20261217-181048 f52892..53763). Was func_ov003_02113050.
    BOOL updatePlayerNames();
    // EVIDENCE: hideAll: hides every button and text of the screen. Was func_ov003_02112fb4.
    void hideAll();
};

#include <nitro/code32.h>
inline const char* NetworkLobbyScreen::bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }
inline const char* NetworkLobbyScreen::topScreenBackground() { return "Frontend/Screen/MultiPlayerTopBG"; }
#include <nitro/codereset.h>

NetworkLobbyScreen::NetworkLobbyScreen()
    : FrontEndScreen(0x35), lobbyMode(1), unk_100(0), timeout(0), isDownloadPlay(0) {}

static inline UiFactory* Unk_020ffc08_get() { return uiFactory; }

void NetworkLobbyScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    UiFactory& factory = *Unk_020ffc08_get();
    linkIconAlways = 1;
    linkIconVisible = 1;
    hasWaitIcon = 1;
    waitIconVisible = 0;

    chooseGameText = makeTextByName(&factory, "NetChooseGame", FX32_CONST(128), FX32_CONST(22), 1, 1, 0, FX32_CONST(252));
    chooseGameText->setVisible(0);
    itemMenu_->addNode(toNodePtr(chooseGameText.ptr));

    waitChooseText = makeTextByName(&factory, "NetWaitChoose", FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252));
    waitChooseText->setVisible(0);
    itemMenu_->addNode(toNodePtr(waitChooseText.ptr));

    waitText = makeTextByName(&factory, "NetWaitPlayers", FX32_CONST(128), FX32_CONST(20), 0, 1, 0, FX32_CONST(252));
    waitText->setVisible(0);
    itemMenu_->addNode(toNodePtr(waitText.ptr));

    hostNameText = makeTextByName(&factory, "", FX32_CONST(128), FX32_CONST(86), 1, 1, 0, FX32_CONST(252));
    hostNameText->setVisible(0);
    itemMenu_->addNode(toNodePtr(hostNameText.ptr));

    for (int i = 0; i < 4; i++) {
        playerNameTexts[i] = makeTextByName(&factory, "", FX32_CONST(128), (fx32)((60 + i * 29) * FX32_ONE + 0.5), 1, 1, 0, FX32_CONST(252));
        itemMenu_->addNode(toNodePtr(playerNameTexts[i].ptr));
    }

    for (int i = 0; i < 4; i++) {
        Unk_Vec2 pos(FX32_CONST(72), FX32_CONST(34) + i * FX32_CONST(28));
        gameButtons[i] = makeButton(uiFactory, 0, i, 0, pos);
        MenuNode* item = gameButtons[i].ptr;
        item->size.x = FX32_CONST(232);
        item->size.y = FX32_CONST(16);
        gameNameTexts[i] = makeTextByName(&factory, "", FX32_CONST(56), FX32_CONST(12), 0, 1, 1, FX32_CONST(252));
        gameButtons[i]->addChild(toNodePtr(gameNameTexts[i].ptr));
        gameButtons[i]->addChild(makeEntryNode(&factory, 0x82, Unk_Vec2((fx32)(-48 * FX32_ONE + 0.5), FX32_CONST(4))));
        gameButtons[i]->addChild(makeEntryNode(&factory, 0x83, Unk_Vec2(FX32_CONST(136), FX32_CONST(4))));
        gameButtons[i]->setVisible(0);
        gameButtons[i]->inputEnabled = 0;
        itemMenu_->addNode(gameButtons[i]);
    }

    if (lobbyMode == 1) {
        titleMenu_->addNode(makeFittedTextByName(uiSpriteTable, "JoinGameTitle"));
    } else {
        titleMenu_->addNode(makeFittedTextByName(uiSpriteTable, "CreateGameTitle"));
    }

    aButton = makeAButton(uiSpriteTable, 0x17);
    itemMenu_->addNode(aButton);
    bButton = makeBButton(uiSpriteTable, 0x19);
    itemMenu_->addNode(bButton);
}

void NetworkLobbyScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    aButton = (MenuNode*)0;
    bButton = (MenuNode*)0;
    waitText = (TextNode*)0;
    chooseGameText = (TextNode*)0;
    hostNameText = (TextNode*)0;
    waitChooseText = (TextNode*)0;
    for (int i = 0; i < 4; i++) {
        playerNameTexts[i] = (TextNode*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_B8[i] = (MenuNode*)0;
    }
    for (int i = 0; i < 4; i++) {
        gameNameTexts[i] = (TextNode*)0;
    }
    for (int i = 0; i < 4; i++) {
        gameButtons[i] = (MenuNode*)0;
    }
}

void NetworkLobbyScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    slidingOut = 0;
    choice = -1;
    unk_100 = 0;
    timeout = 0;
    isDownloadPlay = 0;
    canStart = 1;
    unk_108 = 0;
    for (int i = 0; i < 0x60; i++) {
        unk_114[i] = 0;
    }
    seenPlayers = 0;
    wirelessLayer->setGgid(0x0080022a);
    NetworkGame* networkGame_ = networkGame;
    for (int i = 0; i < 4; i++) {
        char empty[4];
        empty[0] = 0;
        networkGame_->setPlayerName(i, empty);
        if (i < 4) {
            networkGame_->playerCars[i] = 0;
        }
    }
    networkLink->useWifi = 0;
    menuStateSetRaceMode(menuState, 2);
    switch (lobbyMode) {
        case 1:
            startJoin(0);
            break;
        case 2:
            startHost(0);
            break;
        case 3:
            startHost(1);
            break;
    }
}

void NetworkLobbyScreen::leave(int nextState) {
    graphicsManager->clearSpritePalette(0);
    FrontEndScreen::leave(nextState);
}

static inline s32 get_cur_id(Menu* tree) {
    Unk_020ba574_Ptr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

// EVIDENCE: LobbyPlayerMessage: the wireless message of type 3 a player sends (its id, name and car), 0x18 bytes;
//   handleMessages reads it into networkGame. Was Unk_ov003_02113700_Msg.
struct LobbyPlayerMessage {
    u32 type;
    s32 id;
    u8 name[11];
    u32 unk_14;
};

static inline int send_cmd_u32(WirelessLayerBase* self, u32 value) {
    return self->send(&value, 4, 0);
}

static inline u32 get_8f0(NetworkGame* self, int playerIndex) {
    if (playerIndex < 4) {
        return self->playerCars[playerIndex];
    }
    return 0;
}

void NetworkLobbyScreen::updateScreen(int frames) {
    WirelessLayerBase* net = wirelessLayer;
    frontEndCyclePalette(this);
    getTitleMenu()->update();
    s32 btn = getItemMenu()->update();
    if (btn != -1 && choice == -1) {
        choice = btn;
    }
    u32 netState = net->getState();
    bool inactive = netState == 3;
    BOOL err = net->isMultiBootChild();
    if (aButton.ptr != 0 && net->isParent()) {
        aButton->setVisible(net->getOtherPlayerCount() != 0 && net->canRequestStart() && canStart != 0);
    }
    switch (step) {
        case 2:
            handleMessages();
            if (slidingOut) {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (!inactive) {
                            return;
                        }
                        hideAll();
                        if (!err && choice == 1001) {
                            leaveLobby();
                            return;
                        }
                        networkGame->downloadPlay = 0;
                        wirelessLayer->end();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                    if (choice == 1000 || net->getOtherPlayerCount() == 3) {
                        hideAll();
                        hideAll();
                        waitText->setVisible(0);
                        choice = -1;
                        slidingOut = 0;
                        if (isDownloadPlay) {
                            timeout = 720;
                        } else {
                            timeout = 180;
                        }
                        step = 6;
                        return;
                    }
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if (updatePlayerNames()) {
                        net->end();
                        networkGame->downloadPlay = 0;
                        wirelessLayer->end();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                        return;
                    } else if (choice == 1000 || net->getOtherPlayerCount() == 3) {
                        if (net->getOtherPlayerCount() == 0) {
                            choice = -1;
                        } else if (net->canRequestStart()) {
                            if (net->requestStart()) {
                                slidingOut = 1;
                                canStart = 0;
                                getItemMenu()->slideOut(0xc);
                                getTitleMenu()->slideOut(0xc);
                            }
                        } else {
                            choice = -1;
                        }
                    }
                }
            }
            break;
        case 3:
            if (slidingOut) {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (inactive) {
                            hideAll();
                            if (!err && choice == 1001) {
                                leaveLobby();
                            } else {
                                networkGame->downloadPlay = 0;
                                wirelessLayer->end();
                                goTo(0x3c, 2, 0, 0, 1);
                            }
                        }
                    } else if (choice >= 0 && choice < 4) {
                        hideAll();
                        hideAll();
                        hostNameText->setText((const char*)hostName);
                        waitText->setTextByName("NetWaitConnect");
                        waitText->setPos(FX32_CONST(128), FX32_CONST(50));
                        hostNameText->setVisible(1);
                        choice = -1;
                        slidingOut = 0;
                        timeout = 180;
                        step = 4;
                    }
                }
                if (--timeout == 0) {
                    hideAll();
                    net->end();
                    networkGame->downloadPlay = 0;
                    wirelessLayer->end();
                    goTo(0x3c, 2, 0, 0, 1);
                    return;
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    updateGameList();
                    if (choice == 1000) {
                        choice = get_cur_id(getItemMenu().ptr);
                    }
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                        return;
                    } else if (choice >= 0 && choice < 4) {
                        net->getParentName(rowParent[choice], (char*)hostName, 0x40);
                        keyboardFilterText((char*)hostName);
                        if (net->selectParent(rowParent[choice])) {
                            slidingOut = 1;
                            getItemMenu()->slideOut(0xc);
                        } else {
                            choice = -1;
                        }
                        return;
                    }
                }
            }
            break;
        case 4:
            if (slidingOut) {
                BOOL anim = getItemMenu()->root->isAnyMoving();
                if (!anim) {
                    if ((!err && choice == 1001) || inactive) {
                        if (inactive) {
                            hideAll();
                            if (!isDownloadPlay && choice == 1001) {
                                leaveLobby();
                            } else {
                                networkGame->downloadPlay = 0;
                                wirelessLayer->end();
                                goTo(0x3c, 2, 0, 0, 1);
                            }
                        }
                    } else if (netState == 1) {
                        int aid = net->getLocalPlayer();
                        NetworkGame* game = networkGame;
                        SaveTables* save = saveTables;
                        if (err) {
                            Profile* prof = (Profile*)save->tables[save->profile * 3].table;
                            profileSetCarSkin(prof, 0, wirelessLayer->getLocalPlayer());
                        }
                        game->setLocalPlayer(aid);
                        game->setPlayerName(aid, ((Profile*)save->tables[save->profile * 3].table)->name);
                        u32 val = profileGetCarSkins((Profile*)save->tables[save->profile * 3].table);
                        if (aid < 4) {
                            game->playerCars[aid] = val;
                        }
                        NetworkGame* networkGame_ = networkGame;
                        const char* pname = networkGame_->getPlayerName(aid)->unk_00;
                        LobbyPlayerMessage msg;
                        msg.type = 3;
                        msg.id = aid;
                        msg.unk_14 = get_8f0(networkGame_, aid);
                        memcpy(msg.name, pname, 10);
                        msg.name[10] = 0;
                        wirelessLayer->send(&msg, 0x18, 0);
                        hideAll();
                        hideAll();
                        waitText->setVisible(1);
                        waitText->setPos(FX32_CONST(128), FX32_CONST(50));
                        hostNameText->setText((const char*)hostName);
                        waitText->setTextByName("NetWaitStart");
                        hostNameText->setVisible(1);
                        choice = -1;
                        slidingOut = 0;
                        step = 5;
                    }
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                    } else if (netState == 1) {
                        slidingOut = 1;
                    }
                }
            }
            if (--timeout == 0) {
                hideAll();
                net->end();
                networkGame->downloadPlay = 0;
                wirelessLayer->end();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 5:
            if (slidingOut) {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if (((!err && choice == 1001) || inactive) && inactive) {
                        hideAll();
                        if (!isDownloadPlay && choice == 1001) {
                            leaveLobby();
                            return;
                        }
                        networkGame->downloadPlay = 0;
                        wirelessLayer->end();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                        return;
                    }
                    handleMessages();
                    return;
                }
            }
            break;
        case 6:
            if (slidingOut) {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if (((!err && choice == 1001) || inactive) && inactive) {
                        hideAll();
                        if (!isDownloadPlay && choice == 1001) {
                            leaveLobby();
                        } else {
                            networkGame->downloadPlay = 0;
                            wirelessLayer->end();
                            goTo(0x3c, 2, 0, 0, 1);
                        }
                    }
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                    } else if (net->isReadyToStart()) {
                        if (!isDownloadPlay) {
                            net->updateGameInfo(1);
                        }
                        net->refuseChildren();
                        NetworkGame* game = networkGame;
                        game->setLocalPlayer(net->getLocalPlayer());
                        step = 7;
                        timeout = 180;
                    }
                }
            }
            if (--timeout == 0) {
                hideAll();
                net->end();
                networkGame->downloadPlay = 0;
                wirelessLayer->end();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 7:
            if (slidingOut) {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if (((!err && choice == 1001) || inactive) && inactive) {
                        hideAll();
                        if (!isDownloadPlay && choice == 1001) {
                            leaveLobby();
                        } else {
                            networkGame->downloadPlay = 0;
                            wirelessLayer->end();
                            goTo(0x3c, 2, 0, 0, 1);
                        }
                    }
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                    } else {
                        handleMessages();
                        if ((playerInfoMask & net->getPlayerMask()) == net->getPlayerMask()) {
                            for (u32 i = 0; i < 4; i++) {
                                if (playerInfoMask & (1 << i)) {
                                    NetworkGame* game = networkGame;
                                    const char* pname = game->getPlayerName(i)->unk_00;
                                    LobbyPlayerMessage msg;
                                    msg.type = 3;
                                    msg.id = i;
                                    msg.unk_14 = get_8f0(game, i);
                                    memcpy(msg.name, pname, 10);
                                    msg.name[10] = 0;
                                    wirelessLayer->send(&msg, 0x18, 0);
                                }
                            }
                            if (send_cmd_u32(wirelessLayer, 1)) {
                                NetworkGame* game = networkGame;
                                game->setLocalPlayer(net->getLocalPlayer());
                                step = 8;
                            }
                        }
                    }
                }
            }
            if (--timeout == 0) {
                hideAll();
                net->end();
                networkGame->downloadPlay = 0;
                wirelessLayer->end();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 8:
            if (slidingOut) {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (inactive) {
                            hideAll();
                            if (!isDownloadPlay && choice == 1001) {
                                leaveLobby();
                                return;
                            }
                            networkGame->downloadPlay = 0;
                            wirelessLayer->end();
                            goTo(0x3c, 2, 0, 0, 1);
                            return;
                        }
                    } else {
                        hideAll();
                        networkGame->inNetworkGame = 1;
                        if (net->isParent()) {
                            goTo(0x37, 2, 0, 0, 1);
                        } else {
                            goTo(0x3b, 0, 0, 0, 1);
                        }
                        return;
                    }
                }
            } else {
                if (!getItemMenu()->root->isAnyMoving()) {
                    if ((!err && choice == 1001) || inactive) {
                        if (choice == 1001) {
                            net->end();
                        }
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                        getTitleMenu()->slideOut(0xc);
                        return;
                    } else if (net->getPendingSendCount() == 0) {
                        slidingOut = 1;
                        getItemMenu()->slideOut(0xc);
                    }
                }
            }
            break;
    }
}
// EVIDENCE: LobbyMessage: a received lobby message (handleMessages: type 1 start, 3 a player's id, name and car).
//   Was Unk_ov003_02113604_Msg.
struct LobbyMessage {
    s32 type;
    s32 id;
    char name[12];
    u32 unk_14;
};

void NetworkLobbyScreen::handleMessages() {
    u32 aid;
    BOOL done = 0;
    LobbyMessage* msg;
    while ((msg = (LobbyMessage*)wirelessLayer->receive(&aid)) != NULL) {
        switch (msg->type) {
            case 1:
                slidingOut = 1;
                getItemMenu()->slideOut(0xc);
                getTitleMenu()->slideOut(0xc);
                step = 8;
                done = 1;
                break;
            case 3: {
                playerInfoMask |= 1 << msg->id;
                NetworkGame* networkGame_ = networkGame;
                networkGame_->setPlayerName(msg->id, msg->name);
                u32 cars = msg->unk_14;
                if (msg->id < 4) {
                    networkGame_->playerCars[msg->id] = cars;
                }
                break;
            }
            case 7:
                break;
        }
        wirelessLayer->releaseReceived();
        if (done) {
            break;
        }
    }

}

#pragma auto_inline off
void NetworkLobbyScreen::leaveLobby() {
    NetworkGame* networkGame_ = networkGame;
    networkGame_->downloadPlay = 0;
    networkGame_->inNetworkGame = 0;
    if (wirelessLayer->isMultiBootChild() && wirelessLayer->getState() == 3) {
        networkLink->end(0);
        goTo(0x3c, 2, 0, 0, 1);
    } else {
        wirelessLayer->end();
        if (isDownloadPlay) {
            goTo(0x34, 2, 0, 0, 1);
        } else {
            goTo(0x36, 0, 0, 0, 1);
        }
    }
}
#pragma auto_inline reset

static void setLobbyDownloadInfo();

void NetworkLobbyScreen::startHost(BOOL dlPlay) {
    isDownloadPlay = dlPlay;
    setLobbyDownloadInfo();
    SaveTables* save = saveTables;
    NetworkGame* networkGame_ = networkGame;
    networkGame_->setLocalPlayer(0);
    networkGame_->setPlayerName(0, ((Profile*)save->tables[save->profile * 3].table)->name);
    networkGame_->playerCars[0] = profileGetCarSkins((Profile*)save->tables[save->profile * 3].table);
    WirelessLayerBase* net = wirelessLayer;
    if (dlPlay) {
        if (application->getRegion() == 0) {
            net->setDownloadRomPath("download.srl");
        } else {
            net->setDownloadRomPath("downloadus.srl");
        }
    }
    // REVISIT: assigned twice so the profile name is computed before the stack arguments (NULL, 0) are stored.
    const char* name = (const char*)save;
    name += (save->profile * 3) << 4;
    name = (*(Profile* const*)(name + 4))->name;
    net->startParent(dlPlay, 3, name, NULL, 0);
    playerInfoMask = 1;
    networkGame_->downloadPlay = isDownloadPlay;
    choice = -1;
    slidingOut = 0;
    waitIconVisible = 1;
    step = 2;
    hideAll();
    bButton->setVisible(1);
    waitText->setVisible(1);
    for (int i = 0; i < 4; i++) {
        playerNameTexts[i]->setVisible(1);
    }
    playerNameTexts[0]->setText(((Profile*)save->tables[save->profile * 3].table)->name);
}

void NetworkLobbyScreen::startJoin(BOOL dlPlay) {
    SaveTables* save = saveTables;
    setLobbyDownloadInfo();
    // REVISIT: assigned twice so the profile name is computed before the stack arguments (NULL, 0) are stored.
    const char* name = (const char*)save;
    name += (save->profile * 3) << 4;
    name = (*(Profile* const*)(name + 4))->name;
    wirelessLayer->startChild(dlPlay, 3, name, NULL, 0);
    isDownloadPlay = dlPlay;
    networkGame->downloadPlay = isDownloadPlay;
    hideAll();
    bButton->setVisible(1);
    if (!wirelessLayer->shouldRejoinParent()) {
        chooseGameText->setVisible(1);
    }
    waitIconVisible = 1;
    choice = -1;
    slidingOut = 0;
    timeout = 180;
    step = 3;
    if (wirelessLayer->shouldRejoinParent()) {
        step = 4;
    }
}

// REVISIT: dont_inline keeps it a call in 0x02113368 and 0x02113428, as in the ROM.
#pragma dont_inline on
// EVIDENCE: setLobbyDownloadInfo: wirelessLayer->setDownloadGameInfo with "NetDownloadTitle" and "NetDownloadDesc"
//   ('@' as new lines). Was func_ov003_021132a4.
static void setLobbyDownloadInfo() {
    WirelessLayerBase* net = wirelessLayer;
    TextTable* str = textTable;
    std::string desc(textTableGetText(str, textTableFindId(str, "NetDownloadDesc")));
    for (u32 i = 0; i < desc.length(); i++) {
        if (desc[i] == '@') {
            desc[i] = '\n';
        }
    }
    net->setDownloadGameInfo(textTableGetText(str, textTableFindId(str, "NetDownloadTitle")), desc.c_str());
}
#pragma dont_inline reset

void NetworkLobbyScreen::updateGameList() {
    WirelessLayerBase* net = wirelessLayer;
    s32 curId = get_cur_id(getItemMenu().ptr);
    u8 hasSel = 0;
    int shown = 0;
    for (int i = 0; i < 4; i++) {
        gameButtons[i]->setVisible(0);
        gameButtons[i]->inputEnabled = 0;
        gameNameTexts[i]->setText("");
        rowParent[i] = -1;
    }
    for (u32 i = 0; i < net->getMaxPeers(); i++) {
        if (shown == 4) {
            break;
        }
        char name[64];
        if (net->getParentName(i, name, 64)) {
            keyboardFilterText(name);
            gameNameTexts[shown]->setText(name);
            gameButtons[shown]->setVisible(1);
            gameButtons[shown]->inputEnabled = 1;
            if (shown == curId) {
                hasSel = 1;
            }
            rowParent[shown] = i;
            shown++;
        }
    }
    if (curId >= shown) {
        getItemMenu()->selectNode(gameButtons[0]);
    }
    waitChooseText->setVisible(shown == 0);
    chooseGameText->setVisible(shown != 0);
    aButton->setVisible(hasSel);
}

#pragma auto_inline off
BOOL NetworkLobbyScreen::updatePlayerNames() {
    WirelessLayerBase* net = wirelessLayer;
    BOOL left = 0;
    for (u32 i = 1; i < 4; i++) {
        char name[64];
        name[0] = 0;
        if (net->getParentName(i, name, 64)) {
            seenPlayers |= 1 << i;
        } else {
            if (seenPlayers & (1 << i)) {
                left = 1;
            }
        }
        keyboardFilterText(name);
        playerNameTexts[i]->setText(name);
    }
    return left;
}
#pragma auto_inline reset

void NetworkLobbyScreen::hideAll() {
    aButton->setVisible(0);
    bButton->setVisible(0);
    waitText->setVisible(0);
    hostNameText->setVisible(0);
    chooseGameText->setVisible(0);
    waitChooseText->setVisible(0);
    for (int i = 0; i < 4; i++) {
        gameButtons[i]->setVisible(0);
        gameButtons[i]->inputEnabled = 0;
        gameNameTexts[i]->setVisible(0);
    }
    for (int i = 0; i < 4; i++) {
        playerNameTexts[i]->setVisible(0);
    }
}





