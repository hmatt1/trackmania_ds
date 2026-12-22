// wirelessLayer: the object behind the network layer's first backend (see src/network/network_link.cpp), the wireless
// layer of src/network/wireless_layer.cpp. WirelessLayerHolder keeps wirelessLayer pointing at the object; WirelessLayerBase is the
// interface (vtable 0x020df434, 44 slots), whose slots the game calls.
#ifndef UNK_020F35EC_H
#define UNK_020F35EC_H

#include <nitro/types.h>

struct WirelessLayerBase;
extern "C" WirelessLayerBase* wirelessLayer;

// ---- the base: keeps wirelessLayer ----

// EVIDENCE: its constructor points wirelessLayer at the object, its destructor clears it (WirelessLayerBase's base).
//   Was Unk_020df4ec_T.
template <class T>
struct WirelessLayerHolder {
    WirelessLayerHolder() { wirelessLayer = (T*)this; }
    virtual ~WirelessLayerHolder() { wirelessLayer = 0; }
};

// ---- the interface (vtable 0x020df434) ----
// EVIDENCE: the interface behind wirelessLayer: its one implementation WirelessLayer (src/network/wireless_layer.cpp) runs
//   NitroSDK WM (WM_Initialize, WM_StartParent, WM_StartScan, WM_StartConnectEx, WM_StartMPEx,
//   WM_SetMPDataToPortEx) and MB (MB_Init, MB_StartParentFromIdle, MB_Fake*) as parent and child; NetworkLink, the
//   lobby and the share screens call it. Slot names: each one's body in WirelessLayer. Was Unk_020f35ec.
struct WirelessLayerBase : WirelessLayerHolder<WirelessLayerBase> {
    virtual BOOL vf2() = 0;
    virtual BOOL vf3() = 0;
    virtual BOOL vf4() = 0;
    virtual BOOL vf5() = 0;  // NOTE: the opposite of isMultiBootChild; nothing in src calls it, never ran in the R4 sessions.
    virtual BOOL isMultiBootChild() = 0;  // EVIDENCE: MB_IsMultiBootChild() at construction; NitroMain, the error screens and the lobby test it. Was vf6.
    virtual u32 setCustomCommSize(u32 max, u32 parentSize, u32 childSize) = 0;  // EVIDENCE: checks the MP sizes for max children against the WM limit (0x15e0) and keeps them as size 0x57; returns 0x57 or 0x58 (refused). Was vf7.
    virtual void setGgid(u32 ggid) = 0;  // EVIDENCE: stores the GGID into the MBGameRegistry (0x80022a/0x80022b are passed). Session 20261217-181629 f93071 (Data Share host): 0x80022b; -181947 f99735 (Download Play): 0x80022a. Was vf8.
    virtual u32 getGgid() = 0;  // EVIDENCE: returns it; scans keep parents with that gameInfo.ggid. Was vf9.
    virtual void setDownloadGameInfo(const char* name, const char* intro) = 0;  // EVIDENCE: the MBGameRegistry's gameNamep/gameIntroductionp (to UTF-16), "download.char"/"download.plt" icons. Was vf10.
    virtual void setDownloadGameInfoW(const u16* name, const u16* intro) = 0;  // EVIDENCE: the same from UTF-16 strings. Was vf11.
    virtual BOOL setDownloadRomPath(const char* path) = 0;  // EVIDENCE: keeps the path that becomes MBGameRegistry.romFilePathp (MB_ReadSegment), FALSE when FS_OpenFile fails. Ran once, host Single-Card Play (session 20261217-181947 f99735, "download.srl"). Was vf12.
    virtual BOOL startParent(u32 flags, int size, const char* name, const void* data, u32 dataSize) = 0;  // EVIDENCE: mode 1: WM_Initialize, WM_SetParentParameter, WM_StartParent, MB parent; SendTrackScreen and the lobby (NetworkLobbyScreen) call it. Sessions 20261217-181048 f52892 and -181510 f74875 (lobby host), -181814 f28360 (SendTrackScreen::offerTrack). Was vf13.
    virtual BOOL startChild(u32 flags, int size, const char* name, const void* data, u32 dataSize) = 0;  // EVIDENCE: mode 2: WM_Initialize, WM_StartScan for parents of the GGID (a Download Play child rejoins its parent); ReceiveTrackScreen and the lobby call it. Sessions 20261217-181050 f38340, -181512 f5623 (lobby join), -181630 f23821 and -181813 f96305 (ReceiveTrackScreen::startSearch). Was vf14.
    virtual BOOL isParent() = 0;  // EVIDENCE: running in mode 1 (startParent). Was vf15.
    virtual BOOL isChild() = 0;  // EVIDENCE: running in mode 2 or 3 (startChild). Was vf16.
    virtual u32 getState() = 0;  // EVIDENCE: 0 starting, 1 connected, 2 ending, 3 idle (set around WM_End/WM_Reset). Was vf17.
    virtual void end() = 0;  // EVIDENCE: asks the per-frame update to end (WM_EndMP/WM_EndParent/WM_Disconnect, WM_End). Sessions 20261217-181048 f66152 (communication error), -181510 f88595 (host quit), -181813 f97833 / -181814 f28911 (share done). Was vf18.
    virtual int send(const void* data, u16 size, int usePort4) = 0;  // EVIDENCE: copies the data into a buffer and WM_SetMPDataToPortEx to every aid. Was vf19.
    virtual void* receive(u32* aid) = 0;  // EVIDENCE: the oldest message the port callback queued and its sender's player number. Was vf20.
    virtual void releaseReceived() = 0;  // EVIDENCE: frees the oldest queued message's buffer and drops it from the queue. Was vf21.
    virtual s32 getPendingSendCount() = 0;  // EVIDENCE: WirelessLayer: send()s not yet confirmed by their WM_SetMPDataToPortEx callback; the lobby waits for 0. Was vf22.
    virtual BOOL canRequestStart() = 0;  // EVIDENCE: FALSE while a Download Play child is requested/waiting/being sent the program (MB states); the lobby tests it before requestStart. Host lobby every frame once a child joined (session 20261217-181048 f53259..53768, 511 calls). Was vf23.
    virtual BOOL requestStart() = 0;  // EVIDENCE: asks to start when canRequestStart (flag the parent then waits on: Download Play children booted, then all back); TRUE if asked. Once, on the host's A (sessions 20261217-181048 f53763, -181510 f75807, -181814 f28885). Was vf24.
    virtual BOOL isReadyToStart() = 0;  // EVIDENCE: the flag the parent update sets once every player is in after requestStart; the lobby then updateGameInfo(1)s and refuseChildren. Sessions 20261217-181048 f53765, -181510 f75809, -181814 f28887 (with updateGameInfo and refuseChildren the same frame). Was vf25.
    virtual void refuseChildren() = 0;  // EVIDENCE: sets the flag that makes the connection test (acceptChild, acceptRejoiningChild) refuse every new child. Same frames as isReadyToStart (sessions 20261217-181048 f53765, -181814 f28887); acceptChildren never ran in R4. Was vf26.
    virtual void acceptChildren() = 0;  // EVIDENCE: clears it. Was vf27.
    virtual BOOL isPlayerDownloading(u32 player) = 0;  // EVIDENCE: parent in Download Play: player's aid is being sent the program (between MB_COMM_RESPONSE_REQUEST_DOWNLOAD and MB_COMM_PSTATE_SEND_COMPLETE). Was vf28.
    virtual BOOL hasLinkLevel() { return 0; }  // EVIDENCE: WirelessLayer: the last WM_GetLinkLevel() is >= 0 (-1 while idle). Was vf29.
    virtual s32 getLinkLevel() { return 0; }  // EVIDENCE: WirelessLayer: the last WM_GetLinkLevel(), 0 without one; the HUD and menus add it to their network icon frame. Was vf30.
    virtual u32 vf31() = 0;  // NOTE: WirelessLayer returns 16; nothing calls it (never ran in the R4 sessions).
    virtual u32 getMaxPeers() = 0;  // EVIDENCE: WirelessLayer returns 16, the size of its peers table; the lobby (updateGameList) and ReceiveTrackScreen loop getParentName over 0..getMaxPeers()-1 (sessions 20261217-181050 f38340..38515, 20261217-181630 f23821.., 20261217-181813 f96305..97787: 2,907..25,024 calls). Was vf32.
    virtual u32 vf33() = 0;  // NOTE: WirelessLayer returns 12; nothing calls it (never ran in the R4 sessions).
    virtual u32 getPlayerMask() = 0;  // EVIDENCE: a bit per player number that joined (the parent sends it to all on each join, system message 1). Was vf34.
    virtual BOOL getParentName(int peerIndex, char* buf, u32 size) = 0;  // EVIDENCE: found parent peerIndex's player name (from its beacon's user game info). Was vf35.
    virtual u32 getParentUserData(int peerIndex, void* buf, u32 size) = 0;  // EVIDENCE: found parent peerIndex's user data from its beacon's user game info (what startParent was given). Only ReceiveTrackScreen (session 20261217-181813 f97333..97787, the offered track's info). Was vf36.
    virtual BOOL selectParent(int peerIndex) = 0;  // EVIDENCE: takes found parent i's WMBssDesc (MB_FakeReadParentBssDesc on a Download Play child) to connect to. Once per join, on the A on a found game (sessions 20261217-181050 f38515, -181512 f5826, -181813 f97787). Was vf37.
    virtual BOOL shouldRejoinParent() = 0;  // EVIDENCE: TRUE on a Download Play child until its first session ends; startChild then rejoins the parent that sent it (MB_ReadMultiBootParentBssDesc). Was vf38.
    virtual int getOtherPlayerCount() = 0;  // EVIDENCE: parent: the connected children; child: 1 while connected. Was vf39.
    virtual u32 takeDisconnectedMask() = 0;  // EVIDENCE: returns and clears the bits of players whose WM_STATECODE_DISCONNECTED came. Was vf40.
    virtual u8 getLocalPlayer() = 0;  // EVIDENCE: this console's player number (its aid through the parent's table); the lobby passes it to networkGame->setLocalPlayer. The joining console gets 1 (networkGame->localPlayer := 1, sessions 20261217-181512 f5844, -182354 i1 f45284). Was vf41.
    virtual void updateGameInfo(u32 status) = 0;  // EVIDENCE: WM_SetGameInfo with the current user game info (the lobby and SendTrackScreen call it). Was vf42.
    virtual u8 startTimedOut() = 0;  // EVIDENCE: the parent gave up waiting for all booted Download Play children (0x2d0 frames). Was vf43.
};

#endif
