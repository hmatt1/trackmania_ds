// TrackPieceShape: a track piece's footprint on the grid (TrackPieceCatalog::getShape). Its derived classes
// (TrackPieceShape0..57) and functions are src/overlay2/ov002_track_piece_catalog.cpp's, which includes this file where the
// class was (inside its code32.h block); other users only read the fields.
#ifndef OV002_TRACK_PIECE_SHAPE_H
#define OV002_TRACK_PIECE_SHAPE_H

#include <nitro/types.h>

// EVIDENCE: a piece's footprint on the grid: id, size in cells (sx, sy, sz) and the occupancy grid; TrackPiece
//   offsets its model by sx/sz (trackPieceUpdateTransform). Was Unk_ov002_0212e678_Shape, and TrackPieceShapeView
//   (the views of src/overlay2/ov002_race_track.cpp, src/editor/track_editor.cpp, src/editor/editor_grid_overlay.cpp).
struct TrackPieceShape {
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0b;

    TrackPieceShape(s32 id_, u8 sx_, u8 sy_, u8 sz_)
        : id(id_), sx(sx_), sy(sy_), sz(sz_), unk_0b(0) {}
    virtual const u8* getGrid() const = 0;
};

#endif
