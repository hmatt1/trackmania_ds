// Overlay 3, 0x02106f30..0x0210844c (.text), 0x021237b0..0x021238a0 (.data), 0x02126e08..0x02126e0c (.bss): one
// translation unit, Thumb code but the copy of vf10 (ARM).
//
// The send track screen's receiving side: ReceiveTrackScreen (index 0x47), derived from FrontEndScreen
// (src/overlay3/front_end_screen.h). Its vf8 lists up to four games the wireless layer (wirelessLayer) finds (gameButtons, the
// texts gameTexts "<host player> - <track>"); choosing one connects to it (state 1, "NetShareClientWait" until the host
// answers or 180 frames pass), then the track comes in 0x100-byte pieces (receiveTrackPieces, message 0x14; message 0x15
// answers when all eight are in) and goes to the name entry (0x4a) or, if no saved track has that name yet, is saved
// (vf7, saveWhenFaded). Without room for another track it only shows "NetShareClientNoSpace".
// The object starts with the copy of vf10 (ARM), then its Thumb functions in the reverse of their order here.
// (0x02106eec, before it, is the object before's: a template copy only 0x02105194..0x02106eec calls.)
// See docs/2026-12-10_object_ov003_02106f30_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>

#include "menus/ui_nodes.h"
#include "network_link.h"
#include "save_tables.h"
#include "wireless_layer.h"
#include "brightness_fade.h"

#include <nitro/code32.h>
#include "front_end_screen.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the name entry screen (src/menus/share_name_entry_screen.cpp); only its static functions are used here.
struct ShareNameEntryScreen {
    static BOOL isNameFree(const char* name);
    static u8 wasNameRejected();
    static char* getEnteredName();
    static void setEnteredName(const char* name);
};

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeButton(UiFactory* self, u32 kind, u32 id, u32 keys, const FxVec2& pos);
MenuNode* makeEntryNode(UiFactory* self, u32 kind, const FxVec2& pos);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
void keyboardFilterText(char* text);
void saveScreenStart(int a, int b, int c, int d);

// NOTE: see the REVISIT at frontEndCyclePalette in src/overlay3/front_end_screen.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}

// ---- the unit ----

// A piece of the track (message 0x14): its size in all, and its number (low byte) and the sender's (high byte).
// REVISIT: only the fields read here.
// EVIDENCE: a view of TrackDataPiece (message 20, src/network/saved_track_transfer.cpp). Was Unk_ov003_021083cc_Msg.
struct TrackDataPieceView {
    s32 type;  // See src/network/saved_track_transfer.cpp (TrackDataPiece; 20). Was unk_00.
    u16 dataSize;  // See TrackDataPiece: the track's size. Was unk_04.
    u16 index;  // See TrackDataPiece; here the piece in the low byte, the sender in the high byte. Was unk_06.
    u8 unk_08;
    u8 data[0x100];  // See TrackDataPiece. Was unk_09.
};

// The answer when all eight pieces are in (message 0x15).
// EVIDENCE: a view of TrackDataAck (message 21, src/network/saved_track_transfer.cpp). Was Unk_ov003_021083cc_Ack.
struct TrackDataAckView {
    s32 type;  // See src/network/saved_track_transfer.cpp (TrackDataAck; 21). Was unk_00.
    u16 pieces;  // See TrackDataAck. Was unk_04.
};

// The shared track's name (the first 11 bytes of the host's ParentUserData).
// EVIDENCE: the sender copies TrackInfo::trackName into its ParentUserData (send_track_send.cpp offerTrack); here
//   copied as one and checked against the saved tracks' names (isNameFree). Was Unk_ov003_021083cc_Name, then
//   PlayerName.
struct SharedTrackName {
    char unk_00[11];
};

// REVISIT: what the wireless layer's getParentUserData gives for a game; only its first 14 bytes are copied (as one), the
// shared track's name first.
// EVIDENCE: what getParentUserData gives for a game (the track's name first: the sender's offerTrack copies
//   TrackInfo::trackName there). Was Unk_ov003_021083cc_Info.
struct ParentUserData {
    char unk_00[14];
};

// EVIDENCE: ReceiveTrackScreen: screen 0x47, the share menu's "ButtonReceive": top
//   "Frontend/Screen/SendTrackTopBG", finds the hosts ("%s - %s"), "NetShareClientWait", receives the track in
//   0x100-byte pieces (message 0x14), "NetShareClientNoSpace". Was Unk_ov003_021083cc.
struct ReceiveTrackScreen : FrontEndScreen {
    s32 screenState;  // EVIDENCE: updateScreen's switch: 0 choosing a game, 1 connecting, 2 receiving, 3 no room. Was unk_58.
    s32 chosenKey;  // EVIDENCE: the key (1000, 1001) or the game chosen (-1: none). Was unk_5C.
    u8 done;  // EVIDENCE: set when leaving; updateScreen then waits for the trees to stop moving. Was unk_60.
    // EVIDENCE: the chosen host player's name (wirelessLayer->getParentName; the sender's startParent passes its
    //   Profile::name). Was unk_61, then gameName.
    char hostName[0x40];
    // EVIDENCE: the shared track's name (getParentUserData; the sender puts TrackInfo::trackName there), the name the
    //   track is saved under. Was unk_A1, then hostPlayerName.
    SharedTrackName receivedTrackName;
    u8 unk_AC[0xb4 - 0xac];                // REVISIT: not used here
    Ptr<MenuNode> aButton;  // EVIDENCE: makeAButton (0x17). Was unk_B4.
    Ptr<TextNode> waitText;  // EVIDENCE: the waiting text ("NetShareClientWait" once a game is chosen). Was unk_B8.
    Ptr<TextNode> statusText;  // EVIDENCE: "NetShareClientWait" / "NetShareClientNoSpace". Was unk_BC.
    Ptr<MenuNode> gameButtons[4];  // EVIDENCE: the games' buttons (listGames). Was unk_C0.
    Ptr<TextNode> gameTexts[4];  // EVIDENCE: and their texts ("%s - %s"). Was unk_D0.
    Ptr<TextNode> chooseGameText;  // EVIDENCE: "NetChooseGameData". Was unk_E0.
    Ptr<TextNode> waitChooseText;  // EVIDENCE: "NetWaitChoose". Was unk_E4.
    u8* trackData;  // EVIDENCE: the track (0x800 bytes; receiveTrackPieces copies the pieces in, storeTrack). Was unk_E8.
    s32 pieceSender;  // EVIDENCE: the sender of the pieces (a new sender clears piecesReceived). Was unk_EC.
    u32 piecesReceived;  // EVIDENCE: a bit per piece received (0xff: all eight). Was unk_F0.
    u32 trackSize;  // EVIDENCE: the track's size (the message's; storeTrack). Was unk_F4.
    s32 unk_F8;  // NOTE: only cleared (Unk_ov003_02106f30_wait); nothing reads it; session 20261217-181813 f97818 cleared it.
    s32 unk_FC;  // NOTE: only cleared at enter; nothing reads it.
    s32 connectTimer;  // EVIDENCE: frames left to connect (waitForHost: 180). Was unk_100.
    s32 completeCount;  // EVIDENCE: how many times all pieces were in. Was unk_104.
    u8 connectionLost;  // EVIDENCE: the connection was lost. Was unk_108.
    u8 saveWhenFaded;  // EVIDENCE: set when no saved track has the received name (isNameFree): storeTrack when the fade ends. Was unk_109.
    u32 gameIndices[4];  // EVIDENCE: the wireless layer's index of each game listed (getParentName, selectParent). Was unk_10C.

    ReceiveTrackScreen();
    virtual ~ReceiveTrackScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL receiveTrackPieces();
    void listGames();
    void waitForHost();
    void startSearch();
};

// the number of times the games were listed
// EVIDENCE: ReceiveTrackScreen::listGames adds 1 each time it lists the games found. Was data_ov003_02126e08.
static s32 gameListCount;

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/overlay3/language_select.cpp; its real form is not known.
static inline s32 getSelectedNodeId(Menu* tree) {
    MenuNodeSelectedPtr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

ReceiveTrackScreen::ReceiveTrackScreen() : FrontEndScreen(0x47), trackData(0), connectTimer(0) {}

ReceiveTrackScreen::~ReceiveTrackScreen() {}

void ReceiveTrackScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    if (prevState == 0x4a) {
        if (!ShareNameEntryScreen::wasNameRejected()) {
            SavedTracks* savedTracks_ = savedTracks;
            savedTracks_->setPackedTrackName(trackData, (const u8*)ShareNameEntryScreen::getEnteredName());
            savedTracks_ = savedTracks;
            savedTracks_->storeTrack(savedTracks_->savedCount(), trackSize, trackData);
            saveScreenStart(0x38, 2, 1, 3);
            return;
        }
    } else {
        wirelessLayer->setGgid(0x0080022b);
        networkLink->useWifi = 0;
        startSearch();
    }
    saveWhenFaded = 0;
    done = 0;
    connectionLost = 0;
    chosenKey = -1;
    connectTimer = 0;
    pieceSender = 0;
    piecesReceived = 0;
    completeCount = 0;
    unk_FC = 0;
    trackData = new u8[0x800];
}

void ReceiveTrackScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    if (nextState != 0x4a) {
        delete[] trackData;
        trackData = 0;
    }
    chooseGameText = (TextNode*)0;
    waitChooseText = (TextNode*)0;
    statusText = (TextNode*)0;
    waitText = (TextNode*)0;
    aButton = (MenuNode*)0;
    for (int i = 0; i < 4; i++) {
        gameButtons[i] = (MenuNode*)0;
        gameTexts[i] = (TextNode*)0;
    }
}

void ReceiveTrackScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiFactory* uiFactory_ = uiFactory;
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "NetShareClientTitle"));
    aButton = makeAButton(uiSpriteTable, 0x17);
    itemMenu_.ptr->addNode(aButton);
    if (!savedTracks->hasFreeSlot()) {
        statusText = makeTextByName(uiFactory_, "NetShareClientNoSpace", FX32_CONST(128), FX32_CONST(80), 1, 1, 0, FX32_CONST(252));
        itemMenu_.ptr->addNode(toNodePtr(statusText.ptr));
        return;
    }
    linkIconAlways = 1;
    linkIconVisible = 1;
    hasWaitIcon = 1;
    waitIconVisible = 0;
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    chooseGameText = makeTextByName(uiFactory_, "NetChooseGameData", FX32_CONST(128), FX32_CONST(22), 1, 1, 0, FX32_CONST(252));
    chooseGameText->setVisible(0);
    itemMenu_.ptr->addNode(toNodePtr(chooseGameText.ptr));
    waitChooseText = makeTextByName(uiFactory_, "NetWaitChoose", FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252));
    waitChooseText->setVisible(0);
    itemMenu_.ptr->addNode(toNodePtr(waitChooseText.ptr));
    statusText = makeTextByName(uiFactory_, "NetShareClientWait", FX32_CONST(128), FX32_CONST(20), 1, 1, 0, FX32_CONST(252));
    statusText->setVisible(0);
    itemMenu_.ptr->addNode(toNodePtr(statusText.ptr));
    waitText = makeTextByName(uiFactory_, "", FX32_CONST(128), FX32_CONST(84), 1, 1, 0, FX32_CONST(252));
    itemMenu_.ptr->addNode(toNodePtr(waitText.ptr));
    for (int i = 0; i < 4; i++) {
        FxVec2 pos(FX32_CONST(72), FX32_CONST(34) + i * FX32_CONST(28));
        gameButtons[i] = makeButton(uiFactory, 0, i, 0, pos);
        MenuNode* button = gameButtons[i].ptr;
        button->size.x = FX32_CONST(232);
        button->size.y = FX32_CONST(16);
        gameTexts[i] = makeTextByName(uiFactory_, "", FX32_CONST(56), FX32_CONST(12), 0, 1, 1, FX32_CONST(252));
        gameButtons[i]->addChild(toNodePtr(gameTexts[i].ptr));
        gameButtons[i]->addChild(makeEntryNode(uiFactory_, 0x82, FxVec2(-0x33fff, FX32_CONST(4))));
        gameButtons[i]->addChild(makeEntryNode(uiFactory_, 0x83, FxVec2(FX32_CONST(140), FX32_CONST(4))));
        gameButtons[i]->setVisible(0);
        gameButtons[i]->inputEnabled = 0;
        itemMenu_.ptr->addNode(gameButtons[i]);
    }
}

const char* ReceiveTrackScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

static void resetToWaitingState(ReceiveTrackScreen* self);

void ReceiveTrackScreen::updateScreen(int frames) {
    WirelessLayerBase* w = wirelessLayer;
    frontEndCyclePalette(this);
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    if (key != -1 && chosenKey == -1) {
        chosenKey = key;
    }
    if (connectionLost != 0) {
        return;
    }
    if (saveWhenFaded != 0 && brightnessFade->fading == 0) {
        SavedTracks* tracks = savedTracks;
        tracks->storeTrack(tracks->savedCount(), trackSize, trackData);
        saveScreenStart(0x38, 2, 1, 3);
        return;
    }
    u32 st = w->getState();
    BOOL lost = st == 3;
    switch (screenState) {
    case 3:
        if (chosenKey == 1000) {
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
        if (done != 0) {
            if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                if (chosenKey == 1001) {
                    goTo(0x38, 2, 0, 0, 1);
                    return;
                }
                waitForHost();
                return;
            }
        } else {
            listGames();
            if (chosenKey == 1000) {
                chosenKey = getSelectedNodeId(getItemMenu().ptr);
            }
            if (key == 1001) {
                w->end();
                done = 1;
                chosenKey = 1001;
                return;
            }
            if (chosenKey >= 0 && chosenKey < 4) {
                s32 i = getSelectedNodeId(getItemMenu().ptr);
                if (w->getParentName(gameIndices[i], hostName, 0x40)) {
                    ParentUserData info;
                    u8 data[0x40];
                    keyboardFilterText(hostName);
                    w->getParentUserData(gameIndices[i], data, 0x40);
                    memcpy(&info, data, sizeof(info));
                    memcpy(&receivedTrackName, &info, sizeof(receivedTrackName));
                    if (w->selectParent(gameIndices[i])) {
                        done = 1;
                    }
                }
                chosenKey = -1;
                return;
            }
        }
        break;
    case 1:
        if (st == 1) {
            resetToWaitingState(this);
        }
        connectTimer--;
        if (connectTimer == 0 || lost) {
            wirelessLayer->end();
            goTo(0x3c, 2, 0, 0, 1);
            return;
        }
        break;
    case 2:
        if (done != 0) {
            if (lost) {
                if (!getItemMenu()->root->isAnyMoving() && !getTitleMenu()->root->isAnyMoving()) {
                    startSearch();
                    return;
                }
            }
        } else {
            if (chosenKey == 1001) {
                waitText->setTextByName("");
                w->end();
                done = 1;
                return;
            }
            if (receiveTrackPieces()) {
                linkIconVisible = 0;
                wirelessLayer->end();
                if (ShareNameEntryScreen::isNameFree(receivedTrackName.unk_00)) {
                    saveWhenFaded = 1;
                    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
                    return;
                }
                ShareNameEntryScreen::setEnteredName(receivedTrackName.unk_00);
                goTo(0x4a, 2, 0, 0, 1);
            }
        }
        break;
    }
}

// Back to the list of games: connects again (vf8's ggid is the wireless layer's), or with no room says so (3).
// EVIDENCE: without a free saved-track slot goes to state 3 ("NetShareClientNoSpace"); else starts looking for
//   games (wirelessLayer->startChild with the player's name) and empties the list. Sessions 20261217-181630 f23821,
//   -181813 f96305 (the Receive button). Was func_021072f8.
void ReceiveTrackScreen::startSearch() {
    if (!savedTracks->hasFreeSlot()) {
        screenState = 3;
        return;
    }
    SaveTables* saveTables_ = saveTables;
    wirelessLayer->startChild(0, 0, ((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->name, 0, 0);
    for (int i = 0; i < 4; i++) {
        gameButtons[i]->setVisible(0);
        gameButtons[i]->inputEnabled = 0;
        gameTexts[i]->setTextByName("");
    }
    statusText->setVisible(0);
    chooseGameText->setVisible(0);
    waitChooseText->setVisible(0);
    linkIconVisible = 1;
    waitIconVisible = 1;
    chosenKey = -1;
    done = 0;
    screenState = 0;
}

// The game was chosen: hides the list and waits for the host (180 frames).
// EVIDENCE: see the line above (state 1, 180 frames). Session 20261217-181813 f97788 (connectTimer 0xb4 counting down). Was func_02107268.
void ReceiveTrackScreen::waitForHost() {
    chooseGameText->setVisible(0);
    waitChooseText->setVisible(0);
    waitText->setVisible(0);
    statusText->setVisible(0);
    aButton->setVisible(0);
    for (int i = 0; i < 4; i++) {
        gameButtons[i]->inputEnabled = 0;
        gameButtons[i]->setVisible(0);
    }
    chosenKey = -1;
    done = 0;
    pieceSender = 0;
    piecesReceived = 0;
    connectTimer = 180;
    screenState = 1;
}

// Lists the games the wireless layer finds (at most four), each as "<host player> - <track>".
// EVIDENCE: see the line above (getParentName / getParentUserData, "%s - %s"). Every frame while choosing (session 20261217-181813 f96305..97787, 1,472 calls; "MELONDS - STADIUM1" listed). Was func_02107044.
void ReceiveTrackScreen::listGames() {
    WirelessLayerBase* w = wirelessLayer;
    s32 sel = getSelectedNodeId(getItemMenu().ptr);
    u8 found = FALSE;
    int n = 0;
    for (int i = 0; i < 4; i++) {
        gameButtons[i]->setVisible(found);
        gameButtons[i]->inputEnabled = found;
        gameTexts[i]->setText("");
        gameIndices[i] = -1;
    }
    for (u32 j = 0; j < w->getMaxPeers(); j++) {
        char name[0x40];
        if (n == 4) {
            break;
        }
        if (w->getParentName(j, name, 0x40)) {
            ParentUserData info;
            char text[0x40];
            u8 data[0x40];
            keyboardFilterText(hostName);
            w->getParentUserData(j, data, 0x40);
            info = *(ParentUserData*)data;
            snprintf(text, 0x40, "%s - %s", name, info.unk_00);
            gameTexts[n]->setText(text);
            gameButtons[n]->setVisible(1);
            gameButtons[n]->inputEnabled = 1;
            if (n == sel) {
                found = TRUE;
            }
            gameIndices[n] = j;
            n++;
        }
    }
    if (sel >= n) {
        getItemMenu().ptr->selectNode(gameButtons[0]);
    }
    gameListCount++;
    waitChooseText->setVisible(n == 0);
    chooseGameText->setVisible(n != 0);
    aButton->setVisible(found);
}

// Takes the track's pieces (message 0x14) from the network layer; when all eight are in, answers (message 0x15).
// TRUE the first time all are in. A lost connection leaves for the network error screen (0x3c).
// EVIDENCE: copies each message 0x14's 0x100-byte piece into the track buffer; once all eight are in, answers
//   0x15; TRUE after the first answer; a lost link goes to 0x3c. Session 20261217-181813: piecesReceived 1, 3, .. 0xff
//   f97820..97833, trackSize 0x5a, pieceSender 0xff; then storeTrack f97850 and SaveTables::save f97888. Was func_02106f3c.
BOOL ReceiveTrackScreen::receiveTrackPieces() {
    u32 size;
    u32 from;
    TrackDataPieceView* msg;
    while ((msg = (TrackDataPieceView*)networkLink->receive(&from, &size)) != 0) {
        if (msg->type == 0x14) {
            s32 sender = msg->index >> 8;
            u32 piece = msg->index & 0xff;
            if (pieceSender != sender) {
                piecesReceived = 0;
            }
            pieceSender = sender;
            piecesReceived |= 1 << piece;
            trackSize = msg->dataSize;
            memcpy(trackData + piece * 0x100, msg->data, 0x100);
        }
        networkLink->release();
    }
    if (piecesReceived == 0xff) {
        TrackDataAckView ack;
        ack.type = 0x15;
        ack.pieces = 0xff;
        networkLink->send(&ack, 8, 0);
        completeCount++;
    } else if (!networkLink->isConnected()) {
        connectionLost = 1;
        wirelessLayer->end();
        goTo(0x3c, 2, 0, 0, 1);
    }
    if (completeCount == 1) {
        return TRUE;
    }
    return FALSE;
}

// REVISIT: defined last so that its string is pooled first (it is inlined into updateScreen).
static void resetToWaitingState(ReceiveTrackScreen* self) {
    self->waitText->setTextByName("NetShareClientWait");
    self->waitText->setVisible(1);
    self->chooseGameText->setVisible(0);
    self->waitChooseText->setVisible(0);
    self->pieceSender = 0;
    self->piecesReceived = 0;
    self->completeCount = 0;
    self->unk_F8 = 0;
    self->done = 0;
    self->chosenKey = -1;
    self->screenState = 2;
}

#include <nitro/code32.h>

inline const char* ReceiveTrackScreen::topScreenBackground() {
    return "Frontend/Screen/SendTrackTopBG";
}

#include <nitro/codereset.h>

