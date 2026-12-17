// Overlay 3, 0x0210844c..0x02109098 (.text), 0x021238a0..0x02123984 (.data), 0x02126e0c..0x02126e10 (.bss): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The send track screen's sending side: SendTrackScreen (index 0x46), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). vf3 makes the wireless layer (wirelessLayer) offer the track chosen in the share host
// menu (data_ov003_02126e0c, src/unk_ov003_0210c0b0.cpp) as a game (offerTrack); a client that connects (state
// 4) is sent the track in 0x100-byte pieces (sendTrackPieces, message 0x14) until it answers (message 0x15), then
// "NetShareComplete". The receiving side is src/unk_ov003_02106f30.cpp.
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0210844c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "unk_0203ff90.h"
#include "unk_0208a960.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020f35ec.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeAButton(UiSpriteTable* p, u32 kind);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);
void saveScreenShowResult(s32 error, int b, int c, int d);
}

// ---- the unit ----

// A piece of the track (message 0x14): the track's size, the piece's number (low byte) and the sender's (high byte).
// REVISIT: as Unk_ov003_021083cc_Msg in src/unk_ov003_02106f30.cpp.
struct Unk_ov003_02109074_Msg {
    s32 unk_00;  // 0x14
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
    u8 unk_09[0x100];
};

// What the game offers (the wireless layer's startParent): the player's name and a flag.
// REVISIT: the receiving side reads it as 14 bytes (Unk_ov003_021083cc_Info).
struct Unk_ov003_02109074_Info {
    char unk_00[11];
    u8 unk_0B;
    u8 unk_0C[2];
};

// EVIDENCE: SendTrackScreen: screen 0x46, the share menu's "ButtonSend": top "Frontend/Screen/SendTrackTopBG",
//   offers the track chosen in ShareHostScreen and sends it in 0x100-byte pieces (message 0x14),
//   "NetShareActive"/"NetShareComplete". Was Unk_ov003_02109074.
struct SendTrackScreen : FrontEndScreen {
    s32 unk_58;                    // 0 no track, 3 waiting for a client, 4 connecting, 5 sending, 6 done
    s32 unk_5C;                    // the key (1000, 1001), -1: none
    u8 unk_60;                     // leaving (waits for the trees to stop moving)
    Unk_Ptr<MenuNode> unk_64;  // the back button
    Unk_Ptr<MenuNode> unk_68;
    Unk_Ptr<TextNode> unk_6C;  // "NetShareHostNone" / "NetShareActive" / "NetShareComplete"
    Unk_Ptr<TextNode> unk_70;  // "NetShareWaitClients"
    s32 unk_74;                    // the next piece (twice each, 0..15)
    s32 unk_78;                    // the sender's number in the pieces
    s32 unk_7C;                    // frames left to connect
    u32 unk_80;                    // a bit per player that has answered
    s32 unk_84;
    u16 unk_88;

    SendTrackScreen();
    virtual ~SendTrackScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL sendTrackPieces();
    void offerTrack();
};

// the share host menu's record (the track to send)
s32 data_ov003_02126e0c;

SendTrackScreen::SendTrackScreen() : FrontEndScreen(0x46), unk_7C(0) {}

SendTrackScreen::~SendTrackScreen() {}

void SendTrackScreen::enter(int arg) {
    int has = savedTracks->savedCount();
    if (has != 0 && arg != 0x48) {
        stateMachine->setNextState(0x48);
        return;
    }
    FrontEndScreen::enter(arg);
    unk_30 = 0;
    unk_31 = 1;
    unk_32 = 0;
    unk_60 = 0;
    unk_5C = -1;
    unk_7C = 0;
    unk_80 = 1;
    unk_84 = -1;
    unk_88 = 0;
    wirelessLayer->setGgid(0x0080022b);
    NetworkGame* s = networkGame;
    for (int i = 0; i < 4; i++) {
        char name[8];
        name[0] = 0;
        s->setPlayerName(i, name);
    }
    if (has == 0) {
        unk_64->setVisible(0);
        unk_58 = 0;
        unk_6C->setTextByName("NetShareHostNone");
        return;
    }
    offerTrack();
}

void SendTrackScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
    unk_70 = (TextNode*)0;
    unk_6C = (TextNode*)0;
    unk_64 = (MenuNode*)0;
    unk_68 = (MenuNode*)0;
}

void SendTrackScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    UiFactory* m = uiFactory;
    unk_2F = 1;
    unk_30 = 1;
    unk_30 = 0;
    a.ptr->addNode(makeFittedTextByName(uiSpriteTable, "NetShareHostTitle"));
    unk_64 = makeAButton(uiSpriteTable, 0x17);
    b.ptr->addNode(unk_64);
    unk_68 = makeBButton(uiSpriteTable, 0x19);
    b.ptr->addNode(unk_68);
    unk_70 = makeTextByName(m, "NetShareWaitClients", FX32_CONST(128), FX32_CONST(84), 1, 1, 0, FX32_CONST(252));
    unk_70->setVisible(0);
    b.ptr->addNode(func_0208f868(unk_70.ptr));
    unk_6C = makeTextByName(m, "", FX32_CONST(128), FX32_CONST(84), 1, 1, 0, FX32_CONST(252));
    b.ptr->addNode(func_0208f868(unk_6C.ptr));
}

static void Unk_ov003_0210844c_done(SendTrackScreen* s);

void SendTrackScreen::updateScreen(int arg) {
    WirelessLayerBase* w = wirelessLayer;
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (key != -1 && unk_5C == -1) {
        unk_5C = key;
    }
    u32 st = w->getState();
    BOOL lost = st == 3;
    switch (unk_58) {
    case 0:
        if (unk_60 != 0) {
            if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                goTo(0x38, 0, 0, 0, 1);
                return;
            }
        } else if (unk_5C == 1001) {
            unk_60 = 1;
            getItemMenu()->slideOut(0xc);
            getTitleMenu()->slideOut(0xc);
        }
        break;
    case 3:
        if (lost) {
            wirelessLayer->end();
            goTo(0x3c, 2, 0, 0, 1);
            return;
        }
        if (unk_60 != 0) {
            if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                if (unk_5C == 1001) {
                    goTo(0x38, 0, 0, 0, 1);
                    return;
                }
                unk_70->setVisible(0);
                unk_5C = -1;
                unk_60 = 0;
                unk_7C = 180;
                unk_58 = 4;
                return;
            }
        } else {
            WirelessLayerBase* v = wirelessLayer;
            if (unk_5C == 1001) {
                v->end();
                unk_60 = 1;
                return;
            }
            if (v->getOtherPlayerCount() && v->canRequestStart()) {
                if (v->requestStart()) {
                    unk_60 = 1;
                    return;
                }
                unk_5C = -1;
                return;
            }
        }
        break;
    case 4:
        if (w->isReadyToStart()) {
            w->updateGameInfo(1);
            w->refuseChildren();
            s32 n = unk_84;
            unk_64->setVisible(0);
            unk_70->setVisible(0);
            unk_6C->setVisible(1);
            unk_6C->setTextByName("NetShareActive");
            unk_74 = 0;
            unk_80 = 1;
            unk_78 = n;
            unk_60 = 0;
            unk_5C = -1;
            unk_58 = 5;
        }
        unk_7C--;
        if (unk_7C == 0) {
            wirelessLayer->end();
            goTo(0x3c, 2, 0, 0, 1);
            return;
        }
        break;
    case 5:
        if (unk_60 != 0) {
            if (lost) {
                if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                    goTo(0x38, 0, 0, 0, 1);
                    return;
                }
            }
        } else {
            if (unk_5C == 1001) {
                unk_60 = 1;
                getItemMenu()->slideOut(0xc);
                getTitleMenu()->slideOut(0xc);
                w->end();
                return;
            }
            if (sendTrackPieces()) {
                Unk_ov003_0210844c_done(this);
                return;
            }
            if (lost) {
                w->end();
                goTo(0x3c, 0, 0, 0, 1);
                return;
            }
        }
        break;
    case 6:
        if (key == 1000) {
            goTo(0x38, 0, 0, 0, 1);
        }
        break;
    }
}

// Offers the track as a game: the player's name to the network game's state and the wireless layer.
// EVIDENCE: as above: startParent with the player's name and the chosen saved track's name as user data. Was
//   func_02108580.
void SendTrackScreen::offerTrack() {
    SaveTables* q = saveTables;
    const char* name = ((Profile*)q->tables[q->profile * 3].table)->name;
    NetworkGame* s = networkGame;
    s->setLocalPlayer(0);
    s->setPlayerName(0, name);
    WirelessLayerBase* w = wirelessLayer;
    s32 rec = data_ov003_02126e0c;
    Unk_ov003_02109074_Info info;
    TrackInfo d;
    savedTracks->getInfo(rec, &d);
    memcpy(info.unk_00, d.trackName, sizeof(info.unk_00));
    info.unk_0B = 1;
    w->startParent(0, 0, name, &info, 0xe);
    unk_70->setVisible(1);
    unk_64->setVisible(0);
    unk_32 = 1;
    unk_5C = -1;
    unk_60 = 0;
    unk_30 = 1;
    unk_58 = 3;
}

// Sends the next piece of the track (each twice; message 0x14) and takes the answers (message 0x15). TRUE when the
// network layer says all have answered. A save error leaves for the error screen.
// EVIDENCE: as above (savedTracks->readTrack, message 0x14 with the piece number, answers 0x15). Was func_02108464.
BOOL SendTrackScreen::sendTrackPieces() {
    u16 size = 0;
    u16 got;
    s32 error;
    u32 from;
    Unk_ov003_02109074_Msg msg;
    u8* data = savedTracks->readTrack(data_ov003_02126e0c, &size, &error);
    if (error != 0) {
        networkLink->end(0);
        saveScreenShowResult(error, 1, 5, 3);
        return FALSE;
    }
    int n = size - (unk_74 >> 1) * 0x100;
    if (n < 0) {
        n = 0;
    }
    if (n > 0x100) {
        n = 0x100;
    }
    msg.unk_00 = 0x14;
    if ((unk_74 & 1) == 0) {
        msg.unk_04 = size;
        msg.unk_08 = 0;
        msg.unk_06 = (unk_74 >> 1) | (unk_78 << 8);
        if (n != 0) {
            memcpy(msg.unk_09, data + (unk_74 >> 1) * 0x100, n);
        }
        networkLink->send(&msg, sizeof(msg), 0);
    }
    unk_74++;
    if (unk_74 > 15) {
        unk_74 = 0;
    }
    s32* ans;
    // REVISIT: the size is a u16 here (sp+2), as it is passed.
    while ((ans = (s32*)networkLink->receive(&from, (u32*)&got)) != 0) {
        if (*ans == 0x15) {
            unk_80 |= 1 << from;
        }
        networkLink->release();
    }
    if (networkLink->getPlayerMask() == 1) {
        return TRUE;
    }
    return FALSE;
}

// The track is sent: shows "NetShareComplete" and the back button.
// REVISIT: vf7's block, defined last so that its string is pooled first (as the ROM has it); inlined into vf7.
static void Unk_ov003_0210844c_done(SendTrackScreen* s) {
    s->unk_30 = 0;
    s->unk_32 = 0;
    wirelessLayer->end();
    s->unk_6C->setTextByName("NetShareComplete");
    s->unk_5C = -1;
    s->unk_58 = 6;
    s->unk_64->setVisible(1);
    s->unk_68->setVisible(0);
}

#include <nitro/code32.h>

inline const char* SendTrackScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* SendTrackScreen::topScreenBackground() {
    return "Frontend/Screen/SendTrackTopBG";
}

#include <nitro/codereset.h>
