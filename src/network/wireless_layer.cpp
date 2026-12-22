// 0x0206472c..0x02068b48 (.text), .data 0x020def34..(vtables, the size tables, the strings), .bss 0x020f57c0..0x020fbde8:
// one translation unit, Thumb.
//
// The object behind wirelessLayer: the game's wireless layer (WM and multiboot, parent and child, as NitroSDK's
// wireless helper demo code does it, made a class). WirelessLayerHolder keeps wirelessLayer pointing at it, the
// interface WirelessLayerBase has the slots the game calls, and WirelessLayer is the class; s_instance (data_020f57c0)
// is the same object for the WM callbacks.
// Names are placeholders (an address, a vtable slot or an offset) except those with an EVIDENCE comment (here and in
// src/network/wireless_layer.h).
#include <nitro.h>
#include <nitro/mb.h>
#include <string.h>

#include <nitro/code32.h>
#include <new>
#include <nitro/codereset.h>

extern "C" u32 stringLength(const char* str);
extern "C" void toUpperLatin1(char* s);
extern "C" OSHeapHandle mainHeap;

#include "wireless_layer.h"

// ---- the received messages' list ----

// A received message: its buffer, the sender's aid, a flag and the port.
// EVIDENCE: what onDataReceived queues for receive (buffer from receivePool, aid, read flag, port). Was
//   Unk_0206472c_Msg.
struct ReceivedMessage {
    u32* buffer;  // EVIDENCE: the receivePool buffer onDataReceived copied the data into; receive returns it. Was unk_00.
    u8 aid;  // EVIDENCE: the sender's aid (cb->aid); receive turns it into a player number (playerOfAid). Was unk_04.
    u8 flags;  // EVIDENCE: 0 when queued; receive sets bit 0 (handed out); a port-0xe message replaces only a port-4 one with it clear. Was unk_05.
    u16 port;  // EVIDENCE: the WM port it came on (cb->port: 4 or 0xe). Was unk_06.
    ReceivedMessage& operator=(const ReceivedMessage& o);
};

// EVIDENCE: the queue's arrays (messages, previous, next). Was Unk_0206472c_Arr.
struct MessageQueueArrays {
    ReceivedMessage* entries;  // See src/io/file_system.h (FileLoadRequestSlots). Was unk_00.
    s16* prev;  // See src/io/file_system.h. Was unk_04.
    s16* next;  // See src/io/file_system.h. Was unk_08.
};

// The list's iterator (vtable 0x020df420).
// EVIDENCE: the iterator erase returns. Was Unk_020df420.
// EVIDENCE (slots): as SlotListIter's (src/io/file_system.h): next steps once, advance n + 1 times (both return an
//   iterator one entry past where they stepped to), get returns the entry. Were vf0, vf1, vf2.
struct MessageQueueIter {
    s16 index;  // See src/io/file_system.h (SlotListIter). Was unk_04.
    MessageQueueArrays* slots;  // See src/io/file_system.h. Was unk_08.
    MessageQueueIter(s16 index_, MessageQueueArrays* slots_);
    // REVISIT: declared (never defined) only so that get's copy comes out before next's and advance's, as in the ROM:
    // a vtable's copies come out in the order the class body first declares each name. The original probably had
    // a const overload of this accessor.
    const ReceivedMessage* get() const;
    virtual MessageQueueIter next(int) {
        index = slots->next[index];
        return MessageQueueIter(slots->next[index], slots);
    }
    virtual MessageQueueIter advance(int n) {
        for (n++; n != 0; n--) {
            index = slots->next[index];
        }
        return MessageQueueIter(slots->next[index], slots);
    }
    virtual ReceivedMessage* get() { return &slots->entries[index]; }
};

// A list of up to capacity messages in arrays: count of them, from head to tail, and a free entry freeSlot.
// EVIDENCE: receivedQueue's type (24 ReceivedMessage); onDataReceived pushes, receive/releaseReceived take the head.
//   Was Unk_0206472c_List.
struct MessageQueue {
    u32 capacity;  // See src/io/file_system.h (FileLoadRequestList). Was unk_00.
    u32 count;  // See src/io/file_system.h. Was unk_04.
    s16 head;  // See src/io/file_system.h. Was unk_08.
    s16 tail;  // See src/io/file_system.h. Was unk_0A.
    s16 freeSlot;  // See src/io/file_system.h. Was unk_0C.
    MessageQueueArrays slots;  // See src/io/file_system.h. Was unk_10.

    // REVISIT: through a local pointer only so that the class's constructor fills the list through a pointer to
    // it, as the ROM does (0x02067db4); with the members written directly it stores at this + a literal each.
    MessageQueue() {
        MessageQueue* queue = this;
        queue->capacity = 0;
        queue->count = 0;
        queue->head = 0;
        queue->tail = 0;
        queue->freeSlot = 0;
        queue->slots.entries = 0;
        queue->slots.prev = 0;
        queue->slots.next = 0;
    }
    s16 findFree(int skip);  // EVIDENCE: the first entry with no previous and no next, other than skip. Was func_020685f8.
    MessageQueueIter erase(s16 slot) {
        if (freeSlot == -1) {
            freeSlot = slot;
            slots.next[tail] = freeSlot;
        }
        if (slot == tail && count > 1) {
            tail = slots.prev[slot];
        }
        s16 prev = slots.prev[slot];
        s16 next = slots.next[slot];
        slots.prev[slot] = -1;
        slots.next[slot] = -1;
        if (slot == head) {
            head = next;
            if (head == -1) {
                head = freeSlot;
            }
            if (count == 1) {
                tail = head;
            }
            slots.prev[head] = -1;
        }
        if (prev != -1) {
            slots.next[prev] = next;
        }
        if (next != -1) {
            slots.prev[next] = prev;
        }
        count--;
        return MessageQueueIter(next, &slots);
    }
    void push_back(const ReceivedMessage& message) {
        if (count != capacity) {
            ReceivedMessage* n = new (&slots.entries[freeSlot]) ReceivedMessage(message);
            *n = message;
            if (count != 0) {
                slots.prev[freeSlot] = tail;
            } else {
                slots.prev[freeSlot] = -1;
            }
            slots.next[tail] = freeSlot;
            tail = freeSlot;
            freeSlot = findFree(freeSlot);
            slots.next[tail] = freeSlot;
            count++;
        }
    }
};

// A pool of N buffers of 0x200 bytes, with a mask of the used ones and their count.
// EVIDENCE: the send and receive buffers (a bit per buffer taken, given back by the send/receive code). Was
//   Unk_0206472c_Pool.
template <int N>
struct BufferPool {
    u32 buffers[N][0x80];  // EVIDENCE: the N buffers of 0x200 bytes the send/receive code takes. Was unk_00.
    u32 usedMask;  // EVIDENCE: a bit per buffer taken (set when taken, cleared when given back). Was unk_mask.
    s32 usedCount;  // EVIDENCE: the buffers taken (counted with usedMask). Was unk_count.
    BufferPool() {
        usedCount = 0;
        usedMask = 0;
    }
};

// ---- the class (vtable 0x020def3c) ----

// EVIDENCE: WirelessLayer::sessionFlags' bits (the batch 25 NOTE's, by their uses). Was Unk_0206472c_Flags.
struct WirelessSessionFlags {
    int downloadPlay : 1;  // EVIDENCE: startParent/startChild's flags & 1 (prepareSession): a Download Play session. Was b0.
    int peersChanged : 1;  // EVIDENCE: set when an entry of peers is added, changed or dropped. Was b1.
    int endRequested : 1;  // EVIDENCE: set by end; the per-frame steps then end the parent or child. Was b2.
    int b3 : 1;
    int b4 : 1;  // NOTE: prepareSession clears it, update tests and clears it; nothing sets it.
    int b5 : 1;  // NOTE: cleared once; nothing reads it.
    int startRequested : 1;  // EVIDENCE: set by requestStart; the Download Play parent then boots its children. Was b6.
    int readyToStart : 1;  // EVIDENCE: isReadyToStart returns it; set once the booted children are back (or timed out). Was b7.
    int disconnectedByParent : 1;  // EVIDENCE: set when the parent disconnected this child. Was b8.
    int sharingStarted : 1;  // EVIDENCE: set once WM_StartDataSharing succeeded. Was b9.
};
// EVIDENCE: WirelessLayer::joinFlags' bits. Was Unk_0206472c_Flags (the same type as sessionFlags').
struct WirelessJoinFlags {
    int refuseChildren : 1;  // EVIDENCE: set by refuseChildren, cleared by acceptChildren: new children are refused. Was b0.
    int playerTablesArrived : 1;  // EVIDENCE: set by system message 3 (the player tables). Was b1.
    int b2 : 1;
    int b3 : 1;
    int b4 : 1;
    int b5 : 1;
    int b6 : 1;
    int b7 : 1;
    int b8 : 1;
    int b9 : 1;
};

// EVIDENCE: an entry of peers: a parent found by the scan (its WMBssDesc, its user game info's first word, a
//   timeout) or, on the parent, a child's name; getParentName/getParentUserData/selectParent read it. Was
//   Unk_0206472c_Parent.
struct WirelessPeer {
    u32 present;    // EVIDENCE: set when found/joined, cleared on timeout or disconnection. Was unk_00.
    u32 gameState;  // EVIDENCE: the parent's UserGameInfo.status (updateGameInfo); getParentName and selectParent skip 1. Was unk_04.
    s32 timeout;    // EVIDENCE: frames left (0xb4 per beacon, 0x7fffffff for MB_Fake parents); update counts it down. Was unk_08.
    WMBssDesc bssDesc;  // EVIDENCE: copied to parentBssDesc by selectParent. Was unk_0C.
    char name[12];  // EVIDENCE: the player name from the user game info / SSID / MBUserInfo (convertName). Was unk_CC.
};

// EVIDENCE: the game's wireless layer: WM parent/child and MB (Download Play) parent/child through NitroSDK (WM_Initialize,
//   WM_StartParent, WM_StartScan, WM_StartConnectEx, WM_StartMPEx, MB_Init, MB_Fake*), behind wirelessLayer; NitroMain
//   creates it (createWirelessLayer) and runs update every frame. Was Unk_020def3c.
struct WirelessLayer : WirelessLayerBase {
    void* downloadTextBuffer;  // EVIDENCE: downloadText: setDownloadGameInfo writes gameNamep/gameIntroductionp into it. Was unk_04.
    s32 step;  // EVIDENCE: the mode's per-frame state machine step (update switches on it; 1 start .. 0x10). Was unk_08.
    void* (*allocate)(u32 size, void* p);  // EVIDENCE: allocateOrFree (MB_Init/MB_FakeInit work areas, the download segment). Was unk_0C.
    void (*convertName)(const u16* name, u32 len, char* out);  // EVIDENCE: nameToAscii, for every player name. Was unk_10.
    u32 dmaNo;  // EVIDENCE: the DMA channel passed to WM_Initialize and MB_Init (setDmaNo). Was unk_14.
    u32 maxChildren;  // EVIDENCE: WMParentParam.maxEntry and MB_SetParentCommParam's count (gameRegistry.maxPlayerNum - 1). Was unk_18.
    u32 commSize;  // EVIDENCE: 0x58 (none) or 0x57 once setCustomCommSize accepted sizes; startParent/startChild refuse size 0x57 without one. Was unk_1C.
    u32 parentMpSize;  // EVIDENCE: WMParentParam.parentMaxSize (and MB_*ReadParentBssDesc's parent size). Was unk_20.
    u32 childMpSize;  // EVIDENCE: WMParentParam.childMaxSize (and the child size). Was unk_24.
    u32 maxChildrenForSize;  // EVIDENCE: setCustomCommSize's max, or maxChildrenBySize[size]; startParent/startChild copy it to maxChildren. Was unk_28.
    // NOTE: a state code (0, 1 prepareSession, 3, 9, 0xb, 0xd) the child and Download Play child steps set; what each means is
    //   not clear. The R4 sessions (local wireless, no Download Play child) only show 1 from prepareSession and 0 from
    //   startChildSession (20261217-181050 f38340, -181630 f23821); 3/9/0xb/0xd come from steps that never ran.
    // REVISIT: volatile, and the (void)unk_2C; reads before some stores, only for the ROM's dead loads before
    // those stores; what the original had is not known.
    volatile s32 unk_2C;
    WirelessPeer peers[16];  // EVIDENCE: child: the parents found by the scan; parent: the children's names by player. Was unk_30.
    u32 namesChanged;  // EVIDENCE: set when playerNames changes (a child's name kept, the parent's own); update clears it each frame; nothing else reads it (session 20261217-181048: onParentStartMP f52908, acceptChild f53259, cleared the next frame). Was unk_DB0.
    u16 wmChannel;  // EVIDENCE: the channel WM_MeasureChannel found least busy (WMParentParam.channel, MB_StartParentFromIdle). Was unk_DB4.
    u16 scanChannel;  // EVIDENCE: the channel being measured or scanned next (WM_MeasureChannel, scanParam.channel). Was unk_DB6.
    u16 bestBusyRatio;  // EVIDENCE: the lowest ccaBusyRatio WM_MeasureChannel gave so far. Was unk_DB8.
    u16 sharingSize;  // EVIDENCE: WM_StartDataSharing's size (0: no data sharing). Was unk_DBA.
    u16 ownAid;  // EVIDENCE: the child's aid from WM_STATECODE_CONNECTED (system message 0 sends it). Was unk_DBC.
    u16 wmTgid;  // EVIDENCE: RTC time (h << 12 | m << 6 | s) as WMParentParam.tgid. Was unk_DBE.
    WirelessSessionFlags sessionFlags;  // EVIDENCE: the session's state bits (see WirelessSessionFlags). Was unk_DC0.
    u32 unk_DC4;  // NOTE: the constructor sets it to rejoinParent, several steps clear it; nothing reads it; never changed in the R4 sessions.
    WirelessJoinFlags joinFlags;  // EVIDENCE: the joining bits (see WirelessJoinFlags). Was unk_DC8.
    s32 connectRetries;  // EVIDENCE: the child's connection tries left (0x14 or 10); a lost connection retries while --connectRetries != 0 (0x14 when connecting: sessions 20261217-181512 f5827, -181813 f97788). Was unk_DCC.
    u32 waitFrames;  // EVIDENCE: a frame counter: the parent counts frames waiting for the booted children (gives up after 0x2d0), the child counts down a delay before startConnect connects. Was unk_DD0.
    s32 selectedParent;  // EVIDENCE: selectParent's index (0xfffffff none); updateChild connects once it is set. Was unk_DD4.
    u16 bootedMask;  // EVIDENCE: the Download Play children booted (dlSent when booting); the parent waits for them to rejoin. Was unk_DD8.
    u32 disconnectedMask;  // EVIDENCE: a bit per player WM_STATECODE_DISCONNECTED took out; takeDisconnectedMask. Was unk_DDC.
    s32 linkLevel;  // EVIDENCE: WM_GetLinkLevel() each frame, -1 when idle. Was unk_DE0.
    s32 sessionMode;  // EVIDENCE: 1 parent (startParent), 2 child (startChild), 3 a Download Play child rejoining its parent (1 in session 20261217-181048 f52892, 2 in -181050 f38340; 3 never). Was unk_DE4.
    s32 linkState;  // EVIDENCE: getState's value: 0 starting, 1 connected, 2 ending, 3 idle (session 20261217-181048: 0 f52892, 1, 2 end() f66152, 3 parentEndCallback). Was unk_DE8.
    s32 unk_DEC;  // NOTE: only cleared (constructor); nothing reads it; never changed in the R4 sessions.
    s32 unk_DF0;  // NOTE: only cleared (constructor); nothing reads it; never changed in the R4 sessions.
    u32 currentGgid;  // EVIDENCE: setGgid/getGgid; WMParentParam.ggid, MB_Init and scans match it. Was unk_DF4.
    u32 sharedMask;  // EVIDENCE: a bit per aid whose WM_GetSharedDataAddress gave data this frame. Was unk_DF8.
    u32 unk_DFC;  // NOTE: only cleared; nothing reads it; never changed in the R4 sessions.
    BOOL isMbChild;  // EVIDENCE: MB_IsMultiBootChild() at construction; isMultiBootChild returns it. Was unk_E00.
    BOOL rejoinParent;  // EVIDENCE: starts as isMbChild, cleared when WM ends; startChild rejoins the Download Play parent while set. Was unk_E04.
    OSAlarm rejoinAlarm;  // EVIDENCE: OS_SetAlarm(.., rejoinTimeoutAlarm) in rejoinDownloadParent, cancelled once connected. Was unk_E08.
    u32 rejoinTimedOut;  // EVIDENCE: set by rejoinTimeoutAlarm; updateRejoin then ends the child. Was unk_E34.
    PMSleepCallbackInfo sleepCallback;  // EVIDENCE: PM_AppendPreSleepCallback(preSleepCallback). Was unk_E38.
    u8 aidOfPlayer[16];  // EVIDENCE: player number -> aid (0x7f free); system message 2 sends it. Was unk_E44.
    u8 playerOfAid[17];  // EVIDENCE: aid -> player number; system message 3 sends it, receive/getLocalPlayer read it. Was unk_E54.
    u8 childMacs[16][6];  // EVIDENCE: each player's MAC address (WM_CopyBssid), to know them again when they rejoin. Was unk_E65.
    u8 timedOut;  // EVIDENCE: set when a Download Play start gave up waiting for all booted children (0x2d0 frames); startTimedOut returns it. Was unk_EC5.
    char romPath[0x22];  // EVIDENCE: setDownloadRomPath's path, MBGameRegistry.romFilePathp. Was unk_EC6.
    MessageQueue receivedQueue;  // EVIDENCE: the messages onDataReceived queued; receive/releaseReceived take the oldest. Was unk_EE8.
    s32 pendingSends;  // EVIDENCE: send increments, onPortSend decrements; getPendingSendCount returns it. Was unk_F04.
    void* mpBuffer;  // EVIDENCE: OS_AllocFromHeap block holding the MP buffers (freed on end). Was unk_F08.
    u32 sendBuffer;  // EVIDENCE: WM_StartMPEx's send buffer (32-aligned in mpBuffer). Was unk_F0C.
    u32 recvBuffer;  // EVIDENCE: WM_StartMPEx's receive buffer. Was unk_F10.
    u16 allowedChannels;  // EVIDENCE: WM_GetAllowedChannel(). Was unk_F14.
    u16 connectedMask;  // EVIDENCE: a bit per aid between WM_STATECODE_CONNECTED and _DISCONNECTED. Was unk_F16.
    u16 readyMask;  // EVIDENCE: a bit per aid that sent system message 0 (its MP started); send waits for one. Was unk_F18.
    u16 playerMask;  // EVIDENCE: a bit per player number that joined; getPlayerMask, system message 1. Was unk_F1A.
    BOOL (*acceptFn)(void* arg);  // EVIDENCE: asked on each WM_STATECODE_CONNECTED; FALSE: WM_Disconnect. Was unk_F1C.
    s32 parentPhase;  // EVIDENCE: how far the parent got (1 initialized, 2 parent started, 3 MP started): what endParent undoes. Was unk_F20.
    s32 parentError;  // EVIDENCE: set on a failed WM call (2: no allowed channel); endParent then WM_Resets. Was unk_F24.
    void (*scanFn)(WMBssDesc* desc);  // EVIDENCE: called for each WM_STATECODE_PARENT_FOUND of our GGID (parentFoundCallback). Was unk_F28.
    s32 childPhase;  // EVIDENCE: how far the child got (1 initialized, 2 scanning, 3 scan ending, 4 connected, 5 MP started): what endChild undoes. Was unk_F2C.
    s32 childError;  // EVIDENCE: set on a failed WM call or lost parent (3: retry the connection). Was unk_F30.
    s32 childEnding;  // EVIDENCE: set by endChild; endScanCallback then ends WM. Was unk_F34.
    u16 dlConnected;  // EVIDENCE: MB_COMM_PSTATE_CONNECTED children. Was unk_F38.
    u16 dlRequested;  // EVIDENCE: MB_COMM_PSTATE_REQUESTED children (accepted). Was unk_F3A.
    u16 dlWaiting;  // EVIDENCE: MB_COMM_PSTATE_WAIT_TO_SEND children until MB_COMM_RESPONSE_REQUEST_DOWNLOAD. Was unk_F3C.
    u16 dlSending;  // EVIDENCE: children being sent the program, until MB_COMM_PSTATE_SEND_COMPLETE. Was unk_F3E.
    u16 dlSent;  // EVIDENCE: MB_COMM_PSTATE_SEND_COMPLETE children (booted by bootDownloadChildren). Was unk_F40.
    u16 dlBootable;  // EVIDENCE: MB_COMM_PSTATE_BOOT_STARTABLE children; all of them: MB_EndToIdle. Was unk_F42.
    s32 dlStep;  // EVIDENCE: updateDownloadParent's state (1 MB_StartParentFromIdle, 2 waiting, 4 booting, 5 to WM parent, 6/7 ending). Was unk_F44.
    void* mbWork;  // EVIDENCE: MB_Init's work area (0xb100 bytes). Was unk_F48.
    void* mbSegment;  // EVIDENCE: MB_ReadSegment's buffer for MB_RegisterFile. Was unk_F4C.
    u8 unk_F50[0x1c4];
    s32 fakeStep;  // EVIDENCE: updateDownloadChild's state over MB_FakeInit/MB_FakeStartScanParent/MB_FakeEntryToParent/MB_FakeEnd. Was unk_1114.
    void* fakeWork;  // EVIDENCE: MB_FakeInit's work area (MB_FakeGetWorkSize()). Was unk_1118.

    static WirelessLayer* s_instance;

    WirelessLayer();
    // REVISIT: the order of these declarations is only for the function order. The 16 small overriders below are
    // defined `inline` (after the class), and the destructor and vf44..vf49 in the class, so all of them are the
    // vtable's copies, which come out in the order the class body declares them (not slot order): vf2 .. getGgid,
    // D1, vf44..vf49, D0, as at 0x0206472c..0x02064a88. An overrider's slot comes from the interface, so the
    // declaration order does not change the vtable.
    // NOTE: vf2..vf4, vf31, vf33 return constants (TRUE, FALSE, TRUE, 16, 12) and nothing in src calls them; none ran in
    //   the R4 network sessions (20261217-180351..182354; first execution in a session's range).
    virtual BOOL vf2();
    virtual BOOL vf3();
    virtual BOOL vf4();
    virtual BOOL startParent(u32 flags, int size, const char* name, const void* data, u32 dataSize);
    virtual BOOL startChild(u32 flags, int size, const char* name, const void* data, u32 dataSize);
    virtual BOOL isParent();
    virtual BOOL isChild();
    virtual s32 getPendingSendCount();
    virtual u32 vf31();
    virtual u32 getMaxPeers();
    virtual u32 vf33();
    virtual BOOL shouldRejoinParent();
    virtual u8 getLocalPlayer();
    virtual u32 getPlayerMask();
    virtual u8 startTimedOut();
    virtual u32 getGgid();
    virtual ~WirelessLayer() {
            while (receivedQueue.count != 0) {
            if (receivedQueue.count != 0) {
                if (receivedQueue.freeSlot == -1) {
                    receivedQueue.freeSlot = receivedQueue.head;
                }
                s16 n = receivedQueue.slots.next[receivedQueue.head];
                if (n == -1) {
                    n = receivedQueue.freeSlot;
                }
                if (receivedQueue.count == 1) {
                    receivedQueue.tail = n;
                }
                receivedQueue.slots.next[receivedQueue.head] = -1;
                receivedQueue.slots.prev[receivedQueue.head] = -1;
                receivedQueue.slots.prev[n] = -1;
                if (receivedQueue.count != 1) {
                    receivedQueue.slots.next[receivedQueue.tail] = receivedQueue.freeSlot;
                }
                receivedQueue.head = n;
                receivedQueue.count--;
            }
        }
        delete[] receivedQueue.slots.entries;
        delete[] receivedQueue.slots.prev;
        delete[] receivedQueue.slots.next;
    }
    virtual BOOL vf5();
    virtual BOOL isMultiBootChild();
    virtual u32 setCustomCommSize(u32 max, u32 parentSize, u32 childSize);
    virtual void setGgid(u32 ggid);
    virtual void setDownloadGameInfo(const char* name, const char* intro);
    virtual void setDownloadGameInfoW(const u16* name, const u16* intro);
    virtual BOOL setDownloadRomPath(const char* path);
    virtual u32 getState();
    virtual void end();
    virtual int send(const void* data, u16 size, int usePort4);
    virtual void* receive(u32* aid);
    virtual void releaseReceived();
    virtual BOOL canRequestStart();
    virtual BOOL requestStart();
    virtual BOOL isReadyToStart();
    virtual void refuseChildren();
    virtual void acceptChildren();
    virtual BOOL isPlayerDownloading(u32 player);
    virtual BOOL hasLinkLevel();
    virtual s32 getLinkLevel();
    virtual BOOL getParentName(int peerIndex, char* buf, u32 size);
    virtual u32 getParentUserData(int peerIndex, void* buf, u32 size);
    virtual BOOL selectParent(int peerIndex);
    virtual int getOtherPlayerCount();
    virtual u32 takeDisconnectedMask();
    virtual void updateGameInfo(u32 status);
    // NOTE: vf44: an empty hook nothing calls (no call in src; never ran in the R4 sessions 20261217-180351..182354).
    virtual void vf44() {}
    // EVIDENCE: empty hooks (no derived class) update/endParent/updateChild/endChild call at one point of the session:
    //   updateParentMpStarted each frame of the parent's step 0xf (set by onParentStartMP when MP started; before
    //   linkState 1; sessions 20261217-181048 f52908, -181510 f74891, -181814 f28378, once each, as vf49 lets step 0xf
    //   end at once), onParentEnding first thing in endParent (-180351 f49984, -181048 f66152, -181510 f88595, -181814
    //   f28911), updateChildMpStarted each frame of the child's step 0xc (set by onChildStartMP) until the player tables
    //   arrive (-181050 f38544..38546 3 calls, -181512 f5840..5843 4, -181813 f97816..97818 3; also updateRejoin step
    //   0xe), onChildEnding in endChild (-180352 f35281, -181512 f19198, -181813 f97834). Were vf45, vf46, vf47, vf48.
    virtual void updateParentMpStarted() {}
    virtual void onParentEnding() {}
    virtual void updateChildMpStarted() {}
    virtual void onChildEnding() {}
    // NOTE: returns TRUE; the parent's step 0xf and the child's step 0xc go on to linkState 1 (connected) only when it
    //   does (sessions 20261217-181048 f52908, -181050 f38544..38546). A gate a derived layer could hold; none does.
    virtual BOOL vf49() { return TRUE; }

    // EVIDENCE: MB_FakeStartScanParent's callback: found parents into peers, then MB_FakeEntryToParent. Never ran in R4 (no Download Play child). Was func_02064a88.
    void onFakeScan(u32 state, void* arg);
    // EVIDENCE: MB_FakeSetCStateCallback's callback (MB_COMM_CSTATE_* codes). Never ran in R4 (no Download Play child). Was func_02064b6c.
    void onFakeChildState(u32 state, void* arg);
    // EVIDENCE: MB_CommSetParentStateCallback's callback: MB_COMM_PSTATE_CONNECTED, REQUESTED (accept), WAIT_TO_SEND (download), SEND_COMPLETE, BOOT_STARTABLE, END, ERROR. Session 20261217-181947 (host Single-Card Play) from f99750 while "Waiting for players". Was func_02064c38.
    void onDownloadParentState(u16 aid, u32 state, void* arg);
    inline u32 slotOf(u8 aid);
    // EVIDENCE: MB_CommResponseRequest(.., MB_COMM_RESPONSE_REQUEST_BOOT) to every sent child (MB_DisconnectChild on failure). Never ran in R4 (no child downloaded the program). Was func_02065094.
    void bootDownloadChildren();
    // EVIDENCE: MB_GetSegmentLength, MB_ReadSegment and MB_RegisterFile for the registry's ROM file. Session 20261217-181947 f99750 ("download.srl"). Was func_02065164.
    BOOL registerDownloadFile(MBGameRegistry* reg);
    // EVIDENCE: MB_Init with the owner's name, MB_SetParentCommParam, MB_CommSetParentStateCallback. Session 20261217-181947 f99748. Was func_02065204.
    BOOL initDownloadParent();
    // EVIDENCE: empties the four buffer pools and the received queue. Once per session start (20261217-181048 f52892 host, -181050 f38340 child). Was func_020652d8.
    void resetBuffers();
    // EVIDENCE: WM_StepDataSharing, then WM_GetSharedDataAddress of each aid into sharedData. Never ran in R4 (sharingSize 0 in every session). Was func_020653f0.
    void stepDataSharing();
    // EVIDENCE: mode 3's per-frame state: WM_StartConnectEx to the Download Play parent, retries, then MP. Never ran in R4 (no Download Play child). Was func_02065680.
    void updateRejoin();
    // EVIDENCE: MB_ReadMultiBootParentBssDesc (the parent that sent this program), tgid + 1, a timeout alarm, then WM_Initialize as child (mode 3). Never ran in R4 (no Download Play child). Was func_02065848.
    void rejoinDownloadParent();
    // EVIDENCE: adds or refreshes a scanned parent in peers (bssid, user game info, 0xb4-frame timeout). Sessions 20261217-181050 f38366.., -181813 f97333.. (the host found while scanning). Was func_02065cc0.
    void onParentFound(WMBssDesc* desc);
    // EVIDENCE: on a child's connection: finds its MAC or a free player number, keeps its name; FALSE refuses it. Session 20261217-181048 f53258 (the other console joined); -182354 twice (two consoles, f114206..). Was func_02065da8.
    BOOL acceptChild(WMStartParentCallback* cb);
    // EVIDENCE: startChild's body: sizes, prepareSession, mode 2 (rejoinDownloadParent when shouldRejoinParent). Sessions 20261217-181050 f38340, -181512 f5623, -181630 f23821, -181813 f96305. Was func_020660a0.
    BOOL startChildSession(u32 flags, int size, const char* name, const void* data, u32 dataSize);
    // EVIDENCE: WM_StartConnectEx to the selected parent with this console's name as SSID. Session 20261217-181050 f38517..38518 (after selectParent at f38515). Was func_0206617c.
    void startConnect();
    // EVIDENCE: the Download Play child's state: MB_FakeInit, MB_FakeStartScanParent, MB_FakeReadParentBssDesc, MB_FakeEntryToParent, MB_FakeEnd. Never ran in R4 (no Download Play child). Was func_02066230.
    void updateDownloadChild();
    // EVIDENCE: the child's shutdown by childPhase: WM_EndDataSharing/WM_EndMP, WM_Disconnect, WM_EndScan or WM_End, else WM_Reset. Sessions 20261217-181512 f19198 (the host quit: "Communication error"), -181813 f97834 (the share done). Was func_020663f0.
    void endChild();
    // EVIDENCE: WM_Initialize's callback (child): the port callbacks, then WM_StartScan over the allowed channels. Sessions 20261217-181050 f38345, -181630 f23830. Was func_02066570.
    void onChildInitialize(WMCallback* cb);
    // EVIDENCE: WM_StartScan's callback: parents of our GGID to scanFn, then the next channel. Every scanned channel while looking for games (session 20261217-181050 f38348..38515; scanChannel 0..7 written 448 times). Was func_020666cc.
    void onStartScan(WMStartScanCallback* cb);
    // EVIDENCE: WM_StartConnectEx's callback: on WM_STATECODE_CONNECTED WM_StartMPEx; on disconnection end. Sessions 20261217-181050 f38518, -181512 f5830 (ownAid 1 at f5840). Was func_020667c4.
    void onStartConnect(WMStartConnectCallback* cb);
    // EVIDENCE: WM_StartMPEx's callback (child): WM_StartDataSharing, system message 0 with its aid. Sessions 20261217-181050 f38544, -181512 f5840, -181813 f97816. Was func_02066900.
    void onChildStartMP(WMStartMPCallback* cb);
    // EVIDENCE: mode 2's per-frame state: WM_Initialize, WM_EndScan when a parent is selected, connect, retries. Every frame on the joining console (session 20261217-181050 f37192..51482, 14,107 calls). Was func_02066b64.
    void updateChild();
    // EVIDENCE: the parent's state while MP runs: waits for the rebooted Download Play children before isReadyToStart, steps data sharing. Every frame on the host while connected (session 20261217-181048 f52909..66152, 13,065 calls). Was func_02066da8.
    void updateParentConnected();
    // EVIDENCE: the Download Play parent's state over dlStep (MB_StartParentFromIdle, registerDownloadFile, boot, MB_EndToIdle, then the WM parent). Session 20261217-181947 f99749.. (Download Play host). Was func_02066e98.
    void updateDownloadParent();
    // EVIDENCE: WM_SetParentParameter (parentParam: GGID, tgid, channel, sizes, maxEntry), or initDownloadParent in Download Play. Sessions 20261217-181048 f52907 (WM parent), -181947 f99748 (Download Play: initDownloadParent). Was func_02067138.
    void setParentParameter();
    // EVIDENCE: mode 1's start: tgid from RTC_GetTime, clears the tables, WM_Initialize(.., parentInitializeCallback, dmaNo). Sessions 20261217-181048 f52897 (tgid 0x2120), -181510 f74880 (0x22c7). Was func_02067224.
    void initializeParent();
    // EVIDENCE: the parent's shutdown by parentPhase: WM_EndDataSharing/WM_EndMP, WM_EndParent, WM_End, else WM_Reset. Sessions 20261217-181048 f66152 (communication error), -181510 f88595 (host Quit), -181814 f28911 (share done). Was func_02067334.
    void endParent();
    // EVIDENCE: WM_Initialize's callback (parent): WM_SetPortCallback for ports 4, 0xe, 0xf, WM_GetAllowedChannel, WM_MeasureChannel. Sessions 20261217-181048 f52898, -181947 f99739. Was func_02067448.
    void onParentInitialize(WMCallback* cb);
    // EVIDENCE: keeps the least busy channel (ccaBusyRatio), measures the next allowed one. Sessions 20261217-181048 f52901..52906: wmChannel 1, 7, 13 as the measures came in. Was func_02067550.
    void onMeasureChannel(WMMeasureChannelCallback* cb);
    // EVIDENCE: WM_StartParent's callback: WM_STATECODE_PARENT_START (WM_StartMPEx), CONNECTED (acceptFn), DISCONNECTED. Sessions 20261217-181048 f52908 (start); -181814 f28910 and -182354 f117222 (a child left: disconnectedMask 2, 4). Was func_0206765c.
    void onStartParent(WMStartParentCallback* cb);
    // EVIDENCE: WM_StartMPEx's callback (parent): connected, WM_StartDataSharing. Sessions 20261217-181048 f52908, -181510 f74891, -181814 f28378. Was func_0206788c.
    void onParentStartMP(WMStartMPCallback* cb);
    // EVIDENCE: the per-frame state machine (by mode: parent, child, Download Play child), then WM_GetLinkLevel();
    //   NitroMain's loop and the sleep callback call it. Was func_02067a7c.
    void update();
    // EVIDENCE: what startParent and startChild share: clears the state and flags, puts the name and user data in localGameInfo (flags & 1: Download Play), resetBuffers. Sessions 20261217-181048 f52892 (host), -181050 f38340 (child). Was func_02067bd0.
    void prepareSession(u32 flags, const char* name, const void* data, u32 dataSize);
    BOOL setDmaNo(u32 dma);  // EVIDENCE: keeps the DMA channel (0..3) WM_Initialize is given; NitroMain passes 0. Was func_02067da4.
    // EVIDENCE: port 0xf's receive callback: messages 0 (a child's MP started), 1 (player mask), 2/3 (player tables). Sessions 20261217-181048 f52898.., -181050 f38345.. (system messages of each join). Was func_02068134.
    void onSystemMessage(WMPortRecvCallback* cb);
    // EVIDENCE: ports 4 and 0xe's receive callback: copies the data into receivePool and queues it. Every message received (session 20261217-180351 from f29164 in the race). Was func_02068274.
    void onDataReceived(WMPortRecvCallback* cb);
    // EVIDENCE: WM_SetMPDataToPortEx on port 0xf from systemSendPool. On each join: three messages from the host (session 20261217-181048 f53260: 1 mask, 2/3 tables), one from the child (message 0 with its aid, -181050 f38544). Was func_02068660.
    BOOL sendSystemMessage(const void* data, u16 size, u16 dest);
    // EVIDENCE: WM_SetMPDataToPortEx's callback for send: frees the buffer (port 0xe or 4 pool), pendingSends - 1. Each confirmed send (session 20261217-180351 from f25433). Was func_02068944.
    void onPortSend(WMPortSendCallback* cb);
};

// ---- the object's globals ----

// EVIDENCE: WM_StartConnectEx's SSID: the name's length and the name (localGameInfo's). Was Unk_020f57e0.
struct ConnectSsid {
    u16 length;  // EVIDENCE: localGameInfo.nameLength (startConnect). Was unk_00.
    u16 name[11];  // EVIDENCE: the name (localGameInfo's) WM_StartConnectEx sends as the SSID. Was unk_02.
};

// EVIDENCE: WMParentParam.userGameInfo (0x60 bytes) and WM_SetGameInfo's data: a status word, the owner's name
//   (OS_GetOwnerInfo / startParent's name), its colour and the caller's data (getParentUserData). Was Unk_020f58a0.
struct UserGameInfo {
    u32 status;         // EVIDENCE: 1 for Download Play at start; updateGameInfo sets it (the lobby passes 1 when it starts). Was unk_00.
    u16 name[11];       // EVIDENCE: OS_GetOwnerInfo's nickName, or startParent/startChild's name. Was unk_04.
    u16 nameLength;     // EVIDENCE: nickNameLength / stringLength(name). Was unk_1A.
    u8 favoriteColor;   // EVIDENCE: OS_GetOwnerInfo's favoriteColor (MBUserInfo.favoriteColor). Was unk_1C.
    u8 userData[0x43];  // EVIDENCE: startParent/startChild's data; getParentUserData copies it out. Was unk_1D.
};

// EVIDENCE (the globals below): each is the SDK argument named: connectSsid WM_StartConnectEx's ssid (Was
//   data_020f57e0), scanParam WM_StartScan's (data_020f5800), gameRegistry MB_RegisterFile's (data_020f5820),
//   parentParam WM_SetParentParameter's (data_020f5860), localGameInfo the user game info (data_020f58a0),
//   parentBssDesc the parent connected to (WM_StartConnectEx, MB_ReadMultiBootParentBssDesc; data_020f5900),
//   scanBssDesc WMScanParam.scanBuf (data_020f59c0).
WirelessLayer* WirelessLayer::s_instance;
ConnectSsid connectSsid ATTRIBUTE_ALIGN(32);
WMScanParam scanParam ATTRIBUTE_ALIGN(32);
MBGameRegistry gameRegistry ATTRIBUTE_ALIGN(32);
WMParentParam parentParam ATTRIBUTE_ALIGN(32);
UserGameInfo localGameInfo ATTRIBUTE_ALIGN(32);
WMBssDesc parentBssDesc ATTRIBUTE_ALIGN(32);
WMBssDesc scanBssDesc ATTRIBUTE_ALIGN(32);
// A mask of the slots with a name, then the 16 names. REVISIT: one object only because .bss is ordered by size
// and the ROM's order fits one 0xc4-byte item, not a word and a 0xc0 array.
// EVIDENCE: the players' names by number (convertName of each join; acceptRejoiningChild). Was Unk_020f5a80.
struct PlayerNames {
    u32 mask;  // EVIDENCE: a bit per player number whose name is kept (the parent's own: 1). Was unk_00.
    char names[16][12];  // EVIDENCE: convertName of each player's name, by player number. Was unk_04.
};
// EVIDENCE: playerNames (Was data_020f5a80); downloadText, the Download Play name and introduction in UTF-16
//   (data_020f5b44); sharedSendData/sharingDataSet/sharingInfo, WM_StepDataSharing's send data, data set and info
//   (data_020f5c60, data_020f6060, data_020f6260); sharedData, the shared data copied out per aid (data_020f5e60).
PlayerNames playerNames;
u8 downloadText[0x11c];
u16 sharedSendData[0x100] ATTRIBUTE_ALIGN(32);
u8 sharedData[0x200] ATTRIBUTE_ALIGN(32);
WMDataSet sharingDataSet ATTRIBUTE_ALIGN(32);
WMDataSharingInfo sharingInfo ATTRIBUTE_ALIGN(32);
// REVISIT: one word bigger than port14SendPool only for .bss's order. The ROM constructs this pool first
// (__sinit_020d3890) but places it after port14SendPool; with equal sizes the one defined first always comes first
// (no definition order, linkage or extern declaration changed it), so the two differ in size. Nothing reads the
// extra word. What the original's difference was is not known.
// EVIDENCE: systemSendPool's type (sendSystemMessage's buffers). Was Unk_020f95c0.
struct SystemSendPool : BufferPool<8> {
    u32 unk_1008;
};
// EVIDENCE: the buffers of sendSystemMessage (port 0xf), send's port 4 sends, WM_Initialize's system buffer
//   (WM_SYSTEM_BUF_SIZE), send's port 0xe sends and onDataReceived's copies. Were data_020f95c0, data_020f6a80,
//   data_020f76a0, data_020f85a0, data_020fa5e0.
SystemSendPool systemSendPool ATTRIBUTE_ALIGN(32);
BufferPool<6> port4SendPool ATTRIBUTE_ALIGN(32);
u8 wmSystemBuffer[WM_SYSTEM_BUF_SIZE] ATTRIBUTE_ALIGN(32);
BufferPool<8> port14SendPool ATTRIBUTE_ALIGN(32);
BufferPool<12> receivePool ATTRIBUTE_ALIGN(32);

// The tables startParent and startChild take a size from (index 0x57 keeps the one setCustomCommSize set).
// startParent/startChild's tables, indexed by their size argument.
// EVIDENCE: maxChildrenBySize gives maxChildren, parentSizeBySize parentMpSize, childSizeBySize childMpSize (Was
//   data_020df004, data_020df160, data_020df2bc).
u32 maxChildrenBySize[0x57] = {
    0x1, 0x2, 0x2, 0x3, 0x3, 0x3, 0x3, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6,
    0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x8, 0x8, 0x8, 0x8, 0x8,
    0x8, 0x8, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0xa, 0xa, 0xa,
    0xa, 0xa, 0xa, 0xa, 0xa, 0xb, 0xb, 0xb, 0xb, 0xb, 0xb, 0xb,
    0xb, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xd, 0xd, 0xd,
    0xd, 0xd, 0xd, 0xd, 0xe, 0xe, 0xe, 0xe, 0xe, 0xe, 0xf, 0xf,
    0xf, 0xf, 0xf,
};
u32 parentSizeBySize[0x57] = {
    0x200, 0x200, 0x1c0, 0x200, 0x1c0, 0x180, 0x140, 0x200, 0x1c0, 0x180, 0x140, 0x100,
    0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0,
    0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x200, 0x1c0, 0x180, 0x140, 0x100,
    0xc0, 0x80, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x200, 0x1c0, 0x180,
    0x140, 0x100, 0xc0, 0x80, 0x40, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80,
    0x40, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x40, 0x1c0, 0x180, 0x140,
    0x100, 0xc0, 0x80, 0x40, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x40, 0x140, 0x100,
    0xc0, 0x80, 0x40,
};
u32 childSizeBySize[0x57] = {
    0x200, 0x142, 0x162, 0xc2, 0xd8, 0xee, 0x102, 0x82, 0x92, 0xa2, 0xb2, 0xc2,
    0x5c, 0x6a, 0x76, 0x82, 0x90, 0x9c, 0x42, 0x4e, 0x58, 0x62, 0x6e, 0x78,
    0x30, 0x3a, 0x42, 0x4c, 0x56, 0x5e, 0x68, 0x22, 0x2a, 0x32, 0x3a, 0x42,
    0x4a, 0x52, 0x18, 0x20, 0x26, 0x2e, 0x34, 0x3c, 0x42, 0x10, 0x16, 0x1c,
    0x22, 0x2a, 0x30, 0x36, 0x3c, 0x8, 0xe, 0x14, 0x1a, 0x20, 0x26, 0x2c,
    0x32, 0x2, 0x8, 0xe, 0x12, 0x18, 0x1e, 0x22, 0x28, 0x2, 0x8, 0xc,
    0x12, 0x16, 0x1c, 0x20, 0x2, 0x8, 0xc, 0x10, 0x16, 0x1a, 0x2, 0x8,
    0xc, 0x10, 0x14,
};

// ---- the object's functions, from the last in the ROM ----

static void portSendCallback(void* cb);
static void systemSendCallback(void* arg);
static void dataReceiveCallback(void* cb);
static void systemReceiveCallback(void* cb);
static void preSleepCallback(void* arg);
static void parentEndCallback(void* arg);
static void parentResetCallback(void* arg);
static void endParentCallback(void* arg);
static void parentEndMPCallback(void* arg);
static void parentStartMPCallback(void* cb);
static void startParentCallback(void* cb);
static void setParentParameterCallback(void* arg);
static void measureChannelCallback(void* cb);
static void parentInitializeCallback(void* cb);
static void childEndCallback(void* arg);
static void endScanCallback(void* arg);
static void childResetCallback(void* arg);
static void retryResetCallback(void* arg);
static void disconnectCallback(void* arg);
static void childEndMPCallback(void* arg);
static void childStartMPCallback(void* cb);
static void startConnectCallback(void* cb);
static void startScanCallback(void* cb);
static void childInitializeCallback(void* cb);
static void rejoinTimeoutAlarm(void* arg);


// EVIDENCE: makes the one WirelessLayer (OS_Terminate if there is one); NitroMain calls it at start. Was func_02068a18.
void createWirelessLayer() {
    if (WirelessLayer::s_instance != 0) {
        OS_Terminate();
    }
    if (WirelessLayer::s_instance == 0) {
        WirelessLayer::s_instance = new WirelessLayer();
    }
}

// EVIDENCE: WirelessLayer::s_instance, made if missing. Was func_020689e8.
WirelessLayer* getWirelessLayer() {
    if (WirelessLayer::s_instance == 0) {
        WirelessLayer::s_instance = new WirelessLayer();
    }
    return WirelessLayer::s_instance;
}

void WirelessLayer::onPortSend(WMPortSendCallback* cb) {
    if (cb->state != WM_STATECODE_PORT_SEND) {
        OS_Terminate();
    }
    OSIntrMode enabled = OS_DisableInterrupts();
    u32* d = (u32*)cb->data;
    if (cb->port == 0xe) {
        u32 i = 0;
        for (u32* buffer = port14SendPool.buffers[0]; buffer < port14SendPool.buffers[8]; buffer += 0x80) {
            if (buffer == d) {
                port14SendPool.usedMask &= ~(1 << i);
                port14SendPool.usedCount--;
                break;
            }
            i++;
        }
    } else {
        u32 i = 0;
        for (u32* buffer = port4SendPool.buffers[0]; buffer < port4SendPool.buffers[6]; buffer += 0x80) {
            if (buffer == d) {
                port4SendPool.usedMask &= ~(1 << i);
                port4SendPool.usedCount--;
                break;
            }
            i++;
        }
    }
    pendingSends--;
    OS_RestoreInterrupts(enabled);
}

// EVIDENCE: WM_SetMPDataToPortEx's callback for send(): onPortSend. Was func_02068930.
static void portSendCallback(void* cb) {
    WirelessLayer::s_instance->onPortSend((WMPortSendCallback*)cb);
}

int WirelessLayer::send(const void* data, u16 size, int usePort4) {
    if (data == 0) {
        return 0;
    }
    if (linkState != 1) {
        return 0;
    }
    if (sessionMode == 1 && (readyMask & 0xfffe) == 0) {
        return 0;
    }
    int ret = 1;
    OSIntrMode intrMode = OS_DisableInterrupts();
    pendingSends++;
    u32* buf;
    if (usePort4 == 0) {
        for (int i = 0; i < 8; i++) {
            u32 bit = 1 << i;
            if ((port14SendPool.usedMask & bit) == 0) {
                port14SendPool.usedCount++;
                port14SendPool.usedMask |= bit;
                buf = port14SendPool.buffers[i];
                goto found;
            }
        }
        buf = 0;
    } else {
        for (int i = 0; i < 6; i++) {
            u32 bit = 1 << i;
            if ((port4SendPool.usedMask & bit) == 0) {
                port4SendPool.usedCount++;
                port4SendPool.usedMask |= bit;
                buf = port4SendPool.buffers[i];
                goto found;
            }
        }
        buf = 0;
    }
found:
    OS_RestoreInterrupts(intrMode);
    if (buf != 0) {
        MI_CpuCopy8(data, buf, size);
        // REVISIT: the ports as (u16) constants only so the argument is passed without a truncation.
        if (WM_SetMPDataToPortEx(portSendCallback, 0, (u16*)buf, size, 0xffff, usePort4 == 0 ? (u16)0xe : (u16)4, 2) !=
            WM_ERRCODE_OPERATING) {
            intrMode = OS_DisableInterrupts();
            if (usePort4 == 0) {
                u32 i = 0;
                for (u32* buffer = port14SendPool.buffers[0]; buffer < port14SendPool.buffers[8]; buffer += 0x80) {
                    if (buffer == buf) {
                        port14SendPool.usedMask &= ~(1 << i);
                        port14SendPool.usedCount--;
                        break;
                    }
                    i++;
                }
            } else {
                u32 i = 0;
                for (u32* buffer = port4SendPool.buffers[0]; buffer < port4SendPool.buffers[6]; buffer += 0x80) {
                    if (buffer == buf) {
                        port4SendPool.usedMask &= ~(1 << i);
                        port4SendPool.usedCount--;
                        break;
                    }
                    i++;
                }
            }
            OS_RestoreInterrupts(intrMode);
            ret = 0;
        }
    } else {
        ret = 0;
    }
    if (ret == 0) {
        intrMode = OS_DisableInterrupts();
        pendingSends--;
        OS_RestoreInterrupts(intrMode);
    }
    return ret;
}

// EVIDENCE: WM_SetMPDataToPortEx's callback for sendSystemMessage: frees its systemSendPool buffer. Was func_02068730.
static void systemSendCallback(void* arg) {
    WMPortSendCallback* cb = (WMPortSendCallback*)arg;
    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        OSIntrMode enabled = OS_DisableInterrupts();
        u32* d = (u32*)cb->data;
        u32 i = 0;
        for (u32* buffer = systemSendPool.buffers[0]; buffer < systemSendPool.buffers[8]; buffer += 0x80) {
            if (buffer == d) {
                systemSendPool.usedMask &= ~(1 << i);
                systemSendPool.usedCount--;
                break;
            }
            i++;
        }
        OS_RestoreInterrupts(enabled);
    }
}

BOOL WirelessLayer::sendSystemMessage(const void* data, u16 size, u16 dest) {
    if (data == 0) {
        return FALSE;
    }
    BOOL ret = TRUE;
    OSIntrMode intrMode = OS_DisableInterrupts();
    u32* buf;
    for (int i = 0; i < 8; i++) {
        u32 bit = 1 << i;
        if ((systemSendPool.usedMask & bit) == 0) {
            systemSendPool.usedCount++;
            systemSendPool.usedMask |= bit;
            buf = systemSendPool.buffers[i];
            goto found;
        }
    }
    buf = 0;
found:
    OS_RestoreInterrupts(intrMode);
    if (buf != 0) {
        MI_CpuCopy8(data, buf, size);
        if (WM_SetMPDataToPortEx(systemSendCallback, 0, (u16*)buf, size, dest, 0xf, 1) != WM_ERRCODE_OPERATING) {
            intrMode = OS_DisableInterrupts();
            u32 i = 0;
            for (u32* buffer = systemSendPool.buffers[0]; buffer < systemSendPool.buffers[8]; buffer += 0x80) {
                if (buffer == buf) {
                    systemSendPool.usedMask &= ~(1 << i);
                    systemSendPool.usedCount--;
                    break;
                }
                i++;
            }
            OS_RestoreInterrupts(intrMode);
            ret = FALSE;
        }
    } else {
        ret = FALSE;
    }
    return ret;
}

ReceivedMessage& ReceivedMessage::operator=(const ReceivedMessage& o) {
    buffer = o.buffer;
    aid = o.aid;
    flags = o.flags;
    port = o.port;
    return *this;
}

s16 MessageQueue::findFree(int skip) {
    for (u32 i = 0; i < capacity; i++) {
        if (slots.next[i] == -1 && slots.prev[i] == -1 && i != skip) {
            return i;
        }
    }
    return -1;
}

MessageQueueIter::MessageQueueIter(s16 index_, MessageQueueArrays* slots_) : index(index_), slots(slots_) {}

void WirelessLayer::onDataReceived(WMPortRecvCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && cb->state == WM_STATECODE_PORT_RECV) {
        OSIntrMode intrMode = OS_DisableInterrupts();
        ReceivedMessage message;
        message.flags = 0;
        message.aid = cb->aid;
        message.port = cb->port;
        u32* buf;
        for (int i = 0; i < 12; i++) {
            u32 bit = 1 << i;
            if ((receivePool.usedMask & bit) == 0) {
                receivePool.usedCount++;
                receivePool.usedMask |= bit;
                buf = receivePool.buffers[i];
                goto found;
            }
        }
        buf = 0;
    found:
        message.buffer = buf;
        if (message.buffer != 0) {
            MI_CpuCopy8(cb->data, message.buffer, cb->length);
                        receivedQueue.push_back(message);
        } else if (cb->port == 0xe) {
                                s16 i = receivedQueue.head;
                MessageQueueArrays* slots = &receivedQueue.slots;
                while (i != receivedQueue.freeSlot) {
                    ReceivedMessage* entry = &slots->entries[i];
                    if (entry->port == 4 && entry->flags == 0) {
                        u32* entryBuffer = entry->buffer;
                        u32 k = 0;
                        for (u32* poolBuffer = receivePool.buffers[0]; poolBuffer < receivePool.buffers[12]; poolBuffer += 0x80) {
                            if (poolBuffer == entryBuffer) {
                                receivePool.usedMask &= ~(1 << k);
                                receivePool.usedCount--;
                                break;
                            }
                            k++;
                        }
                        MessageQueueIter it = receivedQueue.erase(i);
                        i = it.index;
                        slots = it.slots;
                        for (int j = 0; j < 12; j++) {
                            u32 bit = 1 << j;
                            if ((receivePool.usedMask & bit) == 0) {
                                receivePool.usedCount++;
                                receivePool.usedMask |= bit;
                                buf = receivePool.buffers[j];
                                goto found2;
                            }
                        }
                        buf = 0;
                    found2:
                        message.buffer = buf;
                        if (message.buffer != 0) {
                            MI_CpuCopy8(cb->data, message.buffer, cb->length);
                            receivedQueue.push_back(message);
                            break;
                        }
                    } else {
                        i = slots->next[i];
                    }
                }
        }
        OS_RestoreInterrupts(intrMode);
    }
}

// EVIDENCE: WM_SetPortCallback for ports 4 and 0xe: onDataReceived. Was func_02068260.
static void dataReceiveCallback(void* cb) {
    WirelessLayer::s_instance->onDataReceived((WMPortRecvCallback*)cb);
}

void WirelessLayer::onSystemMessage(WMPortRecvCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && cb->state == WM_STATECODE_PORT_RECV) {
        u32 type;
        MI_CpuCopy8(cb->data, &type, 4);
        switch (type) {
        case 0: {
            struct {
                u32 type;
                u32 aid;
            } m;
            MI_CpuCopy8(cb->data, &m, 8);
            u32 bit = 1 << m.aid;
            if (connectedMask & bit) {
                readyMask |= bit;
                playerMask |= 1 << playerOfAid[m.aid];
                struct {
                    u32 type;
                    u32 mask;
                } r;
                r.type = 1;
                r.mask = playerMask;
                s_instance->sendSystemMessage(&r, 8, 0xffff);
                struct {
                    u32 type;
                    u8 table[16];
                } t;
                t.type = 2;
                MI_CpuCopy8(aidOfPlayer, t.table, 0x10);
                s_instance->sendSystemMessage(&t, 0x14, 0xffff);
                t.type = 3;
                MI_CpuCopy8(playerOfAid, t.table, 0x10);
                s_instance->sendSystemMessage(&t, 0x14, 0xffff);
            }
            break;
        }
        case 1: {
            struct {
                u32 type;
                u32 mask;
            } m;
            MI_CpuCopy8(cb->data, &m, 8);
            playerMask = m.mask;
            break;
        }
        case 2:
            MI_CpuCopy8((u8*)cb->data + 4, aidOfPlayer, 0x10);
            break;
        case 3:
            MI_CpuCopy8((u8*)cb->data + 4, playerOfAid, 0x10);
            joinFlags.playerTablesArrived = 1;
            break;
        }
    }
}

// EVIDENCE: WM_SetPortCallback for port 0xf: onSystemMessage. Was func_02068120.
static void systemReceiveCallback(void* cb) {
    WirelessLayer::s_instance->onSystemMessage((WMPortRecvCallback*)cb);
}

void* WirelessLayer::receive(u32* aid) {
    void* ret = 0;
    OSIntrMode enabled = OS_DisableInterrupts();
    if (receivedQueue.count != 0) {
        ReceivedMessage* entry = &receivedQueue.slots.entries[receivedQueue.head];
        u32 player;
        if (entry->aid == 0x7f) {
            player = 0x7f;
        } else {
            player = playerOfAid[entry->aid];
        }
        *aid = player;
        entry->flags |= 1;
        ret = entry->buffer;
    }
    OS_RestoreInterrupts(enabled);
    return ret;
}

void WirelessLayer::releaseReceived() {
    OSIntrMode intrMode = OS_DisableInterrupts();
    ReceivedMessage entry = receivedQueue.slots.entries[receivedQueue.head];
    u32* entryBuffer = entry.buffer;
    u32 i = 0;
    for (u32* poolBuffer = receivePool.buffers[0]; poolBuffer < receivePool.buffers[12]; poolBuffer += 0x80) {
        if (poolBuffer == entryBuffer) {
            receivePool.usedMask &= ~(1 << i);
            receivePool.usedCount--;
            break;
        }
        i++;
    }
        if (receivedQueue.count != 0) {
        if (receivedQueue.freeSlot == -1) {
            receivedQueue.freeSlot = receivedQueue.head;
        }
        s16 n = receivedQueue.slots.next[receivedQueue.head];
        if (n == -1) {
            n = receivedQueue.freeSlot;
        }
        if (receivedQueue.count == 1) {
            receivedQueue.tail = n;
        }
        receivedQueue.slots.next[receivedQueue.head] = -1;
        receivedQueue.slots.prev[receivedQueue.head] = -1;
        receivedQueue.slots.prev[n] = -1;
        if (receivedQueue.count != 1) {
            receivedQueue.slots.next[receivedQueue.tail] = receivedQueue.freeSlot;
        }
        receivedQueue.head = n;
        receivedQueue.count--;
    }
    OS_RestoreInterrupts(intrMode);
}

static void preSleepCallback(void* arg);
static void* allocateOrFree(u32 size, void* block);
static void nameToAscii(const u16* name, u16 len, char* out);

WirelessLayer::WirelessLayer() {
    s_instance = this;
    allocate = allocateOrFree;
    // REVISIT: the cast (nameToAscii takes a u32 length) only for the ROM's code at its uses.
    convertName = (void (*)(const u16*, u32, char*))nameToAscii;
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    MI_CpuCopy8(info.nickName, localGameInfo.name, 0x16);
    localGameInfo.nameLength = info.nickNameLength;
    localGameInfo.favoriteColor = info.favoriteColor;
    step = 0;
    sessionMode = 0;
    linkState = 3;
    unk_DEC = 0;
    unk_DF0 = 0;
    isMbChild = MB_IsMultiBootChild();
    fakeWork = 0;
    rejoinParent = isMbChild;
    unk_DC4 = rejoinParent;
    downloadTextBuffer = downloadText;
    MI_CpuFill8(&gameRegistry, 0, 0x3c);
    gameRegistry.iconCharPathp = "/net/icon.char";
    gameRegistry.iconPalettePathp = "/net/icon.plt";
    sessionFlags.downloadPlay = 0;
    sharingSize = 0;
    delete[] receivedQueue.slots.entries;
    delete[] receivedQueue.slots.prev;
    delete[] receivedQueue.slots.next;
    // REVISIT: raw bytes, not new Msg[24] (which calls __cxa_vec_new: the message has an operator=); the push
    // constructs in place, so the original container probably allocated raw storage.
    receivedQueue.slots.entries = (ReceivedMessage*)new u8[24 * sizeof(ReceivedMessage)];
    receivedQueue.slots.prev = new s16[24];
    receivedQueue.slots.next = new s16[24];
    for (u32 i = 0; i < 24; i++) {
        receivedQueue.slots.next[i] = -1;
        receivedQueue.slots.prev[i] = receivedQueue.slots.next[i];
    }
    receivedQueue.capacity = 24;
    receivedQueue.count = 0;
    receivedQueue.head = 0;
    receivedQueue.freeSlot = receivedQueue.head;
    receivedQueue.tail = receivedQueue.freeSlot;
    setGgid(0);
    dmaNo = 0;
    commSize = 0x58;
    linkLevel = -1;
    timedOut = 0;
    if (isMbChild) {
        MB_ReadMultiBootParentBssDesc(&parentBssDesc, 0x100, 0x100, FALSE, FALSE);
        currentGgid = parentBssDesc.gameInfo.ggid;
    }
    sleepCallback.callback = preSleepCallback;
    sleepCallback.arg = 0;
    PM_AppendPreSleepCallback(&sleepCallback);
}

BOOL WirelessLayer::setDmaNo(u32 dma) {
    if (dma > 3) {
        return FALSE;
    }
    dmaNo = dma;
    return TRUE;
}

void WirelessLayer::setGgid(u32 ggid) {
    currentGgid = ggid;
    gameRegistry.ggid = currentGgid;
}

// EVIDENCE: the allocate function: delete[] block, or new u8[size] (MB work areas, the download segment). Was func_02067d68.
static void* allocateOrFree(u32 size, void* block) {
    if (block != 0) {
        delete[] (u8*)block;
    } else if (size != 0) {
        return new u8[size];
    }
    return 0;
}

u32 WirelessLayer::setCustomCommSize(u32 max, u32 parentSize, u32 childSize) {
    u32 ret = 0x58;
    u32 parentMpSize_ = parentSize + (parentSize & 1);
    u32 childMpSize_ = childSize + (childSize & 1);
    if (max != 0 && max < 0x10 && parentMpSize_ != 0 && childMpSize_ != 0 && parentMpSize_ * 4 + 0x1e2 + (childMpSize_ * 4 + 0xf0) * max <= 0x15e0) {
        ret = 0x57;
        commSize = 0x57;
        parentMpSize = parentMpSize_;
        childMpSize = childMpSize_;
        maxChildrenForSize = max;
    }
    return ret;
}

void WirelessLayer::prepareSession(u32 flags, const char* name, const void* data, u32 dataSize) {
    int k = 0;
    step = 0;
    selectedParent = 0xfffffff;
    unk_2C = 1;
    sessionFlags.endRequested = 0;
    sessionFlags.peersChanged = 0;
    sessionFlags.b4 = 0;
    sessionMode = 0;
    linkState = 3;
    linkLevel = -1;
    sessionFlags.b5 = 0;
    sessionFlags.startRequested = 0;
    sessionFlags.readyToStart = 0;
    sessionFlags.downloadPlay = 0;
    disconnectedMask = 0;
    sessionFlags.disconnectedByParent = 0;
    sessionFlags.sharingStarted = 0;
    joinFlags.refuseChildren = 0;
    namesChanged = 0;
    timedOut = 0;
    localGameInfo.status = 0;
    for (int i = 0; i < 10; i++) {
        localGameInfo.name[i] = (u8)name[k];
        if (name != 0) {
            k++;
        }
    }
    localGameInfo.nameLength = stringLength(name);
    MI_CpuCopy8(data, localGameInfo.userData, dataSize);
    if (flags & 1) {
        sessionFlags.downloadPlay = 1;
        localGameInfo.status = 1;
    }
    MI_CpuFill8(peers, 0, sizeof(peers));
    MI_CpuFill8(&parentBssDesc, 0, sizeof(WMBssDesc));
    resetBuffers();
    mpBuffer = 0;
    sendBuffer = 0;
    recvBuffer = 0;
}

void WirelessLayer::update() {
    if (sessionFlags.b4) {
        sessionFlags.b4 = 0;
    }
    sharedMask = 0;
    switch (sessionMode) {
    case 1:
        switch (step) {
        case 1:
            initializeParent();
            break;
        case 3:
            setParentParameter();
            break;
        case 8:
            updateDownloadParent();
            break;
        case 0xf:
            updateParentMpStarted();
            if (sessionFlags.endRequested) {
                sessionFlags.endRequested = 0;
                endParent();
            } else if (vf49()) {
                linkState = 1;
                step = 0x10;
            }
            break;
        case 0x10:
            updateParentConnected();
            break;
        case 0:  // REVISIT: empty, only for the ROM's switch layout
            break;
        }
        break;
    case 2:
        updateChild();
        if (getState() == 0) {
            WirelessPeer* peers_ = peers;
            for (u32 i = 0; i < 16; peers_++, i++) {
                if (peers_->present != 0 && peers_->timeout != 0x7fffffff && --peers_->timeout == 0) {
                    peers_->present = 0;
                }
            }
        }
        break;
    case 3:
        updateRejoin();
        break;
    }
    if (namesChanged != 0) {
        namesChanged = 0;
    }
    if (linkState != 3) {
        linkLevel = WM_GetLinkLevel();
        return;
    }
    linkLevel = -1;
}

// EVIDENCE: PM_AppendPreSleepCallback's callback: ends the session and runs update until idle. Was func_02067a44.
static void preSleepCallback(void* arg) {
    WirelessLayer* layer = WirelessLayer::s_instance;
    if (layer->getState() != 3) {
        layer->end();
        do {
            OS_WaitVBlankIntr();
            layer->update();
        } while (layer->getState() != 3);
    }
}

// EVIDENCE: WM_End's callback (parent): idle (linkState 3), frees the MP buffer. Was func_020679d8.
static void parentEndCallback(void* arg) {
    WirelessLayer* layer = WirelessLayer::s_instance;
    layer->linkState = 3;
    layer->step = 2;
    layer->rejoinParent = 0;
    layer->unk_DC4 = 0;
    if (layer->mpBuffer != 0) {
        OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, layer->mpBuffer);
        layer->recvBuffer = 0;
        layer->sendBuffer = layer->recvBuffer;
        layer->mpBuffer = (void*)layer->sendBuffer;
    }
    layer->romPath[0] = 0;
}

// EVIDENCE: WM_Reset's callback (parent): WM_End. Was func_020679c8.
static void parentResetCallback(void* arg) {
    WM_End(parentEndCallback);
}

// EVIDENCE: WM_EndParent's callback: WM_End, else WM_Reset. Was func_020679a8.
static void endParentCallback(void* arg) {
    if (WM_End(parentEndCallback) != WM_ERRCODE_OPERATING) {
        WM_Reset(parentResetCallback);
    }
}

// EVIDENCE: WM_EndMP's callback (parent): WM_EndParent, else WM_Reset. Was func_02067988.
static void parentEndMPCallback(void* arg) {
    if (WM_EndParent(endParentCallback) != WM_ERRCODE_OPERATING) {
        WM_Reset(parentResetCallback);
    }
}

// EVIDENCE: WM_StartMPEx's callback (parent): onParentStartMP. Was func_02067974.
static void parentStartMPCallback(void* cb) {
    WirelessLayer::s_instance->onParentStartMP((WMStartMPCallback*)cb);
}

void WirelessLayer::onParentStartMP(WMStartMPCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && (u16)(cb->state + 0xfff5) <= 2) {
        return;
    }
    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        if (cb->state == WM_STATECODE_MP_START) {
            parentPhase = 3;
            if (sessionFlags.endRequested) {
                endParent();
                return;
            }
            {
                unk_DFC = 0;
                step = 0xf;
                u16 len = localGameInfo.nameLength;
                if (len > 11) {
                    len = 11;
                }
                convertName(localGameInfo.name, len, playerNames.names[0]);
                playerNames.mask = 1;
                namesChanged = 1;
                if (sharingSize != 0 && WM_StartDataSharing(&sharingInfo, 0xd, (1 << (maxChildren + 1)) - 1, sharingSize, TRUE) ==
                                        WM_ERRCODE_SUCCESS) {
                    sessionFlags.sharingStarted = 1;
                }
                disconnectedMask = 0;
                return;
            }
        }
    } else {
        parentError = 1;
        endParent();
    }
}

// EVIDENCE: WM_StartParent's callback: onStartParent. Was func_02067878.
static void startParentCallback(void* cb) {
    WirelessLayer::s_instance->onStartParent((WMStartParentCallback*)cb);
}

void WirelessLayer::onStartParent(WMStartParentCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && cb->state == WM_STATECODE_BEACON_SENT) {
        return;
    }
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        switch (cb->state) {
        case WM_STATECODE_PARENT_START: {
            parentPhase = 2;
            connectedMask = 1;
            readyMask = 1;
            playerMask = 1;
            ownAid = 0;
            u16 send_ = WM_GetMPSendBufferSize();
            u16 recv = WM_GetMPReceiveBufferSize();
            if (mpBuffer != 0) {
                OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
                recvBuffer = 0;
                sendBuffer = recvBuffer;
                mpBuffer = (void*)sendBuffer;
            }
            u32 sendSize = (send_ + 0x3f) & ~0x3f;
            // REVISIT: the receive size copied, then rounded in place: only so it is computed before the call's
            // other arguments, as in the ROM (a single expression or a one-use local is evaluated with them).
            u32 recvSize = recv;
            recvSize = (recvSize + 0x3f) & ~0x3f;
            mpBuffer = OS_AllocFromHeap(OS_ARENA_MAIN, mainHeap, sendSize + (recvSize + 0x20));
            sendBuffer = ((u32)mpBuffer + 0x1f) & ~0x1f;
            recvBuffer = sendBuffer + sendSize;
            if (WM_StartMPEx(parentStartMPCallback, (u16*)recvBuffer, recv, (u16*)sendBuffer, send_, 1, 0, FALSE, FALSE,
                             FALSE, FALSE) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
            break;
        }
        case WM_STATECODE_CONNECTED:
            connectedMask |= 1 << cb->aid;
            if (acceptFn != 0 && !acceptFn(cb)) {
                connectedMask &= ~(1 << cb->aid);
                if (WM_Disconnect(0, cb->aid) != WM_ERRCODE_OPERATING) {
                    err = TRUE;
                }
            }
            break;
        case WM_STATECODE_DISCONNECTED: {
            connectedMask &= ~(1 << cb->aid);
            readyMask &= ~(1 << cb->aid);
            playerMask &= ~(1 << playerOfAid[cb->aid]);
            disconnectedMask |= 1 << playerOfAid[cb->aid];
            peers[cb->aid].present = 0;
            u8 aid = cb->aid;
            u8 slot = playerOfAid[aid];
            aidOfPlayer[slot] = 0x7f;
            playerOfAid[aid] = 0x7f;
            MI_CpuFill8(childMacs[slot], 0, 6);
            if (playerMask & 0xfffe) {
                struct {
                    u32 type;
                    u32 mask;
                } recvSize;
                recvSize.type = 1;
                recvSize.mask = playerMask;
                sendSystemMessage(&recvSize, 8, 0xffff);
            }
            break;
        }
        }
    }
    if (err) {
        parentError = 1;
        endParent();
    }
}

// EVIDENCE: WM_SetParentParameter's callback: WM_StartParent. Was func_02067620.
static void setParentParameterCallback(void* arg) {
    WMCallback* cb = (WMCallback*)arg;
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else if (WM_StartParent(startParentCallback) != WM_ERRCODE_OPERATING) {
        err = TRUE;
    }
    if (err) {
        WirelessLayer::s_instance->parentError = 1;
        WirelessLayer::s_instance->endParent();
    }
}

// EVIDENCE: WM_MeasureChannel's callback: onMeasureChannel. Was func_0206760c.
static void measureChannelCallback(void* cb) {
    WirelessLayer::s_instance->onMeasureChannel((WMMeasureChannelCallback*)cb);
}

void WirelessLayer::onMeasureChannel(WMMeasureChannelCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        if (cb->ccaBusyRatio <= bestBusyRatio) {
            wmChannel = cb->channel;
            bestBusyRatio = cb->ccaBusyRatio;
        }
        while (((1 << scanChannel) & allowedChannels) == 0) {
            scanChannel++;
            if (scanChannel >= 16) {
                scanChannel = 0;
            }
        }
        scanChannel++;
        if (scanChannel > cb->channel) {
            if (WM_MeasureChannel(measureChannelCallback, 3, 0x11, scanChannel, 0x1e) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
        } else {
            step = 3;
        }
    }
    if (err) {
        parentError = 1;
        endParent();
    }
}

// EVIDENCE: WM_Initialize's callback (parent): onParentInitialize. Was func_0206753c.
static void parentInitializeCallback(void* cb) {
    WirelessLayer::s_instance->onParentInitialize((WMCallback*)cb);
}

void WirelessLayer::onParentInitialize(WMCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        parentPhase = 1;
        WM_SetPortCallback(4, dataReceiveCallback, 0);
        WM_SetPortCallback(0xe, dataReceiveCallback, 0);
        WM_SetPortCallback(0xf, systemReceiveCallback, 0);
        allowedChannels = WM_GetAllowedChannel();
        if (allowedChannels == 0 || allowedChannels == 0x8000) {
            parentError = 2;
            err = TRUE;
        } else {
            scanChannel = 0;
            bestBusyRatio = 0x65;
            while (((1 << scanChannel) & allowedChannels) == 0) {
                scanChannel++;
            }
            scanChannel++;
            if (WM_MeasureChannel(measureChannelCallback, 3, 0x11, scanChannel, 0x1e) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
        }
    }
    if (err) {
        if (parentError == 0) {
            parentError = 1;
        }
        endParent();
    }
}

void WirelessLayer::endParent() {
    onParentEnding();
    step = 2;
    switch (parentPhase) {
    case 0:
        linkState = 3;
        step = 2;
        rejoinParent = 0;
        unk_DC4 = 0;
        if (mpBuffer != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
            recvBuffer = 0;
            sendBuffer = recvBuffer;
            mpBuffer = (void*)sendBuffer;
        }
        romPath[0] = 0;
        break;
    case 1:
        linkState = 2;
        WM_End(parentEndCallback);
        break;
    case 2:
        linkState = 2;
        if (parentError == 0) {
            WM_EndParent(endParentCallback);
        } else {
            WM_Reset(parentResetCallback);
        }
        break;
    case 3:
        linkState = 2;
        if (sessionFlags.sharingStarted) {
            WM_EndDataSharing(&sharingInfo);
            sessionFlags.sharingStarted = 0;
        }
        if (parentError == 0) {
            WM_EndMP(parentEndMPCallback);
        } else {
            WM_Reset(parentResetCallback);
        }
        break;
    }
}

void WirelessLayer::initializeParent() {
    RTCTime now;
    RTC_GetTime(&now);
    wmTgid = (now.hour << 12) | (now.minute << 6) | now.second;
    parentPhase = 0;
    parentError = 0;
    bootedMask = 0;
    connectedMask = 0;
    readyMask = 0;
    playerMask = 0;
    for (u16 i = 1; i < 16; i++) {
        aidOfPlayer[i] = 0x7f;
        playerOfAid[i] = 0x7f;
    }
    aidOfPlayer[0] = 0;
    playerOfAid[0] = 0;
    MI_CpuFill8(childMacs, 0, sizeof(childMacs));
    step = 2;
    if (WM_Initialize(wmSystemBuffer, parentInitializeCallback, (u16)dmaNo) != WM_ERRCODE_OPERATING) {
        linkState = 3;
        step = 2;
        rejoinParent = 0;
        unk_DC4 = 0;
        if (mpBuffer != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
            recvBuffer = 0;
            sendBuffer = recvBuffer;
            mpBuffer = (void*)sendBuffer;
        }
        romPath[0] = 0;
    }
}

static BOOL acceptChildCallback(void* cb);
static BOOL acceptRejoiningChild(void* arg);

void WirelessLayer::setParentParameter() {
    if (sessionFlags.downloadPlay) {
        step = 8;
        initDownloadParent();
        return;
    }
    acceptFn = acceptChildCallback;
    MIi_CpuClearFast(0, sharedSendData, 0x1fc);
    MIi_CpuClearFast(0, sharedData, 0x1fc);
    DC_FlushRange(sharedSendData, 0x1fc);
    DC_FlushRange(sharedData, 0x1fc);
    DC_WaitWriteBufferEmpty();
    sharedMask = 0;
    parentParam.userGameInfo = (u16*)&localGameInfo;
    parentParam.userGameInfoLength = 0x60;
    if (parentParam.userGameInfoLength > 0x70) {
        OS_Terminate();
    }
    parentParam.ggid = currentGgid;
    parentParam.tgid = wmTgid;
    parentParam.channel = wmChannel;
    parentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
    parentParam.parentMaxSize = (u16)parentMpSize;
    parentParam.childMaxSize = (u16)childMpSize;
    parentParam.maxEntry = (u16)maxChildren;
    parentParam.CS_Flag = 0;
    parentParam.multiBootFlag = 0;
    parentParam.entryFlag = 1;
    parentParam.KS_Flag = 0;
    step = 2;
    if (WM_SetParentParameter(setParentParameterCallback, &parentParam) != WM_ERRCODE_OPERATING) {
        parentError = 1;
        endParent();
    }
}

void WirelessLayer::updateDownloadParent() {
    switch (dlStep) {
    case 1: {
        gameRegistry.romFilePathp = 0;
        if (romPath[0] != 0) {
            gameRegistry.romFilePathp = romPath;
        }
        u16 ch = wmChannel;
        dlStep = 2;
        if (MB_StartParentFromIdle(ch) != 0) {
            dlStep = 7;
            return;
        }
        if (!registerDownloadFile(&gameRegistry)) {
            dlStep = 7;
            return;
        }
        break;
    }
    case 2:
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            dlStep = 6;
            MB_EndToIdle();
            linkState = 2;
            return;
        }
        if (sessionFlags.startRequested && dlWaiting == 0 && dlRequested == 0 && dlSending == 0 && dlSent != 0) {
            bootedMask = dlSent;
            waitFrames = 0;
            bootDownloadChildren();
            return;
        }
        break;
    case 3: {
        if (dlConnected == 0) {
            sessionFlags.endRequested = 1;
        }
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            dlStep = 6;
            MB_EndToIdle();
            linkState = 2;
            return;
        }
        BOOL all;
        if (dlConnected == 0) {
            all = FALSE;
        } else {
            for (u16 i = 1; i < 16; i++) {
                if ((dlConnected & (1 << i)) && !MB_CommIsBootable(i)) {
                    all = FALSE;
                    goto done;
                }
            }
            all = TRUE;
        }
    done:
        if (all) {
            bootDownloadChildren();
            return;
        }
        break;
    }
    case 4:
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            dlStep = 6;
            MB_EndToIdle();
            linkState = 2;
            return;
        }
        break;
    case 5:
        acceptFn = acceptRejoiningChild;
        MIi_CpuClearFast(0, sharedSendData, 0x1fc);
        MIi_CpuClearFast(0, sharedData, 0x1fc);
        DC_FlushRange(sharedSendData, 0x1fc);
        DC_FlushRange(sharedData, 0x1fc);
        DC_WaitWriteBufferEmpty();
        sharedMask = 0;
        parentParam.userGameInfo = (u16*)&localGameInfo;
        parentParam.userGameInfoLength = 0x60;
        if (parentParam.userGameInfoLength > 0x70) {
            OS_Terminate();
        }
        parentParam.ggid = currentGgid;
        parentParam.tgid = wmTgid + 1;
        parentParam.channel = wmChannel;
        parentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
        parentParam.parentMaxSize = (u16)parentMpSize;
        parentParam.childMaxSize = (u16)childMpSize;
        parentParam.maxEntry = (u16)maxChildren;
        parentParam.CS_Flag = 0;
        parentParam.multiBootFlag = 0;
        parentParam.entryFlag = 1;
        parentParam.KS_Flag = 0;
        step = 2;
        if (WM_SetParentParameter(setParentParameterCallback, &parentParam) != WM_ERRCODE_OPERATING) {
            parentError = 1;
            endParent();
            return;
        }
        break;
    case 7:
        parentError = 1;
        dlStep = 6;
        MB_EndToIdle();
        break;
    case 0:
        endParent();
        break;
    }
}

void WirelessLayer::updateParentConnected() {
    if (parentPhase == 3) {
        if (sessionFlags.downloadPlay) {
            int bootedCount = 0;
            int readyCount = 0;
            for (int i = 1; i < 16; i++) {
                if (bootedMask & (1 << i)) {
                    bootedCount++;
                }
                if (readyMask & (1 << i)) {
                    readyCount++;
                }
            }
            waitFrames++;
            if (bootedCount == readyCount || waitFrames > 0x2d0) {
                if (sessionFlags.startRequested && !sessionFlags.readyToStart) {
                    sessionFlags.readyToStart = 1;
                    if (bootedCount != readyCount) {
                        timedOut = 1;
                    }
                }
            }
        } else if (sessionFlags.startRequested) {
            sessionFlags.readyToStart = 1;
        }
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endParent();
            return;
        }
        if (sharingSize != 0) {
            stepDataSharing();
        }
    } else {
        endParent();
    }
}

static void retryResetCallback(void* arg);
static void childInitializeCallback(void* cb);

void WirelessLayer::updateChild() {
    switch (step) {
    case 4:
        childPhase = 0;
        childError = 0;
        selectedParent = 0xfffffff;
        connectedMask = 0;
        joinFlags.playerTablesArrived = 0;
        step = 2;
        if (WM_Initialize(wmSystemBuffer, childInitializeCallback, (u16)dmaNo) != WM_ERRCODE_OPERATING) {
            linkState = 3;
            step = 2;
            rejoinParent = 0;
            unk_DC4 = 0;
            if (mpBuffer != 0) {
                OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
                recvBuffer = 0;
                sendBuffer = recvBuffer;
                mpBuffer = (void*)sendBuffer;
            }
            romPath[0] = 0;
            return;
        }
        break;
    case 6:
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endChild();
            return;
        }
        if (selectedParent != 0xfffffff) {
            step = 2;
            childPhase = 3;
            if (WM_EndScan(endScanCallback) != WM_ERRCODE_OPERATING) {
                childError = 1;
                endChild();
                return;
            }
            connectRetries = 0x14;
            waitFrames = 0;
            step = 10;
            return;
        }
        break;
    case 7:
        updateDownloadChild();
        return;
    case 10:
        startConnect();
        return;
    case 0xb:
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endChild();
            return;
        }
        if (childError == 3) {
            if (--connectRetries != 0) {
                step = 2;
                if (WM_Reset(retryResetCallback) != WM_ERRCODE_OPERATING) {
                    childError = 1;
                    endChild();
                    return;
                }
            } else {
                childError = 1;
                endChild();
                return;
            }
        }
        break;
    case 0xc:
        updateChildMpStarted();
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endChild();
            return;
        }
        if (vf49() && joinFlags.playerTablesArrived) {
            step = 0xd;
            linkState = 1;
            return;
        }
        break;
    case 0xd:
        if (childError != 0) {
            endChild();
            return;
        }
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endChild();
            return;
        }
        if (sharingSize != 0) {
            stepDataSharing();
        }
        break;
    }
}

// EVIDENCE: WM_End's callback (child): idle (linkState 3), frees the MP buffer. Was func_02066af8.
static void childEndCallback(void* arg) {
    WirelessLayer* layer = WirelessLayer::s_instance;
    layer->linkState = 3;
    layer->step = 2;
    layer->rejoinParent = 0;
    layer->unk_DC4 = 0;
    if (layer->mpBuffer != 0) {
        OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, layer->mpBuffer);
        layer->recvBuffer = 0;
        layer->sendBuffer = layer->recvBuffer;
        layer->mpBuffer = (void*)layer->sendBuffer;
    }
    layer->romPath[0] = 0;
}

// EVIDENCE: WM_EndScan's callback: WM_End when ending or failed, else scan done (childPhase 1). Was func_02066aa4.
static void endScanCallback(void* arg) {
    WMCallback* cb = (WMCallback*)arg;
    WirelessLayer* layer;
    if (cb->errcode != WM_ERRCODE_SUCCESS || (layer = WirelessLayer::s_instance)->childError != 0 || layer->childEnding != 0) {
        if (WM_End(childEndCallback) != WM_ERRCODE_OPERATING) {
            WM_Reset(childResetCallback);
        }
    } else {
        layer->childPhase = 1;
    }
}

// EVIDENCE: WM_Reset's callback (child): WM_End. Was func_02066a94.
static void childResetCallback(void* arg) {
    WM_End(childEndCallback);
}

// EVIDENCE: WM_Reset's callback when a connection is retried: back to step 10 (connect again). Was func_02066a48.
static void retryResetCallback(void* arg) {
    WMCallback* cb = (WMCallback*)arg;
    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        WirelessLayer::s_instance->childError = 0;
        WirelessLayer::s_instance->childPhase = 1;
        WirelessLayer::s_instance->step = 10;
        WirelessLayer::s_instance->waitFrames = 0x1e;
        return;
    }
    WM_End(childEndCallback);
}

// EVIDENCE: WM_Disconnect's callback: WM_End, else WM_Reset. Was func_02066a28.
static void disconnectCallback(void* arg) {
    if (WM_End(childEndCallback) != WM_ERRCODE_OPERATING) {
        WM_Reset(childResetCallback);
    }
}

// EVIDENCE: WM_EndMP's callback (child): WM_Disconnect, else WM_Reset. Was func_02066a04.
static void childEndMPCallback(void* arg) {
    if (WM_Disconnect(disconnectCallback, 0) != WM_ERRCODE_OPERATING) {
        WM_Reset(childResetCallback);
    }
}

// EVIDENCE: WM_StartMPEx's callback (child): onChildStartMP. Was func_020669f0.
static void childStartMPCallback(void* cb) {
    WirelessLayer::s_instance->onChildStartMP((WMStartMPCallback*)cb);
}

void WirelessLayer::onChildStartMP(WMStartMPCallback* cb) {
    if (cb->errcode != WM_ERRCODE_SUCCESS || (u16)(cb->state + 0xfff5) > 2) {
        BOOL err = FALSE;
        if ((u16)(cb->state + 0xfff5) > 2) {
            if (cb->errcode != WM_ERRCODE_SUCCESS) {
                err = TRUE;
            } else {
                if (cb->state == WM_STATECODE_MP_START) {
                    childPhase = 5;
                    if (sessionFlags.endRequested) {
                        endChild();
                    } else {
                        if (sessionMode == 3) {
                            step = 0xe;
                        } else {
                            step = 0xc;
                        }
                        unk_DC4 = 0;
                        if (sharingSize != 0 && WM_StartDataSharing(&sharingInfo, 0xd, (1 << (maxChildren + 1)) - 1, sharingSize,
                                                                TRUE) == WM_ERRCODE_SUCCESS) {
                            sessionFlags.sharingStarted = 1;
                        }
                        struct {
                            u32 type;
                            u32 aid;
                        } r;
                        r.type = 0;
                        r.aid = ownAid;
                        sendSystemMessage(&r, 8, 0xffff);
                    }
                }
            }
            if (err) {
                childError = 3;
                endChild();
            }
        }
    }
}

// EVIDENCE: WM_StartConnectEx's callback: onStartConnect. Was func_020668ec.
static void startConnectCallback(void* cb) {
    WirelessLayer::s_instance->onStartConnect((WMStartConnectCallback*)cb);
}

void WirelessLayer::onStartConnect(WMStartConnectCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        switch (cb->state) {
        case WM_STATECODE_CONNECTED: {
            childPhase = 4;
            ownAid = cb->aid;
            connectedMask = 1;
            playerMask = 1;
            u16 send_ = WM_GetMPSendBufferSize();
            u16 recv = WM_GetMPReceiveBufferSize();
            if (mpBuffer != 0) {
                OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
                recvBuffer = 0;
                sendBuffer = recvBuffer;
                mpBuffer = (void*)sendBuffer;
            }
            u32 sendSize = (send_ + 0x3f) & ~0x3f;
            // REVISIT: the receive size copied, then rounded in place: only so it is computed before the call's
            // other arguments, as in the ROM (a single expression or a one-use local is evaluated with them).
            u32 recvSize = recv;
            recvSize = (recvSize + 0x3f) & ~0x3f;
            mpBuffer = OS_AllocFromHeap(OS_ARENA_MAIN, mainHeap, sendSize + (recvSize + 0x20));
            sendBuffer = ((u32)mpBuffer + 0x1f) & ~0x1f;
            recvBuffer = sendBuffer + sendSize;
            if (WM_StartMPEx(childStartMPCallback, (u16*)recvBuffer, recv, (u16*)sendBuffer, send_, 1, 0, FALSE, FALSE,
                             FALSE, FALSE) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
            break;
        }
        case WM_STATECODE_BEACON_LOST:
            break;
        case WM_STATECODE_DISCONNECTED:
            sessionFlags.disconnectedByParent = 1;
            childError = 4;
            end();
            break;
        }
    }
    if (err) {
        childError = 3;
    }
}

// EVIDENCE: WM_StartScan's callback: onStartScan. Was func_020667b0.
static void startScanCallback(void* cb) {
    WirelessLayer::s_instance->onStartScan((WMStartScanCallback*)cb);
}

void WirelessLayer::onStartScan(WMStartScanCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        if (cb->state == WM_STATECODE_PARENT_FOUND && cb->gameInfo.ggid == currentGgid &&
            (cb->gameInfo.gameNameCount_attribute & 3) == 1 && scanFn != 0) {
            DC_InvalidateRange(&scanBssDesc, sizeof(WMBssDesc));
            scanFn(&scanBssDesc);
        }
        if (childPhase == 2) {
            while (((1 << scanChannel) & allowedChannels) == 0) {
                scanChannel++;
                if (scanChannel >= 16) {
                    scanChannel = 0;
                }
            }
            scanChannel++;
            scanParam.channel = scanChannel;
            scanParam.maxChannelTime = WM_GetDispersionScanPeriod();
            if (WM_StartScan(startScanCallback, &scanParam) == WM_ERRCODE_OPERATING) {
                step = 6;
            } else {
                err = TRUE;
            }
        }
    }
    if (err) {
        childError = 1;
        endChild();
    }
}

// EVIDENCE: WM_Initialize's callback (child): onChildInitialize. Was func_020666b8.
static void childInitializeCallback(void* cb) {
    WirelessLayer::s_instance->onChildInitialize((WMCallback*)cb);
}

static void parentFoundCallback(WMBssDesc* desc);

void WirelessLayer::onChildInitialize(WMCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        childPhase = 1;
        WM_SetPortCallback(4, dataReceiveCallback, 0);
        WM_SetPortCallback(0xe, dataReceiveCallback, 0);
        WM_SetPortCallback(0xf, systemReceiveCallback, 0);
        if (sessionMode == 3) {
            step = 10;
        } else if (sessionFlags.downloadPlay) {
            step = 7;
            fakeStep = 0;
        } else {
            allowedChannels = WM_GetAllowedChannel();
            if (allowedChannels == 0 || allowedChannels == 0x8000) {
                childError = 2;
                err = TRUE;
            } else {
                scanChannel = 0;
                while (((1 << scanChannel) & allowedChannels) == 0) {
                    scanChannel++;
                }
                scanChannel++;
                scanParam.scanBuf = &scanBssDesc;
                scanParam.channel = scanChannel;
                scanParam.maxChannelTime = WM_GetDispersionScanPeriod();
                MI_CpuFill8(scanParam.bssid, 0xff, 6);
                childPhase = 2;
                scanFn = parentFoundCallback;
                if (WM_StartScan(startScanCallback, &scanParam) == WM_ERRCODE_OPERATING) {
                    step = 6;
                } else {
                    err = TRUE;
                }
            }
        }
    }
    if (err) {
        if (childError == 0) {
            childError = 1;
        }
        endChild();
    }
}

void WirelessLayer::endChild() {
    step = 2;
    childEnding = 1;
    onChildEnding();
    BOOL reset = FALSE;
    switch (childPhase) {
    case 0:
        linkState = 3;
        step = 2;
        rejoinParent = 0;
        unk_DC4 = 0;
        if (mpBuffer != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
            recvBuffer = 0;
            sendBuffer = recvBuffer;
            mpBuffer = (void*)sendBuffer;
        }
        romPath[0] = 0;
        break;
    case 1:
        linkState = 2;
        if (sessionFlags.disconnectedByParent) {
            reset = TRUE;
        } else if (WM_End(childEndCallback) != WM_ERRCODE_OPERATING) {
            reset = TRUE;
        }
        break;
    case 2:
        linkState = 2;
        childPhase = 3;
        if (WM_EndScan(endScanCallback) != WM_ERRCODE_OPERATING) {
            reset = TRUE;
            childError = 1;
        }
        break;
    case 4:
        linkState = 2;
        if (childError == 0 && !sessionFlags.disconnectedByParent) {
            if (WM_Disconnect(disconnectCallback, 0) != WM_ERRCODE_OPERATING) {
                reset = TRUE;
            }
        } else {
            reset = TRUE;
        }
        break;
    case 5:
        linkState = 2;
        if (sessionFlags.sharingStarted) {
            WM_EndDataSharing(&sharingInfo);
            sessionFlags.sharingStarted = 0;
        }
        if (WM_EndMP(childEndMPCallback) != WM_ERRCODE_OPERATING) {
            reset = TRUE;
        }
        break;
    }
    if (reset && WM_Reset(childResetCallback) != WM_ERRCODE_OPERATING) {
        OS_Terminate();
    }
}

static void fakeChildStateCallback(u32 state, void* arg);
static void fakeScanCallback(u16 state, void* arg);

void WirelessLayer::updateDownloadChild() {
    switch (fakeStep) {
    case 0: {
        MBUserInfo user;
        user.favoriteColor = localGameInfo.favoriteColor;
        user.nameLength = (u8)localGameInfo.nameLength;
        MI_CpuCopy8(localGameInfo.name, user.name, localGameInfo.nameLength << 1);
        user.playerNo = 0;
        fakeWork = allocate(MB_FakeGetWorkSize(), 0);
        MB_FakeInit(fakeWork, &user);
        fakeStep = 2;
        MB_FakeSetCStateCallback(fakeChildStateCallback);
        MB_FakeStartScanParent(fakeScanCallback, currentGgid);
        break;
    }
    case 2:
        if (sessionFlags.endRequested) {
            fakeStep = 9;
            MB_FakeEnd();
            sessionFlags.endRequested = 0;
            return;
        }
        if (selectedParent != 0xfffffff) {
            if (MB_FakeReadParentBssDesc((u16)selectedParent, &parentBssDesc, (u16)parentMpSize, (u16)childMpSize, FALSE, FALSE)) {
                fakeStep = 3;
                MB_FakeEndScan();
                return;
            }
            fakeStep = 8;
            return;
        }
        break;
    case 4:
        if (!MB_FakeEntryToParent((u16)selectedParent)) {
            fakeStep = 8;
            return;
        }
        fakeStep = 5;
        break;
    case 5:
        if (sessionFlags.endRequested) {
            fakeStep = 9;
            MB_FakeEnd();
            sessionFlags.endRequested = 0;
            return;
        }
        break;
    case 6:
        fakeStep = 3;
        MB_FakeEnd();
        break;
    case 10:
        parentBssDesc.gameInfo.tgid++;
        (void)unk_2C;
        unk_2C = 3;
        connectRetries = 0x14;
        waitFrames = 10;
        step = 10;
        break;
    case 8:
        fakeStep = 9;
        MB_FakeEnd();
        break;
    case 0xb:
        (void)unk_2C;
        unk_2C = 3;
        endChild();
        break;
    }
}

void WirelessLayer::startConnect() {
    if (sessionFlags.endRequested) {
        sessionFlags.endRequested = 0;
        endChild();
        return;
    }
    if (childPhase != 3) {
        if (waitFrames != 0) {
            waitFrames--;
            return;
        }
        MI_CpuFill8(&connectSsid, 0, sizeof(connectSsid));
        connectSsid.length = localGameInfo.nameLength;
        MI_CpuCopy8(localGameInfo.name, connectSsid.name, 0x16);
        DC_FlushRange(&connectSsid, sizeof(connectSsid));
        DC_WaitWriteBufferEmpty();
        step = 0xb;
        if (WM_StartConnectEx(startConnectCallback, &parentBssDesc, (u8*)&connectSsid, TRUE, 0) != WM_ERRCODE_OPERATING) {
            childError = 1;
            endChild();
        }
    }
}

BOOL WirelessLayer::startChildSession(u32 flags, int size, const char* name, const void* data, u32 dataSize) {
    if (getState() != 3) {
        return FALSE;
    }
    BOOL ok;
    if (size == 0x58) {
        ok = FALSE;
    } else {
        if (size == 0x57) {
            if (commSize == 0x58) {
                ok = FALSE;
                goto done;
            }
        } else {
            parentMpSize = parentSizeBySize[size];
            childMpSize = childSizeBySize[size];
            maxChildrenForSize = maxChildrenBySize[size];
        }
        maxChildren = maxChildrenForSize;
        gameRegistry.maxPlayerNum = maxChildren + 1;
        ok = TRUE;
    }
done:
    if (!ok) {
        return FALSE;
    }
    prepareSession(flags, name, data, dataSize);
    step = 4;
    sessionMode = 2;
    linkState = 0;
    scanFn = 0;
    childEnding = 0;
    acceptFn = 0;
    sessionFlags.peersChanged = 1;
    (void)unk_2C;
    unk_2C = 0;
    if (shouldRejoinParent()) {
        rejoinDownloadParent();
    }
    return TRUE;
}

BOOL WirelessLayer::getParentName(int peerIndex, char* buf, u32 size) {
    BOOL ret = FALSE;
    OSIntrMode enabled = OS_DisableInterrupts();
    if (peers[peerIndex].present != 0 && peers[peerIndex].gameState == 0) {
        const u8* name = (const u8*)peers[peerIndex].name;
        while (size > 1) {
            *buf++ = *name++;
            size--;
        }
        *buf = 0;
        ret = TRUE;
    }
    OS_RestoreInterrupts(enabled);
    return ret;
}

u32 WirelessLayer::getParentUserData(int peerIndex, void* buf, u32 size) {
    OSIntrMode enabled = OS_DisableInterrupts();
    u32 ret = 0;
    if (peers[peerIndex].present != 0 && peers[peerIndex].gameState == 0) {
        MI_CpuCopy8(((UserGameInfo*)peers[peerIndex].bssDesc.gameInfo.userGameInfo)->userData, buf, size);
        ret = size;
    }
    OS_RestoreInterrupts(enabled);
    return ret;
}

// EVIDENCE: the convertName function: UTF-16 to 8-bit ('_' outside 0x20..0xff), then toUpperLatin1. Was func_02065fd4.
static void nameToAscii(const u16* name, u16 len, char* out) {
    char* dst = out;
    if (len != 0) {
        do {
            u32 ch = *name++;
            if (ch < 0x20 || ch >= 0x100) {
                ch = '_';
            }
            *dst++ = ch;
            len--;
        } while (len != 0);
    }
    *dst = 0;
    toUpperLatin1(out);
}

// EVIDENCE: acceptFn of the WM parent after Download Play: only children whose MAC is known (childMacs), their names to playerNames. Was func_02065f04.
static BOOL acceptRejoiningChild(void* arg) {
    WMStartParentCallback* cb = (WMStartParentCallback*)arg;
    WirelessLayer* wireless = WirelessLayer::s_instance;
    if (wireless->joinFlags.refuseChildren) {
        return FALSE;
    }
    u8 i;
    for (i = 1; i < 16; i++) {
        u8* childMac = wireless->childMacs[i];
        BOOL same;
        if (cb->macAddress[0] == childMac[0] && cb->macAddress[1] == childMac[1] && cb->macAddress[2] == childMac[2] && cb->macAddress[3] == childMac[3] && cb->macAddress[4] == childMac[4] && cb->macAddress[5] == childMac[5]) {
            same = TRUE;
        } else {
            same = FALSE;
        }
        if (same) {
            goto found;
        }
    }
    i = 0x7f;
found:
    if (i == 0x7f) {
        return FALSE;
    }
    if (wireless->peers[i].present == 0) {
        OS_Terminate();
    }
    MI_CpuCopy8(wireless->peers[i].name, playerNames.names[i], 0xc);
    playerNames.mask |= 1 << i;
    wireless->namesChanged = 1;
    return TRUE;
}

static inline u16 clampMax11(u16 n) {  // Was Unk_clamp11.
    if (n > 11) {
        n = 11;
    }
    return n;
}

BOOL WirelessLayer::acceptChild(WMStartParentCallback* cb) {
    if (joinFlags.refuseChildren) {
        return FALSE;
    }
    u8 i;
    for (i = 1; i < 16; i++) {
        u8* childMac = childMacs[i];
        BOOL same;
        if (cb->macAddress[0] == childMac[0] && cb->macAddress[1] == childMac[1] && cb->macAddress[2] == childMac[2] && cb->macAddress[3] == childMac[3] && cb->macAddress[4] == childMac[4] && cb->macAddress[5] == childMac[5]) {
            same = TRUE;
        } else {
            same = FALSE;
        }
        if (same) {
            goto found;
        }
    }
    i = 0x7f;
found:
    if (i == 0x7f) {
        for (i = 1; i < 16; i = (i + 1) & 0xff) {
            if (aidOfPlayer[i] == 0x7f) {
                goto free;
            }
        }
        i = 0x7f;
    free:
        if (i == 0x7f) {
            return FALSE;
        }
        WM_CopyBssid(cb->macAddress, childMacs[i]);
    }
    u8 aid = cb->aid;
    aidOfPlayer[i] = aid;
    playerOfAid[aid] = i;
    u16* name = (u16*)(cb->ssid + 2);
    u16 len = ((u16*)cb->ssid)[0];
    convertName(name, clampMax11(len), peers[i].name);
    peers[i].present = 1;
    convertName(name, clampMax11(len), playerNames.names[i]);
    playerNames.mask |= 1 << i;
    namesChanged = 1;
    return TRUE;
}

// EVIDENCE: acceptFn of the WM parent: acceptChild. Was func_02065d94.
static BOOL acceptChildCallback(void* cb) {
    return WirelessLayer::s_instance->acceptChild((WMStartParentCallback*)cb);
}

void WirelessLayer::onParentFound(WMBssDesc* desc) {
    WirelessPeer* peers_ = peers;
    WirelessPeer* empty = 0;
    for (u32 i = 0; i < 16; peers_++, i++) {
        if (peers_->present != 0) {
            BOOL same;
            if (desc->bssid[0] == peers_->bssDesc.bssid[0] && desc->bssid[1] == peers_->bssDesc.bssid[1] &&
                desc->bssid[2] == peers_->bssDesc.bssid[2] && desc->bssid[3] == peers_->bssDesc.bssid[3] &&
                desc->bssid[4] == peers_->bssDesc.bssid[4] && desc->bssid[5] == peers_->bssDesc.bssid[5]) {
                same = TRUE;
            } else {
                same = FALSE;
            }
            if (same) {
                u32* gi = (u32*)desc->gameInfo.userGameInfo;
                if (peers_->gameState != *gi) {
                    sessionFlags.peersChanged = 1;
                }
                peers_->gameState = *gi;
                peers_->timeout = 0xb4;
                return;
            }
        } else if (empty == 0) {
            empty = peers_;
        }
    }
    if (empty != 0) {
        empty->present = 1;
        empty->timeout = 0xb4;
        MI_CpuCopy8(desc, &empty->bssDesc, sizeof(WMBssDesc));
        u16* gi = desc->gameInfo.userGameInfo;
        empty->gameState = *(u32*)gi;
        u16 len = gi[0xd];
        if (len > 11) {
            len = 11;
        }
        convertName(gi + 2, len, empty->name);
        sessionFlags.peersChanged = 1;
    }
}

// EVIDENCE: scanFn: onParentFound. Was func_02065cac.
static void parentFoundCallback(WMBssDesc* desc) {
    WirelessLayer::s_instance->onParentFound(desc);
}

// EVIDENCE: WM_SetGameInfo's callback (empty). Was func_02065ca8.
static void setGameInfoCallback(void* arg) {}

void WirelessLayer::updateGameInfo(u32 status) {
    localGameInfo.status = status;
    WM_SetGameInfo(setGameInfoCallback, (u16*)&localGameInfo, 0x60, currentGgid, wmTgid, 1);
}

BOOL WirelessLayer::selectParent(int peerIndex) {
    if (peers[peerIndex].present == 0 || peers[peerIndex].gameState == 1) {
        return FALSE;
    }
    {
        if (sessionFlags.downloadPlay) {
            if (!MB_FakeReadParentBssDesc((u16)peerIndex, &parentBssDesc, (u16)parentMpSize, (u16)childMpSize, FALSE, FALSE)) {
                return FALSE;
            }
            selectedParent = peerIndex;
            MB_FakeEndScan();
        } else {
            selectedParent = peerIndex;
            MI_CpuCopy8(&peers[peerIndex].bssDesc, &parentBssDesc, sizeof(WMBssDesc));
        }
        return TRUE;
    }
}

BOOL WirelessLayer::canRequestStart() {
    if (sessionFlags.downloadPlay && (dlWaiting != 0 || dlRequested != 0 || dlSending != 0)) {
        return FALSE;
    }
    return TRUE;
}

BOOL WirelessLayer::requestStart() {
    if (sessionFlags.downloadPlay && (dlWaiting != 0 || dlRequested != 0 || dlSending != 0)) {
        sessionFlags.startRequested = 0;
    } else {
        sessionFlags.startRequested = 1;
    }
    sessionFlags.readyToStart = 0;
    if (sessionFlags.startRequested) {
        return TRUE;
    }
    return FALSE;
}

BOOL WirelessLayer::isReadyToStart() {
    if (sessionFlags.readyToStart) {
        return TRUE;
    }
    return FALSE;
}

void WirelessLayer::refuseChildren() {
    joinFlags.refuseChildren = 1;
}

void WirelessLayer::acceptChildren() {
    joinFlags.refuseChildren = 0;
}

BOOL WirelessLayer::isPlayerDownloading(u32 player) {
    u32 slot;
    if (!isParent() || player >= 16 || !sessionFlags.downloadPlay || (slot = aidOfPlayer[player]) == 0x7f || !(dlSending & (1 << slot))) {
        return FALSE;
    }
    return TRUE;
}

BOOL WirelessLayer::vf5() {
    if (isMbChild == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL WirelessLayer::isMultiBootChild() {
    if (isMbChild != 0) {
        return TRUE;
    }
    return FALSE;
}

int WirelessLayer::getOtherPlayerCount() {
    int mode = sessionMode;
    switch (mode) {
    case 2:
    case 3:
        if (getState() == 1) {
            return 1;
        }
        return 0;
    }
    if (mode == 1) {
        int n = 0;
        for (u32 i = 1; i < 16; i++) {
            if (peers[i].present != 0) {
                n++;
            }
        }
        return n;
    }
    return 0;
}

u32 WirelessLayer::takeDisconnectedMask() {
    u32 disconnectedMask_ = disconnectedMask;
    disconnectedMask = 0;
    return disconnectedMask_;
}

void WirelessLayer::end() {
    sessionFlags.endRequested = 1;
    if (linkState == 1) {
        linkState = 2;
    }
}

void WirelessLayer::rejoinDownloadParent() {
    MB_ReadMultiBootParentBssDesc(&parentBssDesc, (u16)parentMpSize, (u16)childMpSize, FALSE, FALSE);
    wmChannel = parentBssDesc.channel;
    parentBssDesc.gameInfo.tgid++;
    MIi_CpuClearFast(0, sharedSendData, 0x1fc);
    MIi_CpuClearFast(0, sharedData, 0x1fc);
    DC_FlushRange(sharedSendData, 0x1fc);
    DC_FlushRange(sharedData, 0x1fc);
    DC_WaitWriteBufferEmpty();
    sharedMask = 0;
    selectedParent = 0;
    step = 10;
    sessionMode = 3;
    linkState = 0;
    waitFrames = 0;
    connectRetries = 10;
    unk_2C = 3;
    sessionFlags.endRequested = 0;
    sessionFlags.peersChanged = 0;
    const u8* src = MB_GetMultiBootDownloadParameter();
    if (src != 0) {
        peers[0].present = 1;
        MI_CpuCopy8(src, peers[0].name, 0xc);
        sessionFlags.peersChanged = 1;
    }
    rejoinTimedOut = 0;
    OS_CreateAlarm(&rejoinAlarm);
    OS_SetAlarm(&rejoinAlarm, 0x27f3a9, rejoinTimeoutAlarm, 0);
    childPhase = 0;
    childError = 0;
    step = 2;
    joinFlags.playerTablesArrived = 0;
    if (WM_Initialize(wmSystemBuffer, childInitializeCallback, (u16)dmaNo) != WM_ERRCODE_OPERATING) {
        linkState = 3;
        step = 2;
        rejoinParent = 0;
        unk_DC4 = 0;
        if (mpBuffer != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, mainHeap, mpBuffer);
            recvBuffer = 0;
            sendBuffer = recvBuffer;
            mpBuffer = (void*)sendBuffer;
        }
        romPath[0] = 0;
    }
}

// EVIDENCE: OS_SetAlarm's handler in rejoinDownloadParent: sets rejoinTimedOut. Was func_02065834.
static void rejoinTimeoutAlarm(void* arg) {
    WirelessLayer::s_instance->rejoinTimedOut = 1;
}

void WirelessLayer::updateRejoin() {
    switch (step) {
    case 10:
        MI_CpuFill8(&connectSsid, 0, sizeof(connectSsid));
        connectSsid.length = localGameInfo.nameLength;
        MI_CpuCopy8(localGameInfo.name, connectSsid.name, 0x16);
        DC_FlushRange(&connectSsid, sizeof(connectSsid));
        DC_WaitWriteBufferEmpty();
        childError = 0;
        step = 0xb;
        if (WM_StartConnectEx(startConnectCallback, &parentBssDesc, (u8*)&connectSsid, TRUE, 0) != WM_ERRCODE_OPERATING) {
            childError = 1;
            endChild();
        }
        break;
    case 0xb:
        if (childError == 3) {
            if (--connectRetries != 0) {
                step = 2;
                if (WM_Reset(retryResetCallback) != WM_ERRCODE_OPERATING) {
                    childError = 1;
                    endChild();
                }
            } else {
                childError = 1;
                endChild();
            }
        }
        break;
    case 0xe:
        OS_CancelAlarm(&rejoinAlarm);
        rejoinTimedOut = 0;
        updateChildMpStarted();
        step = 0xc;
        break;
    case 0xc:
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endChild();
        } else if (vf49() && joinFlags.playerTablesArrived) {
            step = 0xd;
            linkState = 1;
        }
        break;
    case 0xd:
        if (sessionFlags.endRequested) {
            sessionFlags.endRequested = 0;
            endChild();
        } else if (childError != 0) {
            endChild();
        } else if (sharingSize != 0) {
            stepDataSharing();
        }
        break;
    case 0:  // REVISIT: empty, only for the ROM's switch layout
        break;
    }
    if (rejoinTimedOut != 0) {
        rejoinTimedOut = 0;
        childError = 1;
        endChild();
    }
}

void WirelessLayer::setDownloadGameInfo(const char* name, const char* intro) {
    u32 nameLen = stringLength(name) + 1;
    u32 introLen = stringLength(intro) + 1;
    u32 total = (nameLen + introLen) * 2;
    u16* text = (u16*)downloadTextBuffer;
    gameRegistry.gameNamep = text;
    u16* dst = text;
    u32 ch;
    do {
        ch = *(const u8*)name++;
        if (ch == 0x8c) {
            ch = 0x152;
        } else if (ch == 0x9c) {
            ch = 0x153;
        } else if (ch == 0x80) {
            ch = 0x20ac;
        } else if (ch == 0x99) {
            ch = 0x2122;
        }
        *dst++ = ch;
    } while (ch != 0);
    text = (u16*)((u8*)text + nameLen * 2);
    gameRegistry.gameIntroductionp = text;
    do {
        ch = *(const u8*)intro++;
        if (ch == 0x8c) {
            ch = 0x152;
        } else if (ch == 0x9c) {
            ch = 0x153;
        } else if (ch == 0x80) {
            ch = 0x20ac;
        } else if (ch == 0x99) {
            ch = 0x2122;
        }
        *text++ = ch;
    } while (ch != 0);
    u16 len = localGameInfo.nameLength;
    if (len > 11) {
        len = 11;
    }
    convertName(localGameInfo.name, len, (char*)gameRegistry.userParam);
    gameRegistry.iconCharPathp = "download.char";
    gameRegistry.iconPalettePathp = "download.plt";
    DC_FlushRange(&gameRegistry, sizeof(gameRegistry));
    DC_FlushRange(downloadTextBuffer, total);
    DC_WaitWriteBufferEmpty();
}

void WirelessLayer::setDownloadGameInfoW(const u16* name, const u16* intro) {
    int nameLen = 0;
    const u16* src = name;
    for (;;) {
        if (*src == 0) {
            break;
        }
        src++;
        nameLen++;
    }
    int introLen = 0;
    src = intro;
    for (;;) {
        if (*src == 0) {
            break;
        }
        src++;
        introLen++;
    }
    u32 total = (introLen + 2 + nameLen) * 2;
    u16* dst = (u16*)downloadTextBuffer;
    gameRegistry.gameNamep = dst;
    u32 size = (nameLen + 1) * 2;
    MIi_CpuCopy16(name, dst, size);
    dst = (u16*)((u8*)dst + size);
    gameRegistry.gameIntroductionp = dst;
    MIi_CpuCopy16(intro, dst, (introLen + 1) * 2);
    u16 len = localGameInfo.nameLength;
    if (len > 11) {
        len = 11;
    }
    convertName(localGameInfo.name, len, (char*)gameRegistry.userParam);
    gameRegistry.iconCharPathp = "download.char";
    gameRegistry.iconPalettePathp = "download.plt";
    DC_FlushRange(&gameRegistry, sizeof(gameRegistry));
    DC_FlushRange(downloadTextBuffer, total);
    DC_WaitWriteBufferEmpty();
}

BOOL WirelessLayer::setDownloadRomPath(const char* path) {
    if (path == 0) {
        romPath[0] = 0;
        return TRUE;
    }
    strcpy(romPath, path);
    FSFile file;
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path)) {
        FS_CloseFile(&file);
        return TRUE;
    }
    return FALSE;
}

void WirelessLayer::stepDataSharing() {
    sharedMask = 0;
    if (sessionFlags.sharingStarted && (sessionMode != 1 || (readyMask & 0xfffe) != 0)) {
        WMErrCode result = WM_StepDataSharing(&sharingInfo, sharedSendData, &sharingDataSet);
        if (result != WM_ERRCODE_NO_CHILD && result != WM_ERRCODE_NO_DATASET && result == WM_ERRCODE_SUCCESS) {
            u32 bit = 1;
            for (u16 i = 0; i <= maxChildren; i++) {
                u16* src = WM_GetSharedDataAddress(&sharingInfo, &sharingDataSet, i);
                if (src != 0) {
                    MI_CpuCopy8(src, sharedData + i * sharingSize, sharingSize);
                    sharedMask |= bit;
                }
                bit <<= 1;
            }
        }
    }
}

BOOL WirelessLayer::hasLinkLevel() {
    if (linkLevel >= 0) {
        return TRUE;
    }
    return FALSE;
}

s32 WirelessLayer::getLinkLevel() {
    if (hasLinkLevel()) {
        return linkLevel;
    }
    return 0;
}

// REVISIT: the pool reset reads the list's count again at each use (the ROM reloads it after every store), while
// the destructor's identical loop does not; a volatile read here only. What the original wrote is unknown.
static inline u32 queueCount(MessageQueue& queue) {  // Was Unk_count.
    return *(volatile u32*)&queue.count;
}

void WirelessLayer::resetBuffers() {
    OSIntrMode intrMode = OS_DisableInterrupts();
    systemSendPool.usedCount = 0;
    systemSendPool.usedMask = 0;
    port4SendPool.usedCount = 0;
    port4SendPool.usedMask = 0;
    port14SendPool.usedCount = 0;
    port14SendPool.usedMask = 0;
    receivePool.usedCount = 0;
    receivePool.usedMask = 0;
        while (queueCount(receivedQueue) != 0) {
        if (queueCount(receivedQueue) != 0) {
            if (receivedQueue.freeSlot == -1) {
                receivedQueue.freeSlot = receivedQueue.head;
            }
            s16 n = receivedQueue.slots.next[receivedQueue.head];
            if (n == -1) {
                n = receivedQueue.freeSlot;
            }
            if (queueCount(receivedQueue) == 1) {
                receivedQueue.tail = n;
            }
            receivedQueue.slots.next[receivedQueue.head] = -1;
            receivedQueue.slots.prev[receivedQueue.head] = -1;
            receivedQueue.slots.prev[n] = -1;
            if (queueCount(receivedQueue) != 1) {
                receivedQueue.slots.next[receivedQueue.tail] = receivedQueue.freeSlot;
            }
            receivedQueue.head = n;
            receivedQueue.count = queueCount(receivedQueue) - 1;
        }
    }
    pendingSends = 0;
    OS_RestoreInterrupts(intrMode);
}

static void downloadParentStateCallback(u16 aid, u32 state, void* arg);

BOOL WirelessLayer::initDownloadParent() {
    dlStep = 0;
    dlConnected = 0;
    dlRequested = 0;
    dlWaiting = 0;
    dlSending = 0;
    dlSent = 0;
    dlBootable = 0;
    MBUserInfo user;
    user.favoriteColor = localGameInfo.favoriteColor;
    user.nameLength = (u8)localGameInfo.nameLength;
    MI_CpuCopy8(localGameInfo.name, user.name, localGameInfo.nameLength << 1);
    user.playerNo = 0;
    mbWork = allocate(0xb100, 0);
    if (MB_Init(mbWork, &user, currentGgid, wmTgid, dmaNo) != 0) {
        return FALSE;
    }
    MB_SetParentCommParam(0x100, (u16)maxChildren);
    MB_CommSetParentStateCallback(downloadParentStateCallback);
    dlStep = 1;
    return TRUE;
}

BOOL WirelessLayer::registerDownloadFile(MBGameRegistry* reg) {
    FSFile fsFile;
    FSFile* file = 0;
    if (reg->romFilePathp != 0) {
        FS_InitFile(&fsFile);
        if (!FS_OpenFile(&fsFile, reg->romFilePathp)) {
            return FALSE;
        }
        file = &fsFile;
    }
    BOOL ret = FALSE;
    u32 len = MB_GetSegmentLength(file);
    if (len == 0) {
        return FALSE;
    }
    if (len > 0x10000) {
        len = 0x10000;
    }
    mbSegment = allocate(len, 0);
    if (mbSegment != 0) {
        if (MB_ReadSegment(file, mbSegment, len) && MB_RegisterFile(reg, mbSegment)) {
            ret = TRUE;
        }
        if (!ret) {
            allocate(0, mbSegment);
        }
    }
    if (file != 0) {
        FS_CloseFile(file);
    }
    return ret;
}

// EVIDENCE: MB_CommSetParentStateCallback's callback: onDownloadParentState. Was func_02065144.
static void downloadParentStateCallback(u16 aid, u32 state, void* arg) {
    WirelessLayer::s_instance->onDownloadParentState(aid, state, arg);
}

void WirelessLayer::bootDownloadChildren() {
    u16 booted = 0;
    for (u16 i = 1; i < 16; i++) {
        u32 bit = 1 << i;
        if (dlSent & bit) {
            if (MB_CommResponseRequest(i, MB_COMM_RESPONSE_REQUEST_BOOT)) {
                booted |= bit;
            } else {
                u16 m = ~bit;
                OSIntrMode enabled = OS_DisableInterrupts();
                dlConnected &= m;
                dlRequested &= m;
                dlWaiting &= m;
                dlSending &= m;
                dlSent &= m;
                dlBootable &= m;
                OS_RestoreInterrupts(enabled);
                MB_DisconnectChild(i);
            }
        }
    }
    if (booted == 0) {
        dlStep = 7;
        return;
    }
    dlStep = 4;
}

// REVISIT: an inline helper only because its u8 parameter takes these uses off aid: with them in
// onDownloadParentState itself aid has more uses than arg and bit and gets r5 (the allocator gives the most used the lowest
// register); the ROM has bit r5, arg r6, aid r7.
inline u32 WirelessLayer::slotOf(u8 aid) {
    u32 slot;
    if (aid == 0x7f) {
        slot = 0x7f;
    } else {
        slot = playerOfAid[aid];
    }
    return slot;
}

void WirelessLayer::onDownloadParentState(u16 aid, u32 state, void* arg) {
    u32 aidBits = 1;
    aidBits <<= aid;
    u16 bit = aidBits;
    switch (state) {
    case MB_COMM_PSTATE_CONNECTED:
        if (dlStep == 2) {
            OSIntrMode intrMode = OS_DisableInterrupts();
            dlConnected |= bit;
            OS_RestoreInterrupts(intrMode);
            u8 i;
            for (i = 1; i < 16; i++) {
                if (aidOfPlayer[i] == 0x7f) {
                    goto found;
                }
            }
            i = 0x7f;
        found:
            if (i != 0x7f) {
                WMStartParentCallback* cb = (WMStartParentCallback*)arg;
                u8 aid_ = aid;
                aidOfPlayer[i] = aid_;
                playerOfAid[aid_] = i;
                WM_CopyBssid(cb->macAddress, childMacs[i]);
                return;
            }
        }
        break;
    case MB_COMM_PSTATE_DISCONNECTED:
        if ((dlConnected & dlBootable & bit) == 0) {
            u16 clearMask = ~aidBits;
            OSIntrMode intrMode = OS_DisableInterrupts();
            dlConnected &= clearMask;
            dlRequested &= clearMask;
            dlWaiting &= clearMask;
            dlSending &= clearMask;
            dlSent &= clearMask;
            dlBootable &= clearMask;
            OS_RestoreInterrupts(intrMode);
            peers[aid].present = 0;
            u8 aid_ = aid;
            u8 slot = playerOfAid[aid_];
            aidOfPlayer[slot] = 0x7f;
            playerOfAid[aid_] = 0x7f;
            MI_CpuFill8(childMacs[slot], 0, 6);
            return;
        }
        break;
    case MB_COMM_PSTATE_REQUESTED:
        if (dlStep != 2) {
            if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_KICK)) {
                MB_DisconnectChild(aid);
            }
            u16 clearMask = ~aidBits;
            OSIntrMode intrMode = OS_DisableInterrupts();
            dlConnected &= clearMask;
            dlRequested &= clearMask;
            dlWaiting &= clearMask;
            dlSending &= clearMask;
            dlSent &= clearMask;
            dlBootable &= clearMask;
            OS_RestoreInterrupts(intrMode);
            u8 aid_ = aid;
            u8 slot = playerOfAid[aid_];
            aidOfPlayer[slot] = 0x7f;
            playerOfAid[aid_] = 0x7f;
            MI_CpuFill8(childMacs[slot], 0, 6);
            return;
        }
        dlRequested |= bit;
        if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_ACCEPT)) {
            u16 clearMask = ~aidBits;
            OSIntrMode intrMode = OS_DisableInterrupts();
            dlConnected &= clearMask;
            dlRequested &= clearMask;
            dlWaiting &= clearMask;
            dlSending &= clearMask;
            dlSent &= clearMask;
            dlBootable &= clearMask;
            OS_RestoreInterrupts(intrMode);
            MB_DisconnectChild(aid);
            u8 aid_ = aid;
            u8 slot = playerOfAid[aid_];
            aidOfPlayer[slot] = 0x7f;
            playerOfAid[aid_] = 0x7f;
            MI_CpuFill8(childMacs[slot], 0, 6);
            return;
        }
        if (arg != 0) {
            u32 slot = slotOf(aid);
            MBUserInfo* user = (MBUserInfo*)arg;
            u8 len = user->nameLength;
            if (len > 11) {
                len = 11;
            }
            convertName(user->name, len, peers[slot].name);
            peers[slot].present = 1;
            return;
        }
        break;
    case MB_COMM_PSTATE_WAIT_TO_SEND: {
        dlRequested &= ~bit;
        dlWaiting |= bit;
        if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_DOWNLOAD)) {
            u16 clearMask = ~aidBits;
            OSIntrMode intrMode = OS_DisableInterrupts();
            dlConnected &= clearMask;
            dlRequested &= clearMask;
            dlWaiting &= clearMask;
            dlSending &= clearMask;
            dlSent &= clearMask;
            dlBootable &= clearMask;
            OS_RestoreInterrupts(intrMode);
            MB_DisconnectChild(aid);
            u8 aid_ = aid;
            u8 slot = playerOfAid[aid_];
            aidOfPlayer[slot] = 0x7f;
            playerOfAid[aid_] = 0x7f;
            MI_CpuFill8(childMacs[slot], 0, 6);
            return;
        }
        OSIntrMode intrMode = OS_DisableInterrupts();
        dlWaiting &= ~bit;
        dlSending |= bit;
        OS_RestoreInterrupts(intrMode);
        return;
    }
    case MB_COMM_PSTATE_SEND_COMPLETE:
        dlSending &= ~bit;
        dlSent |= bit;
        break;
    case MB_COMM_PSTATE_BOOT_STARTABLE: {
        dlSent &= ~bit;
        dlBootable |= bit;
        if (dlConnected == dlBootable) {
            MB_EndToIdle();
            return;
        }
        break;
    }
    case MB_COMM_PSTATE_END: {
        if (dlStep == 4) {
            dlStep = 5;
        } else {
            dlStep = 0;
        }
        if (mbSegment != 0) {
            allocate(0, mbSegment);
            mbSegment = 0;
        }
        if (mbWork != 0) {
            allocate(0, mbWork);
            mbWork = 0;
            return;
        }
        break;
    }
    case MB_COMM_PSTATE_ERROR:
        switch (((MBErrorStatus*)arg)->errcode) {
        case 1:
        case 2:
        case 9:
            dlStep = 7;
            break;
        case 8:
            break;
        }
        break;
    }
}

// EVIDENCE: MB_FakeSetCStateCallback's callback: onFakeChildState. Was func_02064c20.
static void fakeChildStateCallback(u32 state, void* arg) {
    WirelessLayer::s_instance->onFakeChildState(state, arg);
}

void WirelessLayer::onFakeChildState(u32 state, void* arg) {
    switch (state) {
    case 0xb:
        (void)unk_2C;
        unk_2C = 9;
        fakeStep = 6;
        break;
    case 3:
    case 4:
    case 6:
    case 0xe:
    case 0x13:
        fakeStep = 8;
        if (unk_2C == 10 || unk_2C == 0xc) {
            (void)unk_2C;
        unk_2C = 0xb;
        } else {
            (void)unk_2C;
        unk_2C = 0xd;
        }
        break;
    case 0x14:
        if (fakeWork != 0) {
            allocate(0, fakeWork);
            fakeWork = 0;
        }
        if (fakeStep == 9) {
            fakeStep = 0xb;
        } else {
            fakeStep = 10;
        }
        if (unk_2C == 10) {
            (void)unk_2C;
        unk_2C = 0xb;
            return;
        }
        (void)unk_2C;
        unk_2C = 3;
        break;
    case 0:  // REVISIT: empty cases only so the switch gets the ROM's jump table
    case 1:
    case 2:
        break;
    }
}

// EVIDENCE: MB_FakeStartScanParent's callback: onFakeScan. Was func_02064b54.
static void fakeScanCallback(u16 state, void* arg) {
    WirelessLayer::s_instance->onFakeScan(state, arg);
}

// EVIDENCE: what MB_FakeStartScanParent's callback (onFakeScan) gets: the peer index, the game info (name at 0x222) and the WMBssDesc. Was Unk_02064a88_Arg.
struct FakeScanArg {
    u16 peerIndex;  // Was unk_00. the peer index
    u16 unk_02;
    u8* gameInfo;  // Was unk_04. the game info (name at 0x222)
    WMBssDesc* bssDesc;  // Was unk_08. the WMBssDesc
};

void WirelessLayer::onFakeScan(u32 state, void* arg) {
    FakeScanArg* scanArg = (FakeScanArg*)arg;
    switch (state) {
    case 0: {
        WMBssDesc* desc = scanArg->bssDesc;
        u8* info = scanArg->gameInfo;
        peers[scanArg->peerIndex].present = 1;
        peers[scanArg->peerIndex].timeout = 0x7fffffff;
        MI_CpuCopy8(desc, &peers[scanArg->peerIndex].bssDesc, sizeof(WMBssDesc));
        char* dst = peers[scanArg->peerIndex].name;
        u8 len = info[0x221];
        if (len > 11) {
            len = 11;
        }
        convertName((u16*)(info + 0x222), len, dst);
        sessionFlags.peersChanged = 1;
        break;
    }
    case 1:
        peers[scanArg->peerIndex].present = 0;
        sessionFlags.peersChanged = 1;
        break;
    case 2:
        fakeStep = 8;
        (void)unk_2C;
        unk_2C = 0xd;
        break;
    case 3:
        fakeStep = 4;
        (void)unk_2C;
        unk_2C = 3;
        break;
    default:
        fakeStep = 8;
        (void)unk_2C;
        unk_2C = 0xd;
        break;
    }
}


inline u32 WirelessLayer::getGgid() { return currentGgid; }
inline u8 WirelessLayer::startTimedOut() { return timedOut; }
inline u32 WirelessLayer::getPlayerMask() { return playerMask; }
inline u8 WirelessLayer::getLocalPlayer() { return playerOfAid[ownAid]; }

inline BOOL WirelessLayer::shouldRejoinParent() {
    if (rejoinParent != 0) {
        return TRUE;
    }
    return FALSE;
}

inline u32 WirelessLayer::vf33() { return 0xc; }
inline u32 WirelessLayer::getMaxPeers() { return 0x10; }
inline u32 WirelessLayer::vf31() { return 0x10; }
inline s32 WirelessLayer::getPendingSendCount() { return pendingSends; }

inline BOOL WirelessLayer::isChild() {
    BOOL ret = FALSE;
    if (linkState != 3) {
        BOOL childMode = TRUE;
        if (sessionMode != 2 && sessionMode != 3) {
            childMode = FALSE;
        }
        if (childMode) {
            ret = TRUE;
        }
    }
    return ret;
}

inline BOOL WirelessLayer::isParent() {
    if (linkState != 3 && sessionMode == 1) {
        return TRUE;
    }
    return FALSE;
}

inline BOOL WirelessLayer::startChild(u32 flags, int size, const char* name, const void* data, u32 dataSize) {
    return startChildSession(flags, size, name, data, dataSize);
}

inline BOOL WirelessLayer::startParent(u32 flags, int size, const char* name, const void* data, u32 dataSize) {
    if (getState() != 3) {
        return FALSE;
    }
    BOOL ok;
    if (size == 0x58) {
        ok = FALSE;
    } else {
        if (size == 0x57) {
            if (commSize == 0x58) {
                ok = FALSE;
                goto done;
            }
        } else {
            parentMpSize = parentSizeBySize[size];
            childMpSize = childSizeBySize[size];
            maxChildrenForSize = maxChildrenBySize[size];
        }
        maxChildren = maxChildrenForSize;
        gameRegistry.maxPlayerNum = maxChildren + 1;
        ok = TRUE;
    }
done:
    if (!ok) {
        return FALSE;
    }
    prepareSession(flags, name, data, dataSize);
    step = 1;
    sessionMode = 1;
    linkState = 0;
    acceptFn = 0;
    return TRUE;
}

inline BOOL WirelessLayer::vf4() { return TRUE; }
inline BOOL WirelessLayer::vf3() { return FALSE; }
inline BOOL WirelessLayer::vf2() { return TRUE; }

// REVISIT: stand-in. Nothing refers to the state names (no table of them is in the ROM), but the string pool
// has them first; arrays the link removes give the pool's bytes. Probably the SDK demo's debug name tables.
const char* parentStateNames[] = {  // Was Unk_0206472c_pstate.
    "MB_COMM_PSTATE_NONE",
    "MB_COMM_PSTATE_INIT_COMPLETE",
    "MB_COMM_PSTATE_CONNECTED",
    "MB_COMM_PSTATE_DISCONNECTED",
    "MB_COMM_PSTATE_KICKED",
    "MB_COMM_PSTATE_REQ_ACCEPTED",
    "MB_COMM_PSTATE_SEND_PROCEED",
    "MB_COMM_PSTATE_SEND_COMPLETE",
    "MB_COMM_PSTATE_BOOT_REQUEST",
    "MB_COMM_PSTATE_BOOT_STARTABLE",
    "MB_COMM_PSTATE_REQUESTED",
    "MB_COMM_PSTATE_MEMBER_FULL",
    "MB_COMM_PSTATE_END",
    "MB_COMM_PSTATE_ERROR",
    "MB_COMM_PSTATE_WAIT_TO_SEND",
};

const char* childStateNames[] = {  // Was Unk_0206472c_cstate.
    "MB_COMM_CSTATE_NONE",
    "MB_COMM_CSTATE_INIT_COMPLETE",
    "MB_COMM_CSTATE_CONNECT",
    "MB_COMM_CSTATE_CONNECT_FAILED",
    "MB_COMM_CSTATE_DISCONNECTED_BY_PARENT",
    "MB_COMM_CSTATE_REQ_ENABLE",
    "MB_COMM_CSTATE_REQ_REFUSED",
    "MB_COMM_CSTATE_DLINFO_ACCEPTED",
    "MB_COMM_CSTATE_RECV_PROCEED",
    "MB_COMM_CSTATE_RECV_COMPLETE",
    "MB_COMM_CSTATE_BOOTREQ_ACCEPTED",
    "MB_COMM_CSTATE_BOOT_READY",
    "MB_COMM_CSTATE_CANCELLED",
    "MB_COMM_CSTATE_AUTHENTICATION_FAILED",
    "MB_COMM_CSTATE_MEMBER_FULL",
    "MB_COMM_CSTATE_GAMEINFO_VALIDATED",
    "MB_COMM_CSTATE_GAMEINFO_INVALIDATED",
    "MB_COMM_CSTATE_GAMEINFO_LOST",
    "MB_COMM_CSTATE_GAMEINFO_LIST_FULL",
    "MB_COMM_CSTATE_ERROR",
    "MB_COMM_CSTATE_FAKE_END",
};
