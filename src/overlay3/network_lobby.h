// NetworkLobbyScreen: the network lobby (screen 0x35); src/overlay3/network_lobby.cpp has its functions. The menus
// before it set its lobbyMode. Include after front_end_screen.h (its users include that in a code32.h block).
#ifndef NETWORK_LOBBY_H
#define NETWORK_LOBBY_H

#include <nitro/types.h>

#include "menus/ui_ptr.h"
#include "front_end_screen.h"

struct Menu;
struct MenuNode;
struct TextNode;

// EVIDENCE: NetworkLobbyScreen: screen 0x35, where "ButtonCreateGame"/"ButtonJoinGame" and "ButtonSingleCardPlay"
//   lead: titles "CreateGameTitle"/"JoinGameTitle", "NetChooseGame", "NetWaitChoose", "NetWaitPlayers",
//   "NetWaitConnect", "NetWaitStart", Download Play ("NetDownloadTitle", "NetDownloadDesc"). Was
//   Unk_ov003_021154b8.
struct NetworkLobbyScreen : FrontEndScreen {
    s32 step;  // EVIDENCE: updateScreen's switch: 2 hosting, 3 choosing a game, 4 connecting, 5 waiting for the start, 6..8 starting. Was unk_58.
    s32 lobbyMode;  // EVIDENCE: set by the menus before 0x35: 1 join ("JoinGameTitle", startJoin), 2 create (startHost), 3 single card play (startHost with Download Play). Was unk_5C.
    u8 hostName[0x40];  // EVIDENCE: the chosen parent's name (getParentName), shown in hostNameText. Was unk_60.
    Ptr<MenuNode> aButton;  // EVIDENCE: makeAButton (0x17); shown when the host can start or a game is selected. Was unk_A0.
    Ptr<MenuNode> bButton;  // EVIDENCE: makeBButton (0x19). Was unk_A4.
    Ptr<MenuNode> gameButtons[4];  // EVIDENCE: the found games' rows (ids 0..3, updateGameList). Was unk_A8.
    Ptr<MenuNode> unk_B8[4];  // NOTE: only reset by freeMenus; nothing makes or reads them; never changed in the R4 lobby sessions (20261217-180351..182354).
    Ptr<TextNode> gameNameTexts[4];  // EVIDENCE: each row's parent name (updateGameList). Was unk_C8.
    Ptr<TextNode> playerNameTexts[4];  // EVIDENCE: the host's list of players (the profile name first, updatePlayerNames). Was unk_D8.
    Ptr<TextNode> waitText;  // EVIDENCE: "NetWaitPlayers", then "NetWaitConnect" / "NetWaitStart". Was unk_E8.
    Ptr<TextNode> chooseGameText;  // EVIDENCE: "NetChooseGame", shown while games are found. Was unk_EC.
    Ptr<TextNode> waitChooseText;  // EVIDENCE: "NetWaitChoose", shown while no game is found. Was unk_F0.
    Ptr<TextNode> hostNameText;  // EVIDENCE: shows hostName while connecting/waiting. Was unk_F4.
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
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void freeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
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

#endif
