// Overlay 2, 0x02106a20..0x0210a260 (.text), 0x0212b64c..0x0212b688 (.rodata), 0x0212ceb4..0x0212d008 (.data),
// 0x0212e244..0x0212e4e8 (.bss), 0x0212bd6c..0x0212c22c (.init), 0x0212c718..0x0212c71c (.ctor): one translation
// unit, all ARM code.
//
// Linked (2026-12-14). REVISIT: the unused s_pad_* arrays steer the .bss order of the s_off_* arrays (see their
// note).
//
// TrackPiece: a track piece on the editor/race grid (0xc0 bytes). Functions are defined in reverse ROM order.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
#include "unk_0204c114_impl.h"
#include "unk_020559dc.h"
#include "unk_0205e334.h"
#include "unk_020e54c0.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

struct TrackPiece;

// EVIDENCE: a view of TrackPieceInfo (offsets, comboParts, name1, name2). Was Unk_ov002_0212e678_Entry.
struct TrackPieceInfoView {
    u8 unk_00[0x0c];
    VecFx32 groundOffset;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo groundOffsetX..Z). Was unk_0C.
    VecFx32 raisedOffset;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo raisedOffsetX..Z). Was unk_18.
    VecFx32 direction;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo directionX..Z). Was unk_24.
    u8 comboParts[4];  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_30.
    const char* name1;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_34.
    const char* name2;  // See src/unk_ov002_021267d4.cpp (TrackPieceInfo). Was unk_38.
};

struct TrackPieceShape {
    void* vtbl;
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0B;
};

struct TrackPieceCatalog {
    TrackPieceInfoView* getPiece(s32 pieceId);
    u32 getShapeId(s32 pieceId);
    TrackPieceShape* getShape(s32 shapeId);
    bool hasCombo(s32 pieceId);
};

struct EditorGrid;
struct RaceTrack;

struct TrackScene {
    u8 unk_00[0xfc];
    s32 balloonVariant;  // See src/unk_ov002_02120bf4.cpp. Was unk_FC.
};

// A view of TrackPiece with main's getModel (src/unk_020986dc.cpp). Was Unk_0209d25c_e598Elem.
struct TrackPieceView {
    RefPtr<Visual3d> getModel();
};

extern "C" void _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE(
    Visual3d* v, const NameId<GraphicsNames>& key);
#define setModel _ZN19ShopBlockListScreen12setModelNameEP8Visual3d6NameIdI13GraphicsNamesE

extern "C" {
extern TrackPieceCatalog* trackPieceCatalog;
extern EditorGrid* editorGrid;
extern RaceTrack* raceTrack;
extern TrackScene* trackScene;

const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
int stricmp(const char* a, const char* b);
void mtxBasisFromDirection(MtxFx43* m, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);
TrackPiece* editorGridPieceAt(EditorGrid* self, VecFx32* pos);
TrackPiece* raceTrackGetPieceAt(RaceTrack* self, VecFx32* pos);
}

static inline fx16 Unk_0210a098_cosRad(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    s32 r = FX_ModS32(rad, 0x6488);
    if (neg) {
        r = 0x6488 - r;
    }
    return FX_CosIdx(r * 0xffff / 0x6488);
}

static inline fx16 Unk_0210a098_sinRad(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    s32 r = FX_ModS32(rad, 0x6488);
    if (neg) {
        r = 0x6488 - r;
    }
    return FX_SinIdx(r * 0xffff / 0x6488);
}

static inline void Unk_0210a098_rotAxisX(MtxFx43* m, fx32 rad) {
    VecFx32 axis;
    axis.y = 0;
    axis.x = -4095;
    axis.z = 0;
    fx16 s = Unk_0210a098_sinRad(rad);
    fx16 c = Unk_0210a098_cosRad(rad);
    MTX_RotAxis43(m, &axis, s, c);
}

static inline void Unk_0210a098_rotY(MtxFx43* m, fx32 rad) {
    fx16 c = Unk_0210a098_cosRad(rad);
    fx16 s = Unk_0210a098_sinRad(rad);
    MTX_RotY43(m, s, c);
}

// EVIDENCE: the vector type of TrackPiece's functions. Was Unk_0210a098_Vec3.
struct TrackPieceVec {
    fx32 x;
    fx32 y;
    fx32 z;
    TrackPieceVec() {}
    TrackPieceVec(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
    TrackPieceVec(const VecFx32& other) : x(other.x), y(other.y), z(other.z) {}
    TrackPieceVec(const TrackPieceVec& other) : x(other.x), y(other.y), z(other.z) {}
    TrackPieceVec operator+(const TrackPieceVec& o) const {
        return TrackPieceVec(x + o.x, y + o.y, z + o.z);
    }
    TrackPieceVec& operator+=(const VecFx32& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

// ---- static data ----

// EVIDENCE: trackPieceUpdateMarkers makes and places the "Arrow*"/"Arch*" models only while it is set;
//   editorGridUpdateMarkers sets it (TrackEditor: 1 in the editor, 0 for the test drive), raceTrackLoad clears it for
//   a race. Was data_ov002_0212e244.
extern "C" u8 showPieceMarkers;
u8 showPieceMarkers;

static const u8 s_unk_0212b64c[4] = { 1, 2, 4, 8 };
static const u8 s_unk_0212b650[4] = { 25, 30, 50, 60 };
static const fx32 s_unk_0212b654[4] = { 0x0000, 0x1922, 0x3244, 0x4b66 };
static const fx32 s_unk_0212b664[4] = { 0x3244, 0x4b66, 0x0000, 0x1922 };
static const u8 s_unk_0212b674[3][6] = {
    { 0x23, 0x24, 0x94, 0xaa, 0xab, 0xac },
    { 0x20, 0x21, 0x56, 0x62, 0x64, 0x00 },
    { 0x5a, 0x5b, 0x5c, 0x42, 0x40, 0x00 },
};

// 14 arrays of 4 Vec3s initialized by __sinit_ov002_0212bd6c in source order.
static TrackPieceVec s_off_00[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-131071, 0, 0),
    TrackPieceVec(0, 0, 131072),
    TrackPieceVec(0, 0, 0),
};
static TrackPieceVec s_off_01[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-262143, 0, 0),
    TrackPieceVec(0, 0, 262144),
    TrackPieceVec(0, 0, 0),
};
static TrackPieceVec s_off_02[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-655359, 0, 0),
    TrackPieceVec(0, 0, 655360),
    TrackPieceVec(0, 0, 0),
};
static TrackPieceVec s_off_03[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-131071, 0, 0),
    TrackPieceVec(0, 0, 131072),
};
// REVISIT: the unused s_pad_* arrays (the link drops them) only steer mwcc's size sort so that the 14 s_off_*
// arrays get the ROM's .bss order (0x0212e248..0x0212e4e8); found with the heapsort simulator of
// docs/2026-11-30_mwcc_compiler_behaviour.md ("The .bss order is the size sort's heapsort").
static u8 s_pad_00[38];
static TrackPieceVec s_off_04[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-131071, 0, 0),
    TrackPieceVec(-131071, 0, 131072),
    TrackPieceVec(0, 0, 131072),
};
static TrackPieceVec s_off_05[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-262143, 0, 0),
    TrackPieceVec(-131071, 0, 262144),
    TrackPieceVec(0, 0, 131072),
};
static u8 s_pad_01[48];
static TrackPieceVec s_off_06[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-262143, 0, 0),
    TrackPieceVec(-262143, 0, 262144),
    TrackPieceVec(0, 0, 262144),
};
static u8 s_pad_02[81];
static TrackPieceVec s_off_07[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-131072, 0, 0),
    TrackPieceVec(-262143, 0, 131072),
    TrackPieceVec(0, 0, 262144),
};
static u8 s_pad_03[22];
static TrackPieceVec s_off_08[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-262143, 0, 0),
    TrackPieceVec(0, 0, 262144),
};
static u8 s_pad_04[48];
static u8 s_pad_05[101];
static TrackPieceVec s_off_09[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-131071, 0, 0),
    TrackPieceVec(-393215, 0, 131072),
    TrackPieceVec(0, 0, 393216),
};
static u8 s_pad_06[85];
static u8 s_pad_07[4];
static TrackPieceVec s_off_10[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-262143, 0, 0),
    TrackPieceVec(-393215, 0, 262144),
    TrackPieceVec(0, 0, 393216),
};
static TrackPieceVec s_off_11[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-393215, 0, 0),
    TrackPieceVec(-393215, 0, 393216),
    TrackPieceVec(0, 0, 393216),
};
static u8 s_pad_08[48];
static TrackPieceVec s_off_12[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-524287, 0, 0),
    TrackPieceVec(-524287, 0, 524288),
    TrackPieceVec(0, 0, 524288),
};
static u8 s_pad_09[42];
static TrackPieceVec s_off_13[4] = {
    TrackPieceVec(0, 0, 0),
    TrackPieceVec(-393215, 0, 0),
    TrackPieceVec(-786431, 0, 393216),
    TrackPieceVec(0, 0, 786432),
};
static u8 s_pad_10[4];
static u8 s_pad_11[10];
static u8 s_pad_12[16];
static u8 s_pad_13[17];
static u8 s_pad_14[75];
static u8 s_pad_15[23];

// ---- the class ----

// EVIDENCE: a piece of a track on the grid: the script's "TrackPiece" entries (id, rotation, grid x/y/z) become
//   these (trackLoaderLoadTrack); its model is "Tracks/<env>/<name>" from the TrackPieceCatalog, and checkpoint,
//   start, finish and multilap pieces get an "Arrow*" and an "Arch*" model (trackPieceUpdateMarkers). RaceTrack and
//   the editor's grid hold them. Was Unk_0210a098.
struct TrackPiece {
    s32 id;  // EVIDENCE: the piece id: the key of TrackPieceCatalog::getPiece, the "TrackPiece" entry's 1st number. Was unk_00.
    u32 shapeId;  // EVIDENCE: TrackPieceCatalog::getShapeId(id). Was unk_04.
    std::string modelPath;  // EVIDENCE: "Tracks/<env>/" + the catalog's model name (trackPieceSetPosition). Was unk_08.
    std::string lowModelPath;  // EVIDENCE: modelPath + "_low", kept if that model exists. Was unk_14.
    NameId<GraphicsNames> dupCollisionName;  // EVIDENCE: "%s%d_dup" of modelPath and dupIndex (trackPieceSetDupCollision); the CollisionMesh trackPieceSetCollision makes (createTrimesh). Was unk_20.
    u8 dupIndex;  // EVIDENCE: the "%s%d_dup" collision variant (trackPieceSetDupCollision; raceTrackFillGrid gives neighbours of one kind different ones). Was unk_24.
    u8 checkpointNumber;  // EVIDENCE: RaceTrack numbers the checkpoint pieces into it (the "cp%d" triggers). Was unk_25.
    TrackPieceVec position;  // EVIDENCE: the world position (trackPieceSetPosition; gridPos = position / (32, 8, 32)). Was unk_28.
    VecFx32 gridPos;  // EVIDENCE: the grid cell: position.x / 32, .y / 8, .z / 32 (the bit stream's 6-bit x/y/z). Was unk_34.
    TrackPieceVec centreOffset;  // EVIDENCE: half the shape's size (in world units) turned by rotation (trackPieceUpdateCentre). Was unk_40.
    TrackPieceVec centre;  // EVIDENCE: the centre in grid cells (model position + centreOffset, / 32, 8, 32); the detail level test measures from it. Was unk_4C.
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

    const TrackPieceVec& getPosition() const { return position; }  // EVIDENCE: returns position. Was getUnk28.

    TrackPiece(u32 id_, VecFx32* pos, int rot);
    TrackPiece(const TrackPiece& other);
    ~TrackPiece();
};

extern "C" {
BOOL trackPieceIsCheckpoint(TrackPiece* self);
BOOL trackPieceIsMultilap(TrackPiece* self);
void trackPieceUpdateMarkers(TrackPiece* self);
void trackPieceCreatePillars(TrackPiece* self);
void trackPieceUpdatePillars(TrackPiece* self, VecFx32* oldPos, BOOL force);
void trackPieceUpdateTransform(TrackPiece* piece);
void trackPieceLoadModel(TrackPiece* piece, const NameId<GraphicsNames>& key);
void trackPieceSetCollision(TrackPiece* self, int collisionEnabled);
void trackPieceUpdateCentre(TrackPiece* self);
void trackPieceSetPosition(TrackPiece* piece, VecFx32* pos);
}

// ---- functions in reverse ROM order ----

// EVIDENCE: see the class. Was Unk_0210a098::Unk_0210a098.
TrackPiece::TrackPiece(u32 id_, VecFx32* pos, int rot)
    : id(id_),
      shapeId(trackPieceCatalog->getShapeId(id_)),
      dupIndex(0),
      checkpointNumber(0xff),
      position(*pos),
      size(0),
      cull(1),
      detailLevel(0),
      rotation(rot),
      collisionEnabled(0),
      raised(0),
      fixed(0),
      hasLowModel(0),
      fullEnvCost(0),
      collision(0),
      arrow(0),
      arch(0) {
    for (u8 i = 0; i < 4; i++) {
        pillars[i] = 0;
    }
    trackPieceSetPosition(this, pos);
    trackPieceUpdateMarkers(this);
}

TrackPiece::TrackPiece(const TrackPiece& other)
    : id(other.id),
      shapeId(other.shapeId),
      dupIndex(0),
      checkpointNumber(0xff),
      position(other.getPosition()),
      size(other.size),
      cull(other.cull),
      rotation(other.rotation),
      collisionEnabled(0),
      raised(other.raised),
      fixed(0),
      hasLowModel(0),
      fullEnvCost(0),
      collision(0),
      arrow(0),
      arch(0) {
    for (u8 i = 0; i < 4; i++) {
        pillars[i] = 0;
    }
    trackPieceSetPosition(this, (VecFx32*)&position);
    trackPieceUpdateMarkers(this);
}

TrackPiece::~TrackPiece() {
    trackPieceSetCollision(this, 0);
    for (u8 i = 0; i < 4; i++) {
        if (pillars[i] != 0) {
            delete pillars[i];
            pillars[i] = 0;
        }
    }
    Layer* layer = application->getLayer(1);
    if (lowModel.ptr != 0) {
        layer->removeVisual(lowModel.ptr);
    }
    lowModel = 0;
    layer->removeVisual(model.ptr);
    model = 0;
    if (arrow.ptr != 0) {
        layer->removeVisual(arrow.ptr);
        arrow = 0;
    }
    if (arch.ptr != 0) {
        layer->removeVisual(arch.ptr);
        arch = 0;
    }
}

// EVIDENCE: sets position and gridPos, builds modelPath "Tracks/<env>/<name>" (the balloon/zeppelin variants by
//   TrackScene), reloads the model if needed and updates its pillars. Was func_ov002_021096e8.
extern "C" void trackPieceSetPosition(TrackPiece* piece, VecFx32* pos) {
    VecFx32 oldPos;
    oldPos.x = piece->position.x;
    oldPos.y = piece->position.y;
    oldPos.z = piece->position.z;
    piece->position.x = pos->x;
    piece->position.y = pos->y;
    piece->position.z = pos->z;
    piece->gridPos.x = FX_Div(piece->position.x, FX32_CONST(32)) >> 12;
    piece->gridPos.y = FX_Div(piece->position.y, FX32_CONST(8)) >> 12;
    piece->gridPos.z = FX_Div(piece->position.z, FX32_CONST(32)) >> 12;

    bool raised = true;
    piece->modelPath = "Tracks/";
    piece->modelPath += raceSetupGetEnvironmentShortName(raceSetup);
    piece->modelPath += "/";
    if (piece->id == -1) {
        piece->modelPath += std::string("TestArrow");
        piece->hasLowModel = 0;
        if (piece->model.ptr == 0) {
            trackPieceLoadModel(piece, NameId<GraphicsNames>(piece->modelPath.c_str()));
        }
        trackPieceUpdateTransform(piece);
        return;
    }
    TrackPieceInfoView* entry = trackPieceCatalog->getPiece(piece->id);
    if (piece->position.y <= FX32_CONST(1) || entry->name2 == 0) {
        if (entry->name1 != 0) {
            piece->modelPath += std::string(entry->name1);
        } else {
            piece->modelPath += std::string(entry->name2);
        }
        raised = false;
    } else {
        TrackScene* scene = trackScene;
        if (stricmp(entry->name2, "balloon") == 0) {
            s32 variant = scene->balloonVariant;
            if (variant == 1) {
                piece->modelPath += "balloonF";
            } else if (variant == 2) {
                piece->modelPath += "balloonFB";
            } else {
                piece->modelPath += "balloon";
            }
        } else if (stricmp(entry->name2, "zeppelin") == 0) {
            s32 variant = scene->balloonVariant;
            if (variant == 1) {
                piece->modelPath += "zeppelinF";
            } else if (variant == 2) {
                piece->modelPath += "zeppelinFB";
            } else {
                piece->modelPath += "zeppelin";
            }
        } else {
            piece->modelPath += std::string(entry->name2);
        }
    }

    if (piece->raised != raised || piece->lowModelPath.empty()) {
        piece->lowModelPath = piece->modelPath + "_low";
        piece->hasLowModel = graphicsManager->modelExists(NameId<GraphicsNames>(piece->lowModelPath.c_str()));
        if (!piece->hasLowModel) {
            piece->lowModelPath.clear();
        }
    }
    if (piece->model.ptr == 0 || raised != piece->raised) {
        trackPieceLoadModel(piece, NameId<GraphicsNames>(piece->modelPath.c_str()));
    }
    piece->raised = raised;
    trackPieceUpdateTransform(piece);
    if (trackPieceCatalog->hasCombo(piece->id)) {
        for (int i = 0; i < 4; i++) {
            if (piece->pillars[i] != 0) {
                piece->pillars[i]->position.x = piece->position.x;
                piece->pillars[i]->position.z = piece->position.z;
                trackPieceUpdateTransform(piece->pillars[i]);
            }
        }
        trackPieceUpdatePillars(piece, &oldPos, FALSE);
    }
}

// REVISIT: a single-field wrapper for a matrix pointer (match only; also used by trackPieceUpdateMarkers). Here each
// rotation's matrix pointer goes through one so that it takes r6 and the inline's neg/cos r7, as in the ROM (a plain
// MtxFx43* local swaps them in the first rotation).
struct Unk_0210a098_MtxBox {
    MtxFx43* p;
};

// EVIDENCE: turns rotation one step (dir != 0: back) and the models' and pillars' matrices with it. Was
//   func_ov002_02109394.
extern "C" void trackPieceRotate(TrackPiece* piece, int dir) {
    piece->rotation = (dir != 0 ? --piece->rotation : ++piece->rotation) & 3;
    fx32 angle = s_unk_0212b654[piece->rotation];
    Unk_0210a098_MtxBox mb;
    mb.p = &piece->model.ptr->matrix;
    Unk_0210a098_rotY(mb.p, angle);
    if (piece->lowModel.ptr != 0) {
        MI_CpuCopyFast(&piece->model.ptr->matrix, &piece->lowModel.ptr->matrix, sizeof(MtxFx43));
    }
    if (piece->arrow.ptr != 0) {
        fx32 angle = s_unk_0212b654[piece->rotation];
        Unk_0210a098_MtxBox mb;
        mb.p = &piece->arrow.ptr->matrix;
        Unk_0210a098_rotY(mb.p, angle);
    }
    if (piece->arch.ptr != 0) {
        fx32 angle = s_unk_0212b654[piece->rotation];
        Unk_0210a098_MtxBox mb;
        mb.p = &piece->arch.ptr->matrix;
        Unk_0210a098_rotY(mb.p, angle);
    }
    for (int i = 0; i < 4; i++) {
        if (piece->pillars[i] != 0) {
            trackPieceRotate(piece->pillars[i], dir);
        }
    }
    trackPieceUpdateTransform(piece);
}

// EVIDENCE: sets rotation, position and gridPos and every model's matrix at once. Was func_ov002_021090bc.
extern "C" void trackPiecePlace(TrackPiece* piece, u8 rot, VecFx32* pos) {
    piece->rotation = rot;
    piece->position.x = pos->x;
    piece->position.y = pos->y;
    piece->position.z = pos->z;
    piece->gridPos.x = FX_Div(piece->position.x, FX32_CONST(32)) >> 12;
    piece->gridPos.y = FX_Div(piece->position.y, FX32_CONST(8)) >> 12;
    piece->gridPos.z = FX_Div(piece->position.z, FX32_CONST(32)) >> 12;
    MtxFx43 mtx;
    Unk_0210a098_rotY(&mtx, s_unk_0212b654[piece->rotation]);
    mtx._30 = pos->x;
    mtx._31 = pos->y;
    mtx._32 = pos->z;
    MI_CpuCopyFast(&mtx, &piece->model.ptr->matrix, sizeof(MtxFx43));
    trackPieceUpdateTransform(piece);
    if (piece->lowModel.ptr != 0) {
        MI_CpuCopyFast(&piece->model.ptr->matrix, &piece->lowModel.ptr->matrix, sizeof(MtxFx43));
    }
    if (piece->arrow.ptr != 0) {
        MI_CpuCopyFast(&mtx, &piece->arrow.ptr->matrix, sizeof(MtxFx43));
    }
    if (piece->arch.ptr != 0) {
        MI_CpuCopyFast(&mtx, &piece->arch.ptr->matrix, sizeof(MtxFx43));
    }
    for (int i = 0; i < 4; i++) {
        if (piece->pillars[i] != 0) {
            fx32 y = ((TrackPieceView*)piece->pillars[i])->getModel()->matrix._31;
            mtx._31 = y;
            MI_CpuCopyFast(&mtx, &((TrackPieceView*)piece->pillars[i])->getModel()->matrix, sizeof(MtxFx43));
        }
    }
}

// EVIDENCE: computes centre (in cells) and size from the shape and rotation; trackPieceUpdateTransform calls it last,
//   RaceTrack's detail pass reads them. Was func_ov002_02108c78.
extern "C" void trackPieceUpdateCentre(TrackPiece* self) {
    TrackPieceShape* shape = trackPieceCatalog->getShape(self->shapeId);
    s32 sx = shape->sx - 1;
    s32 sz = shape->sz - 1;
    if (sx & 1) {
        sx--;
    }
    if (sz & 1) {
        sz--;
    }
    const VecFx32& position = *(const VecFx32*)&self->model.ptr->matrix._30;
    self->centre.x = position.x;
    self->centre.y = position.y;
    self->centre.z = position.z;
    self->centreOffset.y = 0;
    if (self->rotation == 0) {
        self->centreOffset.x = -FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        self->centreOffset.z = FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    } else if (self->rotation == 1) {
        self->centreOffset.x = FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        self->centreOffset.z = FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    } else if (self->rotation == 2) {
        self->centreOffset.x = FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        self->centreOffset.z = -FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    } else if (self->rotation == 3) {
        self->centreOffset.x = -FX_Mul(FX_Div((fx32)((double)(sz << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
        self->centreOffset.z = -FX_Mul(FX_Div((fx32)((double)(sx << 12) + 0.5), FX32_CONST(2)), FX32_CONST(32));
    }
    self->centre.x += self->centreOffset.x;
    self->centre.y += self->centreOffset.y;
    self->centre.z += self->centreOffset.z;
    self->centre.x = FX_Div(self->centre.x, FX32_CONST(32));
    self->centre.y = FX_Div(self->centre.y, FX32_CONST(8));
    self->centre.z = FX_Div(self->centre.z, FX32_CONST(32));
    self->size = (shape->sx > shape->sz)
        ? (fx32)((double)(shape->sx << 12) + 0.5)
        : (fx32)((double)(shape->sz << 12) + 0.5);
    RaceSetup* raceSetup_ = raceSetup;
    if ((self->id == 106 || self->id == 101) && raceSetup_->environment == 1 && raceSetup_->difficulty == 0 && raceSetup_->trackNumber == 1) {
        self->size = FX32_CONST(10);
    }
}

// EVIDENCE: adds (collisionEnabled != 0) or removes the piece's collision mesh in the collision world (createTrimesh/addShape/removeShape), and its
//   pillars'. Was func_ov002_02108b6c.
extern "C" void trackPieceSetCollision(TrackPiece* self, int collisionEnabled) {
    if (collisionEnabled == self->collisionEnabled) {
        return;
    }
    CollisionWorldBase* phys = CollisionWorldBase::s_instance;
    self->collisionEnabled = collisionEnabled;
    if (self->collisionEnabled) {
        if (self->collision == 0) {
            self->collision = (TrimeshPrimitive*)phys->createTrimesh(NameId<GraphicsNames>(self->dupCollisionName), (u32)-1);
            self->collision->transformMeshFromOriginal((u32)&self->model.ptr->matrix, (u32)&self->inverseMatrix);
        }
        phys->addShape(self->collision);
    } else {
        phys->removeShape(self->collision);
        self->collision = 0;
    }
    if (self->pillars[0] != 0) {
        for (int i = 0; i < 4; i++) {
            if (self->pillars[i] != 0) {
                trackPieceSetCollision(self->pillars[i], collisionEnabled);
            }
        }
    }
}

// EVIDENCE: trackPieceLoadModel of the piece's own modelPath; EditorTestDrive::startTestDrive calls it on the start
//   piece before handing its model to the scene. Was func_ov002_02108b28.
extern "C" void trackPieceReloadModel(TrackPiece* piece) {
    trackPieceLoadModel(piece, NameId<GraphicsNames>(piece->modelPath.c_str()));
}

// REVISIT: graphicsManager read through an inline (match only): written out, `gfx` is given earlier and r4..r7 rotate
// (the ROM has gfx r4, layer r5, list/new visual r6, flag r7).
static inline GraphicsManagerBase* Unk_0210a098_gfx() {
    return graphicsManager;
}

// EVIDENCE: replaces model (and lowModel) by new visuals of key / lowModelPath, turned by rotation. Was
//   func_ov002_0210859c.
extern "C" void trackPieceLoadModel(TrackPiece* piece, const NameId<GraphicsNames>& key) {
    Layer* layer = application->getLayer(1);
    if (piece->model.ptr != 0) {
        layer->removeVisual(piece->model.ptr);
        piece->model = 0;
    }
    if (piece->lowModel.ptr != 0) {
        layer->removeVisual(piece->lowModel.ptr);
        piece->lowModel = 0;
    }
    s32 env = raceSetup->environment;
    GraphicsManagerBase* gfx = Unk_0210a098_gfx();
    piece->cull = 1;
    for (int i = 0; i < 6; i++) {
        if (piece->id == s_unk_0212b674[env][i]) {
            piece->cull = 0;
        }
    }
    u8 flag = piece->cull;
    piece->model = new (visual3dPool) Visual3d();
    setModel(piece->model.ptr, key);
    piece->model.ptr->drawOrder = s_unk_0212b650[0];
    piece->model.ptr->visible = 0;
    piece->model.ptr->cull = flag;
    Unk_0210a098_rotY(&piece->model.ptr->matrix, s_unk_0212b654[piece->rotation]);
    trackPieceUpdateTransform(piece);
    layer->addVisual(piece->model.ptr);
    gfx->loadModel(key, FALSE);
    gfx->makeVisual3dContext(piece->model.ptr);
    if (piece->hasLowModel) {
        piece->lowModel = new (visual3dPool) Visual3d();
        setModel(piece->lowModel.ptr, NameId<GraphicsNames>(piece->lowModelPath.c_str()));
        piece->lowModel.ptr->drawOrder = s_unk_0212b650[1];
        MI_CpuCopyFast(&piece->model.ptr->matrix, &piece->lowModel.ptr->matrix, sizeof(MtxFx43));
        piece->lowModel.ptr->visible = 1;
        piece->lowModel.ptr->cull = flag;
        layer->addVisual(piece->lowModel.ptr);
        gfx->loadModel(NameId<GraphicsNames>(piece->lowModelPath.c_str()), FALSE);
        gfx->makeVisual3dContext(piece->lowModel.ptr);
    } else {
        piece->model.ptr->visible = 1;
    }
}

// EVIDENCE: switches the piece (and its pillars) to collision variant a: loads the CollisionMesh "<modelPath><a>_dup"
//   (the "_dup.hzc" files trackLoaderListFiles lists) and names it in dupCollisionName. Was func_ov002_02108438.
extern "C" void trackPieceSetDupCollision(TrackPiece* self, int dupIndex) {
    if (self->id == -1) {
        return;
    }
    trackPieceSetCollision(self, 0);
    self->dupIndex = dupIndex;
    char buf[128];
    snprintf(buf, 127, "%s%d_dup", self->modelPath.c_str(), dupIndex);
    Singleton<ResourceTable<CollisionMeshTable> >::getInstance()->get(
        NameId<GraphicsNames>(buf), false);
    self->dupCollisionName.assign(buf);
    if (self->pillars[0] != 0) {
        for (int i = 0; i < 4; i++) {
            if (self->pillars[i] != 0) {
                trackPieceSetDupCollision(self->pillars[i], dupIndex);
            }
        }
    }
}

// EVIDENCE: sets detailLevel: the models' draw order (s_unk_0212b650[detailLevel]) and their unk_10 flags (model or
//   lowModel by level); RaceTrack sets 0 for the near pieces and 1.. by distance (raceTrackSetDetailLevels). Was
//   trackPieceSetDetailLevel.
extern "C" void trackPieceSetDetailLevel(TrackPiece* self, int detailLevel, u8 lowOrderOffset) {
    u8 drawOrder = s_unk_0212b650[detailLevel];
    self->model.ptr->drawOrder = drawOrder;
    if (self->lowModel.ptr != 0) {
        self->lowModel.ptr->drawOrder = drawOrder + lowOrderOffset;
    }
    self->detailLevel = detailLevel;
    if (!self->hasLowModel && detailLevel == 1) {
        self->model.ptr->visible = 1;
        return;
    }
    if (detailLevel == 1 || detailLevel == 2) {
        self->model.ptr->visible = 0;
        if (self->lowModel.ptr != 0) {
            self->lowModel.ptr->visible = 1;
        }
    } else if (detailLevel == 0) {
        self->model.ptr->visible = 1;
        if (self->lowModel.ptr != 0) {
            self->lowModel.ptr->visible = 0;
        }
    } else {
        self->model.ptr->visible = 0;
        if (self->lowModel.ptr != 0) {
            self->lowModel.ptr->visible = 0;
        }
    }
}

// EVIDENCE: turns off the low model's useAmbient/useDiffuse and sets useAlpha to useAlpha with alpha 30 (useAlpha) or 31: the
//   model's materials are drawn with polygon alpha 30 (just translucent) when a; the race's detail pass gives 1 to the
//   (up to 3) farthest pieces of detailPieces and 0 to the others. Why those pieces are drawn translucent is not
//   known. Was func_ov002_02108330.
extern "C" void trackPieceSetLowModelTranslucent(TrackPiece* self, bool useAlpha) {
    Visual3d* lowModel = self->lowModel.ptr;
    if (lowModel == 0) {
        return;
    }
    lowModel->useAmbient = 0;
    lowModel->useDiffuse = 0;
    lowModel->useAlpha = useAlpha;
    self->lowModel.ptr->alpha = useAlpha ? 30 : 31;
}

// EVIDENCE: puts the model's matrix at position plus the shape's offset for its size and rotation, then the markers,
//   the low model and the inverse matrix inverseMatrix. Was func_ov002_02107ca4.
extern "C" void trackPieceUpdateTransform(TrackPiece* piece) {
    TrackPieceShape* shape = trackPieceCatalog->getShape(piece->shapeId);
    if (shape->sx == 1 && shape->sz == 1) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position;
    } else if (shape->sx == 1 && shape->sz == 2) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_00[piece->rotation];
    } else if (shape->sx == 1 && shape->sz == 3) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_01[piece->rotation];
    } else if (shape->sx == 1 && shape->sz == 6) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_02[piece->rotation];
    } else if (shape->sx == 2 && shape->sz == 1) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_03[piece->rotation];
    } else if (shape->sx == 2 && shape->sz == 2) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_04[piece->rotation];
    } else if (shape->sx == 2 && shape->sz == 3) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_05[piece->rotation];
    } else if (shape->sx == 3 && shape->sz == 1) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_08[piece->rotation];
    } else if (shape->sx == 3 && shape->sz == 2) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_07[piece->rotation];
    } else if (shape->sx == 3 && shape->sz == 3) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_06[piece->rotation];
    } else if (shape->sx == 4 && shape->sz == 2) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_09[piece->rotation];
    } else if (shape->sx == 4 && shape->sz == 3) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_10[piece->rotation];
    } else if (shape->sx == 4 && shape->sz == 4) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_11[piece->rotation];
    } else if (shape->sx == 5 && shape->sz == 5) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_12[piece->rotation];
    } else if (shape->sx == 7 && shape->sz == 4) {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position + s_off_13[piece->rotation];
    } else {
        *(TrackPieceVec*)&piece->model.ptr->matrix._30 = piece->position;
    }
    if (piece->id != -1) {
        trackPieceUpdateMarkers(piece);
    }
    if (piece->lowModel.ptr != 0) {
        MI_CpuCopyFast(&piece->model.ptr->matrix, &piece->lowModel.ptr->matrix, sizeof(MtxFx43));
    }
    MI_CpuCopyFast(&piece->model.ptr->matrix, &piece->inverseMatrix, sizeof(MtxFx43));
    MTX_Inverse43(&piece->inverseMatrix, &piece->inverseMatrix);
    trackPieceUpdateCentre(piece);
}

// EVIDENCE: deletes the pillars if not raised, else (re)creates them when the height changed. Was
//   func_ov002_02107bb4.
extern "C" void trackPieceUpdatePillars(TrackPiece* self, VecFx32* oldPos, BOOL force) {
    if (!self->raised) {
        for (u8 i = 0; i < 4; i++) {
            if (self->pillars[i] != 0) {
                delete self->pillars[i];
                self->pillars[i] = 0;
            }
        }
        return;
    }
    if (self->pillars[0] == 0) {
        trackPieceCreatePillars(self);
        return;
    }
    if (!force && oldPos->y == self->position.y) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (self->pillars[i] != 0) {
            delete self->pillars[i];
            self->pillars[i] = 0;
        }
    }
    trackPieceCreatePillars(self);
}

// EVIDENCE: creates pillars: for each set bit of the height (1, 2, 4, 8 cells) a TrackPiece of the catalog's combo
//   part, stacked from the ground (rally piece 45 stops at a piece 57 below). Was func_ov002_02107978.
extern "C" void trackPieceCreatePillars(TrackPiece* self) {
    TrackPieceInfoView* entry = trackPieceCatalog->getPiece(self->id);
    s32 base = 0;
    u8 gridY = self->gridPos.y;
    if (gridY > 15 || gridY == 0) {
        return;
    }
    if (self->id == 45 && raceSetup->environment == 2) {
        VecFx32 pos;
        pos.x = self->position.x;
        pos.y = self->position.y;
        pos.z = self->position.z;
        for (int y = gridY; y >= 0; y--) {
            pos.y = (fx32)((double)(y * 0x8000) + 0.5);
            TrackPiece* found;
            s32 mode = raceSetup->mode;
            // REVISIT: split bool avoids mwcc folding mode == 7 || mode == 6 into sub #6; cmp #1.
            bool isEd = (mode == 7 || mode == 6);
            if (isEd) {
                found = editorGridPieceAt(editorGrid, &pos);
            } else {
                found = raceTrackGetPieceAt(raceTrack, &pos);
            }
            if (found != 0 && found->id == 57) {
                if (y == 1) {
                    return;
                }
                if (found->position.y + 0x8000 >= self->position.y) {
                    return;
                }
                s32 diff = gridY - y;
                if (diff == 1) {
                    return;
                }
                gridY = diff - 1;
                base = y + 1;
                if (y == 1) {
                    base--;
                    gridY++;
                }
                break;
            }
        }
    }
    u8 idx = 0;
    for (u8 i = 0; i < 4; i++) {
        if (gridY & 1) {
            VecFx32 pos;
            pos.x = self->position.x;
            pos.y = self->position.y;
            pos.z = self->position.z;
            pos.y = (fx32)((double)(base * 0x8000) + 0.5) + 0x59a;
            self->pillars[idx] = new TrackPiece(entry->comboParts[i], &pos, self->rotation);
            idx++;
            base += s_unk_0212b64c[i];
        }
        gridY >>= 1;
    }
}

static inline BOOL Unk_0210a098_isFinish(TrackPiece* self) {
    if (self == 0) {
        return FALSE;
    }
    s32 id = self->id;
    if (id == 7) {
        return TRUE;
    }
    if (raceSetup->environment == 2 && (id == 32 || id == 43 || id == 59)) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL Unk_0210a098_isStart(TrackPiece* self) {
    if (self == 0) {
        return FALSE;
    }
    s32 id = self->id;
    if (id == 4) {
        return TRUE;
    }
    if (raceSetup->environment == 2 && (id == 31 || id == 42 || id == 58)) {
        return TRUE;
    }
    return FALSE;
}

// REVISIT: single-field scalarized wrappers put cfg above parameter e and let AC's rotY matrix pointer take r6,
// forcing cfg into r7 (matching ROM r4=entry, r5=e, r6=temp, r7=cfg). Unk_0210a098_MtxBox is defined above
// trackPieceRotate.
struct Unk_0210a098_CfgBox {
    RaceSetup* p;
};

static inline void Unk_0210a098_rotAxis(MtxFx43* m, const TrackPieceVec& axis, fx32 rad) {
    fx16 s = Unk_0210a098_sinRad(rad);
    fx16 c = Unk_0210a098_cosRad(rad);
    MTX_RotAxis43(m, (const VecFx32*)&axis, s, c);
}

// EVIDENCE: for start/finish/multilap/checkpoint pieces makes and places the "Arrow*" and "Arch*" models by the
//   catalog's marker vectors; hides them for others. Was func_ov002_02106d48.
extern "C" void trackPieceUpdateMarkers(TrackPiece* self) {
    if (!trackPieceIsCheckpoint(self) && !Unk_0210a098_isFinish(self) && !Unk_0210a098_isStart(self) && !trackPieceIsMultilap(self)) {
        return;
    }
    if (showPieceMarkers) {
        // REVISIT: cfg wrapped in Unk_0210a098_CfgBox and declared before entry so mwcc colours entry=r4, e=r5, cfg=r7.
        Unk_0210a098_CfgBox cfg;
        TrackPieceInfoView* entry;
        MtxFx43 mtx;
        entry = trackPieceCatalog->getPiece(self->id);
        cfg.p = raceSetup;

        if (self->arrow.ptr == 0) {
            std::string name("Tracks/");
            name += raceSetupGetEnvironmentShortName(cfg.p);
            const char* suffix;
            if (Unk_0210a098_isStart(self)) {
                suffix = "/ArrowStart";
            } else if (Unk_0210a098_isFinish(self)) {
                suffix = "/ArrowFinish";
            } else if (trackPieceIsMultilap(self)) {
                suffix = "/ArrowMultilap";
            } else if (trackPieceIsCheckpoint(self)) {
                suffix = "/ArrowCheckpoint";
            } else {
                suffix = 0;
            }
            name += suffix;
            self->arrow = new (visual3dPool) Visual3d();
            setModel(self->arrow.ptr, NameId<GraphicsNames>(name.c_str()));
            self->arrow.ptr->drawOrder = 20;
            graphicsManager->loadModel(NameId<GraphicsNames>(name.c_str()), FALSE);
            application->getLayer(1)->addVisual(self->arrow.ptr);
        }

        Unk_0210a098_rotY(&mtx, s_unk_0212b664[self->rotation]);
        VecFx32 dir;
        VecFx32 off;
        dir.x = entry->direction.x;
        dir.y = entry->direction.y;
        dir.z = entry->direction.z;
        MTX_MultVec33(&dir, (MtxFx33*)&mtx, &dir);
        mtxBasisFromDirection(&self->arrow.ptr->matrix, (VecFx32*)&self->position, &dir, (VecFx32*)&TrackPieceVec(0, FX32_CONST(1), 0));

        if (self->raised) {
            off.x = entry->raisedOffset.x;
            off.y = entry->raisedOffset.y;
            off.z = entry->raisedOffset.z;
        } else {
            off.x = entry->groundOffset.x;
            off.y = entry->groundOffset.y;
            off.z = entry->groundOffset.z;
        }
        MTX_MultVec33(&off, (MtxFx33*)&self->model.ptr->matrix, &off);
        *(TrackPieceVec*)&self->arrow.ptr->matrix._30 += off;

        if (self->id == 129 && cfg.p->environment == 0) {
            MTX_Identity43(&self->arrow.ptr->matrix);
            Unk_0210a098_rotAxis(&self->arrow.ptr->matrix, TrackPieceVec(-4095, 0, 0), 0x1922);
            *(TrackPieceVec*)&self->arrow.ptr->matrix._30 = self->position;
            self->arrow.ptr->matrix._32 += FX32_CONST(8);
        }
        self->arrow.ptr->visible = 1;

        if (self->arch.ptr == 0) {
            std::string name("Tracks/");
            name += raceSetupGetEnvironmentShortName(cfg.p);
            const char* suffix;
            if (Unk_0210a098_isStart(self)) {
                suffix = "/ArchStart";
            } else if (Unk_0210a098_isFinish(self)) {
                suffix = "/ArchFinish";
            } else if (trackPieceIsMultilap(self)) {
                suffix = "/ArchMultilap";
            } else if (trackPieceIsCheckpoint(self)) {
                suffix = "/ArchCheckpoint";
            } else {
                suffix = 0;
            }
            name += suffix;
            self->arch = new (visual3dPool) Visual3d();
            setModel(self->arch.ptr, NameId<GraphicsNames>(name.c_str()));
            self->arch.ptr->drawOrder = 20;
            graphicsManager->loadModel(NameId<GraphicsNames>(name.c_str()), FALSE);
            application->getLayer(1)->addVisual(self->arch.ptr);
        }

        // REVISIT: local angle + Unk_0210a098_MtxBox match ROM's r6=m, r7=cfg, r8=neg/cos, r9=rad, sl=neg2.
        fx32 angle = s_unk_0212b654[self->rotation];
        Unk_0210a098_MtxBox mb;
        mb.p = &self->arch.ptr->matrix;
        Unk_0210a098_rotY(mb.p, angle);
        *(TrackPieceVec*)&self->arch.ptr->matrix._30 = self->position;
        if (self->raised) {
            off.x = entry->raisedOffset.x;
            off.y = entry->raisedOffset.y;
            off.z = entry->raisedOffset.z;
        } else {
            off.x = entry->groundOffset.x;
            off.y = entry->groundOffset.y;
            off.z = entry->groundOffset.z;
        }
        MTX_MultVec33(&off, (MtxFx33*)&self->model.ptr->matrix, &off);
        *(TrackPieceVec*)&self->arch.ptr->matrix._30 += off;

        if (self->id == 129 && cfg.p->environment == 0) {
            MTX_Identity43(&self->arch.ptr->matrix);
            Unk_0210a098_rotAxis(&self->arch.ptr->matrix, TrackPieceVec(-4095, 0, 0), 0x1922);
            *(TrackPieceVec*)&self->arch.ptr->matrix._30 = self->position;
            self->arch.ptr->matrix._32 += FX32_CONST(8);
        }
        self->arch.ptr->visible = 1;
    } else {
        if (self->arrow.ptr != 0) {
            self->arrow.ptr->visible = 0;
        }
        if (self->arch.ptr != 0) {
            self->arch.ptr->visible = 0;
        }
    }
}

// EVIDENCE: position / (32, 8, 32) as whole cells (what trackLoaderPack writes). Was func_ov002_02106cec.
extern "C" void trackPieceGetGridPos(TrackPiece* self, s32* x, s32* y, s32* z) {
    *x = FX_Div(self->position.x, FX32_CONST(32)) >> 12;
    *y = FX_Div(self->position.y, FX32_CONST(8)) >> 12;
    *z = FX_Div(self->position.z, FX32_CONST(32)) >> 12;
}

// EVIDENCE: piece 4 (rally: 31, 42, 58); the same test picks "/ArrowStart" and "/ArchStart". Was
//   func_ov002_02106c90.
extern "C" BOOL trackPieceIsStart(TrackPiece* self) {
    if (self == 0) {
        return FALSE;
    }
    s32 id = self->id;
    if (id == 4) {
        return TRUE;
    }
    if (raceSetup->environment == 2 && (id == 31 || id == 42 || id == 58)) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: piece 7 (rally: 32, 43, 59); the same test picks "/ArrowFinish" and "/ArchFinish". Was
//   func_ov002_02106c34.
extern "C" BOOL trackPieceIsFinish(TrackPiece* self) {
    if (self == 0) {
        return FALSE;
    }
    s32 id = self->id;
    if (id == 7) {
        return TRUE;
    }
    if (raceSetup->environment == 2 && (id == 32 || id == 43 || id == 59)) {
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: picks "/ArrowMultilap" and "/ArchMultilap" (pieces 23 stadium, 16 desert, 18/60 rally). Was
//   func_ov002_02106bc0.
extern "C" BOOL trackPieceIsMultilap(TrackPiece* self) {
    if (self == 0) {
        return FALSE;
    }
    s32 id = self->id;
    s32 env = raceSetup->environment;
    if (env == 2) {
        if (id == 18 || id == 60) {
            return TRUE;
        }
    } else if (env == 1) {
        if (id == 16) {
            return TRUE;
        }
    } else if (env == 0) {
        if (id == 23) {
            return TRUE;
        }
    }
    return FALSE;
}

// EVIDENCE: picks "/ArrowCheckpoint" and "/ArchCheckpoint" (a list of piece ids per environment). Was
//   func_ov002_02106a20.
extern "C" BOOL trackPieceIsCheckpoint(TrackPiece* self) {
    if (self == 0) {
        return FALSE;
    }
    s32 id = self->id;
    s32 env = raceSetup->environment;
    if (env == 0) {
        switch (id) {
        case 24:
        case 25:
        case 55:
        case 56:
        case 102:
        case 103:
        case 111:
        case 112:
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
        case 128:
        case 129:
            return TRUE;
        }
    } else if (env == 2) {
        switch (id) {
        case 19:
        case 24:
        case 33:
        case 44:
        case 61:
            return TRUE;
        }
    } else if (env == 1) {
        switch (id) {
        case 17:
        case 24:
        case 51:
        case 107:
            return TRUE;
        }
    }
    return FALSE;
}

// REVISIT: dead-stripped table to force mwcc's @stringBase0 literal order to match ROM (.data 0x0212ceb4..0x0212d008).
static const char* const s_str_order[] = {
    "/ArchStart", "/ArchFinish", "/ArchMultilap", "/ArchCheckpoint",
    "/ArrowStart", "/ArrowFinish", "/ArrowMultilap", "/ArrowCheckpoint",
};

static u8 s_pad_16[9];
static u8 s_pad_17[114];
static u8 s_pad_18[56];