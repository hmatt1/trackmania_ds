// TrackPiece (0xc0 bytes): a piece of a track on the editor/race grid. src/overlay2/ov002_track_piece.cpp has its
// functions (trackPiece*, C linkage, and the class's constructors and destructor) and says what it is.
#ifndef OV002_TRACK_PIECE_H
#define OV002_TRACK_PIECE_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string>

#include "ref_counted.h"
#include "name_table.h"
#include "fx_vec3.h"

struct Visual3d;
struct TrimeshPrimitive;

// EVIDENCE: a piece of a track on the grid: the script's "TrackPiece" entries (id, rotation, grid x/y/z) become
//   these (trackLoaderLoadTrack); its model is "Tracks/<env>/<name>" from the TrackPieceCatalog, and checkpoint,
//   start, finish and multilap pieces get an "Arrow*" and an "Arch*" model (trackPieceUpdateMarkers). RaceTrack and
//   the editor's grid hold them. Was Unk_020d1ff8_Piece (src/editor/editor_grid_overlay.cpp's view), Unk_0210a098.
struct TrackPiece {
    s32 id;  // EVIDENCE: the piece id: the key of TrackPieceCatalog::getPiece, the "TrackPiece" entry's 1st number. Was unk_00.
    u32 shapeId;  // EVIDENCE: TrackPieceCatalog::getShapeId(id). Was unk_04.
    std::string modelPath;  // EVIDENCE: "Tracks/<env>/" + the catalog's model name (trackPieceSetPosition). Was unk_08.
    std::string lowModelPath;  // EVIDENCE: modelPath + "_low", kept if that model exists. Was unk_14.
    NameId<GraphicsNames> dupCollisionName;  // EVIDENCE: "%s%d_dup" of modelPath and dupIndex (trackPieceSetDupCollision); the CollisionMesh trackPieceSetCollision makes (createTrimesh). Was unk_20.
    u8 dupIndex;  // EVIDENCE: the "%s%d_dup" collision variant (trackPieceSetDupCollision; raceTrackFillGrid gives neighbours of one kind different ones). Was unk_24.
    u8 checkpointNumber;  // EVIDENCE: RaceTrack numbers the checkpoint pieces into it (the "cp%d" triggers). Was unk_25.
    FxVec3 position;  // EVIDENCE: the world position (trackPieceSetPosition; gridPos = position / (32, 8, 32)). Was unk_28.
    VecFx32 gridPos;  // EVIDENCE: the grid cell: position.x / 32, .y / 8, .z / 32 (the bit stream's 6-bit x/y/z). Was unk_34.
    FxVec3 centreOffset;  // EVIDENCE: half the shape's size (in world units) turned by rotation (trackPieceUpdateCentre). Was unk_40.
    FxVec3 centre;  // EVIDENCE: the centre in grid cells (model position + centreOffset, / 32, 8, 32); the detail level test measures from it. Was unk_4C.
    fx32 size;  // EVIDENCE: the shape's larger side in cells (fx32), taken off the squared distance in the detail test. Was unk_58.
    u8 cull;  // EVIDENCE: given to the models' Visual3d cull (trackPieceLoadModel; 0 for the 5-6 ids of s_unk_0212b674[environment], else 1); raceTrackUpdateDetail ignores the height difference for pieces with 0. Was unk_5C.
    s32 detailLevel;  // EVIDENCE: the level trackPieceSetDetailLevel was given (0 for the near pieces, more by distance). Was unk_60.
    MtxFx43 inverseMatrix;  // EVIDENCE: MTX_Inverse43 of the model's matrix (trackPieceUpdateTransform); given with it to the collision mesh's transformMeshFromOriginal. Was unk_64.
    RefPtr<Visual3d> model;  // EVIDENCE: the visual of modelPath (trackPieceLoadModel). Was unk_94.
    RefPtr<Visual3d> lowModel;  // EVIDENCE: the visual of lowModelPath, made only if hasLowModel. Was unk_98.
    u8 rotation;  // EVIDENCE: 0..3 quarter turns (Y rotation 0, pi/2, pi, 3pi/2); the bit stream's 2-bit rotation. Was unk_9C.
    u8 collisionEnabled;  // EVIDENCE: trackPieceSetCollision's state (the collision model added/removed). Was unk_9D.
    u8 raised;  // EVIDENCE: above height 1 and with a 2nd model name (the "balloon"/"zeppelin" variants); pillars only then. Was unk_9E.
    // EVIDENCE: a puzzle's given piece: editorGridAddPieces sets it for the "puz/%s/%d" pieces; TrackEditor will
    //   not pick, move, delete or cover such a piece (editorGridOverlapsFixed). Was unk_9F.
    u8 fixed;
    u8 hasLowModel;  // EVIDENCE: graphicsManager->modelExists("<modelPath>_low") (trackPieceSetPosition); lowModel is made only while set. Was unk_A0.
    u8 unk_A1;
    u8 fullEnvCost;  // EVIDENCE: editorGridAddPiece sets it when the piece paid its kind's full envCost (the first of its id, or next to one); editorGridRemovePiece takes the full cost back only then. Was unk_A2.
    TrimeshPrimitive* collision;  // EVIDENCE: the collision world's createTrimesh mesh of dupCollisionName, added (addShape) and removed (removeShape) by trackPieceSetCollision. Was unk_A4.
    RefPtr<Visual3d> arrow;  // EVIDENCE: the "/ArrowStart|Finish|Multilap|Checkpoint" model. Was unk_A8.
    RefPtr<Visual3d> arch;  // EVIDENCE: the "/ArchStart|Finish|Multilap|Checkpoint" model. Was unk_AC.
    TrackPiece* pillars[4];  // EVIDENCE: the pieces stacked under a raised piece (its combo parts, by height bits); RaceTrack's and the editor's views call it "stands on pillars". Was unk_B0.

    const FxVec3& getPosition() const { return position; }  // EVIDENCE: returns position. Was getUnk28.
    u8 getDupIndex() const { return dupIndex; }  // EVIDENCE: returns dupIndex (src/overlay2/ov002_track_loader.cpp). Was getUnk24.
    const FxVec3& getCentreOffset() const { return centreOffset; }  // src/editor/track_editor.cpp's
    const VecFx32& getCentre() const { return centre; }  // src/editor/track_editor.cpp's
    // EVIDENCE: returns the counted pointer model (src/editor/track_editor.cpp's ARM function 0x0209d150, in the main
    //   module). Was TrackPieceView::getModel (the users' views of TrackPiece).
    RefPtr<Visual3d> getModel();

    TrackPiece(u32 id_, VecFx32* pos, int rot);
    TrackPiece(const TrackPiece& other);
    ~TrackPiece();
};

#include "ov002_track_piece_decls.h"

#endif
