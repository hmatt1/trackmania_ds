// The track piece catalog's global and C function (trackPieceCatalog, src/overlay2/ov002_track_piece_catalog.cpp). Light:
// the classes are only named here (src/overlay2/ov002_track_piece_catalog.h has TrackPieceCatalog; it does not include
// this file, as src/editor/track_editor.cpp, which includes it, keeps its own void* declaration).
#ifndef OV002_TRACK_PIECE_CATALOG_DECLS_H
#define OV002_TRACK_PIECE_CATALOG_DECLS_H

#include <nitro/types.h>

struct TrackPieceCatalog;
struct TrackPieceShape;

extern "C" {
extern TrackPieceCatalog* trackPieceCatalog;

u8* rotateShapeGrid(int rot, TrackPieceShape* shape);
}

#endif
