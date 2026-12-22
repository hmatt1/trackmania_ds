// Overlay 3, 0x0210844c..0x02109098 (.text), 0x021238a0..0x02123984 (.data), 0x02126e0c..0x02126e10 (.bss): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The send track screen's sending side: SendTrackScreen (index 0x46), derived from FrontEndScreen
// (src/overlay3/front_end_screen.h). vf3 makes the wireless layer (wirelessLayer) offer the track chosen in the share host
// menu (trackToSendRecord, src/overlay3/share_host_menu.cpp) as a game (offerTrack); a client that connects (state
// 4) is sent the track in 0x100-byte pieces (sendTrackPieces, message 0x14) until it answers (message 0x15), then
// "NetShareComplete". The receiving side is src/overlay3/send_track_recv.cpp.
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0210844c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "network_game.h"
#include "menus/ui_nodes.h"
#include "network_link.h"
#include "save_tables.h"
#include "state_machine.h"
#include "wireless_layer.h"

#include <nitro/code32.h>
#include "front_end_screen.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
void saveScreenShowResult(s32 error, int b, int c, int d);
}

// ---- the unit ----

// A piece of the track (message 0x14): the track's size, the piece's number (low byte) and the sender's (high byte).
// REVISIT: as TrackDataPieceView in src/overlay3/send_track_recv.cpp.
// EVIDENCE: a view of TrackDataPiece (message 20, src/network/saved_track_transfer.cpp). Was Unk_ov003_02109074_Msg.
struct TrackDataPieceView {
    s32 type;  // See src/network/saved_track_transfer.cpp (TrackDataPiece; 20). Was unk_00.
    u16 dataSize;  // See TrackDataPiece: the track's size. Was unk_04.
    u16 index;  // See TrackDataPiece; here the piece in the low byte, the sender in the high byte. Was unk_06.
    u8 unk_08;
    u8 data[0x100];  // See TrackDataPiece. Was unk_09.
};

// What the game offers (the wireless layer's startParent): the shared track's name and a flag.
// REVISIT: the receiving side reads it as 14 bytes (ParentUserData).
// EVIDENCE: the data startParent offers (offerTrack copies TrackInfo::trackName into unk_00 and sets unk_0B to 1; the
//   player's name goes as startParent's name instead), what getParentUserData gives the children. Was Unk_ov003_02109074_Info.
struct ParentUserData {
    char unk_00[11];
    u8 unk_0B;
    u8 unk_0C[2];
};

// EVIDENCE: SendTrackScreen: screen 0x46, the share menu's "ButtonSend": top "Frontend/Screen/SendTrackTopBG",
//   offers the track chosen in ShareHostScreen and sends it in 0x100-byte pieces (message 0x14),
//   "NetShareActive"/"NetShareComplete". Was Unk_ov003_02109074.
struct SendTrackScreen : FrontEndScreen {
    // EVIDENCE: updateScreen's switch: 0 no track, 3 waiting for a client, 4 connecting, 5 sending, 6 done. Was unk_58.
    //   Session 20261217-181814: 3 (offerTrack f28360), 4 (f28886, the A), 5, 6 (f28911, "Data share complete!").
    s32 screenState;
    s32 chosenKey;  // EVIDENCE: the key (1000, 1001), -1: none, as ReceiveTrackScreen's. Was unk_5C.
    u8 done;  // EVIDENCE: leaving: updateScreen waits for the trees to stop moving. Was unk_60.
    Ptr<MenuNode> aButton;  // EVIDENCE: makeAButton (0x17). Was unk_64.
    Ptr<MenuNode> bButton;  // EVIDENCE: makeBButton (0x19). Was unk_68.
    Ptr<TextNode> statusText;  // EVIDENCE: "NetShareHostNone" / "NetShareActive" / "NetShareComplete". Was unk_6C.
    Ptr<TextNode> waitClientsText;  // EVIDENCE: "NetShareWaitClients". Was unk_70.
    s32 nextPiece;  // EVIDENCE: sendTrackPieces' next piece (twice each, 0..15; piece = nextPiece >> 1). Was unk_74.
    s32 senderId;  // EVIDENCE: the sender's number in the pieces (high byte of the message's index). Was unk_78.
    s32 connectTimer;  // EVIDENCE: frames left to connect (180). Was unk_7C.
    u32 answeredPlayers;  // EVIDENCE: a bit per player that answered a piece (message 0x15 from it, sendTrackPieces); 1 (this one) at enter and when sending starts. Was unk_80.
    s32 unk_84;  // NOTE: -1 at enter; copied to senderId when sending starts (nothing else sets it); -1 through the whole send in session 20261217-181814 (f28360..28911)
    u16 unk_88;  // NOTE: only cleared at enter (session 20261217-181814 f28360); nothing reads it.

    SendTrackScreen();
    virtual ~SendTrackScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL sendTrackPieces();
    void offerTrack();
};

// the share host menu's record (the track to send)
// EVIDENCE: ShareHostScreen::leave stores the chosen item's record; SendTrackScreen reads that track (readTrack) to
//   send. Was data_ov003_02126e0c.
s32 trackToSendRecord;

SendTrackScreen::SendTrackScreen() : FrontEndScreen(0x46), connectTimer(0) {}

SendTrackScreen::~SendTrackScreen() {}

void SendTrackScreen::enter(int prevState) {
    int has = savedTracks->savedCount();
    if (has != 0 && prevState != 0x48) {
        stateMachine->setNextState(0x48);
        return;
    }
    FrontEndScreen::enter(prevState);
    linkIconVisible = 0;
    hasWaitIcon = 1;
    waitIconVisible = 0;
    done = 0;
    chosenKey = -1;
    connectTimer = 0;
    answeredPlayers = 1;
    unk_84 = -1;
    unk_88 = 0;
    wirelessLayer->setGgid(0x0080022b);
    NetworkGame* networkGame_ = networkGame;
    for (int i = 0; i < 4; i++) {
        char name[8];
        name[0] = 0;
        networkGame_->setPlayerName(i, name);
    }
    if (has == 0) {
        aButton->setVisible(0);
        screenState = 0;
        statusText->setTextByName("NetShareHostNone");
        return;
    }
    offerTrack();
}

void SendTrackScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    waitClientsText = (TextNode*)0;
    statusText = (TextNode*)0;
    aButton = (MenuNode*)0;
    bButton = (MenuNode*)0;
}

void SendTrackScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiFactory* uiFactory_ = uiFactory;
    linkIconAlways = 1;
    linkIconVisible = 1;
    linkIconVisible = 0;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "NetShareHostTitle"));
    aButton = makeAButton(uiSpriteTable, 0x17);
    itemMenu_.ptr->addNode(aButton);
    bButton = makeBButton(uiSpriteTable, 0x19);
    itemMenu_.ptr->addNode(bButton);
    waitClientsText = makeTextByName(uiFactory_, "NetShareWaitClients", FX32_CONST(128), FX32_CONST(84), 1, 1, 0, FX32_CONST(252));
    waitClientsText->setVisible(0);
    itemMenu_.ptr->addNode(toNodePtr(waitClientsText.ptr));
    statusText = makeTextByName(uiFactory_, "", FX32_CONST(128), FX32_CONST(84), 1, 1, 0, FX32_CONST(252));
    itemMenu_.ptr->addNode(toNodePtr(statusText.ptr));
}

static void onShareComplete(SendTrackScreen* self);

void SendTrackScreen::updateScreen(int frames) {
    WirelessLayerBase* w = wirelessLayer;
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (key != -1 && chosenKey == -1) {
        chosenKey = key;
    }
    u32 st = w->getState();
    BOOL lost = st == 3;
    switch (screenState) {
    case 0:
        if (done != 0) {
            if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                goTo(0x38, 0, 0, 0, 1);
                return;
            }
        } else if (chosenKey == 1001) {
            done = 1;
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
        if (done != 0) {
            if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                if (chosenKey == 1001) {
                    goTo(0x38, 0, 0, 0, 1);
                    return;
                }
                waitClientsText->setVisible(0);
                chosenKey = -1;
                done = 0;
                connectTimer = 180;
                screenState = 4;
                return;
            }
        } else {
            WirelessLayerBase* wireless = wirelessLayer;
            if (chosenKey == 1001) {
                wireless->end();
                done = 1;
                return;
            }
            if (wireless->getOtherPlayerCount() && wireless->canRequestStart()) {
                if (wireless->requestStart()) {
                    done = 1;
                    return;
                }
                chosenKey = -1;
                return;
            }
        }
        break;
    case 4:
        if (w->isReadyToStart()) {
            w->updateGameInfo(1);
            w->refuseChildren();
            s32 n = unk_84;
            aButton->setVisible(0);
            waitClientsText->setVisible(0);
            statusText->setVisible(1);
            statusText->setTextByName("NetShareActive");
            nextPiece = 0;
            answeredPlayers = 1;
            senderId = n;
            done = 0;
            chosenKey = -1;
            screenState = 5;
        }
        connectTimer--;
        if (connectTimer == 0) {
            wirelessLayer->end();
            goTo(0x3c, 2, 0, 0, 1);
            return;
        }
        break;
    case 5:
        if (done != 0) {
            if (lost) {
                if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                    goTo(0x38, 0, 0, 0, 1);
                    return;
                }
            }
        } else {
            if (chosenKey == 1001) {
                done = 1;
                getItemMenu()->slideOut(0xc);
                getTitleMenu()->slideOut(0xc);
                w->end();
                return;
            }
            if (sendTrackPieces()) {
                onShareComplete(this);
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
    SaveTables* saveTables_ = saveTables;
    const char* name = ((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->name;
    NetworkGame* networkGame_ = networkGame;
    networkGame_->setLocalPlayer(0);
    networkGame_->setPlayerName(0, name);
    WirelessLayerBase* w = wirelessLayer;
    s32 rec = trackToSendRecord;
    ParentUserData info;
    TrackInfo trackInfo;
    savedTracks->getInfo(rec, &trackInfo);
    memcpy(info.unk_00, trackInfo.trackName, sizeof(info.unk_00));
    info.unk_0B = 1;
    w->startParent(0, 0, name, &info, 0xe);
    waitClientsText->setVisible(1);
    aButton->setVisible(0);
    waitIconVisible = 1;
    chosenKey = -1;
    done = 0;
    linkIconVisible = 1;
    screenState = 3;
}

// Sends the next piece of the track (each twice; message 0x14) and takes the answers (message 0x15). TRUE when the
// network layer says all have answered. A save error leaves for the error screen.
// EVIDENCE: as above (savedTracks->readTrack, message 0x14 with the piece number, answers 0x15). Session
//   20261217-181814 f28888..28910 (23 calls, nextPiece 0..; answeredPlayers 1 -> 3 at f28904). Was func_02108464.
BOOL SendTrackScreen::sendTrackPieces() {
    u16 size = 0;
    u16 got;
    s32 error;
    u32 from;
    TrackDataPieceView msg;
    u8* data = savedTracks->readTrack(trackToSendRecord, &size, &error);
    if (error != 0) {
        networkLink->end(0);
        saveScreenShowResult(error, 1, 5, 3);
        return FALSE;
    }
    int n = size - (nextPiece >> 1) * 0x100;
    if (n < 0) {
        n = 0;
    }
    if (n > 0x100) {
        n = 0x100;
    }
    msg.type = 0x14;
    if ((nextPiece & 1) == 0) {
        msg.dataSize = size;
        msg.unk_08 = 0;
        msg.index = (nextPiece >> 1) | (senderId << 8);
        if (n != 0) {
            memcpy(msg.data, data + (nextPiece >> 1) * 0x100, n);
        }
        networkLink->send(&msg, sizeof(msg), 0);
    }
    nextPiece++;
    if (nextPiece > 15) {
        nextPiece = 0;
    }
    s32* ans;
    // REVISIT: the size is a u16 here (sp+2), as it is passed.
    while ((ans = (s32*)networkLink->receive(&from, (u32*)&got)) != 0) {
        if (*ans == 0x15) {
            answeredPlayers |= 1 << from;
        }
        networkLink->release();
    }
    if (networkLink->getPlayerMask() == 1) {
        return TRUE;
    }
    return FALSE;
}

// The track is sent: shows "NetShareComplete" and the back button.
// REVISIT: updateScreen's block, defined last so that its string is pooled first (as the ROM has it); inlined into updateScreen.
static void onShareComplete(SendTrackScreen* self) {
    self->linkIconVisible = 0;
    self->waitIconVisible = 0;
    wirelessLayer->end();
    self->statusText->setTextByName("NetShareComplete");
    self->chosenKey = -1;
    self->screenState = 6;
    self->aButton->setVisible(1);
    self->bButton->setVisible(0);
}

#include <nitro/code32.h>

inline const char* SendTrackScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* SendTrackScreen::topScreenBackground() {
    return "Frontend/Screen/SendTrackTopBG";
}

#include <nitro/codereset.h>

