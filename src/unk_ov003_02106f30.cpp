// Overlay 3, 0x02106f30..0x0210844c (.text), 0x021237b0..0x021238a0 (.data), 0x02126e08..0x02126e0c (.bss): one
// translation unit, Thumb code but the copy of vf10 (ARM).
//
// The send track screen's receiving side: ReceiveTrackScreen (index 0x47), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Its vf8 lists up to four games the wireless layer (wirelessLayer) finds (unk_C0, the
// texts unk_D0 "<name> - <player>"); choosing one connects to it (state 1, "NetShareClientWait" until the host
// answers or 180 frames pass), then the track comes in 0x100-byte pieces (receiveTrackPieces, message 0x14; message 0x15
// answers when all eight are in) and goes to the name entry (0x4a) or, if a record of that name is there, is saved
// (vf7, unk_109). Without room for another track it only shows "NetShareClientNoSpace".
// The object starts with the copy of vf10 (ARM), then its Thumb functions in the reverse of their order here.
// (0x02106eec, before it, is the object before's: a template copy only 0x02105194..0x02106eec calls.)
// See docs/2026-12-10_object_ov003_02106f30_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#include "unk_0208a960.h"
#include "unk_020416bc.h"
#include "unk_02042600.h"
#include "unk_020f35ec.h"
#include "unk_020ffc44.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the name entry screen (src/unk_020d2f14.cpp); only its static functions are used here.
struct ShareNameEntryScreen {
    static BOOL isNameFree(const char* name);
    static u8 wasNameRejected();
    static char* getEnteredName();
    static void setEnteredName(const char* name);
};

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeAButton(UiSpriteTable* p, u32 kind);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
TextNode* makeTextByName(UiFactory* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeButton(UiFactory* m, u32 kind, u32 id, u32 keys, const Unk_Vec2& pos);
MenuNode* makeEntryNode(UiFactory* m, u32 kind, const Unk_Vec2& pos);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);
void keyboardFilterText(char* s);
void saveScreenStart(int a, int b, int c, int d);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void frontEndCyclePalette(FrontEndScreen* p);
}

// ---- the unit ----

// A piece of the track (message 0x14): its size in all, and its number (low byte) and the sender's (high byte).
// REVISIT: only the fields read here.
struct Unk_ov003_021083cc_Msg {
    s32 unk_00;  // 0x14
    u16 unk_04;
    u16 unk_06;
    u8 unk_08;
    u8 unk_09[0x100];
};

// The answer when all eight pieces are in (message 0x15).
struct Unk_ov003_021083cc_Ack {
    s32 unk_00;
    u16 unk_04;
};

// A player's name (as Profile::name).
struct Unk_ov003_021083cc_Name {
    char unk_00[11];
};

// REVISIT: what the wireless layer's getParentUserData gives for a game; only its first 14 bytes are copied (as one), the
// player's name first.
struct Unk_ov003_021083cc_Info {
    char unk_00[14];
};

// EVIDENCE: ReceiveTrackScreen: screen 0x47, the share menu's "ButtonReceive": top
//   "Frontend/Screen/SendTrackTopBG", finds the hosts ("%s - %s"), "NetShareClientWait", receives the track in
//   0x100-byte pieces (message 0x14), "NetShareClientNoSpace". Was Unk_ov003_021083cc.
struct ReceiveTrackScreen : FrontEndScreen {
    s32 unk_58;   // 0 choosing a game, 1 connecting, 2 receiving, 3 no room
    s32 unk_5C;   // the key (1000, 1001) or the game chosen (-1: none)
    u8 unk_60;    // done (waits for the trees to stop moving)
    char unk_61[0x40];                     // the game's name (vf35)
    Unk_ov003_021083cc_Name unk_A1;        // its player's name
    u8 unk_AC[0xb4 - 0xac];                // REVISIT: not used here
    Unk_Ptr<MenuNode> unk_B4;          // the back button
    Unk_Ptr<TextNode> unk_B8;          // the waiting text
    Unk_Ptr<TextNode> unk_BC;          // "NetShareClientWait" / "NetShareClientNoSpace"
    Unk_Ptr<MenuNode> unk_C0[4];       // the games' buttons
    Unk_Ptr<TextNode> unk_D0[4];       // and their texts
    Unk_Ptr<TextNode> unk_E0;          // "NetChooseGameData"
    Unk_Ptr<TextNode> unk_E4;          // "NetWaitChoose"
    u8* unk_E8;                            // the track (0x800 bytes)
    s32 unk_EC;                            // the sender of the pieces
    u32 unk_F0;                            // a bit per piece received
    u32 unk_F4;                            // the track's size
    s32 unk_F8;
    s32 unk_FC;
    s32 unk_100;                           // frames left to connect
    s32 unk_104;                           // how many times all pieces were in
    u8 unk_108;                            // the connection was lost
    u8 unk_109;                            // a record of the name is there: save when the fade ends
    u32 unk_10C[4];                        // the wireless layer's index of each game listed

    ReceiveTrackScreen();
    virtual ~ReceiveTrackScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL receiveTrackPieces();
    void listGames();
    void waitForHost();
    void startSearch();
};

// the number of times the games were listed
static s32 data_ov003_02126e08;

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/unk_ov003_0210435c.cpp; its real form is not known.
static inline s32 Unk_ov003_02106f30_id(Menu* tree) {
    Unk_020ba574_Ptr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

ReceiveTrackScreen::ReceiveTrackScreen() : FrontEndScreen(0x47), unk_E8(0), unk_100(0) {}

ReceiveTrackScreen::~ReceiveTrackScreen() {}

void ReceiveTrackScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    if (arg == 0x4a) {
        if (!ShareNameEntryScreen::wasNameRejected()) {
            SavedTracks* s = savedTracks;
            s->setPackedTrackName(unk_E8, (const u8*)ShareNameEntryScreen::getEnteredName());
            s = savedTracks;
            s->storeTrack(s->savedCount(), unk_F4, unk_E8);
            saveScreenStart(0x38, 2, 1, 3);
            return;
        }
    } else {
        wirelessLayer->setGgid(0x0080022b);
        networkLink->unk_00 = 0;
        startSearch();
    }
    unk_109 = 0;
    unk_60 = 0;
    unk_108 = 0;
    unk_5C = -1;
    unk_100 = 0;
    unk_EC = 0;
    unk_F0 = 0;
    unk_104 = 0;
    unk_FC = 0;
    unk_E8 = new u8[0x800];
}

void ReceiveTrackScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
    if (arg != 0x4a) {
        delete[] unk_E8;
        unk_E8 = 0;
    }
    unk_E0 = (TextNode*)0;
    unk_E4 = (TextNode*)0;
    unk_BC = (TextNode*)0;
    unk_B8 = (TextNode*)0;
    unk_B4 = (MenuNode*)0;
    for (int i = 0; i < 4; i++) {
        unk_C0[i] = (MenuNode*)0;
        unk_D0[i] = (TextNode*)0;
    }
}

void ReceiveTrackScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    UiFactory* m = uiFactory;
    a.ptr->addNode(makeFittedTextByName(uiSpriteTable, "NetShareClientTitle"));
    unk_B4 = makeAButton(uiSpriteTable, 0x17);
    b.ptr->addNode(unk_B4);
    if (!savedTracks->hasFreeSlot()) {
        unk_BC = makeTextByName(m, "NetShareClientNoSpace", FX32_CONST(128), FX32_CONST(80), 1, 1, 0, FX32_CONST(252));
        b.ptr->addNode(func_0208f868(unk_BC.ptr));
        return;
    }
    unk_2F = 1;
    unk_30 = 1;
    unk_31 = 1;
    unk_32 = 0;
    b.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    unk_E0 = makeTextByName(m, "NetChooseGameData", FX32_CONST(128), FX32_CONST(22), 1, 1, 0, FX32_CONST(252));
    unk_E0->setVisible(0);
    b.ptr->addNode(func_0208f868(unk_E0.ptr));
    unk_E4 = makeTextByName(m, "NetWaitChoose", FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252));
    unk_E4->setVisible(0);
    b.ptr->addNode(func_0208f868(unk_E4.ptr));
    unk_BC = makeTextByName(m, "NetShareClientWait", FX32_CONST(128), FX32_CONST(20), 1, 1, 0, FX32_CONST(252));
    unk_BC->setVisible(0);
    b.ptr->addNode(func_0208f868(unk_BC.ptr));
    unk_B8 = makeTextByName(m, "", FX32_CONST(128), FX32_CONST(84), 1, 1, 0, FX32_CONST(252));
    b.ptr->addNode(func_0208f868(unk_B8.ptr));
    for (int i = 0; i < 4; i++) {
        Unk_Vec2 pos(FX32_CONST(72), FX32_CONST(34) + i * FX32_CONST(28));
        unk_C0[i] = makeButton(uiFactory, 0, i, 0, pos);
        MenuNode* c = unk_C0[i].ptr;
        c->size.x = FX32_CONST(232);
        c->size.y = FX32_CONST(16);
        unk_D0[i] = makeTextByName(m, "", FX32_CONST(56), FX32_CONST(12), 0, 1, 1, FX32_CONST(252));
        unk_C0[i]->addChild(func_0208f868(unk_D0[i].ptr));
        unk_C0[i]->addChild(makeEntryNode(m, 0x82, Unk_Vec2(-0x33fff, FX32_CONST(4))));
        unk_C0[i]->addChild(makeEntryNode(m, 0x83, Unk_Vec2(FX32_CONST(140), FX32_CONST(4))));
        unk_C0[i]->setVisible(0);
        unk_C0[i]->inputEnabled = 0;
        b.ptr->addNode(unk_C0[i]);
    }
}

const char* ReceiveTrackScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

static void Unk_ov003_02106f30_wait(ReceiveTrackScreen* s);

void ReceiveTrackScreen::updateScreen(int arg) {
    WirelessLayerBase* w = wirelessLayer;
    frontEndCyclePalette(this);
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (key != -1 && unk_5C == -1) {
        unk_5C = key;
    }
    if (unk_108 != 0) {
        return;
    }
    if (unk_109 != 0 && brightnessFade->fading == 0) {
        SavedTracks* s = savedTracks;
        s->storeTrack(s->savedCount(), unk_F4, unk_E8);
        saveScreenStart(0x38, 2, 1, 3);
        return;
    }
    u32 st = w->getState();
    BOOL lost = st == 3;
    switch (unk_58) {
    case 3:
        if (unk_5C == 1000) {
            goTo(0x38, 2, 0, 0, 1);
            return;
        }
        break;
    case 0:
        if (lost) {
            wirelessLayer->end();
            goTo(0x3c, 2, 0, 0, 1);
            return;
        }
        if (unk_60 != 0) {
            if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                if (unk_5C == 1001) {
                    goTo(0x38, 2, 0, 0, 1);
                    return;
                }
                waitForHost();
                return;
            }
        } else {
            listGames();
            if (unk_5C == 1000) {
                unk_5C = Unk_ov003_02106f30_id(getItemMenu().ptr);
            }
            if (key == 1001) {
                w->end();
                unk_60 = 1;
                unk_5C = 1001;
                return;
            }
            if (unk_5C >= 0 && unk_5C < 4) {
                s32 i = Unk_ov003_02106f30_id(getItemMenu().ptr);
                if (w->getParentName(unk_10C[i], unk_61, 0x40)) {
                    Unk_ov003_021083cc_Info info;
                    u8 data[0x40];
                    keyboardFilterText(unk_61);
                    w->getParentUserData(unk_10C[i], data, 0x40);
                    memcpy(&info, data, sizeof(info));
                    memcpy(&unk_A1, &info, sizeof(unk_A1));
                    if (w->selectParent(unk_10C[i])) {
                        unk_60 = 1;
                    }
                }
                unk_5C = -1;
                return;
            }
        }
        break;
    case 1:
        if (st == 1) {
            Unk_ov003_02106f30_wait(this);
        }
        unk_100--;
        if (unk_100 == 0 || lost) {
            wirelessLayer->end();
            goTo(0x3c, 2, 0, 0, 1);
            return;
        }
        break;
    case 2:
        if (unk_60 != 0) {
            if (lost) {
                if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                    startSearch();
                    return;
                }
            }
        } else {
            if (unk_5C == 1001) {
                unk_B8->setTextByName("");
                w->end();
                unk_60 = 1;
                return;
            }
            if (receiveTrackPieces()) {
                unk_30 = 0;
                wirelessLayer->end();
                if (ShareNameEntryScreen::isNameFree(unk_A1.unk_00)) {
                    unk_109 = 1;
                    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
                    return;
                }
                ShareNameEntryScreen::setEnteredName(unk_A1.unk_00);
                goTo(0x4a, 2, 0, 0, 1);
            }
        }
        break;
    }
}

// Back to the list of games: connects again (vf8's ggid is the wireless layer's), or with no room says so (3).
// EVIDENCE: without a free saved-track slot goes to state 3 ("NetShareClientNoSpace"); else starts looking for
//   games (wirelessLayer->startChild with the player's name) and empties the list. Was func_021072f8.
void ReceiveTrackScreen::startSearch() {
    if (!savedTracks->hasFreeSlot()) {
        unk_58 = 3;
        return;
    }
    SaveTables* q = saveTables;
    wirelessLayer->startChild(0, 0, ((Profile*)q->tables[q->profile * 3].table)->name, 0, 0);
    for (int i = 0; i < 4; i++) {
        unk_C0[i]->setVisible(0);
        unk_C0[i]->inputEnabled = 0;
        unk_D0[i]->setTextByName("");
    }
    unk_BC->setVisible(0);
    unk_E0->setVisible(0);
    unk_E4->setVisible(0);
    unk_30 = 1;
    unk_32 = 1;
    unk_5C = -1;
    unk_60 = 0;
    unk_58 = 0;
}

// The game was chosen: hides the list and waits for the host (180 frames).
// EVIDENCE: see the line above (state 1, 180 frames). Was func_02107268.
void ReceiveTrackScreen::waitForHost() {
    unk_E0->setVisible(0);
    unk_E4->setVisible(0);
    unk_B8->setVisible(0);
    unk_BC->setVisible(0);
    unk_B4->setVisible(0);
    for (int i = 0; i < 4; i++) {
        unk_C0[i]->inputEnabled = 0;
        unk_C0[i]->setVisible(0);
    }
    unk_5C = -1;
    unk_60 = 0;
    unk_EC = 0;
    unk_F0 = 0;
    unk_100 = 180;
    unk_58 = 1;
}

// Lists the games the wireless layer finds (at most four), each as "<game> - <player>".
// EVIDENCE: see the line above (getParentName / getParentUserData, "%s - %s"). Was func_02107044.
void ReceiveTrackScreen::listGames() {
    WirelessLayerBase* w = wirelessLayer;
    s32 sel = Unk_ov003_02106f30_id(getItemMenu().ptr);
    u8 found = FALSE;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        unk_C0[i]->setVisible(found);
        unk_C0[i]->inputEnabled = found;
        unk_D0[i]->setText("");
        unk_10C[i] = -1;
    }
    for (u32 j = 0; j < w->vf32(); j++) {
        char name[0x40];
        if (n == 4) {
            break;
        }
        if (w->getParentName(j, name, 0x40)) {
            Unk_ov003_021083cc_Info info;
            char text[0x40];
            u8 data[0x40];
            keyboardFilterText(unk_61);
            w->getParentUserData(j, data, 0x40);
            info = *(Unk_ov003_021083cc_Info*)data;
            snprintf(text, 0x40, "%s - %s", name, info.unk_00);
            unk_D0[n]->setText(text);
            unk_C0[n]->setVisible(1);
            unk_C0[n]->inputEnabled = 1;
            if (n == sel) {
                found = TRUE;
            }
            unk_10C[n] = j;
            n++;
        }
    }
    if (sel >= n) {
        getItemMenu().ptr->selectNode(unk_C0[0]);
    }
    data_ov003_02126e08++;
    unk_E4->setVisible(n == 0);
    unk_E0->setVisible(n != 0);
    unk_B4->setVisible(found);
}

// Takes the track's pieces (message 0x14) from the network layer; when all eight are in, answers (message 0x15).
// TRUE the first time all are in. A lost connection leaves for the network error screen (0x3c).
// EVIDENCE: copies each message 0x14's 0x100-byte piece into the track buffer; once all eight are in, answers
//   0x15; TRUE after the first answer; a lost link goes to 0x3c. Was func_02106f3c.
BOOL ReceiveTrackScreen::receiveTrackPieces() {
    u32 size;
    u32 from;
    Unk_ov003_021083cc_Msg* msg;
    while ((msg = (Unk_ov003_021083cc_Msg*)networkLink->receive(&from, &size)) != 0) {
        if (msg->unk_00 == 0x14) {
            s32 sender = msg->unk_06 >> 8;
            u32 piece = msg->unk_06 & 0xff;
            if (unk_EC != sender) {
                unk_F0 = 0;
            }
            unk_EC = sender;
            unk_F0 |= 1 << piece;
            unk_F4 = msg->unk_04;
            memcpy(unk_E8 + piece * 0x100, msg->unk_09, 0x100);
        }
        networkLink->release();
    }
    if (unk_F0 == 0xff) {
        Unk_ov003_021083cc_Ack ack;
        ack.unk_00 = 0x15;
        ack.unk_04 = 0xff;
        networkLink->send(&ack, 8, 0);
        unk_104++;
    } else if (!networkLink->isConnected()) {
        unk_108 = 1;
        wirelessLayer->end();
        goTo(0x3c, 2, 0, 0, 1);
    }
    if (unk_104 == 1) {
        return TRUE;
    }
    return FALSE;
}

// REVISIT: defined last so that its string is pooled first (it is inlined into vf7).
static void Unk_ov003_02106f30_wait(ReceiveTrackScreen* s) {
    s->unk_B8->setTextByName("NetShareClientWait");
    s->unk_B8->setVisible(1);
    s->unk_E0->setVisible(0);
    s->unk_E4->setVisible(0);
    s->unk_EC = 0;
    s->unk_F0 = 0;
    s->unk_104 = 0;
    s->unk_F8 = 0;
    s->unk_60 = 0;
    s->unk_5C = -1;
    s->unk_58 = 2;
}

#include <nitro/code32.h>

inline const char* ReceiveTrackScreen::topScreenBackground() {
    return "Frontend/Screen/SendTrackTopBG";
}

#include <nitro/codereset.h>
