// The track piece's global and C functions (trackPiece*, src/overlay2/ov002_track_piece.cpp). Light: the classes are only
// named here (src/overlay2/ov002_track_piece.h has TrackPiece, and includes this file; most users have their own partial
// TrackPiece).
#ifndef OV002_TRACK_PIECE_DECLS_H
#define OV002_TRACK_PIECE_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct TrackPiece;
struct GraphicsNames;
template <class T>
struct NameId;

extern "C" {
extern u8 showPieceMarkers;

void trackPieceSetPosition(TrackPiece* piece, VecFx32* pos);
void trackPieceRotate(TrackPiece* piece, int dir);
void trackPiecePlace(TrackPiece* piece, u8 rot, VecFx32* pos);
void trackPieceUpdateCentre(TrackPiece* self);
void trackPieceSetCollision(TrackPiece* self, int collisionEnabled);
void trackPieceReloadModel(TrackPiece* piece);
void trackPieceLoadModel(TrackPiece* piece, const NameId<GraphicsNames>& key);
void trackPieceSetDupCollision(TrackPiece* self, int dupIndex);
void trackPieceSetDetailLevel(TrackPiece* self, int detailLevel, u8 lowOrderOffset);
void trackPieceSetLowModelTranslucent(TrackPiece* self, bool useAlpha);
void trackPieceUpdateTransform(TrackPiece* piece);
void trackPieceUpdatePillars(TrackPiece* self, VecFx32* oldPos, BOOL force);
void trackPieceCreatePillars(TrackPiece* self);
void trackPieceUpdateMarkers(TrackPiece* self);
void trackPieceGetGridPos(TrackPiece* self, s32* x, s32* y, s32* z);
BOOL trackPieceIsStart(TrackPiece* self);
BOOL trackPieceIsFinish(TrackPiece* self);
BOOL trackPieceIsMultilap(TrackPiece* self);
BOOL trackPieceIsCheckpoint(TrackPiece* self);
}

#endif
