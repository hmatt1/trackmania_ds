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

struct UiSpriteTable;
struct MenuState;

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern MenuState* menuState;

void profileSetCarSkin(Profile* p, u32 i, s32 v);
u32 profileGetCarSkins(Profile* p);
void func_020b0750(char* s);
MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* name);
MenuNode* makeAButton(UiSpriteTable* p, u32 kind);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
MenuNode* makeButton(UiFactory* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);

void func_ov003_02111908(FrontEndScreen* p);
void menuStateSetRaceMode(MenuState* o, s32 v);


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
    Unk_Ptr<MenuNode> unk_A0;
    Unk_Ptr<MenuNode> unk_A4;
    Unk_Ptr<MenuNode> unk_A8[4];
    Unk_Ptr<MenuNode> unk_B8[4];
    Unk_Ptr<TextNode> unk_C8[4];
    Unk_Ptr<TextNode> unk_D8[4];
    Unk_Ptr<TextNode> unk_E8;
    Unk_Ptr<TextNode> unk_EC;
    Unk_Ptr<TextNode> unk_F0;
    Unk_Ptr<TextNode> unk_F4;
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
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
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

static inline UiFactory* Unk_020ffc08_get() { return uiFactory; }

void NetworkLobbyScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    UiFactory& m = *Unk_020ffc08_get();
    unk_2F = 1;
    unk_30 = 1;
    unk_31 = 1;
    unk_32 = 0;

    unk_EC = makeTextByName(&m, "NetChooseGame", FX32_CONST(128), FX32_CONST(22), 1, 1, 0, FX32_CONST(252));
    unk_EC->setVisible(0);
    b->addNode(func_0208f868(unk_EC.ptr));

    unk_F0 = makeTextByName(&m, "NetWaitChoose", FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252));
    unk_F0->setVisible(0);
    b->addNode(func_0208f868(unk_F0.ptr));

    unk_E8 = makeTextByName(&m, "NetWaitPlayers", FX32_CONST(128), FX32_CONST(20), 0, 1, 0, FX32_CONST(252));
    unk_E8->setVisible(0);
    b->addNode(func_0208f868(unk_E8.ptr));

    unk_F4 = makeTextByName(&m, "", FX32_CONST(128), FX32_CONST(86), 1, 1, 0, FX32_CONST(252));
    unk_F4->setVisible(0);
    b->addNode(func_0208f868(unk_F4.ptr));

    for (int i = 0; i < 4; i++) {
        unk_D8[i] = makeTextByName(&m, "", FX32_CONST(128), (fx32)((60 + i * 29) * FX32_ONE + 0.5), 1, 1, 0, FX32_CONST(252));
        b->addNode(func_0208f868(unk_D8[i].ptr));
    }

    for (int i = 0; i < 4; i++) {
        Unk_Vec2 pos(FX32_CONST(72), FX32_CONST(34) + i * FX32_CONST(28));
        unk_A8[i] = makeButton(uiFactory, 0, i, 0, pos);
        MenuNode* item = unk_A8[i].ptr;
        item->size.x = FX32_CONST(232);
        item->size.y = FX32_CONST(16);
        unk_C8[i] = makeTextByName(&m, "", FX32_CONST(56), FX32_CONST(12), 0, 1, 1, FX32_CONST(252));
        unk_A8[i]->addChild(func_0208f868(unk_C8[i].ptr));
        unk_A8[i]->addChild(makeEntryNode(&m, 0x82, Unk_Vec2((fx32)(-48 * FX32_ONE + 0.5), FX32_CONST(4))));
        unk_A8[i]->addChild(makeEntryNode(&m, 0x83, Unk_Vec2(FX32_CONST(136), FX32_CONST(4))));
        unk_A8[i]->setVisible(0);
        unk_A8[i]->inputEnabled = 0;
        b->addNode(unk_A8[i]);
    }

    if (unk_5C == 1) {
        a->addNode(makeFittedTextByName(uiSpriteTable, "JoinGameTitle"));
    } else {
        a->addNode(makeFittedTextByName(uiSpriteTable, "CreateGameTitle"));
    }

    unk_A0 = makeAButton(uiSpriteTable, 0x17);
    b->addNode(unk_A0);
    unk_A4 = makeBButton(uiSpriteTable, 0x19);
    b->addNode(unk_A4);
}

void NetworkLobbyScreen::freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    unk_A0 = (MenuNode*)0;
    unk_A4 = (MenuNode*)0;
    unk_E8 = (TextNode*)0;
    unk_EC = (TextNode*)0;
    unk_F4 = (TextNode*)0;
    unk_F0 = (TextNode*)0;
    for (int i = 0; i < 4; i++) {
        unk_D8[i] = (TextNode*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_B8[i] = (MenuNode*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_C8[i] = (TextNode*)0;
    }
    for (int i = 0; i < 4; i++) {
        unk_A8[i] = (MenuNode*)0;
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
    wirelessLayer->setGgid(0x0080022a);
    NetworkGame* g = networkGame;
    for (int i = 0; i < 4; i++) {
        char empty[4];
        empty[0] = 0;
        g->setPlayerName(i, empty);
        if (i < 4) {
            g->playerCars[i] = 0;
        }
    }
    networkLink->unk_00 = 0;
    menuStateSetRaceMode(menuState, 2);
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

static inline s32 get_cur_id(Menu* tree) {
    Unk_020ba574_Ptr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

struct Unk_ov003_02113700_Msg {
    u32 type;
    s32 id;
    u8 name[11];
    u32 unk_14;
};

static inline int send_cmd_u32(WirelessLayerBase* n, u32 t) {
    return n->send(&t, 4, 0);
}

static inline u32 get_8f0(NetworkGame* g, int i) {
    if (i < 4) {
        return g->playerCars[i];
    }
    return 0;
}

void NetworkLobbyScreen::updateScreen(int arg) {
    WirelessLayerBase* net = wirelessLayer;
    func_ov003_02111908(this);
    func_020d0714()->update();
    s32 btn = func_020d06f4()->update();
    if (btn != -1 && unk_FC == -1) {
        unk_FC = btn;
    }
    u32 netState = net->getState();
    bool inactive = netState == 3;
    BOOL err = net->isMultiBootChild();
    if (unk_A0.ptr != 0 && net->isParent()) {
        unk_A0->setVisible(net->getOtherPlayerCount() != 0 && net->canRequestStart() && unk_178 != 0);
    }
    switch (unk_58) {
        case 2:
            func_ov003_02113604();
            if (unk_177) {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (!inactive) {
                            return;
                        }
                        func_ov003_02112fb4();
                        if (!err && unk_FC == 1001) {
                            func_ov003_0211355c();
                            return;
                        }
                        networkGame->downloadPlay = 0;
                        wirelessLayer->end();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                    if (unk_FC == 1000 || net->getOtherPlayerCount() == 3) {
                        func_ov003_02112fb4();
                        func_ov003_02112fb4();
                        unk_E8->setVisible(0);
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
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if (func_ov003_02113050()) {
                        net->end();
                        networkGame->downloadPlay = 0;
                        wirelessLayer->end();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                        return;
                    } else if (unk_FC == 1000 || net->getOtherPlayerCount() == 3) {
                        if (net->getOtherPlayerCount() == 0) {
                            unk_FC = -1;
                        } else if (net->canRequestStart()) {
                            if (net->requestStart()) {
                                unk_177 = 1;
                                unk_178 = 0;
                                func_020d06f4()->slideOut(0xc);
                                func_020d0714()->slideOut(0xc);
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
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (inactive) {
                            func_ov003_02112fb4();
                            if (!err && unk_FC == 1001) {
                                func_ov003_0211355c();
                            } else {
                                networkGame->downloadPlay = 0;
                                wirelessLayer->end();
                                goTo(0x3c, 2, 0, 0, 1);
                            }
                        }
                    } else if (unk_FC >= 0 && unk_FC < 4) {
                        func_ov003_02112fb4();
                        func_ov003_02112fb4();
                        unk_F4->setText((const char*)unk_60);
                        unk_E8->setTextByName("NetWaitConnect");
                        unk_E8->setPos(FX32_CONST(128), FX32_CONST(50));
                        unk_F4->setVisible(1);
                        unk_FC = -1;
                        unk_177 = 0;
                        unk_104 = 180;
                        unk_58 = 4;
                    }
                }
                if (--unk_104 == 0) {
                    func_ov003_02112fb4();
                    net->end();
                    networkGame->downloadPlay = 0;
                    wirelessLayer->end();
                    goTo(0x3c, 2, 0, 0, 1);
                    return;
                }
            } else {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    func_ov003_021130d4();
                    if (unk_FC == 1000) {
                        unk_FC = get_cur_id(func_020d06f4().ptr);
                    }
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                        return;
                    } else if (unk_FC >= 0 && unk_FC < 4) {
                        net->getParentName(unk_17C[unk_FC], (char*)unk_60, 0x40);
                        func_020b0750((char*)unk_60);
                        if (net->selectParent(unk_17C[unk_FC])) {
                            unk_177 = 1;
                            func_020d06f4()->slideOut(0xc);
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
                BOOL anim = func_020d06f4()->root->isAnyMoving();
                if (!anim) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (inactive) {
                            func_ov003_02112fb4();
                            if (!unk_176 && unk_FC == 1001) {
                                func_ov003_0211355c();
                            } else {
                                networkGame->downloadPlay = 0;
                                wirelessLayer->end();
                                goTo(0x3c, 2, 0, 0, 1);
                            }
                        }
                    } else if (netState == 1) {
                        int aid = net->getLocalPlayer();
                        NetworkGame* g = networkGame;
                        SaveTables* save = saveTables;
                        if (err) {
                            Profile* prof = (Profile*)save->tables[save->profile * 3].table;
                            profileSetCarSkin(prof, 0, wirelessLayer->getLocalPlayer());
                        }
                        g->setLocalPlayer(aid);
                        g->setPlayerName(aid, ((Profile*)save->tables[save->profile * 3].table)->name);
                        u32 val = profileGetCarSkins((Profile*)save->tables[save->profile * 3].table);
                        if (aid < 4) {
                            g->playerCars[aid] = val;
                        }
                        NetworkGame* g2 = networkGame;
                        const char* pname = g2->getPlayerName(aid)->unk_00;
                        Unk_ov003_02113700_Msg msg;
                        msg.type = 3;
                        msg.id = aid;
                        msg.unk_14 = get_8f0(g2, aid);
                        memcpy(msg.name, pname, 10);
                        msg.name[10] = 0;
                        wirelessLayer->send(&msg, 0x18, 0);
                        func_ov003_02112fb4();
                        func_ov003_02112fb4();
                        unk_E8->setVisible(1);
                        unk_E8->setPos(FX32_CONST(128), FX32_CONST(50));
                        unk_F4->setText((const char*)unk_60);
                        unk_E8->setTextByName("NetWaitStart");
                        unk_F4->setVisible(1);
                        unk_FC = -1;
                        unk_177 = 0;
                        unk_58 = 5;
                    }
                }
            } else {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                    } else if (netState == 1) {
                        unk_177 = 1;
                    }
                }
            }
            if (--unk_104 == 0) {
                func_ov003_02112fb4();
                net->end();
                networkGame->downloadPlay = 0;
                wirelessLayer->end();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 5:
            if (unk_177) {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if (((!err && unk_FC == 1001) || inactive) && inactive) {
                        func_ov003_02112fb4();
                        if (!unk_176 && unk_FC == 1001) {
                            func_ov003_0211355c();
                            return;
                        }
                        networkGame->downloadPlay = 0;
                        wirelessLayer->end();
                        goTo(0x3c, 2, 0, 0, 1);
                        return;
                    }
                }
            } else {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                        return;
                    }
                    func_ov003_02113604();
                    return;
                }
            }
            break;
        case 6:
            if (unk_177) {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if (((!err && unk_FC == 1001) || inactive) && inactive) {
                        func_ov003_02112fb4();
                        if (!unk_176 && unk_FC == 1001) {
                            func_ov003_0211355c();
                        } else {
                            networkGame->downloadPlay = 0;
                            wirelessLayer->end();
                            goTo(0x3c, 2, 0, 0, 1);
                        }
                    }
                }
            } else {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                    } else if (net->isReadyToStart()) {
                        if (!unk_176) {
                            net->updateGameInfo(1);
                        }
                        net->refuseChildren();
                        NetworkGame* g = networkGame;
                        g->setLocalPlayer(net->getLocalPlayer());
                        unk_58 = 7;
                        unk_104 = 180;
                    }
                }
            }
            if (--unk_104 == 0) {
                func_ov003_02112fb4();
                net->end();
                networkGame->downloadPlay = 0;
                wirelessLayer->end();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 7:
            if (unk_177) {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if (((!err && unk_FC == 1001) || inactive) && inactive) {
                        func_ov003_02112fb4();
                        if (!unk_176 && unk_FC == 1001) {
                            func_ov003_0211355c();
                        } else {
                            networkGame->downloadPlay = 0;
                            wirelessLayer->end();
                            goTo(0x3c, 2, 0, 0, 1);
                        }
                    }
                }
            } else {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                    } else {
                        func_ov003_02113604();
                        if ((unk_F8 & net->getPlayerMask()) == net->getPlayerMask()) {
                            for (u32 i = 0; i < 4; i++) {
                                if (unk_F8 & (1 << i)) {
                                    NetworkGame* g = networkGame;
                                    const char* pname = g->getPlayerName(i)->unk_00;
                                    Unk_ov003_02113700_Msg msg;
                                    msg.type = 3;
                                    msg.id = i;
                                    msg.unk_14 = get_8f0(g, i);
                                    memcpy(msg.name, pname, 10);
                                    msg.name[10] = 0;
                                    wirelessLayer->send(&msg, 0x18, 0);
                                }
                            }
                            if (send_cmd_u32(wirelessLayer, 1)) {
                                NetworkGame* g = networkGame;
                                g->setLocalPlayer(net->getLocalPlayer());
                                unk_58 = 8;
                            }
                        }
                    }
                }
            }
            if (--unk_104 == 0) {
                func_ov003_02112fb4();
                net->end();
                networkGame->downloadPlay = 0;
                wirelessLayer->end();
                goTo(0x3c, 2, 0, 0, 1);
                return;
            }
            break;
        case 8:
            if (unk_177) {
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (inactive) {
                            func_ov003_02112fb4();
                            if (!unk_176 && unk_FC == 1001) {
                                func_ov003_0211355c();
                                return;
                            }
                            networkGame->downloadPlay = 0;
                            wirelessLayer->end();
                            goTo(0x3c, 2, 0, 0, 1);
                            return;
                        }
                    } else {
                        func_ov003_02112fb4();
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
                if (!func_020d06f4()->root->isAnyMoving()) {
                    if ((!err && unk_FC == 1001) || inactive) {
                        if (unk_FC == 1001) {
                            net->end();
                        }
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
                        func_020d0714()->slideOut(0xc);
                        return;
                    } else if (net->getPendingSendCount() == 0) {
                        unk_177 = 1;
                        func_020d06f4()->slideOut(0xc);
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
    while ((msg = (Unk_ov003_02113604_Msg*)wirelessLayer->receive(&aid)) != NULL) {
        switch (msg->type) {
            case 1:
                unk_177 = 1;
                func_020d06f4()->slideOut(0xc);
                func_020d0714()->slideOut(0xc);
                unk_58 = 8;
                done = 1;
                break;
            case 3: {
                unk_F8 |= 1 << msg->id;
                NetworkGame* g = networkGame;
                g->setPlayerName(msg->id, msg->name);
                u32 v = msg->unk_14;
                if (msg->id < 4) {
                    g->playerCars[msg->id] = v;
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
void NetworkLobbyScreen::func_ov003_0211355c() {
    NetworkGame* g = networkGame;
    g->downloadPlay = 0;
    g->inNetworkGame = 0;
    if (wirelessLayer->isMultiBootChild() && wirelessLayer->getState() == 3) {
        networkLink->end(0);
        goTo(0x3c, 2, 0, 0, 1);
    } else {
        wirelessLayer->end();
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
    NetworkGame* g = networkGame;
    g->setLocalPlayer(0);
    g->setPlayerName(0, ((Profile*)save->tables[save->profile * 3].table)->name);
    g->playerCars[0] = profileGetCarSkins((Profile*)save->tables[save->profile * 3].table);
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
    unk_F8 = 1;
    g->downloadPlay = unk_176;
    unk_FC = -1;
    unk_177 = 0;
    unk_32 = 1;
    unk_58 = 2;
    func_ov003_02112fb4();
    unk_A4->setVisible(1);
    unk_E8->setVisible(1);
    for (int i = 0; i < 4; i++) {
        unk_D8[i]->setVisible(1);
    }
    unk_D8[0]->setText(((Profile*)save->tables[save->profile * 3].table)->name);
}

void NetworkLobbyScreen::func_ov003_02113368(BOOL dlPlay) {
    SaveTables* save = saveTables;
    func_ov003_021132a4();
    // REVISIT: assigned twice so the profile name is computed before the stack arguments (NULL, 0) are stored.
    const char* name = (const char*)save;
    name += (save->profile * 3) << 4;
    name = (*(Profile* const*)(name + 4))->name;
    wirelessLayer->startChild(dlPlay, 3, name, NULL, 0);
    unk_176 = dlPlay;
    networkGame->downloadPlay = unk_176;
    func_ov003_02112fb4();
    unk_A4->setVisible(1);
    if (!wirelessLayer->shouldRejoinParent()) {
        unk_EC->setVisible(1);
    }
    unk_32 = 1;
    unk_FC = -1;
    unk_177 = 0;
    unk_104 = 180;
    unk_58 = 3;
    if (wirelessLayer->shouldRejoinParent()) {
        unk_58 = 4;
    }
}

// REVISIT: dont_inline keeps it a call in 0x02113368 and 0x02113428, as in the ROM.
#pragma dont_inline on
static void func_ov003_021132a4() {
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

void NetworkLobbyScreen::func_ov003_021130d4() {
    WirelessLayerBase* net = wirelessLayer;
    s32 curId = get_cur_id(func_020d06f4().ptr);
    u8 hasSel = 0;
    int shown = 0;
    for (int i = 0; i < 4; i++) {
        unk_A8[i]->setVisible(0);
        unk_A8[i]->inputEnabled = 0;
        unk_C8[i]->setText("");
        unk_17C[i] = -1;
    }
    for (u32 i = 0; i < net->vf32(); i++) {
        if (shown == 4) {
            break;
        }
        char name[64];
        if (net->getParentName(i, name, 64)) {
            func_020b0750(name);
            unk_C8[shown]->setText(name);
            unk_A8[shown]->setVisible(1);
            unk_A8[shown]->inputEnabled = 1;
            if (shown == curId) {
                hasSel = 1;
            }
            unk_17C[shown] = i;
            shown++;
        }
    }
    if (curId >= shown) {
        func_020d06f4()->selectNode(unk_A8[0]);
    }
    unk_F0->setVisible(shown == 0);
    unk_EC->setVisible(shown != 0);
    unk_A0->setVisible(hasSel);
}

#pragma auto_inline off
BOOL NetworkLobbyScreen::func_ov003_02113050() {
    WirelessLayerBase* net = wirelessLayer;
    BOOL left = 0;
    for (u32 i = 1; i < 4; i++) {
        char name[64];
        name[0] = 0;
        if (net->getParentName(i, name, 64)) {
            unk_174 |= 1 << i;
        } else {
            if (unk_174 & (1 << i)) {
                left = 1;
            }
        }
        func_020b0750(name);
        unk_D8[i]->setText(name);
    }
    return left;
}
#pragma auto_inline reset

void NetworkLobbyScreen::func_ov003_02112fb4() {
    unk_A0->setVisible(0);
    unk_A4->setVisible(0);
    unk_E8->setVisible(0);
    unk_F4->setVisible(0);
    unk_EC->setVisible(0);
    unk_F0->setVisible(0);
    for (int i = 0; i < 4; i++) {
        unk_A8[i]->setVisible(0);
        unk_A8[i]->inputEnabled = 0;
        unk_C8[i]->setVisible(0);
    }
    for (int i = 0; i < 4; i++) {
        unk_D8[i]->setVisible(0);
    }
}




