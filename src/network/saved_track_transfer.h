// The saved track transfer's network messages (src/network/saved_track_transfer.cpp, SavedTrackTransfer; the share
// screens src/overlay3/send_track_send.cpp and send_track_recv.cpp send and read them too).
#ifndef SAVED_TRACK_TRANSFER_H
#define SAVED_TRACK_TRANSFER_H

#include <nitro/types.h>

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

#endif
