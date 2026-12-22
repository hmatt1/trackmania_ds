// TrackPieceInfo: one kind of track piece (TrackPieceCatalog::getPiece). src/overlay2/ov002_track_piece_catalog.cpp
// makes them and includes this file where the class was (after its code32.h block); other users only read the fields.
#ifndef OV002_TRACK_PIECE_INFO_H
#define OV002_TRACK_PIECE_INFO_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

// EVIDENCE: one piece of the environment's "screens/%s/TrackPieceLayout" (id, shape id, model names name1/name2)
//   with its "PieceData*" marker vectors and combo parts (comboParts). Was Unk_ov002_0212e678_Piece, and
//   TrackPieceInfoView (the views of src/overlay2/ov002_race_track.cpp, src/editor/track_editor.cpp,
//   src/race/race_state.cpp, src/overlay2/ov002_track_piece.cpp).
struct TrackPieceInfo {
    u8 id;
    s32 shapeId;
    u8 cost;  // EVIDENCE: the layout entry's 3rd number (1 by default); editorGridAddPiece/RemovePiece add/take it to/from EditorGrid::cost. Was unk_08.
    u8 envCost;  // EVIDENCE: the 4th number (1 by default); the first piece of an id adds it to EditorGrid::envCost (repeats 1). Was unk_09.
    fx32 groundOffsetX;  // EVIDENCE: PieceDataStart/Checkpoint/Finish entry's numbers 1..3: the offset (turned with the piece) from the piece's position of its arrow and arch (trackPieceUpdateMarkers) and of the respawn point (RaceState::onCheckpoint) when not raised. Was unk_0c.
    fx32 groundOffsetY;  // EVIDENCE: as groundOffsetX (y). Was unk_10.
    fx32 groundOffsetZ;  // EVIDENCE: as groundOffsetX (z). Was unk_14.
    fx32 raisedOffsetX;  // EVIDENCE: numbers 4..6: the same offset for a raised piece. Was unk_18.
    fx32 raisedOffsetY;  // EVIDENCE: as raisedOffsetX (y). Was unk_1c.
    fx32 raisedOffsetZ;  // EVIDENCE: as raisedOffsetX (z). Was unk_20.
    fx32 directionX;  // EVIDENCE: numbers 7..9 ((0, 0, -1) by default): the arrow's direction and RaceState's respawnDirection, turned with the piece. Was unk_24.
    fx32 directionY;  // EVIDENCE: as directionX (y). Was unk_28.
    fx32 directionZ;  // EVIDENCE: as directionX (z). Was unk_2c.
    u8 comboParts[4];  // EVIDENCE: "PieceDataCombo" sets base + 0..3 (0xff none: hasCombo tests [0]); TrackPiece makes a piece of each id as its pillars. Was unk_30.
    char* name1;  // EVIDENCE: the 1st model name (0: none). Was unk_34.
    char* name2;  // EVIDENCE: the 2nd model name, for a raised piece (0: none). Was unk_38.
    fx32 triggerOffsetZ;  // EVIDENCE: number 10: raceTrackMakeCheckpoints/MakeFinishLine move the trigger's matrix by (0, 0, it) turned with the piece. Was unk_3c.
    fx32 triggerOffsetY;  // EVIDENCE: number 11: added to the trigger matrix's y. Was unk_40.
    fx32 triggerScaleX;  // EVIDENCE: number 12 (2.0 by default): scales the trigger matrix's row 0. Was unk_44.
    fx32 triggerScaleY;  // EVIDENCE: number 13 (1.5 by default): scales the trigger matrix's row 1. Was unk_48.

    TrackPieceInfo(u8 id_, s32 shapeId_, u8 cost_, u8 envCost_, char* name1_, char* name2_)
        : id(id_), shapeId(shapeId_), cost(cost_), envCost(envCost_),
          groundOffsetX(0), groundOffsetY(0), groundOffsetZ(0),
          raisedOffsetX(0), raisedOffsetY(0), raisedOffsetZ(0),
          directionX(0), directionY(0), directionZ(-0xFFF),
          name1(name1_), name2(name2_),
          triggerOffsetZ(0), triggerOffsetY(0), triggerScaleX(0x20000), triggerScaleY(0x18000) {
        memset(comboParts, 0xFF, sizeof(comboParts));
    }

    ~TrackPieceInfo() {
        if (name1 != NULL) {
            delete[] name1;
        }
        if (name2 != NULL) {
            delete[] name2;
        }
        name1 = NULL;
        name2 = NULL;
    }
};

#endif
