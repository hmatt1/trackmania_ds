// 0x02098398..0x020986dc (.text), 0x020e1b6c..0x020e1b90 (.data): one translation unit, Thumb.
//
// SavedTrackTransfer, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x3e): sends a 0x800-byte
// block (networkGame's trackData) to the other players over the network layer in eight 0x100-byte pieces, message 20
// carrying a piece and message 21 the pieces a player has. role 1 is the sender, 2 a receiver. The functions come
// in the reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <string.h>

#include "game_state.h"
#include "state_machine.h"
#include "save_tables.h"
#include "network_game.h"
#include "network_link.h"
#include "audio_manager.h"
#include "race_setup.h"
#include "race_state_machine.h"

// ---- what the unit uses from elsewhere ----

extern "C" void saveScreenShowResult(s32 error, int b, int c, int d);
extern "C" void audioManagerUnloadSounds(AudioManager* self);

// ---- the unit ----

// Message 20: one piece of the block.
// EVIDENCE: the sender's network message 20: a 0x100-byte piece of the saved track (copied to trackData at index
//   * 0x100). Was Unk_02098398_Piece.
struct TrackDataPiece {
    s32 type;         // 20. Was unk_00.
    u16 dataSize;     // EVIDENCE: the track's size (networkGame->trackDataSize takes it). Was unk_04.
    u16 index;        // EVIDENCE: the piece (0..7). Was unk_06.
    u8 unk_08;
    u8 data[0x100];   // Was unk_09.
    u8 everyoneHas;   // EVIDENCE: the sender has seen every player has every piece (receivers then start in 16 frames). Was unk_109.
};

// Message 21: the pieces a player has.
// EVIDENCE: a receiver's network message 21: a bit per piece it has. Was Unk_02098398_Have.
struct TrackDataAck {
    s32 type;    // 21. Was unk_00.
    u16 pieces;  // Was unk_04.
};

// EVIDENCE: state 0x3e, between the network lobby and the race with a saved track: the host sends
//   savedTracks->readTrack(raceSetup->trackNumber) into every player's networkGame->trackData (messages 20/21), then
//   all setupPlayerCars and switchMode(1, 0x27, 1) (NetworkRace); a lost player ends it (state 0x3c). Was Unk_020986b8.
struct SavedTrackTransfer : GameState {
    s32 role;           // EVIDENCE: 1 sends (networkLink->isHost()), 2 receives. Was unk_10.
    s32 frames;         // EVIDENCE: frames since enter (a message every 3). Was unk_14.
    s32 nextPiece;      // EVIDENCE: the next piece to send (0..7, round). Was unk_18.
    s32 dataSize;       // EVIDENCE: the track's size (readTrack's). Was unk_1C.
    s32 startDelay;     // EVIDENCE: frames until the race starts, 0 while waiting. Was unk_20.
    u8* data;           // EVIDENCE: networkGame->trackData. Was unk_24.
    u32 playerMask;     // EVIDENCE: networkLink->getPlayerMask() at enter; a change means a player was lost. Was unk_28.
    s32 piecesHave[8];  // EVIDENCE: the pieces each player has (a bit each; message 21). Was unk_2C.
    u8 everyoneHas;     // EVIDENCE: every player has all 8 pieces (0xff); sent in message 20. Was unk_4C.

    SavedTrackTransfer();
    virtual ~SavedTrackTransfer();
    virtual void enter(int prevState);
    virtual void update(int frames_);
    virtual void leave(int nextState);
};

SavedTrackTransfer::SavedTrackTransfer() : GameState(0x3e, -1), data(0) {
}

SavedTrackTransfer::~SavedTrackTransfer() {
}

void SavedTrackTransfer::enter(int prevState) {
    data = networkGame->trackData;
    BOOL sender = FALSE;
    if (!networkLink->useWifi) {
        sender = networkLink->isHost();
    }
    if (sender) {
        role = 1;
        u16 size = 0;
        s32 error;
        void* src = savedTracks->readTrack(raceSetup->trackNumber, &size, &error);
        if (error) {
            audioManager->fullUnload = 1;
            audioManagerUnloadSounds(audioManager);
            networkLink->end(0);
            saveScreenShowResult(error, 1, 5, 0);
            return;
        }
        dataSize = size;
        memcpy(data, src, dataSize);
        networkGame->trackDataSize = dataSize;
    } else {
        role = 2;
        dataSize = 0;
    }
    playerMask = networkLink->getPlayerMask();
    for (s32 i = 0; i < 8; i++) {
        piecesHave[i] = 0;
    }
    nextPiece = 0;
    frames = 0;
    everyoneHas = 0;
    startDelay = 0;
}

void SavedTrackTransfer::update(int frames_) {
    u32 size;
    u32 from;
    TrackDataAck have;
    TrackDataPiece piece;
    TrackDataPiece* dataPiece;
    for (dataPiece = (TrackDataPiece*)networkLink->receive(&from, &size); dataPiece != 0;
         dataPiece = (TrackDataPiece*)networkLink->receive(&from, &size)) {
        if (dataPiece->type == 20) {
            memcpy(data + ((dataPiece->index & 15) << 8), dataPiece->data, 0x100);
            piecesHave[0] |= 1 << (dataPiece->index & 15);
            networkGame->trackDataSize = dataPiece->dataSize;
            if (dataPiece->everyoneHas) {
                startDelay = 16;
            }
        } else if (dataPiece->type == 21) {
            piecesHave[from & 7] |= ((TrackDataAck*)dataPiece)->pieces;
        }
        networkLink->release();
    }
    if (frames % 3 == 0) {
        if (role == 1) {
            piece.type = 20;
            piece.index = (u8)nextPiece;
            piece.everyoneHas = everyoneHas;
            piece.dataSize = dataSize;
            memcpy(piece.data, data + (nextPiece << 8), 0x100);
            nextPiece++;
            if (nextPiece > 7) {
                nextPiece = 0;
            }
            networkLink->send(&piece, sizeof(piece), 0);
            everyoneHas = 1;
            for (s32 i = 0; i < 8; i++) {
                if (((1 << i) & playerMask) && i != networkGame->getLocalPlayer() && piecesHave[i] != 0xff) {
                    everyoneHas = 0;
                }
            }
            if (everyoneHas && startDelay == 0) {
                startDelay = 16;
            }
        } else if (role == 2) {
            have.type = 21;
            have.pieces = (u8)piecesHave[0];
            networkLink->send(&have, sizeof(have), 0);
        }
    }
    if (startDelay != 0) {
        startDelay--;
        if (startDelay == 0) {
            networkGame->setupPlayerCars();
            switchMode(1, 0x27, 1);
            return;
        }
    }
    frames++;
    BOOL lost = FALSE;
    if (!networkLink->isConnected()) {
        lost = TRUE;
    }
    if (networkLink->useWifi) {
        if (playerMask != networkLink->getPlayerMask()) {
            lost = TRUE;
        }
    } else if (networkLink->isHost()) {
        if (playerMask != networkLink->getPlayerMask()) {
            lost = TRUE;
        }
    }
    if (lost) {
        if (!networkLink->useWifi) {
            networkLink->end(0);
        }
        audioManager->fullUnload = 1;
        audioManagerUnloadSounds(audioManager);
        switchMode(0, 0x3c, 1);
    }
}

void SavedTrackTransfer::leave(int nextState) {
    data = 0;
}
