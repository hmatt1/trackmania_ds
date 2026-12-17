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

#include "unk_0208a960.h"
#include "unk_020ffbe0.h"
#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02046e5c.h"
#include "unk_020f35ec.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;

extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

void func_020af874(Unk_020b00a4* p, u32 i, s32 v);
u32 func_020af890(Unk_020b00a4* p);
void func_020b0750(char* s);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* name);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_02090de8(Unk_020ffc08* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
Unk_0208e034* func_02090e0c(Unk_020ffc08* m, u32 kind, const Unk_Vec2& pos);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);

void func_ov003_02111908(FrontEndScreen* p);
void func_ov003_0211bd28(Unk_027e0c00* o, s32 v);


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
    s32 unk_58;
    s32 unk_5C;
    u8 unk_60[0x40];
    Unk_Ptr<Unk_0208e034> unk_A0;
    Unk_Ptr<Unk_0208e034> unk_A4;
    Unk_Ptr<Unk_0208e034> unk_A8[4];
    Unk_Ptr<Unk_0208e034> unk_B8[4];
    Unk_Ptr<Unk_0208fd8c> unk_C8[4];
    Unk_Ptr<Unk_0208fd8c> unk_D8[4];
    Unk_Ptr<Unk_0208fd8c> unk_E8;
    Unk_Ptr<Unk_0208fd8c> unk_EC;
    Unk_Ptr<Unk_0208fd8c> unk_F0;
    Unk_Ptr<Unk_0208fd8c> unk_F4;
    u32 unk_F8;
    s32 unk_FC;
    s32 unk_100;
    s32 unk_104;
    u8 unk_108;
    u8 unk_109[0x0B];
    u8 unk_114[0x60];
    u16 unk_174;
    u8 unk_176;
    u8 unk_177;
    u8 unk_178;
    s32 unk_17C[4];

    NetworkLobbyScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    void func_ov003_02113604();
    void func_ov003_0211355c();
    void func_ov003_02113428(BOOL dlPlay);
    void func_ov003_02113368(BOOL dlPlay);
    void func_ov003_021130d4();
    BOOL func_ov003_02113050();
    void func_ov003_02112fb4();
};

#include <nitro/code32.h>
inline const char* NetworkLobbyScreen::bottomScreenBackground() { return "Frontend/Screen/GenericBlankButtonBG"; }
inline const char* NetworkLobbyScreen::topScreenBackground() { return "Frontend/Screen/MultiPlayerTopBG"; }
#include <nitro/codereset.h>

NetworkLobbyScreen::NetworkLobbyScreen()
    : FrontEndScreen(0x35), unk_5C(1), unk_100(0), unk_104(0), unk_176(0) {}

static inline Unk_020ffc08* Unk_020ffc08_get() { return data_020ffc08; }

void NetworkLobbyScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffc08& m = *Unk_020ffc08_get();
    unk_2F = 1;
    unk_30 = 1;
    unk_31 = 1;
    unk_32 = 0;

    unk_EC = func_02091010(&m, "NetChooseGame", FX32_CONST(128), FX32_CONST(22), 1, 1, 0, FX32_CONST(252));
    unk_EC->func_0208c4d8(0);
    b->func_0209073c(func_0208f868(unk_EC.ptr));

    unk_F0 = func_02091010(&m, "NetWaitChoose", FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252));
    unk_F0->func_0208c4d8(0);
    b->func_0209073c(func_0208f868(unk_F0.ptr));

    unk_E8 = func_02091010(&m, "NetWaitPlayers", FX32_CONST(128), FX32_CONST(20), 0, 1, 0, FX32_CONST(252));
    unk_E8->func_0208c4d8(0);
    b->func_0209073c(func_0208f868(unk_E8.ptr));

    unk_F4 = func_02091010(&m, "", FX32_CONST(128), FX32_CONST(86), 1, 1, 0, FX32_CONST(252));
    unk_F4->func_0208c4d8(0);
    b->func_0209073c(func_0208f868(unk_F4.ptr));

    for (int i = 0; i < 4; i++) {
        unk_D8[i] = func_02091010(&m, "", FX32_CONST(128), (fx32)((60 + i * 29) * FX32_ONE + 0.5), 1, 1, 0, FX32_CONST(252));
        b->func_0209073c(func_0208f868(unk_D8[i].ptr));
    }

    for (int i = 0; i < 4; i++) {
        Unk_Vec2 pos(FX32_CONST(72), FX32_CONST(34) + i * FX32_CONST(28));
        unk_A8[i] = func_02090de8(data_020ffc08, 0, i, 0, pos);
        Unk_0208e034* item = unk_A8[i].ptr;
        item->unk_30.x = FX32_CONST(232);
        item->unk_30.y = FX32_CONST(16);
        unk_C8[i] = func_02091010(&m, "", FX32_CONST(56), FX32_CONST(12), 0, 1, 1, FX32_CONST(252));
        unk_A8[i]->func_0208dda4(func_0208f868(unk_C8[i].ptr));
        unk_A8[i]->func_0208dda4(func_02090e0c(&m, 0x82, Unk_Vec2((fx32)(-48 * FX32_ONE + 0.5), FX32_CONST(4))));
        unk_A8[i]->func_0208dda4(func_02090e0c(&m, 0x83, Unk_Vec2(FX32_CONST(136), FX32_CONST(4))));
        unk_A8[i]->func_0208c4d8(0);
        unk_A8[i]->unk_53 = 0;
        b->func_0209073c(unk_A8[i]);
    }

    if (unk_5C == 1) {
        a->func_0209073c(func_020acbd8(data_020ffcac, "JoinGameTitle"));
    } else {
        a->func_0209073c(func_020acbd8(data_020ffcac, "CreateGameTitle"));
    }

    unk_A0 = func_020acddc(data_020ffcac, 0x17);
    b->func_0209073c(unk_A0);
    unk_A4 = func_020acd98(data_020ffcac, 0x19);
    b->func_0209073c(unk_A4);
}

void NetworkLobbyScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_A0 = (Unk_0208e034*)0;
    unk_A4 = (Unk_0208e034*)0;
    unk_E8 = (Unk_0208fd8c*)0;
    unk_EC = (Unk_0208fd8c*)0;
    unk_F4 = (Unk_0208fd8c*)0;
    unk_F0 = (Unk_0208fd8c*)0;
    for (int i = 0; i < 4; i++) {
        unk_D8[i] = (Unk_0208fd8c*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_B8[i] = (Unk_0208e034*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_C8[i] = (Unk_0208fd8c*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_A8[i] = (Unk_0208e034*)0;
    }
}

void NetworkLobbyScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    unk_177 = 0;
    unk_FC = -1;
    unk_100 = 0;
    unk_104 = 0;
    unk_176 = 0;
    unk_178 = 1;
    unk_108 = 0;
    for (int i = 0; i < 0x60; i++) {
        unk_114[i] = 0;
    }
    unk_174 = 0;
    data_020f35ec->vf8(0x0080022a);
    Unk_020f3618* g = data_020f3618;
    for (int i = 0; i < 4; i++) {
        char empty[4];
        empty[0] = 0;
        g->func_02041114(i, empty);
        if (i < 4) {
            g->unk_8F0[i] = 0;
        }
    }
    data_020ffc5c->unk_00 = 0;
    func_ov003_0211bd28(data_027e0c00, 2);
    switch (unk_5C) {
        case 1:
            func_ov003_02113368(0);
            break;
        case 2:
            func_ov003_02113428(0);
            break;
        case 3:
            func_ov003_02113428(1);
            break;
    }
}

void NetworkLobbyScreen::leave(int arg) {
    graphicsManager->clearSpritePalette(0);
    FrontEndScreen::leave(arg);
}

static inline s32 get_cur_id(Unk_02090a08* tree) {
    Unk_020ba574_Ptr<Unk_0208e034> n = tree->func_020ba574();
    return n.ptr != 0 ? n->unk_08 : -1;
}

struct Unk_ov003_02113700_Msg {
    u32 type;
    s32 id;
    u8 name[11];
    u32 unk_14;
};

static inline int send_cmd_u32(Unk_020f35ec* n, u32 t) {
    return n->vf19(&t, 4, 0);
}

static inline u32 get_8f0(Unk_020f3618* g, int i) {
    if (i < 4) {
        return g->unk_8F0[i];
    }
    return 0;
}

void NetworkLobbyScreen::updateScreen(int arg) {
    Unk_020f35ec* net = data_020f35ec;
    func_ov003_02111908(this);
    func_020d0714()->func_020901f8();
    s32 btn = func_020d06f4()->func_020901f8();
    if (btn != -1 && unk_FC == -1) {
        unk_FC = btn;
    }
    u32 netState = net->vf17();
    bool inactive = netState == 3;
    BOOL err = net->vf6();
    if (unk_A0.ptr != 0 && net->vf15()) {
        unk_A0->func_0208c4d8(net->vf39() != 0 && net->vf23() && unk_178 != 0);
    }
    switch (unk_58) {
        case 2:
            func_ov003_02113604();
            if (unk_177) {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (!inactive) {
                            return;
                        }
                        func_ov003_02112fb4();
                        if (!err && unk_FC == 1001) {
                            func_ov003_0211355c();
                            return;
                        }
                        data_020f3618->unk_B8 = 0;
                        data_020f35ec->vf18();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                    if (unk_FC == 1000 || net->vf39() == 3) {
                        func_ov003_02112fb4();
                        func_ov003_02112fb4();
                        unk_E8->func_0208c4d8(0);
                        unk_FC = -1;
                        unk_177 = 0;
                        if (unk_176) {
                            unk_104 = 720;
                        } else {
                            unk_104 = 180;
                        }
                        unk_58 = 6;
                        return;
                    }
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if (func_ov003_02113050()) {
                        net->vf18();
                        data_020f3618->unk_B8 = 0;
                        data_020f35ec->vf18();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                        return;
                    } else if (unk_FC == 1000 || net->vf39() == 3) {
                        if (net->vf39() == 0) {
                            unk_FC = -1;
                        } else if (net->vf23()) {
                            if (net->vf24()) {
                                unk_177 = 1;
                                unk_178 = 0;
                                func_020d06f4()->func_02090120(0xc);
                                func_020d0714()->func_02090120(0xc);
                            }
                        } else {
                            unk_FC = -1;
                        }
                    }
                }
            }
            break;
        case 3:
            if (unk_177) {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (inactive) {
                            func_ov003_02112fb4();
                            if (!err && unk_FC == 1001) {
                                func_ov003_0211355c();
                            } else {
                                data_020f3618->unk_B8 = 0;
                                data_020f35ec->vf18();
                                goTo(0x3c, 2, 0, 0, 1);
                            }
                        }
                    } else if (unk_FC >= 0 && unk_FC < 4) {
                        func_ov003_02112fb4();
                        func_ov003_02112fb4();
                        unk_F4->func_0208fbfc((const char*)unk_60);
                        unk_E8->func_0208fd64("NetWaitConnect");
                        unk_E8->func_0208c7bc(FX32_CONST(128), FX32_CONST(50));
                        unk_F4->func_0208c4d8(1);
                        unk_FC = -1;
                        unk_177 = 0;
                        unk_104 = 180;
                        unk_58 = 4;
                    }
                }
                if (--unk_104 == 0) {
                    func_ov003_02112fb4();
                    net->vf18();
                    data_020f3618->unk_B8 = 0;
                    data_020f35ec->vf18();
                    goTo(0x3c, 2, 0, 0, 1);
                    return;
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    func_ov003_021130d4();
                    if (unk_FC == 1000) {
                        unk_FC = get_cur_id(func_020d06f4().ptr);
                    }
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                        return;
                    } else if (unk_FC >= 0 && unk_FC < 4) {
                        net->vf35(unk_17C[unk_FC], (char*)unk_60, 0x40);
                        func_020b0750((char*)unk_60);
                        if (net->vf37(unk_17C[unk_FC])) {
                            unk_177 = 1;
                            func_020d06f4()->func_02090120(0xc);
                        } else {
                            unk_FC = -1;
                        }
                        return;
                    }
                }
            }
            break;
        case 4:
            if (unk_177) {
                BOOL anim = func_020d06f4()->unk_08->func_0208c558();
                if (!anim) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (inactive) {
                            func_ov003_02112fb4();
                            if (!unk_176 && unk_FC == 1001) {
                                func_ov003_0211355c();
                            } else {
                                data_020f3618->unk_B8 = 0;
                                data_020f35ec->vf18();
                                goTo(0x3c, 2, 0, 0, 1);
                            }
                        }
                    } else if (netState == 1) {
                        int aid = net->vf41();
                        Unk_020f3618* g = data_020f3618;
                        SaveTables* save = saveTables;
                        if (err) {
                            Unk_020b00a4* prof = (Unk_020b00a4*)save->tables[save->profile * 3].table;
                            func_020af874(prof, 0, data_020f35ec->vf41());
                        }
                        g->func_020410fc(aid);
                        g->func_02041114(aid, ((Unk_020b00a4*)save->tables[save->profile * 3].table)->unk_2D);
                        u32 val = func_020af890((Unk_020b00a4*)save->tables[save->profile * 3].table);
                        if (aid < 4) {
                            g->unk_8F0[aid] = val;
                        }
                        Unk_020f3618* g2 = data_020f3618;
                        const char* pname = g2->func_02041104(aid)->unk_00;
                        Unk_ov003_02113700_Msg msg;
                        msg.type = 3;
                        msg.id = aid;
                        msg.unk_14 = get_8f0(g2, aid);
                        memcpy(msg.name, pname, 10);
                        msg.name[10] = 0;
                        data_020f35ec->vf19(&msg, 0x18, 0);
                        func_ov003_02112fb4();
                        func_ov003_02112fb4();
                        unk_E8->func_0208c4d8(1);
                        unk_E8->func_0208c7bc(FX32_CONST(128), FX32_CONST(50));
                        unk_F4->func_0208fbfc((const char*)unk_60);
                        unk_E8->func_0208fd64("NetWaitStart");
                        unk_F4->func_0208c4d8(1);
                        unk_FC = -1;
                        unk_177 = 0;
                        unk_58 = 5;
                    }
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                    } else if (netState == 1) {
                        unk_177 = 1;
                    }
                }
            }
            if (--unk_104 == 0) {
                func_ov003_02112fb4();
                net->vf18();
                data_020f3618->unk_B8 = 0;
                data_020f35ec->vf18();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 5:
            if (unk_177) {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if (((!err && unk_FC == 1001) || inactive) && inactive) {
                        func_ov003_02112fb4();
                        if (!unk_176 && unk_FC == 1001) {
                            func_ov003_0211355c();
                            return;
                        }
                        data_020f3618->unk_B8 = 0;
                        data_020f35ec->vf18();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                        return;
                    }
                    func_ov003_02113604();
                    return;
                }
            }
            break;
        case 6:
            if (unk_177) {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if (((!err && unk_FC == 1001) || inactive) && inactive) {
                        func_ov003_02112fb4();
                        if (!unk_176 && unk_FC == 1001) {
                            func_ov003_0211355c();
                        } else {
                            data_020f3618->unk_B8 = 0;
                            data_020f35ec->vf18();
                            goTo(0x3c, 2, 0, 0, 1);
                        }
                    }
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                    } else if (net->vf25()) {
                        if (!unk_176) {
                            net->vf42(1);
                        }
                        net->vf26();
                        Unk_020f3618* g = data_020f3618;
                        g->func_020410fc(net->vf41());
                        unk_58 = 7;
                        unk_104 = 180;
                    }
                }
            }
            if (--unk_104 == 0) {
                func_ov003_02112fb4();
                net->vf18();
                data_020f3618->unk_B8 = 0;
                data_020f35ec->vf18();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 7:
            if (unk_177) {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if (((!err && unk_FC == 1001) || inactive) && inactive) {
                        func_ov003_02112fb4();
                        if (!unk_176 && unk_FC == 1001) {
                            func_ov003_0211355c();
                        } else {
                            data_020f3618->unk_B8 = 0;
                            data_020f35ec->vf18();
                            goTo(0x3c, 2, 0, 0, 1);
                        }
                    }
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                    } else {
                        func_ov003_02113604();
                        if ((unk_F8 & net->vf34()) == net->vf34()) {
                            for (u32 i = 0; i < 4; i++) {
                                if (unk_F8 & (1 << i)) {
                                    Unk_020f3618* g = data_020f3618;
                                    const char* pname = g->func_02041104(i)->unk_00;
                                    Unk_ov003_02113700_Msg msg;
                                    msg.type = 3;
                                    msg.id = i;
                                    msg.unk_14 = get_8f0(g, i);
                                    memcpy(msg.name, pname, 10);
                                    msg.name[10] = 0;
                                    data_020f35ec->vf19(&msg, 0x18, 0);
                                }
                            }
                            if (send_cmd_u32(data_020f35ec, 1)) {
                                Unk_020f3618* g = data_020f3618;
                                g->func_020410fc(net->vf41());
                                unk_58 = 8;
                            }
                        }
                    }
                }
            }
            if (--unk_104 == 0) {
                func_ov003_02112fb4();
                net->vf18();
                data_020f3618->unk_B8 = 0;
                data_020f35ec->vf18();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 8:
            if (unk_177) {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (inactive) {
                            func_ov003_02112fb4();
                            if (!unk_176 && unk_FC == 1001) {
                                func_ov003_0211355c();
                                return;
                            }
                            data_020f3618->unk_B8 = 0;
                            data_020f35ec->vf18();
                            goTo(0x3c, 2, 0, 0, 1);
                            return;
                        }
                    } else {
                        func_ov003_02112fb4();
                        data_020f3618->unk_B7 = 1;
                        if (net->vf15()) {
                            goTo(0x37, 2, 0, 0, 1);
                        } else {
                            goTo(0x3b, 0, 0, 0, 1);
                        }
                        return;
                    }
                }
            } else {
                if (!func_020d06f4()->unk_08->func_0208c558()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->vf18();
                        }
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                        func_020d0714()->func_02090120(0xc);
                        return;
                    } else if (net->vf22() == 0) {
                        unk_177 = 1;
                        func_020d06f4()->func_02090120(0xc);
                    }
                }
            }
            break;
    }
}
struct Unk_ov003_02113604_Msg {
    s32 type;
    s32 id;
    char name[12];
    u32 unk_14;
};

void NetworkLobbyScreen::func_ov003_02113604() {
    u32 aid;
    BOOL done = 0;
    Unk_ov003_02113604_Msg* msg;
    while ((msg = (Unk_ov003_02113604_Msg*)data_020f35ec->vf20(&aid)) != NULL) {
        switch (msg->type) {
            case 1:
                unk_177 = 1;
                func_020d06f4()->func_02090120(0xc);
                func_020d0714()->func_02090120(0xc);
                unk_58 = 8;
                done = 1;
                break;
            case 3: {
                unk_F8 |= 1 << msg->id;
                Unk_020f3618* g = data_020f3618;
                g->func_02041114(msg->id, msg->name);
                u32 v = msg->unk_14;
                if (msg->id < 4) {
                    g->unk_8F0[msg->id] = v;
                }
                break;
            }
            case 7:
                break;
        }
        data_020f35ec->vf21();
        if (done) {
            break;
        }
    }

}

#pragma auto_inline off
void NetworkLobbyScreen::func_ov003_0211355c() {
    Unk_020f3618* g = data_020f3618;
    g->unk_B8 = 0;
    g->unk_B7 = 0;
    if (data_020f35ec->vf6() && data_020f35ec->vf17() == 3) {
        data_020ffc5c->func_020953c0(0);
        goTo(0x3c, 2, 0, 0, 1);
    } else {
        data_020f35ec->vf18();
        if (unk_176) {
            goTo(0x34, 2, 0, 0, 1);
        } else {
            goTo(0x36, 0, 0, 0, 1);
        }
    }
}
#pragma auto_inline reset

static void func_ov003_021132a4();

void NetworkLobbyScreen::func_ov003_02113428(BOOL dlPlay) {
    unk_176 = dlPlay;
    func_ov003_021132a4();
    SaveTables* save = saveTables;
    Unk_020f3618* g = data_020f3618;
    g->func_020410fc(0);
    g->func_02041114(0, ((Unk_020b00a4*)save->tables[save->profile * 3].table)->unk_2D);
    g->unk_8F0[0] = func_020af890((Unk_020b00a4*)save->tables[save->profile * 3].table);
    Unk_020f35ec* net = data_020f35ec;
    if (dlPlay) {
        if (data_020f35e0->func_0203e0a0() == 0) {
            net->vf12("download.srl");
        } else {
            net->vf12("downloadus.srl");
        }
    }
    // REVISIT: assigned twice so the profile name is computed before the stack arguments (NULL, 0) are stored.
    const char* name = (const char*)save;
    name += (save->profile * 3) << 4;
    name = (*(Unk_020b00a4* const*)(name + 4))->unk_2D;
    net->vf13(dlPlay, 3, name, NULL, 0);
    unk_F8 = 1;
    g->unk_B8 = unk_176;
    unk_FC = -1;
    unk_177 = 0;
    unk_32 = 1;
    unk_58 = 2;
    func_ov003_02112fb4();
    unk_A4->func_0208c4d8(1);
    unk_E8->func_0208c4d8(1);
    for (int i = 0; i < 4; i++) {
        unk_D8[i]->func_0208c4d8(1);
    }
    unk_D8[0]->func_0208fbfc(((Unk_020b00a4*)save->tables[save->profile * 3].table)->unk_2D);
}

void NetworkLobbyScreen::func_ov003_02113368(BOOL dlPlay) {
    SaveTables* save = saveTables;
    func_ov003_021132a4();
    // REVISIT: assigned twice so the profile name is computed before the stack arguments (NULL, 0) are stored.
    const char* name = (const char*)save;
    name += (save->profile * 3) << 4;
    name = (*(Unk_020b00a4* const*)(name + 4))->unk_2D;
    data_020f35ec->vf14(dlPlay, 3, name, NULL, 0);
    unk_176 = dlPlay;
    data_020f3618->unk_B8 = unk_176;
    func_ov003_02112fb4();
    unk_A4->func_0208c4d8(1);
    if (!data_020f35ec->vf38()) {
        unk_EC->func_0208c4d8(1);
    }
    unk_32 = 1;
    unk_FC = -1;
    unk_177 = 0;
    unk_104 = 180;
    unk_58 = 3;
    if (data_020f35ec->vf38()) {
        unk_58 = 4;
    }
}

// REVISIT: dont_inline keeps it a call in 0x02113368 and 0x02113428, as in the ROM.
#pragma dont_inline on
static void func_ov003_021132a4() {
    Unk_020f35ec* net = data_020f35ec;
    Unk_020ffbe0* str = data_020ffbe0;
    std::string desc(func_0208a4a4(str, func_0208a4c8(str, "NetDownloadDesc")));
    for (u32 i = 0; i < desc.length(); i++) {
        if (desc[i] == '@') {
            desc[i] = '\n';
        }
    }
    net->vf10(func_0208a4a4(str, func_0208a4c8(str, "NetDownloadTitle")), desc.c_str());
}
#pragma dont_inline reset

void NetworkLobbyScreen::func_ov003_021130d4() {
    Unk_020f35ec* net = data_020f35ec;
    s32 curId = get_cur_id(func_020d06f4().ptr);
    u8 hasSel = 0;
    int shown = 0;
    for (int i = 0; i < 4; i++) {
        unk_A8[i]->func_0208c4d8(0);
        unk_A8[i]->unk_53 = 0;
        unk_C8[i]->func_0208fbfc("");
        unk_17C[i] = -1;
    }
    for (u32 i = 0; i < net->vf32(); i++) {
        if (shown == 4) {
            break;
        }
        char name[64];
        if (net->vf35(i, name, 64)) {
            func_020b0750(name);
            unk_C8[shown]->func_0208fbfc(name);
            unk_A8[shown]->func_0208c4d8(1);
            unk_A8[shown]->unk_53 = 1;
            if (shown == curId) {
                hasSel = 1;
            }
            unk_17C[shown] = i;
            shown++;
        }
    }
    if (curId >= shown) {
        func_020d06f4()->func_0209006c(unk_A8[0]);
    }
    unk_F0->func_0208c4d8(shown == 0);
    unk_EC->func_0208c4d8(shown != 0);
    unk_A0->func_0208c4d8(hasSel);
}

#pragma auto_inline off
BOOL NetworkLobbyScreen::func_ov003_02113050() {
    Unk_020f35ec* net = data_020f35ec;
    BOOL left = 0;
    for (u32 i = 1; i < 4; i++) {
        char name[64];
        name[0] = 0;
        if (net->vf35(i, name, 64)) {
            unk_174 |= 1 << i;
        } else {
            if (unk_174 & (1 << i)) {
                left = 1;
            }
        }
        func_020b0750(name);
        unk_D8[i]->func_0208fbfc(name);
    }
    return left;
}
#pragma auto_inline reset

void NetworkLobbyScreen::func_ov003_02112fb4() {
    unk_A0->func_0208c4d8(0);
    unk_A4->func_0208c4d8(0);
    unk_E8->func_0208c4d8(0);
    unk_F4->func_0208c4d8(0);
    unk_EC->func_0208c4d8(0);
    unk_F0->func_0208c4d8(0);
    for (int i = 0; i < 4; i++) {
        unk_A8[i]->func_0208c4d8(0);
        unk_A8[i]->unk_53 = 0;
        unk_C8[i]->func_0208c4d8(0);
    }
    for (int i = 0; i < 4; i++) {
        unk_D8[i]->func_0208c4d8(0);
    }
}




