// TrackPieceCatalog (trackPieceCatalog, 0x18 bytes): the track pieces' shapes and kinds. src/overlay2/ov002_track_piece_catalog.cpp
// has its functions, TrackPieceShape and TrackPieceInfo, and says what they are.
#ifndef OV002_TRACK_PIECE_CATALOG_H
#define OV002_TRACK_PIECE_CATALOG_H

#include <nitro/types.h>

#include <map>
#include <vector>

struct TrackPieceShape;
struct TrackPieceInfo;
struct LuaRef;
struct LuaScript;

// EVIDENCE: the catalog of the track pieces: the 58 shapes and a map id -> TrackPieceInfo read from
//   "screens/<env>/TrackPieceLayout" ("TopFolder", "PillarList") and "screens/<env>/PieceData". Was
//   Unk_ov002_0212e678.
struct TrackPieceCatalog {
    std::vector<TrackPieceShape*> shapes;
    std::map<s32, TrackPieceInfo*> pieces;

    TrackPieceCatalog();
    ~TrackPieceCatalog();
    void clearPieces();
    TrackPieceShape* getShape(s32 shapeId);
    s32 getShapeId(s32 pieceId);
    TrackPieceInfo* getPiece(s32 pieceId);
    void addPiece(TrackPieceInfo* piece);
    bool hasCombo(s32 pieceId);
    void loadPieceData(const char* envName);
    void readMarkerData(s32 unusedKind, LuaRef* entry);
    void loadLayout(const char* envName);
    void loadFolder(LuaScript* script, const char* tableName);
};

#endif
