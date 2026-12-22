// The network layer (networkLink), and the objects that wait until every player has answered a message:
// NetworkBarrier (0x020416bc..0x02041998) and its table NetworkBarriers (0x02041998..0x02041c40), each a file of its
// own (calls between the three are never inlined, though most of the functions are one line).
#ifndef UNK_020416BC_H
#define UNK_020416BC_H

#include <nitro/types.h>

#include <vector>

#include "ref_counted.h"

// EVIDENCE: the layer the game sends and receives its messages through (NetworkGame, NetworkBarrier, the screens):
//   with useWifi clear every call goes to wirelessLayer (WirelessLayerBase: send, receive, releaseReceived, isParent,
//   getPlayerMask, getLinkLevel, end), else to the second backend wifiBackend (src/network/wifi_backend.h). Was
//   Unk_020ffc5c.
struct NetworkLink {
    // EVIDENCE: set: the second backend (wifiBackend), a Wi-Fi one: the network error screen then
    //   shows "NetErrorOkWifi" (else "NetErrorOk"), the link icon is the Wi-Fi one (11/15, makeLinkIcon) and
    //   NetworkBarrier waits 0x78 frames instead of 0x3c. NOTE: the decompiled code only ever stores 0 (the lobby,
    //   ReceiveTrackScreen, src/overlay3/multi_card_play_menu.cpp); never changed in the R4 sessions (20261217-180351..182354; their write history keeps value changes only), every
    //   call went to wirelessLayer. Was unk_00.
    u8 useWifi;
    u32 answeredMask;  // Was unk_04. EVIDENCE: bitmask of players whose message came; read with expectedMask at network_link.cpp:47: !(bit & answeredMask) && (bit & expectedMask).
    u32 expectedMask;  // Was unk_08. EVIDENCE: bitmask of players expected to answer; read with answeredMask at network_link.cpp:47.
    u32 wifiPlayerMask;  // EVIDENCE: a bit per player (Wi-Fi backend): getPlayerMask's value; a player's bit is cleared when its timer runs out (receive). Was unk_0C.
    s32 wifiPlayerTimers[4];  // EVIDENCE: frames left per player (Wi-Fi backend): 0x438 when its message comes, counted down by receive. Was unk_10.
    u32 zeroLinkLevelCalls;  // EVIDENCE: isConnected counts its calls while getLinkLevel gives 0 (0 otherwise); FALSE past 0x2d. Was unk_20.
    NetworkLink();
    // EVIDENCE: wirelessLayer->getLinkLevel() (WM_GetLinkLevel), or the second backend's value + 9. Was func_02095370.
    int getLinkLevel();
    // EVIDENCE: wirelessLayer->isParent(), or the local player is 0. From setupRace on, NetworkGame asks it each frame
    //   (sendStates, checkPlayersLeft, NetworkBarrier: session 20261217-180351 64,659 calls). Was func_02095580.
    BOOL isHost();
    // EVIDENCE: wirelessLayer->getPlayerMask() (the players that joined), or the second backend's mask. Was
    //   func_02095428.
    u16 getPlayerMask();
    // EVIDENCE: FALSE when the wireless state is ending (2) or idle (3), no other player is connected or the link
    //   level stayed 0 for over 45 calls; NetworkRace and the screens drop out of the game when it is FALSE. Was
    //   func_02095484.
    BOOL isConnected();
    // EVIDENCE: wirelessLayer->end(); called on leaving the network game (FrontEndMode::enter: sessions 20261217-180351
    //   f49983 after Main Menu, -180352 f35280; NetworkRace::update on the communication error: -181048 f66152; -181512
    //   f19215 when the host quit). Was func_020953c0.
    void end(int a);
    // EVIDENCE: wirelessLayer->send(buf, size, a) (WM_SetMPDataToPortEx). Was func_020955d8.
    void send(void* buf, u32 size, int usePort4);
    // EVIDENCE: wirelessLayer->receive(&aid): the oldest received message and its sender. Was func_02095678.
    void* receive(u32* from, u32* size);
    // EVIDENCE: wirelessLayer->releaseReceived(): drops the message receive gave. Was func_02095640.
    void release();
};

extern "C" NetworkLink* networkLink;

// EVIDENCE: sends a message (its own type) and waits until every player has answered it: the host waits for every
//   player in networkLink->getPlayerMask() to send it, then sends it back; the others send it every 0x3c (0x78)
//   frames until the host's comes. NetworkRace waits on number 6 before its countdown (startSync/isSynced). Once per
//   race in the R4 sessions (onMessage: 20261217-180351 f29164..44109, 4 races). Was Unk_020418d0.
struct NetworkBarrier : virtual RefCounted {
    u32 answeredMask;  // EVIDENCE: a bit per player whose message came (host). Was unk_04.
    s32 type;  // EVIDENCE: the message type it sends and answers to (its index in NetworkBarriers). Was unk_08.
    u8 passed;  // EVIDENCE: what update returns: set when the host's message came, or the frame after the host sent it. Was unk_0C.
    u8 allAnswered;  // EVIDENCE: the host sets it in update() once every player in the player mask has answered (answeredMask covers the mask); the next update clears it and sets passed = 1. Transient: true for one frame only, host only. Was unk_0D.
    s32 resendFrames;  // EVIDENCE: frames until a non-host sends again (0x3c, 0x78 on the second backend). Was unk_10.

    NetworkBarrier(s32 type_);
    // EVIDENCE: a message of its type came: the host marks the sender, the others are through. Was func_020416bc.
    BOOL onMessage(void* msg, u32 from);
    // EVIDENCE: per frame: the host sends once every player answered; the others resend; returns passed. Was
    //   func_02041704.
    u8 update();
    // EVIDENCE: clears passed and sends its message (the host marks itself instead). Was func_0204182c.
    void start();
    // EVIDENCE: clears every field but the type. Was func_020418b8.
    void reset();
};

// EVIDENCE: a table of 0x16 NetworkBarrier by message type (NetworkGame::barriers); each function forwards to the
//   barrier at its index. Was Unk_02041ab0.
struct NetworkBarriers {
    std::vector<RefPtr<NetworkBarrier> > unk_00;

    NetworkBarriers();
    void create(int barrier);  // EVIDENCE: new NetworkBarrier(i). Was func_02041a08.
    void reset(int barrier);  // EVIDENCE: NetworkBarrier::reset. Was func_020419f4.
    BOOL exists(int barrier);  // EVIDENCE: whether entry i was created. Was func_020419dc.
    BOOL onMessage(int barrier, void* msg, u32 from);  // EVIDENCE: NetworkBarrier::onMessage. Was func_020419c0.
    void start(int barrier);  // EVIDENCE: NetworkBarrier::start. Was func_020419ac.
    u8 update(int barrier);  // EVIDENCE: NetworkBarrier::update. Was func_02041998.
};

#endif
