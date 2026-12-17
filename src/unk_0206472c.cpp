// 0x0206472c..0x02068b48 (.text), .data 0x020def34..(vtables, the size tables, the strings), .bss 0x020f57c0..0x020fbde8:
// one translation unit, Thumb.
//
// The object behind wirelessLayer: the game's wireless layer (WM and multiboot, parent and child, as NitroSDK's
// wireless helper demo code does it, made a class). WirelessLayerHolder keeps wirelessLayer pointing at it, the
// interface WirelessLayerBase has the slots the game calls, and WirelessLayer is the class; s_instance (data_020f57c0)
// is the same object for the WM callbacks.
// Names are placeholders (an address, a vtable slot or an offset) except the batch-19 names, whose evidence is at
// their declarations here and in src/unk_020f35ec.h.
#include <nitro.h>
#include <nitro/mb.h>
#include <string.h>

#include <nitro/code32.h>
#include <new>
#include <nitro/codereset.h>

extern "C" u32 stringLength(const char* s);
extern "C" void toUpperLatin1(char* s);
extern "C" OSHeapHandle data_020fc0c0;

#include "unk_020f35ec.h"

// ---- the received messages' list ----

// A received message: its buffer, the sender's aid, a flag and the port.
struct Unk_0206472c_Msg {
    u32* unk_00;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
    Unk_0206472c_Msg& operator=(const Unk_0206472c_Msg& o);
};

struct Unk_0206472c_Arr {
    Unk_0206472c_Msg* unk_00;
    s16* unk_04;
    s16* unk_08;
};

// The list's iterator (vtable 0x020df420).
struct Unk_020df420 {
    s16 unk_04;
    Unk_0206472c_Arr* unk_08;
    Unk_020df420(s16 i, Unk_0206472c_Arr* a);
    // REVISIT: declared (never defined) only so that vf2's copy comes out before vf0's and vf1's, as in the ROM:
    // a vtable's copies come out in the order the class body first declares each name. The original probably had
    // a const overload of this accessor.
    const Unk_0206472c_Msg* vf2() const;
    virtual Unk_020df420 vf0(int) {
        unk_04 = unk_08->unk_08[unk_04];
        return Unk_020df420(unk_08->unk_08[unk_04], unk_08);
    }
    virtual Unk_020df420 vf1(int n) {
        for (n++; n != 0; n--) {
            unk_04 = unk_08->unk_08[unk_04];
        }
        return Unk_020df420(unk_08->unk_08[unk_04], unk_08);
    }
    virtual Unk_0206472c_Msg* vf2() { return &unk_08->unk_00[unk_04]; }
};

// A list of up to unk_00 messages in arrays: unk_04 of them, head unk_08, tail unk_0A, a free entry unk_0C.
struct Unk_0206472c_List {
    u32 unk_00;
    u32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    Unk_0206472c_Arr unk_10;

    // REVISIT: through a local pointer only so that the class's constructor fills the list through a pointer to
    // it, as the ROM does (0x02067db4); with the members written directly it stores at this + a literal each.
    Unk_0206472c_List() {
        Unk_0206472c_List* l = this;
        l->unk_00 = 0;
        l->unk_04 = 0;
        l->unk_08 = 0;
        l->unk_0A = 0;
        l->unk_0C = 0;
        l->unk_10.unk_00 = 0;
        l->unk_10.unk_04 = 0;
        l->unk_10.unk_08 = 0;
    }
    s16 func_020685f8(int skip);
    Unk_020df420 erase(s16 i) {
        if (unk_0C == -1) {
            unk_0C = i;
            unk_10.unk_08[unk_0A] = unk_0C;
        }
        if (i == unk_0A && unk_04 > 1) {
            unk_0A = unk_10.unk_04[i];
        }
        s16 prev = unk_10.unk_04[i];
        s16 next = unk_10.unk_08[i];
        unk_10.unk_04[i] = -1;
        unk_10.unk_08[i] = -1;
        if (i == unk_08) {
            unk_08 = next;
            if (unk_08 == -1) {
                unk_08 = unk_0C;
            }
            if (unk_04 == 1) {
                unk_0A = unk_08;
            }
            unk_10.unk_04[unk_08] = -1;
        }
        if (prev != -1) {
            unk_10.unk_08[prev] = next;
        }
        if (next != -1) {
            unk_10.unk_04[next] = prev;
        }
        unk_04--;
        return Unk_020df420(next, &unk_10);
    }
    void push_back(const Unk_0206472c_Msg& m) {
        if (unk_04 != unk_00) {
            Unk_0206472c_Msg* n = new (&unk_10.unk_00[unk_0C]) Unk_0206472c_Msg(m);
            *n = m;
            if (unk_04 != 0) {
                unk_10.unk_04[unk_0C] = unk_0A;
            } else {
                unk_10.unk_04[unk_0C] = -1;
            }
            unk_10.unk_08[unk_0A] = unk_0C;
            unk_0A = unk_0C;
            unk_0C = func_020685f8(unk_0C);
            unk_10.unk_08[unk_0A] = unk_0C;
            unk_04++;
        }
    }
};

// A pool of N buffers of 0x200 bytes, with a mask of the used ones and their count.
template <int N>
struct Unk_0206472c_Pool {
    u32 unk_00[N][0x80];
    u32 unk_mask;
    s32 unk_count;
    Unk_0206472c_Pool() {
        unk_count = 0;
        unk_mask = 0;
    }
};

// ---- the class (vtable 0x020def3c) ----

struct Unk_0206472c_Flags {
    int b0 : 1;
    int b1 : 1;
    int b2 : 1;
    int b3 : 1;
    int b4 : 1;
    int b5 : 1;
    int b6 : 1;
    int b7 : 1;
    int b8 : 1;
    int b9 : 1;
};

struct Unk_0206472c_Parent {
    u32 unk_00;
    u32 unk_04;
    s32 unk_08;
    WMBssDesc unk_0C;
    char unk_CC[12];
};

// EVIDENCE: the game's wireless layer: WM parent/child and MB (Download Play) parent/child through NitroSDK (WM_Initialize,
//   WM_StartParent, WM_StartScan, WM_StartConnectEx, WM_StartMPEx, MB_Init, MB_Fake*), behind wirelessLayer; NitroMain
//   creates it (createWirelessLayer) and runs update every frame. Was Unk_020def3c.
struct WirelessLayer : WirelessLayerBase {
    void* unk_04;
    s32 unk_08;
    void* (*unk_0C)(u32 size, void* p);
    void (*unk_10)(const u16* name, u32 len, char* out);
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    // REVISIT: volatile, and the (void)unk_2C; reads before some stores, only for the ROM's dead loads before
    // those stores; what the original had is not known.
    volatile s32 unk_2C;
    Unk_0206472c_Parent unk_30[16];
    u32 unk_DB0;
    u16 unk_DB4;
    u16 unk_DB6;
    u16 unk_DB8;
    u16 unk_DBA;
    u16 unk_DBC;
    u16 unk_DBE;
    Unk_0206472c_Flags unk_DC0;
    u32 unk_DC4;
    Unk_0206472c_Flags unk_DC8;
    s32 unk_DCC;
    u32 unk_DD0;
    s32 unk_DD4;
    u16 unk_DD8;
    u32 unk_DDC;
    s32 unk_DE0;
    s32 unk_DE4;
    s32 unk_DE8;
    s32 unk_DEC;
    s32 unk_DF0;
    u32 unk_DF4;
    u32 unk_DF8;
    u32 unk_DFC;
    BOOL unk_E00;
    BOOL unk_E04;
    OSAlarm unk_E08;
    u32 unk_E34;
    PMSleepCallbackInfo unk_E38;
    u8 unk_E44[16];
    u8 unk_E54[17];
    u8 unk_E65[16][6];
    u8 unk_EC5;
    char unk_EC6[0x22];
    Unk_0206472c_List unk_EE8;
    s32 unk_F04;
    void* unk_F08;
    u32 unk_F0C;
    u32 unk_F10;
    u16 unk_F14;
    u16 unk_F16;
    u16 unk_F18;
    u16 unk_F1A;
    BOOL (*unk_F1C)(void* arg);
    s32 unk_F20;
    s32 unk_F24;
    void (*unk_F28)(WMBssDesc* desc);
    s32 unk_F2C;
    s32 unk_F30;
    s32 unk_F34;
    u16 unk_F38;
    u16 unk_F3A;
    u16 unk_F3C;
    u16 unk_F3E;
    u16 unk_F40;
    u16 unk_F42;
    s32 unk_F44;
    void* unk_F48;
    void* unk_F4C;
    u8 unk_F50[0x1c4];
    s32 unk_1114;
    void* unk_1118;

    static WirelessLayer* s_instance;

    WirelessLayer();
    // REVISIT: the order of these declarations is only for the function order. The 16 small overriders below are
    // defined `inline` (after the class), and the destructor and vf44..vf49 in the class, so all of them are the
    // vtable's copies, which come out in the order the class body declares them (not slot order): vf2 .. getGgid,
    // D1, vf44..vf49, D0, as at 0x0206472c..0x02064a88. An overrider's slot comes from the interface, so the
    // declaration order does not change the vtable.
    virtual BOOL vf2();
    virtual BOOL vf3();
    virtual BOOL vf4();
    virtual BOOL startParent(u32 flags, int size, const char* name, const void* data, u32 dataSize);
    virtual BOOL startChild(u32 flags, int size, const char* name, const void* data, u32 dataSize);
    virtual BOOL isParent();
    virtual BOOL isChild();
    virtual s32 vf22();
    virtual u32 vf31();
    virtual u32 vf32();
    virtual u32 vf33();
    virtual BOOL vf38();
    virtual u8 getLocalPlayer();
    virtual u32 getPlayerMask();
    virtual u8 vf43();
    virtual u32 getGgid();
    virtual ~WirelessLayer() {
            while (unk_EE8.unk_04 != 0) {
            if (unk_EE8.unk_04 != 0) {
                if (unk_EE8.unk_0C == -1) {
                    unk_EE8.unk_0C = unk_EE8.unk_08;
                }
                s16 n = unk_EE8.unk_10.unk_08[unk_EE8.unk_08];
                if (n == -1) {
                    n = unk_EE8.unk_0C;
                }
                if (unk_EE8.unk_04 == 1) {
                    unk_EE8.unk_0A = n;
                }
                unk_EE8.unk_10.unk_08[unk_EE8.unk_08] = -1;
                unk_EE8.unk_10.unk_04[unk_EE8.unk_08] = -1;
                unk_EE8.unk_10.unk_04[n] = -1;
                if (unk_EE8.unk_04 != 1) {
                    unk_EE8.unk_10.unk_08[unk_EE8.unk_0A] = unk_EE8.unk_0C;
                }
                unk_EE8.unk_08 = n;
                unk_EE8.unk_04--;
            }
        }
        delete[] unk_EE8.unk_10.unk_00;
        delete[] unk_EE8.unk_10.unk_04;
        delete[] unk_EE8.unk_10.unk_08;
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
    virtual int send(const void* data, u16 size, int a);
    virtual void* receive(u32* aid);
    virtual void releaseReceived();
    virtual BOOL vf23();
    virtual BOOL vf24();
    virtual BOOL vf25();
    virtual void vf26();
    virtual void vf27();
    virtual BOOL vf28(u32 i);
    virtual BOOL hasLinkLevel();
    virtual s32 getLinkLevel();
    virtual BOOL getParentName(int i, char* buf, u32 size);
    virtual u32 getParentUserData(int i, void* buf, u32 size);
    virtual BOOL selectParent(int i);
    virtual int getOtherPlayerCount();
    virtual u32 takeDisconnectedMask();
    virtual void updateGameInfo(u32 v);
    virtual void vf44() {}
    virtual void vf45() {}
    virtual void vf46() {}
    virtual void vf47() {}
    virtual void vf48() {}
    virtual BOOL vf49() { return TRUE; }

    void func_02064a88(u32 state, void* arg);
    void func_02064b6c(u32 state, void* arg);
    void func_02064c38(u16 aid, u32 state, void* arg);
    inline u32 slotOf(u8 a);
    void func_02065094();
    BOOL func_02065164(MBGameRegistry* reg);
    BOOL func_02065204();
    void func_020652d8();
    void func_020653f0();
    void func_02065680();
    void func_02065848();
    void func_02065cc0(WMBssDesc* desc);
    BOOL func_02065da8(WMStartParentCallback* cb);
    BOOL func_020660a0(u32 flags, int size, const char* name, const void* data, u32 dataSize);
    void func_0206617c();
    void func_02066230();
    void func_020663f0();
    void func_02066570(WMCallback* cb);
    void func_020666cc(WMStartScanCallback* cb);
    void func_020667c4(WMStartConnectCallback* cb);
    void func_02066900(WMStartMPCallback* cb);
    void func_02066b64();
    void func_02066da8();
    void func_02066e98();
    void func_02067138();
    void func_02067224();
    void func_02067334();
    void func_02067448(WMCallback* cb);
    void func_02067550(WMMeasureChannelCallback* cb);
    void func_0206765c(WMStartParentCallback* cb);
    void func_0206788c(WMStartMPCallback* cb);
    // EVIDENCE: the per-frame state machine (by mode: parent, child, Download Play child), then WM_GetLinkLevel();
    //   NitroMain's loop and the sleep callback call it. Was func_02067a7c.
    void update();
    void func_02067bd0(u32 flags, const char* name, const void* data, u32 dataSize);
    BOOL setDmaNo(u32 dma);  // EVIDENCE: keeps the DMA channel (0..3) WM_Initialize is given; NitroMain passes 0. Was func_02067da4.
    void func_02068134(WMPortRecvCallback* cb);
    void func_02068274(WMPortRecvCallback* cb);
    BOOL func_02068660(const void* data, u16 size, u16 dest);
    void func_02068944(WMPortSendCallback* cb);
};

// ---- the object's globals ----

struct Unk_020f57e0 {
    u16 unk_00;
    u16 unk_02[11];
};

struct Unk_020f58a0 {
    u32 unk_00;
    u16 unk_04[11];
    u16 unk_1A;
    u8 unk_1C;
    u8 unk_1D[0x43];
};

WirelessLayer* WirelessLayer::s_instance;
Unk_020f57e0 data_020f57e0 ATTRIBUTE_ALIGN(32);
WMScanParam data_020f5800 ATTRIBUTE_ALIGN(32);
MBGameRegistry data_020f5820 ATTRIBUTE_ALIGN(32);
WMParentParam data_020f5860 ATTRIBUTE_ALIGN(32);
Unk_020f58a0 data_020f58a0 ATTRIBUTE_ALIGN(32);
WMBssDesc data_020f5900 ATTRIBUTE_ALIGN(32);
WMBssDesc data_020f59c0 ATTRIBUTE_ALIGN(32);
// A mask of the slots with a name, then the 16 names. REVISIT: one object only because .bss is ordered by size
// and the ROM's order fits one 0xc4-byte item, not a word and a 0xc0 array.
struct Unk_020f5a80 {
    u32 unk_00;
    char unk_04[16][12];
};
Unk_020f5a80 data_020f5a80;
u8 data_020f5b44[0x11c];
u16 data_020f5c60[0x100] ATTRIBUTE_ALIGN(32);
u8 data_020f5e60[0x200] ATTRIBUTE_ALIGN(32);
WMDataSet data_020f6060 ATTRIBUTE_ALIGN(32);
WMDataSharingInfo data_020f6260 ATTRIBUTE_ALIGN(32);
// REVISIT: one word bigger than data_020f85a0 only for .bss's order. The ROM constructs this pool first
// (__sinit_020d3890) but places it after data_020f85a0; with equal sizes the one defined first always comes first
// (no definition order, linkage or extern declaration changed it), so the two differ in size. Nothing reads the
// extra word. What the original's difference was is not known.
struct Unk_020f95c0 : Unk_0206472c_Pool<8> {
    u32 unk_1008;
};
Unk_020f95c0 data_020f95c0 ATTRIBUTE_ALIGN(32);
Unk_0206472c_Pool<6> data_020f6a80 ATTRIBUTE_ALIGN(32);
u8 data_020f76a0[WM_SYSTEM_BUF_SIZE] ATTRIBUTE_ALIGN(32);
Unk_0206472c_Pool<8> data_020f85a0 ATTRIBUTE_ALIGN(32);
Unk_0206472c_Pool<12> data_020fa5e0 ATTRIBUTE_ALIGN(32);

// The tables startParent and startChild take a size from (index 0x57 keeps the one setCustomCommSize set).
// startParent/startChild's tables, indexed by their size argument.
u32 data_020df004[0x57] = {
    0x1, 0x2, 0x2, 0x3, 0x3, 0x3, 0x3, 0x4, 0x4, 0x4, 0x4, 0x4,
    0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x6, 0x6, 0x6, 0x6, 0x6, 0x6,
    0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x7, 0x8, 0x8, 0x8, 0x8, 0x8,
    0x8, 0x8, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0x9, 0xa, 0xa, 0xa,
    0xa, 0xa, 0xa, 0xa, 0xa, 0xb, 0xb, 0xb, 0xb, 0xb, 0xb, 0xb,
    0xb, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xc, 0xd, 0xd, 0xd,
    0xd, 0xd, 0xd, 0xd, 0xe, 0xe, 0xe, 0xe, 0xe, 0xe, 0xf, 0xf,
    0xf, 0xf, 0xf,
};
u32 data_020df160[0x57] = {
    0x200, 0x200, 0x1c0, 0x200, 0x1c0, 0x180, 0x140, 0x200, 0x1c0, 0x180, 0x140, 0x100,
    0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0,
    0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x200, 0x1c0, 0x180, 0x140, 0x100,
    0xc0, 0x80, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x200, 0x1c0, 0x180,
    0x140, 0x100, 0xc0, 0x80, 0x40, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80,
    0x40, 0x200, 0x1c0, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x40, 0x1c0, 0x180, 0x140,
    0x100, 0xc0, 0x80, 0x40, 0x180, 0x140, 0x100, 0xc0, 0x80, 0x40, 0x140, 0x100,
    0xc0, 0x80, 0x40,
};
u32 data_020df2bc[0x57] = {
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

static void func_02068930(void* arg);
static void func_02068730(void* arg);
static void func_02068260(void* arg);
static void func_02068120(void* arg);
static void func_02067a44(void* arg);
static void func_020679d8(void* arg);
static void func_020679c8(void* arg);
static void func_020679a8(void* arg);
static void func_02067988(void* arg);
static void func_02067974(void* arg);
static void func_02067878(void* arg);
static void func_02067620(void* arg);
static void func_0206760c(void* arg);
static void func_0206753c(void* arg);
static void func_02066af8(void* arg);
static void func_02066aa4(void* arg);
static void func_02066a94(void* arg);
static void func_02066a48(void* arg);
static void func_02066a28(void* arg);
static void func_02066a04(void* arg);
static void func_020669f0(void* arg);
static void func_020668ec(void* arg);
static void func_020667b0(void* arg);
static void func_020666b8(void* arg);
static void func_02065834(void* arg);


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

void WirelessLayer::func_02068944(WMPortSendCallback* cb) {
    if (cb->state != WM_STATECODE_PORT_SEND) {
        OS_Terminate();
    }
    OSIntrMode e = OS_DisableInterrupts();
    u32* d = (u32*)cb->data;
    if (cb->port == 0xe) {
        u32 i = 0;
        for (u32* p = data_020f85a0.unk_00[0]; p < data_020f85a0.unk_00[8]; p += 0x80) {
            if (p == d) {
                data_020f85a0.unk_mask &= ~(1 << i);
                data_020f85a0.unk_count--;
                break;
            }
            i++;
        }
    } else {
        u32 i = 0;
        for (u32* p = data_020f6a80.unk_00[0]; p < data_020f6a80.unk_00[6]; p += 0x80) {
            if (p == d) {
                data_020f6a80.unk_mask &= ~(1 << i);
                data_020f6a80.unk_count--;
                break;
            }
            i++;
        }
    }
    unk_F04--;
    OS_RestoreInterrupts(e);
}

static void func_02068930(void* arg) {
    WirelessLayer::s_instance->func_02068944((WMPortSendCallback*)arg);
}

int WirelessLayer::send(const void* data, u16 size, int a) {
    if (data == 0) {
        return 0;
    }
    if (unk_DE8 != 1) {
        return 0;
    }
    if (unk_DE4 == 1 && (unk_F18 & 0xfffe) == 0) {
        return 0;
    }
    int ret = 1;
    OSIntrMode e = OS_DisableInterrupts();
    unk_F04++;
    u32* buf;
    if (a == 0) {
        for (int i = 0; i < 8; i++) {
            u32 bit = 1 << i;
            if ((data_020f85a0.unk_mask & bit) == 0) {
                data_020f85a0.unk_count++;
                data_020f85a0.unk_mask |= bit;
                buf = data_020f85a0.unk_00[i];
                goto found;
            }
        }
        buf = 0;
    } else {
        for (int i = 0; i < 6; i++) {
            u32 bit = 1 << i;
            if ((data_020f6a80.unk_mask & bit) == 0) {
                data_020f6a80.unk_count++;
                data_020f6a80.unk_mask |= bit;
                buf = data_020f6a80.unk_00[i];
                goto found;
            }
        }
        buf = 0;
    }
found:
    OS_RestoreInterrupts(e);
    if (buf != 0) {
        MI_CpuCopy8(data, buf, size);
        // REVISIT: the ports as (u16) constants only so the argument is passed without a truncation.
        if (WM_SetMPDataToPortEx(func_02068930, 0, (u16*)buf, size, 0xffff, a == 0 ? (u16)0xe : (u16)4, 2) !=
            WM_ERRCODE_OPERATING) {
            e = OS_DisableInterrupts();
            if (a == 0) {
                u32 i = 0;
                for (u32* p = data_020f85a0.unk_00[0]; p < data_020f85a0.unk_00[8]; p += 0x80) {
                    if (p == buf) {
                        data_020f85a0.unk_mask &= ~(1 << i);
                        data_020f85a0.unk_count--;
                        break;
                    }
                    i++;
                }
            } else {
                u32 i = 0;
                for (u32* p = data_020f6a80.unk_00[0]; p < data_020f6a80.unk_00[6]; p += 0x80) {
                    if (p == buf) {
                        data_020f6a80.unk_mask &= ~(1 << i);
                        data_020f6a80.unk_count--;
                        break;
                    }
                    i++;
                }
            }
            OS_RestoreInterrupts(e);
            ret = 0;
        }
    } else {
        ret = 0;
    }
    if (ret == 0) {
        e = OS_DisableInterrupts();
        unk_F04--;
        OS_RestoreInterrupts(e);
    }
    return ret;
}

static void func_02068730(void* arg) {
    WMPortSendCallback* cb = (WMPortSendCallback*)arg;
    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        OSIntrMode e = OS_DisableInterrupts();
        u32* d = (u32*)cb->data;
        u32 i = 0;
        for (u32* p = data_020f95c0.unk_00[0]; p < data_020f95c0.unk_00[8]; p += 0x80) {
            if (p == d) {
                data_020f95c0.unk_mask &= ~(1 << i);
                data_020f95c0.unk_count--;
                break;
            }
            i++;
        }
        OS_RestoreInterrupts(e);
    }
}

BOOL WirelessLayer::func_02068660(const void* data, u16 size, u16 dest) {
    if (data == 0) {
        return FALSE;
    }
    BOOL ret = TRUE;
    OSIntrMode e = OS_DisableInterrupts();
    u32* buf;
    for (int i = 0; i < 8; i++) {
        u32 bit = 1 << i;
        if ((data_020f95c0.unk_mask & bit) == 0) {
            data_020f95c0.unk_count++;
            data_020f95c0.unk_mask |= bit;
            buf = data_020f95c0.unk_00[i];
            goto found;
        }
    }
    buf = 0;
found:
    OS_RestoreInterrupts(e);
    if (buf != 0) {
        MI_CpuCopy8(data, buf, size);
        if (WM_SetMPDataToPortEx(func_02068730, 0, (u16*)buf, size, dest, 0xf, 1) != WM_ERRCODE_OPERATING) {
            e = OS_DisableInterrupts();
            u32 i = 0;
            for (u32* p = data_020f95c0.unk_00[0]; p < data_020f95c0.unk_00[8]; p += 0x80) {
                if (p == buf) {
                    data_020f95c0.unk_mask &= ~(1 << i);
                    data_020f95c0.unk_count--;
                    break;
                }
                i++;
            }
            OS_RestoreInterrupts(e);
            ret = FALSE;
        }
    } else {
        ret = FALSE;
    }
    return ret;
}

Unk_0206472c_Msg& Unk_0206472c_Msg::operator=(const Unk_0206472c_Msg& o) {
    unk_00 = o.unk_00;
    unk_04 = o.unk_04;
    unk_05 = o.unk_05;
    unk_06 = o.unk_06;
    return *this;
}

s16 Unk_0206472c_List::func_020685f8(int skip) {
    for (u32 i = 0; i < unk_00; i++) {
        if (unk_10.unk_08[i] == -1 && unk_10.unk_04[i] == -1 && i != skip) {
            return i;
        }
    }
    return -1;
}

Unk_020df420::Unk_020df420(s16 i, Unk_0206472c_Arr* a) : unk_04(i), unk_08(a) {}

void WirelessLayer::func_02068274(WMPortRecvCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && cb->state == WM_STATECODE_PORT_RECV) {
        OSIntrMode e = OS_DisableInterrupts();
        Unk_0206472c_Msg m;
        m.unk_05 = 0;
        m.unk_04 = cb->aid;
        m.unk_06 = cb->port;
        u32* buf;
        for (int i = 0; i < 12; i++) {
            u32 bit = 1 << i;
            if ((data_020fa5e0.unk_mask & bit) == 0) {
                data_020fa5e0.unk_count++;
                data_020fa5e0.unk_mask |= bit;
                buf = data_020fa5e0.unk_00[i];
                goto found;
            }
        }
        buf = 0;
    found:
        m.unk_00 = buf;
        if (m.unk_00 != 0) {
            MI_CpuCopy8(cb->data, m.unk_00, cb->length);
                        unk_EE8.push_back(m);
        } else if (cb->port == 0xe) {
                                s16 i = unk_EE8.unk_08;
                Unk_0206472c_Arr* a = &unk_EE8.unk_10;
                while (i != unk_EE8.unk_0C) {
                    Unk_0206472c_Msg* p = &a->unk_00[i];
                    if (p->unk_06 == 4 && p->unk_05 == 0) {
                        u32* b = p->unk_00;
                        u32 k = 0;
                        for (u32* q = data_020fa5e0.unk_00[0]; q < data_020fa5e0.unk_00[12]; q += 0x80) {
                            if (q == b) {
                                data_020fa5e0.unk_mask &= ~(1 << k);
                                data_020fa5e0.unk_count--;
                                break;
                            }
                            k++;
                        }
                        Unk_020df420 it = unk_EE8.erase(i);
                        i = it.unk_04;
                        a = it.unk_08;
                        for (int j = 0; j < 12; j++) {
                            u32 bit = 1 << j;
                            if ((data_020fa5e0.unk_mask & bit) == 0) {
                                data_020fa5e0.unk_count++;
                                data_020fa5e0.unk_mask |= bit;
                                buf = data_020fa5e0.unk_00[j];
                                goto found2;
                            }
                        }
                        buf = 0;
                    found2:
                        m.unk_00 = buf;
                        if (m.unk_00 != 0) {
                            MI_CpuCopy8(cb->data, m.unk_00, cb->length);
                            unk_EE8.push_back(m);
                            break;
                        }
                    } else {
                        i = a->unk_08[i];
                    }
                }
        }
        OS_RestoreInterrupts(e);
    }
}

static void func_02068260(void* arg) {
    WirelessLayer::s_instance->func_02068274((WMPortRecvCallback*)arg);
}

void WirelessLayer::func_02068134(WMPortRecvCallback* cb) {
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
            if (unk_F16 & bit) {
                unk_F18 |= bit;
                unk_F1A |= 1 << unk_E54[m.aid];
                struct {
                    u32 type;
                    u32 mask;
                } r;
                r.type = 1;
                r.mask = unk_F1A;
                s_instance->func_02068660(&r, 8, 0xffff);
                struct {
                    u32 type;
                    u8 table[16];
                } t;
                t.type = 2;
                MI_CpuCopy8(unk_E44, t.table, 0x10);
                s_instance->func_02068660(&t, 0x14, 0xffff);
                t.type = 3;
                MI_CpuCopy8(unk_E54, t.table, 0x10);
                s_instance->func_02068660(&t, 0x14, 0xffff);
            }
            break;
        }
        case 1: {
            struct {
                u32 type;
                u32 mask;
            } m;
            MI_CpuCopy8(cb->data, &m, 8);
            unk_F1A = m.mask;
            break;
        }
        case 2:
            MI_CpuCopy8((u8*)cb->data + 4, unk_E44, 0x10);
            break;
        case 3:
            MI_CpuCopy8((u8*)cb->data + 4, unk_E54, 0x10);
            unk_DC8.b1 = 1;
            break;
        }
    }
}

static void func_02068120(void* arg) {
    WirelessLayer::s_instance->func_02068134((WMPortRecvCallback*)arg);
}

void* WirelessLayer::receive(u32* aid) {
    void* ret = 0;
    OSIntrMode e = OS_DisableInterrupts();
    if (unk_EE8.unk_04 != 0) {
        Unk_0206472c_Msg* m = &unk_EE8.unk_10.unk_00[unk_EE8.unk_08];
        u32 a;
        if (m->unk_04 == 0x7f) {
            a = 0x7f;
        } else {
            a = unk_E54[m->unk_04];
        }
        *aid = a;
        m->unk_05 |= 1;
        ret = m->unk_00;
    }
    OS_RestoreInterrupts(e);
    return ret;
}

void WirelessLayer::releaseReceived() {
    OSIntrMode e = OS_DisableInterrupts();
    Unk_0206472c_Msg m = unk_EE8.unk_10.unk_00[unk_EE8.unk_08];
    u32* d = m.unk_00;
    u32 i = 0;
    for (u32* p = data_020fa5e0.unk_00[0]; p < data_020fa5e0.unk_00[12]; p += 0x80) {
        if (p == d) {
            data_020fa5e0.unk_mask &= ~(1 << i);
            data_020fa5e0.unk_count--;
            break;
        }
        i++;
    }
        if (unk_EE8.unk_04 != 0) {
        if (unk_EE8.unk_0C == -1) {
            unk_EE8.unk_0C = unk_EE8.unk_08;
        }
        s16 n = unk_EE8.unk_10.unk_08[unk_EE8.unk_08];
        if (n == -1) {
            n = unk_EE8.unk_0C;
        }
        if (unk_EE8.unk_04 == 1) {
            unk_EE8.unk_0A = n;
        }
        unk_EE8.unk_10.unk_08[unk_EE8.unk_08] = -1;
        unk_EE8.unk_10.unk_04[unk_EE8.unk_08] = -1;
        unk_EE8.unk_10.unk_04[n] = -1;
        if (unk_EE8.unk_04 != 1) {
            unk_EE8.unk_10.unk_08[unk_EE8.unk_0A] = unk_EE8.unk_0C;
        }
        unk_EE8.unk_08 = n;
        unk_EE8.unk_04--;
    }
    OS_RestoreInterrupts(e);
}

static void func_02067a44(void* arg);
static void* func_02067d68(u32 size, void* p);
static void func_02065fd4(const u16* name, u16 len, char* out);

WirelessLayer::WirelessLayer() {
    s_instance = this;
    unk_0C = func_02067d68;
    // REVISIT: the cast (func_02065fd4 takes a u32 length) only for the ROM's code at its uses.
    unk_10 = (void (*)(const u16*, u32, char*))func_02065fd4;
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    MI_CpuCopy8(info.nickName, data_020f58a0.unk_04, 0x16);
    data_020f58a0.unk_1A = info.nickNameLength;
    data_020f58a0.unk_1C = info.favoriteColor;
    unk_08 = 0;
    unk_DE4 = 0;
    unk_DE8 = 3;
    unk_DEC = 0;
    unk_DF0 = 0;
    unk_E00 = MB_IsMultiBootChild();
    unk_1118 = 0;
    unk_E04 = unk_E00;
    unk_DC4 = unk_E04;
    unk_04 = data_020f5b44;
    MI_CpuFill8(&data_020f5820, 0, 0x3c);
    data_020f5820.iconCharPathp = "/net/icon.char";
    data_020f5820.iconPalettePathp = "/net/icon.plt";
    unk_DC0.b0 = 0;
    unk_DBA = 0;
    delete[] unk_EE8.unk_10.unk_00;
    delete[] unk_EE8.unk_10.unk_04;
    delete[] unk_EE8.unk_10.unk_08;
    // REVISIT: raw bytes, not new Msg[24] (which calls __cxa_vec_new: the message has an operator=); the push
    // constructs in place, so the original container probably allocated raw storage.
    unk_EE8.unk_10.unk_00 = (Unk_0206472c_Msg*)new u8[24 * sizeof(Unk_0206472c_Msg)];
    unk_EE8.unk_10.unk_04 = new s16[24];
    unk_EE8.unk_10.unk_08 = new s16[24];
    for (u32 i = 0; i < 24; i++) {
        unk_EE8.unk_10.unk_08[i] = -1;
        unk_EE8.unk_10.unk_04[i] = unk_EE8.unk_10.unk_08[i];
    }
    unk_EE8.unk_00 = 24;
    unk_EE8.unk_04 = 0;
    unk_EE8.unk_08 = 0;
    unk_EE8.unk_0C = unk_EE8.unk_08;
    unk_EE8.unk_0A = unk_EE8.unk_0C;
    setGgid(0);
    unk_14 = 0;
    unk_1C = 0x58;
    unk_DE0 = -1;
    unk_EC5 = 0;
    if (unk_E00) {
        MB_ReadMultiBootParentBssDesc(&data_020f5900, 0x100, 0x100, FALSE, FALSE);
        unk_DF4 = data_020f5900.gameInfo.ggid;
    }
    unk_E38.callback = func_02067a44;
    unk_E38.arg = 0;
    PM_AppendPreSleepCallback(&unk_E38);
}

BOOL WirelessLayer::setDmaNo(u32 dma) {
    if (dma > 3) {
        return FALSE;
    }
    unk_14 = dma;
    return TRUE;
}

void WirelessLayer::setGgid(u32 ggid) {
    unk_DF4 = ggid;
    data_020f5820.ggid = unk_DF4;
}

static void* func_02067d68(u32 size, void* p) {
    if (p != 0) {
        delete[] (u8*)p;
    } else if (size != 0) {
        return new u8[size];
    }
    return 0;
}

u32 WirelessLayer::setCustomCommSize(u32 max, u32 parentSize, u32 childSize) {
    u32 ret = 0x58;
    u32 p = parentSize + (parentSize & 1);
    u32 c = childSize + (childSize & 1);
    if (max != 0 && max < 0x10 && p != 0 && c != 0 && p * 4 + 0x1e2 + (c * 4 + 0xf0) * max <= 0x15e0) {
        ret = 0x57;
        unk_1C = 0x57;
        unk_20 = p;
        unk_24 = c;
        unk_28 = max;
    }
    return ret;
}

void WirelessLayer::func_02067bd0(u32 flags, const char* name, const void* data, u32 dataSize) {
    int k = 0;
    unk_08 = 0;
    unk_DD4 = 0xfffffff;
    unk_2C = 1;
    unk_DC0.b2 = 0;
    unk_DC0.b1 = 0;
    unk_DC0.b4 = 0;
    unk_DE4 = 0;
    unk_DE8 = 3;
    unk_DE0 = -1;
    unk_DC0.b5 = 0;
    unk_DC0.b6 = 0;
    unk_DC0.b7 = 0;
    unk_DC0.b0 = 0;
    unk_DDC = 0;
    unk_DC0.b8 = 0;
    unk_DC0.b9 = 0;
    unk_DC8.b0 = 0;
    unk_DB0 = 0;
    unk_EC5 = 0;
    data_020f58a0.unk_00 = 0;
    for (int i = 0; i < 10; i++) {
        data_020f58a0.unk_04[i] = (u8)name[k];
        if (name != 0) {
            k++;
        }
    }
    data_020f58a0.unk_1A = stringLength(name);
    MI_CpuCopy8(data, data_020f58a0.unk_1D, dataSize);
    if (flags & 1) {
        unk_DC0.b0 = 1;
        data_020f58a0.unk_00 = 1;
    }
    MI_CpuFill8(unk_30, 0, sizeof(unk_30));
    MI_CpuFill8(&data_020f5900, 0, sizeof(WMBssDesc));
    func_020652d8();
    unk_F08 = 0;
    unk_F0C = 0;
    unk_F10 = 0;
}

void WirelessLayer::update() {
    if (unk_DC0.b4) {
        unk_DC0.b4 = 0;
    }
    unk_DF8 = 0;
    switch (unk_DE4) {
    case 1:
        switch (unk_08) {
        case 1:
            func_02067224();
            break;
        case 3:
            func_02067138();
            break;
        case 8:
            func_02066e98();
            break;
        case 0xf:
            vf45();
            if (unk_DC0.b2) {
                unk_DC0.b2 = 0;
                func_02067334();
            } else if (vf49()) {
                unk_DE8 = 1;
                unk_08 = 0x10;
            }
            break;
        case 0x10:
            func_02066da8();
            break;
        case 0:  // REVISIT: empty, only for the ROM's switch layout
            break;
        }
        break;
    case 2:
        func_02066b64();
        if (getState() == 0) {
            Unk_0206472c_Parent* p = unk_30;
            for (u32 i = 0; i < 16; p++, i++) {
                if (p->unk_00 != 0 && p->unk_08 != 0x7fffffff && --p->unk_08 == 0) {
                    p->unk_00 = 0;
                }
            }
        }
        break;
    case 3:
        func_02065680();
        break;
    }
    if (unk_DB0 != 0) {
        unk_DB0 = 0;
    }
    if (unk_DE8 != 3) {
        unk_DE0 = WM_GetLinkLevel();
        return;
    }
    unk_DE0 = -1;
}

static void func_02067a44(void* arg) {
    WirelessLayer* p = WirelessLayer::s_instance;
    if (p->getState() != 3) {
        p->end();
        do {
            OS_WaitVBlankIntr();
            p->update();
        } while (p->getState() != 3);
    }
}

static void func_020679d8(void* arg) {
    WirelessLayer* p = WirelessLayer::s_instance;
    p->unk_DE8 = 3;
    p->unk_08 = 2;
    p->unk_E04 = 0;
    p->unk_DC4 = 0;
    if (p->unk_F08 != 0) {
        OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, p->unk_F08);
        p->unk_F10 = 0;
        p->unk_F0C = p->unk_F10;
        p->unk_F08 = (void*)p->unk_F0C;
    }
    p->unk_EC6[0] = 0;
}

static void func_020679c8(void* arg) {
    WM_End(func_020679d8);
}

static void func_020679a8(void* arg) {
    if (WM_End(func_020679d8) != WM_ERRCODE_OPERATING) {
        WM_Reset(func_020679c8);
    }
}

static void func_02067988(void* arg) {
    if (WM_EndParent(func_020679a8) != WM_ERRCODE_OPERATING) {
        WM_Reset(func_020679c8);
    }
}

static void func_02067974(void* arg) {
    WirelessLayer::s_instance->func_0206788c((WMStartMPCallback*)arg);
}

void WirelessLayer::func_0206788c(WMStartMPCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && (u16)(cb->state + 0xfff5) <= 2) {
        return;
    }
    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        if (cb->state == WM_STATECODE_MP_START) {
            unk_F20 = 3;
            if (unk_DC0.b2) {
                func_02067334();
                return;
            }
            {
                unk_DFC = 0;
                unk_08 = 0xf;
                u16 len = data_020f58a0.unk_1A;
                if (len > 11) {
                    len = 11;
                }
                unk_10(data_020f58a0.unk_04, len, data_020f5a80.unk_04[0]);
                data_020f5a80.unk_00 = 1;
                unk_DB0 = 1;
                if (unk_DBA != 0 && WM_StartDataSharing(&data_020f6260, 0xd, (1 << (unk_18 + 1)) - 1, unk_DBA, TRUE) ==
                                        WM_ERRCODE_SUCCESS) {
                    unk_DC0.b9 = 1;
                }
                unk_DDC = 0;
                return;
            }
        }
    } else {
        unk_F24 = 1;
        func_02067334();
    }
}

static void func_02067878(void* arg) {
    WirelessLayer::s_instance->func_0206765c((WMStartParentCallback*)arg);
}

void WirelessLayer::func_0206765c(WMStartParentCallback* cb) {
    if (cb->errcode == WM_ERRCODE_SUCCESS && cb->state == WM_STATECODE_BEACON_SENT) {
        return;
    }
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        switch (cb->state) {
        case WM_STATECODE_PARENT_START: {
            unk_F20 = 2;
            unk_F16 = 1;
            unk_F18 = 1;
            unk_F1A = 1;
            unk_DBC = 0;
            u16 send = WM_GetMPSendBufferSize();
            u16 recv = WM_GetMPReceiveBufferSize();
            if (unk_F08 != 0) {
                OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
                unk_F10 = 0;
                unk_F0C = unk_F10;
                unk_F08 = (void*)unk_F0C;
            }
            u32 s = (send + 0x3f) & ~0x3f;
            // REVISIT: the receive size copied, then rounded in place: only so it is computed before the call's
            // other arguments, as in the ROM (a single expression or a one-use local is evaluated with them).
            u32 r = recv;
            r = (r + 0x3f) & ~0x3f;
            unk_F08 = OS_AllocFromHeap(OS_ARENA_MAIN, data_020fc0c0, s + (r + 0x20));
            unk_F0C = ((u32)unk_F08 + 0x1f) & ~0x1f;
            unk_F10 = unk_F0C + s;
            if (WM_StartMPEx(func_02067974, (u16*)unk_F10, recv, (u16*)unk_F0C, send, 1, 0, FALSE, FALSE,
                             FALSE, FALSE) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
            break;
        }
        case WM_STATECODE_CONNECTED:
            unk_F16 |= 1 << cb->aid;
            if (unk_F1C != 0 && !unk_F1C(cb)) {
                unk_F16 &= ~(1 << cb->aid);
                if (WM_Disconnect(0, cb->aid) != WM_ERRCODE_OPERATING) {
                    err = TRUE;
                }
            }
            break;
        case WM_STATECODE_DISCONNECTED: {
            unk_F16 &= ~(1 << cb->aid);
            unk_F18 &= ~(1 << cb->aid);
            unk_F1A &= ~(1 << unk_E54[cb->aid]);
            unk_DDC |= 1 << unk_E54[cb->aid];
            unk_30[cb->aid].unk_00 = 0;
            u8 aid = cb->aid;
            u8 slot = unk_E54[aid];
            unk_E44[slot] = 0x7f;
            unk_E54[aid] = 0x7f;
            MI_CpuFill8(unk_E65[slot], 0, 6);
            if (unk_F1A & 0xfffe) {
                struct {
                    u32 type;
                    u32 mask;
                } r;
                r.type = 1;
                r.mask = unk_F1A;
                func_02068660(&r, 8, 0xffff);
            }
            break;
        }
        }
    }
    if (err) {
        unk_F24 = 1;
        func_02067334();
    }
}

static void func_02067620(void* arg) {
    WMCallback* cb = (WMCallback*)arg;
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else if (WM_StartParent(func_02067878) != WM_ERRCODE_OPERATING) {
        err = TRUE;
    }
    if (err) {
        WirelessLayer::s_instance->unk_F24 = 1;
        WirelessLayer::s_instance->func_02067334();
    }
}

static void func_0206760c(void* arg) {
    WirelessLayer::s_instance->func_02067550((WMMeasureChannelCallback*)arg);
}

void WirelessLayer::func_02067550(WMMeasureChannelCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        if (cb->ccaBusyRatio <= unk_DB8) {
            unk_DB4 = cb->channel;
            unk_DB8 = cb->ccaBusyRatio;
        }
        while (((1 << unk_DB6) & unk_F14) == 0) {
            unk_DB6++;
            if (unk_DB6 >= 16) {
                unk_DB6 = 0;
            }
        }
        unk_DB6++;
        if (unk_DB6 > cb->channel) {
            if (WM_MeasureChannel(func_0206760c, 3, 0x11, unk_DB6, 0x1e) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
        } else {
            unk_08 = 3;
        }
    }
    if (err) {
        unk_F24 = 1;
        func_02067334();
    }
}

static void func_0206753c(void* arg) {
    WirelessLayer::s_instance->func_02067448((WMCallback*)arg);
}

void WirelessLayer::func_02067448(WMCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        unk_F20 = 1;
        WM_SetPortCallback(4, func_02068260, 0);
        WM_SetPortCallback(0xe, func_02068260, 0);
        WM_SetPortCallback(0xf, func_02068120, 0);
        unk_F14 = WM_GetAllowedChannel();
        if (unk_F14 == 0 || unk_F14 == 0x8000) {
            unk_F24 = 2;
            err = TRUE;
        } else {
            unk_DB6 = 0;
            unk_DB8 = 0x65;
            while (((1 << unk_DB6) & unk_F14) == 0) {
                unk_DB6++;
            }
            unk_DB6++;
            if (WM_MeasureChannel(func_0206760c, 3, 0x11, unk_DB6, 0x1e) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
        }
    }
    if (err) {
        if (unk_F24 == 0) {
            unk_F24 = 1;
        }
        func_02067334();
    }
}

void WirelessLayer::func_02067334() {
    vf46();
    unk_08 = 2;
    switch (unk_F20) {
    case 0:
        unk_DE8 = 3;
        unk_08 = 2;
        unk_E04 = 0;
        unk_DC4 = 0;
        if (unk_F08 != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
            unk_F10 = 0;
            unk_F0C = unk_F10;
            unk_F08 = (void*)unk_F0C;
        }
        unk_EC6[0] = 0;
        break;
    case 1:
        unk_DE8 = 2;
        WM_End(func_020679d8);
        break;
    case 2:
        unk_DE8 = 2;
        if (unk_F24 == 0) {
            WM_EndParent(func_020679a8);
        } else {
            WM_Reset(func_020679c8);
        }
        break;
    case 3:
        unk_DE8 = 2;
        if (unk_DC0.b9) {
            WM_EndDataSharing(&data_020f6260);
            unk_DC0.b9 = 0;
        }
        if (unk_F24 == 0) {
            WM_EndMP(func_02067988);
        } else {
            WM_Reset(func_020679c8);
        }
        break;
    }
}

void WirelessLayer::func_02067224() {
    RTCTime t;
    RTC_GetTime(&t);
    unk_DBE = (t.hour << 12) | (t.minute << 6) | t.second;
    unk_F20 = 0;
    unk_F24 = 0;
    unk_DD8 = 0;
    unk_F16 = 0;
    unk_F18 = 0;
    unk_F1A = 0;
    for (u16 i = 1; i < 16; i++) {
        unk_E44[i] = 0x7f;
        unk_E54[i] = 0x7f;
    }
    unk_E44[0] = 0;
    unk_E54[0] = 0;
    MI_CpuFill8(unk_E65, 0, sizeof(unk_E65));
    unk_08 = 2;
    if (WM_Initialize(data_020f76a0, func_0206753c, (u16)unk_14) != WM_ERRCODE_OPERATING) {
        unk_DE8 = 3;
        unk_08 = 2;
        unk_E04 = 0;
        unk_DC4 = 0;
        if (unk_F08 != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
            unk_F10 = 0;
            unk_F0C = unk_F10;
            unk_F08 = (void*)unk_F0C;
        }
        unk_EC6[0] = 0;
    }
}

static BOOL func_02065d94(void* arg);
static BOOL func_02065f04(void* arg);

void WirelessLayer::func_02067138() {
    if (unk_DC0.b0) {
        unk_08 = 8;
        func_02065204();
        return;
    }
    unk_F1C = func_02065d94;
    MIi_CpuClearFast(0, data_020f5c60, 0x1fc);
    MIi_CpuClearFast(0, data_020f5e60, 0x1fc);
    DC_FlushRange(data_020f5c60, 0x1fc);
    DC_FlushRange(data_020f5e60, 0x1fc);
    DC_WaitWriteBufferEmpty();
    unk_DF8 = 0;
    data_020f5860.userGameInfo = (u16*)&data_020f58a0;
    data_020f5860.userGameInfoLength = 0x60;
    if (data_020f5860.userGameInfoLength > 0x70) {
        OS_Terminate();
    }
    data_020f5860.ggid = unk_DF4;
    data_020f5860.tgid = unk_DBE;
    data_020f5860.channel = unk_DB4;
    data_020f5860.beaconPeriod = WM_GetDispersionBeaconPeriod();
    data_020f5860.parentMaxSize = (u16)unk_20;
    data_020f5860.childMaxSize = (u16)unk_24;
    data_020f5860.maxEntry = (u16)unk_18;
    data_020f5860.CS_Flag = 0;
    data_020f5860.multiBootFlag = 0;
    data_020f5860.entryFlag = 1;
    data_020f5860.KS_Flag = 0;
    unk_08 = 2;
    if (WM_SetParentParameter(func_02067620, &data_020f5860) != WM_ERRCODE_OPERATING) {
        unk_F24 = 1;
        func_02067334();
    }
}

void WirelessLayer::func_02066e98() {
    switch (unk_F44) {
    case 1: {
        data_020f5820.romFilePathp = 0;
        if (unk_EC6[0] != 0) {
            data_020f5820.romFilePathp = unk_EC6;
        }
        u16 ch = unk_DB4;
        unk_F44 = 2;
        if (MB_StartParentFromIdle(ch) != 0) {
            unk_F44 = 7;
            return;
        }
        if (!func_02065164(&data_020f5820)) {
            unk_F44 = 7;
            return;
        }
        break;
    }
    case 2:
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            unk_F44 = 6;
            MB_EndToIdle();
            unk_DE8 = 2;
            return;
        }
        if (unk_DC0.b6 && unk_F3C == 0 && unk_F3A == 0 && unk_F3E == 0 && unk_F40 != 0) {
            unk_DD8 = unk_F40;
            unk_DD0 = 0;
            func_02065094();
            return;
        }
        break;
    case 3: {
        if (unk_F38 == 0) {
            unk_DC0.b2 = 1;
        }
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            unk_F44 = 6;
            MB_EndToIdle();
            unk_DE8 = 2;
            return;
        }
        BOOL all;
        if (unk_F38 == 0) {
            all = FALSE;
        } else {
            for (u16 i = 1; i < 16; i++) {
                if ((unk_F38 & (1 << i)) && !MB_CommIsBootable(i)) {
                    all = FALSE;
                    goto done;
                }
            }
            all = TRUE;
        }
    done:
        if (all) {
            func_02065094();
            return;
        }
        break;
    }
    case 4:
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            unk_F44 = 6;
            MB_EndToIdle();
            unk_DE8 = 2;
            return;
        }
        break;
    case 5:
        unk_F1C = func_02065f04;
        MIi_CpuClearFast(0, data_020f5c60, 0x1fc);
        MIi_CpuClearFast(0, data_020f5e60, 0x1fc);
        DC_FlushRange(data_020f5c60, 0x1fc);
        DC_FlushRange(data_020f5e60, 0x1fc);
        DC_WaitWriteBufferEmpty();
        unk_DF8 = 0;
        data_020f5860.userGameInfo = (u16*)&data_020f58a0;
        data_020f5860.userGameInfoLength = 0x60;
        if (data_020f5860.userGameInfoLength > 0x70) {
            OS_Terminate();
        }
        data_020f5860.ggid = unk_DF4;
        data_020f5860.tgid = unk_DBE + 1;
        data_020f5860.channel = unk_DB4;
        data_020f5860.beaconPeriod = WM_GetDispersionBeaconPeriod();
        data_020f5860.parentMaxSize = (u16)unk_20;
        data_020f5860.childMaxSize = (u16)unk_24;
        data_020f5860.maxEntry = (u16)unk_18;
        data_020f5860.CS_Flag = 0;
        data_020f5860.multiBootFlag = 0;
        data_020f5860.entryFlag = 1;
        data_020f5860.KS_Flag = 0;
        unk_08 = 2;
        if (WM_SetParentParameter(func_02067620, &data_020f5860) != WM_ERRCODE_OPERATING) {
            unk_F24 = 1;
            func_02067334();
            return;
        }
        break;
    case 7:
        unk_F24 = 1;
        unk_F44 = 6;
        MB_EndToIdle();
        break;
    case 0:
        func_02067334();
        break;
    }
}

void WirelessLayer::func_02066da8() {
    if (unk_F20 == 3) {
        if (unk_DC0.b0) {
            int a = 0;
            int b = 0;
            for (int i = 1; i < 16; i++) {
                if (unk_DD8 & (1 << i)) {
                    a++;
                }
                if (unk_F18 & (1 << i)) {
                    b++;
                }
            }
            unk_DD0++;
            if (a == b || unk_DD0 > 0x2d0) {
                if (unk_DC0.b6 && !unk_DC0.b7) {
                    unk_DC0.b7 = 1;
                    if (a != b) {
                        unk_EC5 = 1;
                    }
                }
            }
        } else if (unk_DC0.b6) {
            unk_DC0.b7 = 1;
        }
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_02067334();
            return;
        }
        if (unk_DBA != 0) {
            func_020653f0();
        }
    } else {
        func_02067334();
    }
}

static void func_02066a48(void* arg);
static void func_020666b8(void* arg);

void WirelessLayer::func_02066b64() {
    switch (unk_08) {
    case 4:
        unk_F2C = 0;
        unk_F30 = 0;
        unk_DD4 = 0xfffffff;
        unk_F16 = 0;
        unk_DC8.b1 = 0;
        unk_08 = 2;
        if (WM_Initialize(data_020f76a0, func_020666b8, (u16)unk_14) != WM_ERRCODE_OPERATING) {
            unk_DE8 = 3;
            unk_08 = 2;
            unk_E04 = 0;
            unk_DC4 = 0;
            if (unk_F08 != 0) {
                OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
                unk_F10 = 0;
                unk_F0C = unk_F10;
                unk_F08 = (void*)unk_F0C;
            }
            unk_EC6[0] = 0;
            return;
        }
        break;
    case 6:
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_020663f0();
            return;
        }
        if (unk_DD4 != 0xfffffff) {
            unk_08 = 2;
            unk_F2C = 3;
            if (WM_EndScan(func_02066aa4) != WM_ERRCODE_OPERATING) {
                unk_F30 = 1;
                func_020663f0();
                return;
            }
            unk_DCC = 0x14;
            unk_DD0 = 0;
            unk_08 = 10;
            return;
        }
        break;
    case 7:
        func_02066230();
        return;
    case 10:
        func_0206617c();
        return;
    case 0xb:
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_020663f0();
            return;
        }
        if (unk_F30 == 3) {
            if (--unk_DCC != 0) {
                unk_08 = 2;
                if (WM_Reset(func_02066a48) != WM_ERRCODE_OPERATING) {
                    unk_F30 = 1;
                    func_020663f0();
                    return;
                }
            } else {
                unk_F30 = 1;
                func_020663f0();
                return;
            }
        }
        break;
    case 0xc:
        vf47();
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_020663f0();
            return;
        }
        if (vf49() && unk_DC8.b1) {
            unk_08 = 0xd;
            unk_DE8 = 1;
            return;
        }
        break;
    case 0xd:
        if (unk_F30 != 0) {
            func_020663f0();
            return;
        }
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_020663f0();
            return;
        }
        if (unk_DBA != 0) {
            func_020653f0();
        }
        break;
    }
}

static void func_02066af8(void* arg) {
    WirelessLayer* p = WirelessLayer::s_instance;
    p->unk_DE8 = 3;
    p->unk_08 = 2;
    p->unk_E04 = 0;
    p->unk_DC4 = 0;
    if (p->unk_F08 != 0) {
        OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, p->unk_F08);
        p->unk_F10 = 0;
        p->unk_F0C = p->unk_F10;
        p->unk_F08 = (void*)p->unk_F0C;
    }
    p->unk_EC6[0] = 0;
}

static void func_02066aa4(void* arg) {
    WMCallback* cb = (WMCallback*)arg;
    WirelessLayer* p;
    if (cb->errcode != WM_ERRCODE_SUCCESS || (p = WirelessLayer::s_instance)->unk_F30 != 0 || p->unk_F34 != 0) {
        if (WM_End(func_02066af8) != WM_ERRCODE_OPERATING) {
            WM_Reset(func_02066a94);
        }
    } else {
        p->unk_F2C = 1;
    }
}

static void func_02066a94(void* arg) {
    WM_End(func_02066af8);
}

static void func_02066a48(void* arg) {
    WMCallback* cb = (WMCallback*)arg;
    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        WirelessLayer::s_instance->unk_F30 = 0;
        WirelessLayer::s_instance->unk_F2C = 1;
        WirelessLayer::s_instance->unk_08 = 10;
        WirelessLayer::s_instance->unk_DD0 = 0x1e;
        return;
    }
    WM_End(func_02066af8);
}

static void func_02066a28(void* arg) {
    if (WM_End(func_02066af8) != WM_ERRCODE_OPERATING) {
        WM_Reset(func_02066a94);
    }
}

static void func_02066a04(void* arg) {
    if (WM_Disconnect(func_02066a28, 0) != WM_ERRCODE_OPERATING) {
        WM_Reset(func_02066a94);
    }
}

static void func_020669f0(void* arg) {
    WirelessLayer::s_instance->func_02066900((WMStartMPCallback*)arg);
}

void WirelessLayer::func_02066900(WMStartMPCallback* cb) {
    if (cb->errcode != WM_ERRCODE_SUCCESS || (u16)(cb->state + 0xfff5) > 2) {
        BOOL err = FALSE;
        if ((u16)(cb->state + 0xfff5) > 2) {
            if (cb->errcode != WM_ERRCODE_SUCCESS) {
                err = TRUE;
            } else {
                if (cb->state == WM_STATECODE_MP_START) {
                    unk_F2C = 5;
                    if (unk_DC0.b2) {
                        func_020663f0();
                    } else {
                        if (unk_DE4 == 3) {
                            unk_08 = 0xe;
                        } else {
                            unk_08 = 0xc;
                        }
                        unk_DC4 = 0;
                        if (unk_DBA != 0 && WM_StartDataSharing(&data_020f6260, 0xd, (1 << (unk_18 + 1)) - 1, unk_DBA,
                                                                TRUE) == WM_ERRCODE_SUCCESS) {
                            unk_DC0.b9 = 1;
                        }
                        struct {
                            u32 type;
                            u32 aid;
                        } r;
                        r.type = 0;
                        r.aid = unk_DBC;
                        func_02068660(&r, 8, 0xffff);
                    }
                }
            }
            if (err) {
                unk_F30 = 3;
                func_020663f0();
            }
        }
    }
}

static void func_020668ec(void* arg) {
    WirelessLayer::s_instance->func_020667c4((WMStartConnectCallback*)arg);
}

void WirelessLayer::func_020667c4(WMStartConnectCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        switch (cb->state) {
        case WM_STATECODE_CONNECTED: {
            unk_F2C = 4;
            unk_DBC = cb->aid;
            unk_F16 = 1;
            unk_F1A = 1;
            u16 send = WM_GetMPSendBufferSize();
            u16 recv = WM_GetMPReceiveBufferSize();
            if (unk_F08 != 0) {
                OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
                unk_F10 = 0;
                unk_F0C = unk_F10;
                unk_F08 = (void*)unk_F0C;
            }
            u32 s = (send + 0x3f) & ~0x3f;
            // REVISIT: the receive size copied, then rounded in place: only so it is computed before the call's
            // other arguments, as in the ROM (a single expression or a one-use local is evaluated with them).
            u32 r = recv;
            r = (r + 0x3f) & ~0x3f;
            unk_F08 = OS_AllocFromHeap(OS_ARENA_MAIN, data_020fc0c0, s + (r + 0x20));
            unk_F0C = ((u32)unk_F08 + 0x1f) & ~0x1f;
            unk_F10 = unk_F0C + s;
            if (WM_StartMPEx(func_020669f0, (u16*)unk_F10, recv, (u16*)unk_F0C, send, 1, 0, FALSE, FALSE,
                             FALSE, FALSE) != WM_ERRCODE_OPERATING) {
                err = TRUE;
            }
            break;
        }
        case WM_STATECODE_BEACON_LOST:
            break;
        case WM_STATECODE_DISCONNECTED:
            unk_DC0.b8 = 1;
            unk_F30 = 4;
            end();
            break;
        }
    }
    if (err) {
        unk_F30 = 3;
    }
}

static void func_020667b0(void* arg) {
    WirelessLayer::s_instance->func_020666cc((WMStartScanCallback*)arg);
}

void WirelessLayer::func_020666cc(WMStartScanCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        if (cb->state == WM_STATECODE_PARENT_FOUND && cb->gameInfo.ggid == unk_DF4 &&
            (cb->gameInfo.gameNameCount_attribute & 3) == 1 && unk_F28 != 0) {
            DC_InvalidateRange(&data_020f59c0, sizeof(WMBssDesc));
            unk_F28(&data_020f59c0);
        }
        if (unk_F2C == 2) {
            while (((1 << unk_DB6) & unk_F14) == 0) {
                unk_DB6++;
                if (unk_DB6 >= 16) {
                    unk_DB6 = 0;
                }
            }
            unk_DB6++;
            data_020f5800.channel = unk_DB6;
            data_020f5800.maxChannelTime = WM_GetDispersionScanPeriod();
            if (WM_StartScan(func_020667b0, &data_020f5800) == WM_ERRCODE_OPERATING) {
                unk_08 = 6;
            } else {
                err = TRUE;
            }
        }
    }
    if (err) {
        unk_F30 = 1;
        func_020663f0();
    }
}

static void func_020666b8(void* arg) {
    WirelessLayer::s_instance->func_02066570((WMCallback*)arg);
}

static void func_02065cac(WMBssDesc* desc);

void WirelessLayer::func_02066570(WMCallback* cb) {
    BOOL err = FALSE;
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        err = TRUE;
    } else {
        unk_F2C = 1;
        WM_SetPortCallback(4, func_02068260, 0);
        WM_SetPortCallback(0xe, func_02068260, 0);
        WM_SetPortCallback(0xf, func_02068120, 0);
        if (unk_DE4 == 3) {
            unk_08 = 10;
        } else if (unk_DC0.b0) {
            unk_08 = 7;
            unk_1114 = 0;
        } else {
            unk_F14 = WM_GetAllowedChannel();
            if (unk_F14 == 0 || unk_F14 == 0x8000) {
                unk_F30 = 2;
                err = TRUE;
            } else {
                unk_DB6 = 0;
                while (((1 << unk_DB6) & unk_F14) == 0) {
                    unk_DB6++;
                }
                unk_DB6++;
                data_020f5800.scanBuf = &data_020f59c0;
                data_020f5800.channel = unk_DB6;
                data_020f5800.maxChannelTime = WM_GetDispersionScanPeriod();
                MI_CpuFill8(data_020f5800.bssid, 0xff, 6);
                unk_F2C = 2;
                unk_F28 = func_02065cac;
                if (WM_StartScan(func_020667b0, &data_020f5800) == WM_ERRCODE_OPERATING) {
                    unk_08 = 6;
                } else {
                    err = TRUE;
                }
            }
        }
    }
    if (err) {
        if (unk_F30 == 0) {
            unk_F30 = 1;
        }
        func_020663f0();
    }
}

void WirelessLayer::func_020663f0() {
    unk_08 = 2;
    unk_F34 = 1;
    vf48();
    BOOL reset = FALSE;
    switch (unk_F2C) {
    case 0:
        unk_DE8 = 3;
        unk_08 = 2;
        unk_E04 = 0;
        unk_DC4 = 0;
        if (unk_F08 != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
            unk_F10 = 0;
            unk_F0C = unk_F10;
            unk_F08 = (void*)unk_F0C;
        }
        unk_EC6[0] = 0;
        break;
    case 1:
        unk_DE8 = 2;
        if (unk_DC0.b8) {
            reset = TRUE;
        } else if (WM_End(func_02066af8) != WM_ERRCODE_OPERATING) {
            reset = TRUE;
        }
        break;
    case 2:
        unk_DE8 = 2;
        unk_F2C = 3;
        if (WM_EndScan(func_02066aa4) != WM_ERRCODE_OPERATING) {
            reset = TRUE;
            unk_F30 = 1;
        }
        break;
    case 4:
        unk_DE8 = 2;
        if (unk_F30 == 0 && !unk_DC0.b8) {
            if (WM_Disconnect(func_02066a28, 0) != WM_ERRCODE_OPERATING) {
                reset = TRUE;
            }
        } else {
            reset = TRUE;
        }
        break;
    case 5:
        unk_DE8 = 2;
        if (unk_DC0.b9) {
            WM_EndDataSharing(&data_020f6260);
            unk_DC0.b9 = 0;
        }
        if (WM_EndMP(func_02066a04) != WM_ERRCODE_OPERATING) {
            reset = TRUE;
        }
        break;
    }
    if (reset && WM_Reset(func_02066a94) != WM_ERRCODE_OPERATING) {
        OS_Terminate();
    }
}

static void func_02064c20(u32 state, void* arg);
static void func_02064b54(u16 state, void* arg);

void WirelessLayer::func_02066230() {
    switch (unk_1114) {
    case 0: {
        MBUserInfo user;
        user.favoriteColor = data_020f58a0.unk_1C;
        user.nameLength = (u8)data_020f58a0.unk_1A;
        MI_CpuCopy8(data_020f58a0.unk_04, user.name, data_020f58a0.unk_1A << 1);
        user.playerNo = 0;
        unk_1118 = unk_0C(MB_FakeGetWorkSize(), 0);
        MB_FakeInit(unk_1118, &user);
        unk_1114 = 2;
        MB_FakeSetCStateCallback(func_02064c20);
        MB_FakeStartScanParent(func_02064b54, unk_DF4);
        break;
    }
    case 2:
        if (unk_DC0.b2) {
            unk_1114 = 9;
            MB_FakeEnd();
            unk_DC0.b2 = 0;
            return;
        }
        if (unk_DD4 != 0xfffffff) {
            if (MB_FakeReadParentBssDesc((u16)unk_DD4, &data_020f5900, (u16)unk_20, (u16)unk_24, FALSE, FALSE)) {
                unk_1114 = 3;
                MB_FakeEndScan();
                return;
            }
            unk_1114 = 8;
            return;
        }
        break;
    case 4:
        if (!MB_FakeEntryToParent((u16)unk_DD4)) {
            unk_1114 = 8;
            return;
        }
        unk_1114 = 5;
        break;
    case 5:
        if (unk_DC0.b2) {
            unk_1114 = 9;
            MB_FakeEnd();
            unk_DC0.b2 = 0;
            return;
        }
        break;
    case 6:
        unk_1114 = 3;
        MB_FakeEnd();
        break;
    case 10:
        data_020f5900.gameInfo.tgid++;
        (void)unk_2C;
        unk_2C = 3;
        unk_DCC = 0x14;
        unk_DD0 = 10;
        unk_08 = 10;
        break;
    case 8:
        unk_1114 = 9;
        MB_FakeEnd();
        break;
    case 0xb:
        (void)unk_2C;
        unk_2C = 3;
        func_020663f0();
        break;
    }
}

void WirelessLayer::func_0206617c() {
    if (unk_DC0.b2) {
        unk_DC0.b2 = 0;
        func_020663f0();
        return;
    }
    if (unk_F2C != 3) {
        if (unk_DD0 != 0) {
            unk_DD0--;
            return;
        }
        MI_CpuFill8(&data_020f57e0, 0, sizeof(data_020f57e0));
        data_020f57e0.unk_00 = data_020f58a0.unk_1A;
        MI_CpuCopy8(data_020f58a0.unk_04, data_020f57e0.unk_02, 0x16);
        DC_FlushRange(&data_020f57e0, sizeof(data_020f57e0));
        DC_WaitWriteBufferEmpty();
        unk_08 = 0xb;
        if (WM_StartConnectEx(func_020668ec, &data_020f5900, (u8*)&data_020f57e0, TRUE, 0) != WM_ERRCODE_OPERATING) {
            unk_F30 = 1;
            func_020663f0();
        }
    }
}

BOOL WirelessLayer::func_020660a0(u32 flags, int size, const char* name, const void* data, u32 dataSize) {
    if (getState() != 3) {
        return FALSE;
    }
    BOOL ok;
    if (size == 0x58) {
        ok = FALSE;
    } else {
        if (size == 0x57) {
            if (unk_1C == 0x58) {
                ok = FALSE;
                goto done;
            }
        } else {
            unk_20 = data_020df160[size];
            unk_24 = data_020df2bc[size];
            unk_28 = data_020df004[size];
        }
        unk_18 = unk_28;
        data_020f5820.maxPlayerNum = unk_18 + 1;
        ok = TRUE;
    }
done:
    if (!ok) {
        return FALSE;
    }
    func_02067bd0(flags, name, data, dataSize);
    unk_08 = 4;
    unk_DE4 = 2;
    unk_DE8 = 0;
    unk_F28 = 0;
    unk_F34 = 0;
    unk_F1C = 0;
    unk_DC0.b1 = 1;
    (void)unk_2C;
    unk_2C = 0;
    if (vf38()) {
        func_02065848();
    }
    return TRUE;
}

BOOL WirelessLayer::getParentName(int i, char* buf, u32 size) {
    BOOL ret = FALSE;
    OSIntrMode e = OS_DisableInterrupts();
    if (unk_30[i].unk_00 != 0 && unk_30[i].unk_04 == 0) {
        const u8* s = (const u8*)unk_30[i].unk_CC;
        while (size > 1) {
            *buf++ = *s++;
            size--;
        }
        *buf = 0;
        ret = TRUE;
    }
    OS_RestoreInterrupts(e);
    return ret;
}

u32 WirelessLayer::getParentUserData(int i, void* buf, u32 size) {
    OSIntrMode e = OS_DisableInterrupts();
    u32 ret = 0;
    if (unk_30[i].unk_00 != 0 && unk_30[i].unk_04 == 0) {
        MI_CpuCopy8(((Unk_020f58a0*)unk_30[i].unk_0C.gameInfo.userGameInfo)->unk_1D, buf, size);
        ret = size;
    }
    OS_RestoreInterrupts(e);
    return ret;
}

static void func_02065fd4(const u16* name, u16 len, char* out) {
    char* p = out;
    if (len != 0) {
        do {
            u32 c = *name++;
            if (c < 0x20 || c >= 0x100) {
                c = '_';
            }
            *p++ = c;
            len--;
        } while (len != 0);
    }
    *p = 0;
    toUpperLatin1(out);
}

static BOOL func_02065f04(void* arg) {
    WMStartParentCallback* cb = (WMStartParentCallback*)arg;
    WirelessLayer* p = WirelessLayer::s_instance;
    if (p->unk_DC8.b0) {
        return FALSE;
    }
    u8 i;
    for (i = 1; i < 16; i++) {
        u8* m = p->unk_E65[i];
        BOOL same;
        if (cb->macAddress[0] == m[0] && cb->macAddress[1] == m[1] && cb->macAddress[2] == m[2] && cb->macAddress[3] == m[3] && cb->macAddress[4] == m[4] && cb->macAddress[5] == m[5]) {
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
    if (p->unk_30[i].unk_00 == 0) {
        OS_Terminate();
    }
    MI_CpuCopy8(p->unk_30[i].unk_CC, data_020f5a80.unk_04[i], 0xc);
    data_020f5a80.unk_00 |= 1 << i;
    p->unk_DB0 = 1;
    return TRUE;
}

static inline u16 Unk_clamp11(u16 n) {
    if (n > 11) {
        n = 11;
    }
    return n;
}

BOOL WirelessLayer::func_02065da8(WMStartParentCallback* cb) {
    if (unk_DC8.b0) {
        return FALSE;
    }
    u8 i;
    for (i = 1; i < 16; i++) {
        u8* m = unk_E65[i];
        BOOL same;
        if (cb->macAddress[0] == m[0] && cb->macAddress[1] == m[1] && cb->macAddress[2] == m[2] && cb->macAddress[3] == m[3] && cb->macAddress[4] == m[4] && cb->macAddress[5] == m[5]) {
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
            if (unk_E44[i] == 0x7f) {
                goto free;
            }
        }
        i = 0x7f;
    free:
        if (i == 0x7f) {
            return FALSE;
        }
        WM_CopyBssid(cb->macAddress, unk_E65[i]);
    }
    u8 aid = cb->aid;
    unk_E44[i] = aid;
    unk_E54[aid] = i;
    u16* name = (u16*)(cb->ssid + 2);
    u16 len = ((u16*)cb->ssid)[0];
    unk_10(name, Unk_clamp11(len), unk_30[i].unk_CC);
    unk_30[i].unk_00 = 1;
    unk_10(name, Unk_clamp11(len), data_020f5a80.unk_04[i]);
    data_020f5a80.unk_00 |= 1 << i;
    unk_DB0 = 1;
    return TRUE;
}

static BOOL func_02065d94(void* arg) {
    return WirelessLayer::s_instance->func_02065da8((WMStartParentCallback*)arg);
}

void WirelessLayer::func_02065cc0(WMBssDesc* desc) {
    Unk_0206472c_Parent* p = unk_30;
    Unk_0206472c_Parent* empty = 0;
    for (u32 i = 0; i < 16; p++, i++) {
        if (p->unk_00 != 0) {
            BOOL same;
            if (desc->bssid[0] == p->unk_0C.bssid[0] && desc->bssid[1] == p->unk_0C.bssid[1] &&
                desc->bssid[2] == p->unk_0C.bssid[2] && desc->bssid[3] == p->unk_0C.bssid[3] &&
                desc->bssid[4] == p->unk_0C.bssid[4] && desc->bssid[5] == p->unk_0C.bssid[5]) {
                same = TRUE;
            } else {
                same = FALSE;
            }
            if (same) {
                u32* gi = (u32*)desc->gameInfo.userGameInfo;
                if (p->unk_04 != *gi) {
                    unk_DC0.b1 = 1;
                }
                p->unk_04 = *gi;
                p->unk_08 = 0xb4;
                return;
            }
        } else if (empty == 0) {
            empty = p;
        }
    }
    if (empty != 0) {
        empty->unk_00 = 1;
        empty->unk_08 = 0xb4;
        MI_CpuCopy8(desc, &empty->unk_0C, sizeof(WMBssDesc));
        u16* gi = desc->gameInfo.userGameInfo;
        empty->unk_04 = *(u32*)gi;
        u16 len = gi[0xd];
        if (len > 11) {
            len = 11;
        }
        unk_10(gi + 2, len, empty->unk_CC);
        unk_DC0.b1 = 1;
    }
}

static void func_02065cac(WMBssDesc* desc) {
    WirelessLayer::s_instance->func_02065cc0(desc);
}

static void func_02065ca8(void* arg) {}

void WirelessLayer::updateGameInfo(u32 v) {
    data_020f58a0.unk_00 = v;
    WM_SetGameInfo(func_02065ca8, (u16*)&data_020f58a0, 0x60, unk_DF4, unk_DBE, 1);
}

BOOL WirelessLayer::selectParent(int i) {
    if (unk_30[i].unk_00 == 0 || unk_30[i].unk_04 == 1) {
        return FALSE;
    }
    {
        if (unk_DC0.b0) {
            if (!MB_FakeReadParentBssDesc((u16)i, &data_020f5900, (u16)unk_20, (u16)unk_24, FALSE, FALSE)) {
                return FALSE;
            }
            unk_DD4 = i;
            MB_FakeEndScan();
        } else {
            unk_DD4 = i;
            MI_CpuCopy8(&unk_30[i].unk_0C, &data_020f5900, sizeof(WMBssDesc));
        }
        return TRUE;
    }
}

BOOL WirelessLayer::vf23() {
    if (unk_DC0.b0 && (unk_F3C != 0 || unk_F3A != 0 || unk_F3E != 0)) {
        return FALSE;
    }
    return TRUE;
}

BOOL WirelessLayer::vf24() {
    if (unk_DC0.b0 && (unk_F3C != 0 || unk_F3A != 0 || unk_F3E != 0)) {
        unk_DC0.b6 = 0;
    } else {
        unk_DC0.b6 = 1;
    }
    unk_DC0.b7 = 0;
    if (unk_DC0.b6) {
        return TRUE;
    }
    return FALSE;
}

BOOL WirelessLayer::vf25() {
    if (unk_DC0.b7) {
        return TRUE;
    }
    return FALSE;
}

void WirelessLayer::vf26() {
    unk_DC8.b0 = 1;
}

void WirelessLayer::vf27() {
    unk_DC8.b0 = 0;
}

BOOL WirelessLayer::vf28(u32 i) {
    u32 slot;
    if (!isParent() || i >= 16 || !unk_DC0.b0 || (slot = unk_E44[i]) == 0x7f || !(unk_F3E & (1 << slot))) {
        return FALSE;
    }
    return TRUE;
}

BOOL WirelessLayer::vf5() {
    if (unk_E00 == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL WirelessLayer::isMultiBootChild() {
    if (unk_E00 != 0) {
        return TRUE;
    }
    return FALSE;
}

int WirelessLayer::getOtherPlayerCount() {
    int mode = unk_DE4;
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
            if (unk_30[i].unk_00 != 0) {
                n++;
            }
        }
        return n;
    }
    return 0;
}

u32 WirelessLayer::takeDisconnectedMask() {
    u32 v = unk_DDC;
    unk_DDC = 0;
    return v;
}

void WirelessLayer::end() {
    unk_DC0.b2 = 1;
    if (unk_DE8 == 1) {
        unk_DE8 = 2;
    }
}

void WirelessLayer::func_02065848() {
    MB_ReadMultiBootParentBssDesc(&data_020f5900, (u16)unk_20, (u16)unk_24, FALSE, FALSE);
    unk_DB4 = data_020f5900.channel;
    data_020f5900.gameInfo.tgid++;
    MIi_CpuClearFast(0, data_020f5c60, 0x1fc);
    MIi_CpuClearFast(0, data_020f5e60, 0x1fc);
    DC_FlushRange(data_020f5c60, 0x1fc);
    DC_FlushRange(data_020f5e60, 0x1fc);
    DC_WaitWriteBufferEmpty();
    unk_DF8 = 0;
    unk_DD4 = 0;
    unk_08 = 10;
    unk_DE4 = 3;
    unk_DE8 = 0;
    unk_DD0 = 0;
    unk_DCC = 10;
    unk_2C = 3;
    unk_DC0.b2 = 0;
    unk_DC0.b1 = 0;
    const u8* src = MB_GetMultiBootDownloadParameter();
    if (src != 0) {
        unk_30[0].unk_00 = 1;
        MI_CpuCopy8(src, unk_30[0].unk_CC, 0xc);
        unk_DC0.b1 = 1;
    }
    unk_E34 = 0;
    OS_CreateAlarm(&unk_E08);
    OS_SetAlarm(&unk_E08, 0x27f3a9, func_02065834, 0);
    unk_F2C = 0;
    unk_F30 = 0;
    unk_08 = 2;
    unk_DC8.b1 = 0;
    if (WM_Initialize(data_020f76a0, func_020666b8, (u16)unk_14) != WM_ERRCODE_OPERATING) {
        unk_DE8 = 3;
        unk_08 = 2;
        unk_E04 = 0;
        unk_DC4 = 0;
        if (unk_F08 != 0) {
            OS_FreeToHeap(OS_ARENA_MAIN, data_020fc0c0, unk_F08);
            unk_F10 = 0;
            unk_F0C = unk_F10;
            unk_F08 = (void*)unk_F0C;
        }
        unk_EC6[0] = 0;
    }
}

static void func_02065834(void* arg) {
    WirelessLayer::s_instance->unk_E34 = 1;
}

void WirelessLayer::func_02065680() {
    switch (unk_08) {
    case 10:
        MI_CpuFill8(&data_020f57e0, 0, sizeof(data_020f57e0));
        data_020f57e0.unk_00 = data_020f58a0.unk_1A;
        MI_CpuCopy8(data_020f58a0.unk_04, data_020f57e0.unk_02, 0x16);
        DC_FlushRange(&data_020f57e0, sizeof(data_020f57e0));
        DC_WaitWriteBufferEmpty();
        unk_F30 = 0;
        unk_08 = 0xb;
        if (WM_StartConnectEx(func_020668ec, &data_020f5900, (u8*)&data_020f57e0, TRUE, 0) != WM_ERRCODE_OPERATING) {
            unk_F30 = 1;
            func_020663f0();
        }
        break;
    case 0xb:
        if (unk_F30 == 3) {
            if (--unk_DCC != 0) {
                unk_08 = 2;
                if (WM_Reset(func_02066a48) != WM_ERRCODE_OPERATING) {
                    unk_F30 = 1;
                    func_020663f0();
                }
            } else {
                unk_F30 = 1;
                func_020663f0();
            }
        }
        break;
    case 0xe:
        OS_CancelAlarm(&unk_E08);
        unk_E34 = 0;
        vf47();
        unk_08 = 0xc;
        break;
    case 0xc:
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_020663f0();
        } else if (vf49() && unk_DC8.b1) {
            unk_08 = 0xd;
            unk_DE8 = 1;
        }
        break;
    case 0xd:
        if (unk_DC0.b2) {
            unk_DC0.b2 = 0;
            func_020663f0();
        } else if (unk_F30 != 0) {
            func_020663f0();
        } else if (unk_DBA != 0) {
            func_020653f0();
        }
        break;
    case 0:  // REVISIT: empty, only for the ROM's switch layout
        break;
    }
    if (unk_E34 != 0) {
        unk_E34 = 0;
        unk_F30 = 1;
        func_020663f0();
    }
}

void WirelessLayer::setDownloadGameInfo(const char* name, const char* intro) {
    u32 n = stringLength(name) + 1;
    u32 m = stringLength(intro) + 1;
    u32 total = (n + m) * 2;
    u16* p = (u16*)unk_04;
    data_020f5820.gameNamep = p;
    u16* q = p;
    u32 c;
    do {
        c = *(const u8*)name++;
        if (c == 0x8c) {
            c = 0x152;
        } else if (c == 0x9c) {
            c = 0x153;
        } else if (c == 0x80) {
            c = 0x20ac;
        } else if (c == 0x99) {
            c = 0x2122;
        }
        *q++ = c;
    } while (c != 0);
    p = (u16*)((u8*)p + n * 2);
    data_020f5820.gameIntroductionp = p;
    do {
        c = *(const u8*)intro++;
        if (c == 0x8c) {
            c = 0x152;
        } else if (c == 0x9c) {
            c = 0x153;
        } else if (c == 0x80) {
            c = 0x20ac;
        } else if (c == 0x99) {
            c = 0x2122;
        }
        *p++ = c;
    } while (c != 0);
    u16 len = data_020f58a0.unk_1A;
    if (len > 11) {
        len = 11;
    }
    unk_10(data_020f58a0.unk_04, len, (char*)data_020f5820.userParam);
    data_020f5820.iconCharPathp = "download.char";
    data_020f5820.iconPalettePathp = "download.plt";
    DC_FlushRange(&data_020f5820, sizeof(data_020f5820));
    DC_FlushRange(unk_04, total);
    DC_WaitWriteBufferEmpty();
}

void WirelessLayer::setDownloadGameInfoW(const u16* name, const u16* intro) {
    int n = 0;
    const u16* p = name;
    for (;;) {
        if (*p == 0) {
            break;
        }
        p++;
        n++;
    }
    int m = 0;
    p = intro;
    for (;;) {
        if (*p == 0) {
            break;
        }
        p++;
        m++;
    }
    u32 total = (m + 2 + n) * 2;
    u16* d = (u16*)unk_04;
    data_020f5820.gameNamep = d;
    u32 size = (n + 1) * 2;
    MIi_CpuCopy16(name, d, size);
    d = (u16*)((u8*)d + size);
    data_020f5820.gameIntroductionp = d;
    MIi_CpuCopy16(intro, d, (m + 1) * 2);
    u16 len = data_020f58a0.unk_1A;
    if (len > 11) {
        len = 11;
    }
    unk_10(data_020f58a0.unk_04, len, (char*)data_020f5820.userParam);
    data_020f5820.iconCharPathp = "download.char";
    data_020f5820.iconPalettePathp = "download.plt";
    DC_FlushRange(&data_020f5820, sizeof(data_020f5820));
    DC_FlushRange(unk_04, total);
    DC_WaitWriteBufferEmpty();
}

BOOL WirelessLayer::setDownloadRomPath(const char* path) {
    if (path == 0) {
        unk_EC6[0] = 0;
        return TRUE;
    }
    strcpy(unk_EC6, path);
    FSFile f;
    FS_InitFile(&f);
    if (FS_OpenFile(&f, path)) {
        FS_CloseFile(&f);
        return TRUE;
    }
    return FALSE;
}

void WirelessLayer::func_020653f0() {
    unk_DF8 = 0;
    if (unk_DC0.b9 && (unk_DE4 != 1 || (unk_F18 & 0xfffe) != 0)) {
        WMErrCode r = WM_StepDataSharing(&data_020f6260, data_020f5c60, &data_020f6060);
        if (r != WM_ERRCODE_NO_CHILD && r != WM_ERRCODE_NO_DATASET && r == WM_ERRCODE_SUCCESS) {
            u32 bit = 1;
            for (u16 i = 0; i <= unk_18; i++) {
                u16* src = WM_GetSharedDataAddress(&data_020f6260, &data_020f6060, i);
                if (src != 0) {
                    MI_CpuCopy8(src, data_020f5e60 + i * unk_DBA, unk_DBA);
                    unk_DF8 |= bit;
                }
                bit <<= 1;
            }
        }
    }
}

BOOL WirelessLayer::hasLinkLevel() {
    if (unk_DE0 >= 0) {
        return TRUE;
    }
    return FALSE;
}

s32 WirelessLayer::getLinkLevel() {
    if (hasLinkLevel()) {
        return unk_DE0;
    }
    return 0;
}

// REVISIT: the pool reset reads the list's count again at each use (the ROM reloads it after every store), while
// the destructor's identical loop does not; a volatile read here only. What the original wrote is unknown.
static inline u32 Unk_count(Unk_0206472c_List& l) {
    return *(volatile u32*)&l.unk_04;
}

void WirelessLayer::func_020652d8() {
    OSIntrMode e = OS_DisableInterrupts();
    data_020f95c0.unk_count = 0;
    data_020f95c0.unk_mask = 0;
    data_020f6a80.unk_count = 0;
    data_020f6a80.unk_mask = 0;
    data_020f85a0.unk_count = 0;
    data_020f85a0.unk_mask = 0;
    data_020fa5e0.unk_count = 0;
    data_020fa5e0.unk_mask = 0;
        while (Unk_count(unk_EE8) != 0) {
        if (Unk_count(unk_EE8) != 0) {
            if (unk_EE8.unk_0C == -1) {
                unk_EE8.unk_0C = unk_EE8.unk_08;
            }
            s16 n = unk_EE8.unk_10.unk_08[unk_EE8.unk_08];
            if (n == -1) {
                n = unk_EE8.unk_0C;
            }
            if (Unk_count(unk_EE8) == 1) {
                unk_EE8.unk_0A = n;
            }
            unk_EE8.unk_10.unk_08[unk_EE8.unk_08] = -1;
            unk_EE8.unk_10.unk_04[unk_EE8.unk_08] = -1;
            unk_EE8.unk_10.unk_04[n] = -1;
            if (Unk_count(unk_EE8) != 1) {
                unk_EE8.unk_10.unk_08[unk_EE8.unk_0A] = unk_EE8.unk_0C;
            }
            unk_EE8.unk_08 = n;
            unk_EE8.unk_04 = Unk_count(unk_EE8) - 1;
        }
    }
    unk_F04 = 0;
    OS_RestoreInterrupts(e);
}

static void func_02065144(u16 aid, u32 state, void* arg);

BOOL WirelessLayer::func_02065204() {
    unk_F44 = 0;
    unk_F38 = 0;
    unk_F3A = 0;
    unk_F3C = 0;
    unk_F3E = 0;
    unk_F40 = 0;
    unk_F42 = 0;
    MBUserInfo user;
    user.favoriteColor = data_020f58a0.unk_1C;
    user.nameLength = (u8)data_020f58a0.unk_1A;
    MI_CpuCopy8(data_020f58a0.unk_04, user.name, data_020f58a0.unk_1A << 1);
    user.playerNo = 0;
    unk_F48 = unk_0C(0xb100, 0);
    if (MB_Init(unk_F48, &user, unk_DF4, unk_DBE, unk_14) != 0) {
        return FALSE;
    }
    MB_SetParentCommParam(0x100, (u16)unk_18);
    MB_CommSetParentStateCallback(func_02065144);
    unk_F44 = 1;
    return TRUE;
}

BOOL WirelessLayer::func_02065164(MBGameRegistry* reg) {
    FSFile f;
    FSFile* file = 0;
    if (reg->romFilePathp != 0) {
        FS_InitFile(&f);
        if (!FS_OpenFile(&f, reg->romFilePathp)) {
            return FALSE;
        }
        file = &f;
    }
    BOOL ret = FALSE;
    u32 len = MB_GetSegmentLength(file);
    if (len == 0) {
        return FALSE;
    }
    if (len > 0x10000) {
        len = 0x10000;
    }
    unk_F4C = unk_0C(len, 0);
    if (unk_F4C != 0) {
        if (MB_ReadSegment(file, unk_F4C, len) && MB_RegisterFile(reg, unk_F4C)) {
            ret = TRUE;
        }
        if (!ret) {
            unk_0C(0, unk_F4C);
        }
    }
    if (file != 0) {
        FS_CloseFile(file);
    }
    return ret;
}

static void func_02065144(u16 aid, u32 state, void* arg) {
    WirelessLayer::s_instance->func_02064c38(aid, state, arg);
}

void WirelessLayer::func_02065094() {
    u16 booted = 0;
    for (u16 i = 1; i < 16; i++) {
        u32 bit = 1 << i;
        if (unk_F40 & bit) {
            if (MB_CommResponseRequest(i, MB_COMM_RESPONSE_REQUEST_BOOT)) {
                booted |= bit;
            } else {
                u16 m = ~bit;
                OSIntrMode e = OS_DisableInterrupts();
                unk_F38 &= m;
                unk_F3A &= m;
                unk_F3C &= m;
                unk_F3E &= m;
                unk_F40 &= m;
                unk_F42 &= m;
                OS_RestoreInterrupts(e);
                MB_DisconnectChild(i);
            }
        }
    }
    if (booted == 0) {
        unk_F44 = 7;
        return;
    }
    unk_F44 = 4;
}

// REVISIT: an inline helper only because its u8 parameter takes these uses off aid: with them in
// func_02064c38 itself aid has more uses than arg and bit and gets r5 (the allocator gives the most used the lowest
// register); the ROM has bit r5, arg r6, aid r7.
inline u32 WirelessLayer::slotOf(u8 a) {
    u32 slot;
    if (a == 0x7f) {
        slot = 0x7f;
    } else {
        slot = unk_E54[a];
    }
    return slot;
}

void WirelessLayer::func_02064c38(u16 aid, u32 state, void* arg) {
    u32 b = 1;
    b <<= aid;
    u16 bit = b;
    switch (state) {
    case MB_COMM_PSTATE_CONNECTED:
        if (unk_F44 == 2) {
            OSIntrMode e = OS_DisableInterrupts();
            unk_F38 |= bit;
            OS_RestoreInterrupts(e);
            u8 i;
            for (i = 1; i < 16; i++) {
                if (unk_E44[i] == 0x7f) {
                    goto found;
                }
            }
            i = 0x7f;
        found:
            if (i != 0x7f) {
                WMStartParentCallback* cb = (WMStartParentCallback*)arg;
                u8 a = aid;
                unk_E44[i] = a;
                unk_E54[a] = i;
                WM_CopyBssid(cb->macAddress, unk_E65[i]);
                return;
            }
        }
        break;
    case MB_COMM_PSTATE_DISCONNECTED:
        if ((unk_F38 & unk_F42 & bit) == 0) {
            u16 m = ~b;
            OSIntrMode e = OS_DisableInterrupts();
            unk_F38 &= m;
            unk_F3A &= m;
            unk_F3C &= m;
            unk_F3E &= m;
            unk_F40 &= m;
            unk_F42 &= m;
            OS_RestoreInterrupts(e);
            unk_30[aid].unk_00 = 0;
            u8 a = aid;
            u8 slot = unk_E54[a];
            unk_E44[slot] = 0x7f;
            unk_E54[a] = 0x7f;
            MI_CpuFill8(unk_E65[slot], 0, 6);
            return;
        }
        break;
    case MB_COMM_PSTATE_REQUESTED:
        if (unk_F44 != 2) {
            if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_KICK)) {
                MB_DisconnectChild(aid);
            }
            u16 m = ~b;
            OSIntrMode e = OS_DisableInterrupts();
            unk_F38 &= m;
            unk_F3A &= m;
            unk_F3C &= m;
            unk_F3E &= m;
            unk_F40 &= m;
            unk_F42 &= m;
            OS_RestoreInterrupts(e);
            u8 a = aid;
            u8 slot = unk_E54[a];
            unk_E44[slot] = 0x7f;
            unk_E54[a] = 0x7f;
            MI_CpuFill8(unk_E65[slot], 0, 6);
            return;
        }
        unk_F3A |= bit;
        if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_ACCEPT)) {
            u16 m = ~b;
            OSIntrMode e = OS_DisableInterrupts();
            unk_F38 &= m;
            unk_F3A &= m;
            unk_F3C &= m;
            unk_F3E &= m;
            unk_F40 &= m;
            unk_F42 &= m;
            OS_RestoreInterrupts(e);
            MB_DisconnectChild(aid);
            u8 a = aid;
            u8 slot = unk_E54[a];
            unk_E44[slot] = 0x7f;
            unk_E54[a] = 0x7f;
            MI_CpuFill8(unk_E65[slot], 0, 6);
            return;
        }
        if (arg != 0) {
            u32 slot = slotOf(aid);
            MBUserInfo* user = (MBUserInfo*)arg;
            u8 len = user->nameLength;
            if (len > 11) {
                len = 11;
            }
            unk_10(user->name, len, unk_30[slot].unk_CC);
            unk_30[slot].unk_00 = 1;
            return;
        }
        break;
    case MB_COMM_PSTATE_WAIT_TO_SEND: {
        unk_F3A &= ~bit;
        unk_F3C |= bit;
        if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_DOWNLOAD)) {
            u16 m = ~b;
            OSIntrMode e = OS_DisableInterrupts();
            unk_F38 &= m;
            unk_F3A &= m;
            unk_F3C &= m;
            unk_F3E &= m;
            unk_F40 &= m;
            unk_F42 &= m;
            OS_RestoreInterrupts(e);
            MB_DisconnectChild(aid);
            u8 a = aid;
            u8 slot = unk_E54[a];
            unk_E44[slot] = 0x7f;
            unk_E54[a] = 0x7f;
            MI_CpuFill8(unk_E65[slot], 0, 6);
            return;
        }
        OSIntrMode e = OS_DisableInterrupts();
        unk_F3C &= ~bit;
        unk_F3E |= bit;
        OS_RestoreInterrupts(e);
        return;
    }
    case MB_COMM_PSTATE_SEND_COMPLETE:
        unk_F3E &= ~bit;
        unk_F40 |= bit;
        break;
    case MB_COMM_PSTATE_BOOT_STARTABLE: {
        unk_F40 &= ~bit;
        unk_F42 |= bit;
        if (unk_F38 == unk_F42) {
            MB_EndToIdle();
            return;
        }
        break;
    }
    case MB_COMM_PSTATE_END: {
        if (unk_F44 == 4) {
            unk_F44 = 5;
        } else {
            unk_F44 = 0;
        }
        if (unk_F4C != 0) {
            unk_0C(0, unk_F4C);
            unk_F4C = 0;
        }
        if (unk_F48 != 0) {
            unk_0C(0, unk_F48);
            unk_F48 = 0;
            return;
        }
        break;
    }
    case MB_COMM_PSTATE_ERROR:
        switch (((MBErrorStatus*)arg)->errcode) {
        case 1:
        case 2:
        case 9:
            unk_F44 = 7;
            break;
        case 8:
            break;
        }
        break;
    }
}

static void func_02064c20(u32 state, void* arg) {
    WirelessLayer::s_instance->func_02064b6c(state, arg);
}

void WirelessLayer::func_02064b6c(u32 state, void* arg) {
    switch (state) {
    case 0xb:
        (void)unk_2C;
        unk_2C = 9;
        unk_1114 = 6;
        break;
    case 3:
    case 4:
    case 6:
    case 0xe:
    case 0x13:
        unk_1114 = 8;
        if (unk_2C == 10 || unk_2C == 0xc) {
            (void)unk_2C;
        unk_2C = 0xb;
        } else {
            (void)unk_2C;
        unk_2C = 0xd;
        }
        break;
    case 0x14:
        if (unk_1118 != 0) {
            unk_0C(0, unk_1118);
            unk_1118 = 0;
        }
        if (unk_1114 == 9) {
            unk_1114 = 0xb;
        } else {
            unk_1114 = 10;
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

static void func_02064b54(u16 state, void* arg) {
    WirelessLayer::s_instance->func_02064a88(state, arg);
}

struct Unk_02064a88_Arg {
    u16 unk_00;
    u16 unk_02;
    u8* unk_04;
    WMBssDesc* unk_08;
};

void WirelessLayer::func_02064a88(u32 state, void* arg) {
    Unk_02064a88_Arg* a = (Unk_02064a88_Arg*)arg;
    switch (state) {
    case 0: {
        WMBssDesc* desc = a->unk_08;
        u8* info = a->unk_04;
        unk_30[a->unk_00].unk_00 = 1;
        unk_30[a->unk_00].unk_08 = 0x7fffffff;
        MI_CpuCopy8(desc, &unk_30[a->unk_00].unk_0C, sizeof(WMBssDesc));
        char* dst = unk_30[a->unk_00].unk_CC;
        u8 len = info[0x221];
        if (len > 11) {
            len = 11;
        }
        unk_10((u16*)(info + 0x222), len, dst);
        unk_DC0.b1 = 1;
        break;
    }
    case 1:
        unk_30[a->unk_00].unk_00 = 0;
        unk_DC0.b1 = 1;
        break;
    case 2:
        unk_1114 = 8;
        (void)unk_2C;
        unk_2C = 0xd;
        break;
    case 3:
        unk_1114 = 4;
        (void)unk_2C;
        unk_2C = 3;
        break;
    default:
        unk_1114 = 8;
        (void)unk_2C;
        unk_2C = 0xd;
        break;
    }
}


inline u32 WirelessLayer::getGgid() { return unk_DF4; }
inline u8 WirelessLayer::vf43() { return unk_EC5; }
inline u32 WirelessLayer::getPlayerMask() { return unk_F1A; }
inline u8 WirelessLayer::getLocalPlayer() { return unk_E54[unk_DBC]; }

inline BOOL WirelessLayer::vf38() {
    if (unk_E04 != 0) {
        return TRUE;
    }
    return FALSE;
}

inline u32 WirelessLayer::vf33() { return 0xc; }
inline u32 WirelessLayer::vf32() { return 0x10; }
inline u32 WirelessLayer::vf31() { return 0x10; }
inline s32 WirelessLayer::vf22() { return unk_F04; }

inline BOOL WirelessLayer::isChild() {
    BOOL ret = FALSE;
    if (unk_DE8 != 3) {
        BOOL b = TRUE;
        if (unk_DE4 != 2 && unk_DE4 != 3) {
            b = FALSE;
        }
        if (b) {
            ret = TRUE;
        }
    }
    return ret;
}

inline BOOL WirelessLayer::isParent() {
    if (unk_DE8 != 3 && unk_DE4 == 1) {
        return TRUE;
    }
    return FALSE;
}

inline BOOL WirelessLayer::startChild(u32 flags, int size, const char* name, const void* data, u32 dataSize) {
    return func_020660a0(flags, size, name, data, dataSize);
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
            if (unk_1C == 0x58) {
                ok = FALSE;
                goto done;
            }
        } else {
            unk_20 = data_020df160[size];
            unk_24 = data_020df2bc[size];
            unk_28 = data_020df004[size];
        }
        unk_18 = unk_28;
        data_020f5820.maxPlayerNum = unk_18 + 1;
        ok = TRUE;
    }
done:
    if (!ok) {
        return FALSE;
    }
    func_02067bd0(flags, name, data, dataSize);
    unk_08 = 1;
    unk_DE4 = 1;
    unk_DE8 = 0;
    unk_F1C = 0;
    return TRUE;
}

inline BOOL WirelessLayer::vf4() { return TRUE; }
inline BOOL WirelessLayer::vf3() { return FALSE; }
inline BOOL WirelessLayer::vf2() { return TRUE; }

// REVISIT: stand-in. Nothing refers to the state names (no table of them is in the ROM), but the string pool
// has them first; arrays the link removes give the pool's bytes. Probably the SDK demo's debug name tables.
const char* Unk_0206472c_pstate[] = {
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

const char* Unk_0206472c_cstate[] = {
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
