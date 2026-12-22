// Overlay 2, 0x0212437c..0x021267d4 (.text), 0x0212b784..0x0212b7d0 (.rodata),
// 0x0212e674..0x0212e678 (.bss): one translation unit, all ARM code.
//
// EditorGrid (track editor grid/placement & undo/redo manager, singleton editorGrid).
#include <nitro.h>

#include <string.h>
#include <vector>

#include <nitro/code32.h>

// ---- external types & declarations ----

template <typename T>
class CollisionWorldHolder {
public:
    static T* s_instance;
};

class CollisionWorldBase : public CollisionWorldHolder<CollisionWorldBase> {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void createSphere();
    virtual void createBox();
    virtual void createPlane();
    virtual void createTrimesh();
    virtual void createTrimeshWithGrid();
    virtual void collideShapes();
    virtual void castSegment();
    virtual void setQueryMasks();
    virtual void queueSegment();
    virtual void castQueuedSegments();
    virtual void collideShape();
    virtual void addShape();
    virtual void removeShape();
    virtual void removeAllShapes();
    virtual void releaseMeshes();
};

// EVIDENCE: TrackPiece::gridPos's type (grid x, y, z). Was Unk_0210a098_GridPos.
struct GridPos {
    s32 x;
    s32 y;
    s32 z;
};

struct TrackPiece {
    s32 id;       // piece id See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_00.
    s32 shapeId;       // shape id See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_04.
    u8 unk_08[0x20];
    VecFx32 position;   // world pos See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_28.
    GridPos gridPos; // grid x, y, z See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_34.
    u8 unk_40[0x5c];
    u8 rotation;        // rotation (0..3) See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9c.
    u8 collisionEnabled;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9d.
    u8 raised;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9e.
    u8 fixed;         // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9F.
    u8 hasLowModel;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_a0.
    u8 unk_a1;
    u8 fullEnvCost;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_a2.
    u8 unk_a3;
    u8 unk_a4[0x0c];
    s32 pillars;       // has pillar / supports See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_b0.
    u8 unk_b4[0x0c];

    const VecFx32& getPos() const { return position; }

    TrackPiece(u32 id_, VecFx32* pos, int rot); // int: symbols.txt / src/editor/track_editor.cpp mangle it `i`
    ~TrackPiece();
};

struct TrackPieceShape {
    s32 id;
    u8 sx;
    u8 sy;
    u8 sz;
    u8 unk_0b;
    virtual const u8* getGrid() const = 0;
};

struct TrackPieceInfo {
    s32 id;
    s32 shapeId;
    u8 cost;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp. Was unk_08.
    u8 envCost;  // See src/overlay2/ov002_puzzle_test_result_screen.cpp. Was unk_09.
};

struct TrackPieceCatalog {
    u8 pad[24];
    TrackPieceCatalog();
    TrackPieceShape* getShape(s32 shapeId);
    TrackPieceInfo* getPiece(s32 pieceId);
    bool hasCombo(s32 pieceId);
};

struct RaceSetup {
    u8 unk_00[0x10];
    s32 mode; // mode (7 = puzzle?) See src/race/race_setup.cpp. Was unk_10.
    u8 unk_14[0x0c];
    s32 environment; // environment (0, 1, 2) See src/race/race_setup.cpp. Was unk_20.
};

// EVIDENCE: a view of GraphicsManager (graphicsManager). Was Unk_020e54c4.
struct GraphicsManagerView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void releaseAllModels();  // GraphicsManager::releaseAllModels
};

extern "C" {
extern GraphicsManagerView* graphicsManager;
extern RaceSetup* raceSetup;
extern u8* progression;
extern void* editorUi;
extern u8 showPieceMarkers;
extern void* raceTrack;
extern TrackPieceCatalog* trackPieceCatalog;

void editorUiOnPieceRemoved(void* mgr, TrackPiece* piece);
void editorUiOnPiecePlaced(void* mgr, TrackPiece* piece);
void editorUiUpdateMeter(void* mgr);
void editorUiEnableRedo(void* mgr, s32 enable);
void editorUiEnableUndo(void* mgr, s32 enable);
BOOL trackPieceIsMultilap(TrackPiece* piece);
BOOL trackPieceIsStart(TrackPiece* piece);
void trackPieceGetGridPos(TrackPiece* piece, s32* x, s32* y, s32* z);
void trackPieceUpdateMarkers(TrackPiece* piece);
void trackPieceUpdatePillars(TrackPiece* piece, VecFx32* pos, s32 flag);
void raceTrackOnFinishLine(void* self, s32 unused);
const u8* rotateShapeGrid(u8 rot, TrackPieceShape* shape);
}

// ---- rodata ----

// EVIDENCE: envCost's limit by raceSetup->environment (editorGridIsFull, editorGridEnvCostLevel). Was
//   data_ov002_0212b784.
static const s32 envCostLimits[3] = { 310, 300, 290 };
// EVIDENCE: by grid height: the cost a piece's pillars add (twice for envCost <= 5) in editorGridAddPiece/RemovePiece.
//   Was data_ov002_0212b790.
static const s32 pillarCostByHeight[16] = {
    0, 2, 2, 4, 2, 4, 4, 5, 2, 4, 4, 5, 4, 5, 4, 6
};

// ---- types ----

// EVIDENCE: one step of the editor's undo/redo: editorGridAddPiece writes action 0 with the piece's place, id and
//   rotation, editorGridRemovePiece action 1; editorGridUndo/editorGridRedo replay it reversed or as is, a groupId at a
//   time. Was Unk_ov002_0212e674_Undo.
struct EditorUndoEntry {
    s32 action;    // 0x00: 0 = add, 1 = remove
    VecFx32 pos;   // 0x04
    u32 pieceId;   // 0x10
    u8 rot;        // 0x14
    u8 pad_15;     // 0x15
    u16 groupId;   // 0x16
};

// EVIDENCE: the track editor's grid: the pieces placed (127 slots, slot 0 unused), a 20 x 20 x 20 grid of the slot in
//   each cell (32 x 8 x 32 units each, editorGridToCell), and the undo/redo stacks the undo and redo buttons
//   (ids 11/12 in src/overlay2/ov002_editor_ui.cpp) replay. TrackEditor (the editor) creates it at editorGrid (data_ov002_0212e674) and
//   the save screens read its pieceCount ("CustomDataBlocks"). Was Unk_ov002_0212e674.
struct EditorGrid {
    TrackPiece* pieces[127];                  // 0x000..0x1fc
    std::vector<EditorUndoEntry*> undoStack;  // EVIDENCE: editorGridPushUndo / editorGridUndo pop. Was unk_1fc.
    std::vector<EditorUndoEntry*> redoStack;  // EVIDENCE: editorGridUndo pushes, editorGridRedo pops. Was unk_208.
    std::vector<EditorUndoEntry*> undoPool;   // EVIDENCE: 35 free entries made by the constructor. Was unk_214.
    std::vector<u32> unusedIds;  // EVIDENCE: ids of which no piece is left; editorGridUpdate drops their resources. Was unk_220.
    s32 unloadTimer;             // EVIDENCE: 300 frames between two of those drops (editorGridUpdate). Was unk_22c.
    u8 grid[20][20][20];                      // 0x230..0x2170 (y, x, z)
    s32 pieceCount;  // EVIDENCE: +1 per piece added, -1 per removed; full at 126 (editorGridIsFull). Was unk_2170.
    // EVIDENCE: + the piece's TrackPieceInfo::cost (and pillars) per piece; full at 260 (editorGridIsFull); the
    //   meter shows it (editorGridCostLevel). Was unk_2174.
    // NOTE: what the cost stands for (memory, polygons, ...) is not known.
    s32 cost;
    // EVIDENCE: + TrackPieceInfo::envCost for the first piece of an id (1 for repeats); full at envCostLimits[environment]
    //   (310/300/290); the meter shows it (editorGridEnvCostLevel). Was unk_2178.
    s32 envCost;
    u16 undoGroup;   // EVIDENCE: the last undo group id (editorGridNewUndoGroup, never 0). Was unk_217c.

    EditorGrid();
    ~EditorGrid();
};

EditorGrid* editorGrid;

// ---- forward declarations ----

extern "C" {
void finishLinePartInit();
void finishLinePartOnEnter();
void finishLinePartOnStay();
void finishLinePartOnLeave();
void finishLinePartUpdate();
void finishLinePartReset();
void finishLinePartSetPosition();
void finishLinePartSetMatrix();
void editorGridUpdate(EditorGrid* self);
void editorGridAddPieces(EditorGrid* self, std::vector<TrackPiece*>* list, BOOL locked);
EditorUndoEntry* editorGridAddPiece(EditorGrid* self, TrackPiece* piece, BOOL recordUndo, u16 groupId);
BOOL editorGridRemovePieceAt(EditorGrid* self, VecFx32* pos, BOOL recordUndo, u16 groupId);
BOOL editorGridRemovePiece(EditorGrid* self, TrackPiece* piece, BOOL recordUndo, u16 groupId);
u16 editorGridNewUndoGroup(EditorGrid* self);
void editorGridClear(EditorGrid* self, BOOL forceAll);
TrackPiece* editorGridPieceAt(EditorGrid* self, VecFx32* pos);
TrackPiece* editorGridFindStart(EditorGrid* self);
BOOL editorGridIsOccupied(EditorGrid* self, VecFx32* pos);
s32 editorGridCostLevel(EditorGrid* self);
s32 editorGridEnvCostLevel(EditorGrid* self);
BOOL editorGridFits(EditorGrid* self, TrackPiece* piece);
TrackPiece* editorGridFindOverlap(EditorGrid* self, TrackPiece* piece);
BOOL editorGridOverlapsFixed(EditorGrid* self, TrackPiece* piece);
BOOL editorGridIsFull(EditorGrid* self);
void editorGridPushUndo(EditorGrid* self, EditorUndoEntry* entry);
void editorGridUndo(EditorGrid* self);
void editorGridRedo(EditorGrid* self);
void editorGridUpdateMarkers(EditorGrid* self, u8 flag);
BOOL editorGridHasSameNeighbour(EditorGrid* self, TrackPiece* piece);
BOOL editorGridToCell(EditorGrid* self, VecFx32* pos, s32* outX, s32* outY, s32* outZ);
TrackPiece* editorGridFindUndoPiece(EditorGrid* self, EditorUndoEntry* entry);
}

// ---- trailing stubs (emitted at 0x0212679c..0x021267d4) ----

// EVIDENCE: FinishLineTrigger's slots call them (its constructor, testPoint's stay/leave cases, update, reset,
//   setPosition, setMatrix); all empty. (Each one's old name is on it.)
extern "C" void finishLinePartInit() {}  // Was func_ov002_021267d0.

// EVIDENCE: the finish line trigger's testPoint (was vf6) calls it when a point comes inside its plane square (the slot that is
//   CameraTriggerPart::onEnter in gaTrigger; src/overlay2/ov002_track_editor.cpp's FinishLineTrigger); it reports the finish
//   line to raceTrackOnFinishLine. Was func_ov002_021267b4.
extern "C" void finishLinePartOnEnter() {
    raceTrackOnFinishLine(raceTrack, 1);
}

extern "C" void finishLinePartOnStay() {}  // Was func_ov002_021267b0.
extern "C" void finishLinePartOnLeave() {}  // Was func_ov002_021267ac.
extern "C" void finishLinePartUpdate() {}  // Was func_ov002_021267a8.
extern "C" void finishLinePartReset() {}  // Was func_ov002_021267a4.
extern "C" void finishLinePartSetPosition() {}  // Was func_ov002_021267a0.
extern "C" void finishLinePartSetMatrix() {}  // Was func_ov002_0212679c.

// ---- EditorGrid implementation (in reverse ROM order) ----

EditorGrid::EditorGrid() {
    undoStack.reserve(36);
    redoStack.reserve(36);
    undoPool.reserve(36);
    for (u32 i = 0; i < 35; i++) {
        undoPool.push_back(new EditorUndoEntry);
    }
    memset(grid, 0, sizeof(grid));
    memset(pieces, 0, sizeof(pieces));
    pieceCount = 0;
    cost = 0;
    envCost = 0;
    undoGroup = 0;
    unusedIds.reserve(127);
    unloadTimer = 300;
    if (trackPieceCatalog == NULL) {
        trackPieceCatalog = new TrackPieceCatalog();
    }
}

EditorGrid::~EditorGrid() {
    editorGridClear(this, TRUE);
    while (!undoPool.empty()) {
        EditorUndoEntry* entry = undoPool.back();
        undoPool.pop_back();
        if (entry != NULL) {
            delete entry;
        }
    }
}

static inline void pushRedo(EditorGrid* self, EditorUndoEntry* entry) {
    self->redoStack.push_back(entry);
    editorUiEnableRedo(editorUi, 1);
}

static inline void clearRedo(EditorGrid* self) {
    if (!self->redoStack.empty()) {
        for (s32 i = 0; i < self->redoStack.size(); i++) {
            EditorUndoEntry* entry = self->redoStack[i];
            self->undoPool.push_back(entry);
        }
        self->redoStack.clear();
    }
    editorUiEnableRedo(editorUi, 0);
}

static inline s32 countPiecesById(EditorGrid* self, u32 id) {
    s32 count = 0;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && id == (u32)self->pieces[i]->id) {
            count++;
        }
    }
    return count;
}

// EVIDENCE: the grid's frame (TrackEditor's update calls it): every 300 frames it takes one id off unusedIds and, if
//   no piece of it is left, drops the graphics and collision resources. Was func_ov002_0212647c.
extern "C" void editorGridUpdate(EditorGrid* self) {
    self->unloadTimer--;
    if (self->unloadTimer > 0) {
        return;
    }
    if (!self->unusedIds.empty()) {
        s32 count = 0;
        s32 i = 0;
        u32 id = self->unusedIds.back();
        self->unusedIds.pop_back();
        for (; i < 127; i++) {
            if (self->pieces[i] != NULL && id == (u32)self->pieces[i]->id) {
                count++;
            }
        }
        if (count == 0) {
            graphicsManager->releaseAllModels();
            CollisionWorldBase::s_instance->releaseMeshes();
        }
    }
    self->unloadTimer = 300;
}

// EVIDENCE: adds a loaded track's pieces (rally: id 57 first) without undo; `locked` marks them fixed (TrackPiece::fixed), as
//   the puzzle's given pieces; then greys out undo and redo. Was func_ov002_0212632c.
extern "C" void editorGridAddPieces(EditorGrid* self, std::vector<TrackPiece*>* list, BOOL locked) {
    s32 n = list->size();
    if (raceSetup->environment == 2) {
        for (s32 i = 0; i < n; i++) {
            TrackPiece* piece = (*list)[i];
            if (piece->id == 57) {
                editorGridAddPiece(self, piece, FALSE, 0);
            }
        }
        for (s32 i = 0; i < n; i++) {
            TrackPiece* piece = (*list)[i];
            if (piece->id != 57) {
                editorGridAddPiece(self, piece, FALSE, 0);
            }
        }
    } else {
        for (s32 i = 0; i < list->size(); i++) {
            editorGridAddPiece(self, (*list)[i], FALSE, 0);
        }
    }
    if (locked) {
        for (s32 i = 0; i < list->size(); i++) {
            (*list)[i]->fixed = 1;
        }
    }
    editorUiEnableRedo(editorUi, 0);
    editorUiEnableUndo(editorUi, 0);
}

// EVIDENCE: puts a piece in a free slot, writes the slot into every grid cell its shape (and pillars) fills, adds its
//   costs and optionally an undo entry (action 0); calls editorUiUpdateMeter. Was func_ov002_02125cf8.
extern "C" EditorUndoEntry* editorGridAddPiece(
    EditorGrid* self, TrackPiece* piece, BOOL recordUndo, u16 groupId) {
    s32 gx, gy, gz;
    editorGridToCell(self, &piece->position, &gx, &gy, &gz);

    u8 slot;
    for (slot = 1; slot < 127; slot++) {
        if (self->pieces[slot] == NULL) {
            self->pieces[slot] = piece;
            self->pieceCount++;
            break;
        }
    }

    TrackPieceShape* shape = trackPieceCatalog->getShape(piece->shapeId);
    const u8* occ = rotateShapeGrid(piece->rotation, shape);
    u8 rot = piece->rotation;
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (rot == 1 || rot == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }

    if (piece->pillars != 0) {
        BOOL isEnv2 = (raceSetup->environment == 2);
        s32 pid = piece->id;
        for (s32 y = 0; y < gy; y++) {
            s32 idx = 0;
            for (s32 z = 0; z < sz; z++) {
                for (s32 x = 1 - sx; x <= 0; x++) {
                    if (isEnv2 && pid == 45) {
                        u8 cell = self->grid[y][(u32)(gx + x)][(u32)(gz + z)];
                        if (cell != 0 && self->pieces[cell]->id == 57) {
                            trackPieceUpdatePillars(piece, &piece->position, 1);
                            idx++;
                            continue;
                        }
                    }
                    if (occ[idx] != 0) {
                        self->grid[y][(u32)(gx + x)][(u32)(gz + z)] = slot;
                    }
                    idx++;
                }
            }
        }
    }

    s32 idx = 0;
    for (s32 y = 0; y < shape->sy; y++) {
        for (s32 z = 0; z < sz; z++) {
            for (s32 x = 1 - sx; x <= 0; x++) {
                if (occ[idx] != 0) {
                    self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)] = slot;
                }
                idx++;
            }
        }
    }

    EditorUndoEntry* undo = NULL;
    if (recordUndo) {
        if (groupId == 0) {
            self->undoGroup++;
            if (self->undoGroup == 0) {
                self->undoGroup++;
            }
            groupId = self->undoGroup;
        }
        undo = self->undoPool.back();
        self->undoPool.pop_back();
        undo->action = 0;
        const VecFx32& ppos = piece->getPos();
        undo->pos.x = ppos.x;
        undo->pos.y = ppos.y;
        undo->pos.z = ppos.z;
        undo->pieceId = piece->id;
        undo->rot = piece->rotation;
        undo->groupId = groupId;
        editorGridPushUndo(self, undo);
        clearRedo(self);
    }

    if (piece->pillars != 0) {
        s32 add2 = 0;
        s32 add1 = 0;
        TrackPieceCatalog* cat = trackPieceCatalog;
        TrackPieceInfo* pinfo = cat->getPiece(piece->id);
        if (cat->hasCombo(piece->id)) {
            s32 y = piece->gridPos.y;
            if (y >= 16) {
                y = 15;
            }
            if (pinfo->envCost > 5) {
                add2 += pillarCostByHeight[y];
                add1 += pillarCostByHeight[y];
            } else {
                add2 += pillarCostByHeight[y] * 2;
                add1 += pillarCostByHeight[y] * 2;
            }
        }
        self->cost += add1;
        self->envCost += add2;
    }

    TrackPieceInfo* pinfo = trackPieceCatalog->getPiece(piece->id);
    self->cost += pinfo->cost;
    s32 count = 0;
    s32 pid = piece->id;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && self->pieces[i]->id == pid) {
            count++;
        }
    }
    if (count == 1) {
        self->envCost += pinfo->envCost;
        piece->fullEnvCost = 1;
    } else if (editorGridHasSameNeighbour(self, piece)) {
        self->envCost += pinfo->envCost;
        piece->fullEnvCost = 1;
    } else {
        self->envCost += 1;
    }
    editorUiUpdateMeter(editorUi);
    return undo;
}

// EVIDENCE: editorGridRemovePiece of the piece in the cell at pos (FALSE if empty). Was func_ov002_02125c80.
extern "C" BOOL editorGridRemovePieceAt(
    EditorGrid* self, VecFx32* pos, BOOL recordUndo, u16 groupId) {
    s32 gx, gy, gz;
    editorGridToCell(self, pos, &gx, &gy, &gz);
    u8 slot = self->grid[gy][gx][gz];
    if (slot == 0) {
        return FALSE;
    }
    return editorGridRemovePiece(self, self->pieces[slot], recordUndo, groupId);
}

// EVIDENCE: the reverse of editorGridAddPiece: clears the piece's cells, records an undo entry (action 1) if asked,
//   subtracts its costs, deletes it and frees its slot. Was func_ov002_02125788.
extern "C" BOOL editorGridRemovePiece(
    EditorGrid* self, TrackPiece* piece, BOOL recordUndo, u16 groupId) {
    u8 slot = 0;
    for (u8 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && self->pieces[i] == piece) {
            slot = i;
            break;
        }
    }
    if (slot == 0) {
        return FALSE;
    }

    u8* cells = &self->grid[0][0][0];
    for (s32 i = 0; i < 8000; i++) {
        if (*cells == slot) {
            *cells = 0;
        }
        cells++;
    }

    if (recordUndo) {
        if (groupId == 0) {
            self->undoGroup++;
            if (self->undoGroup == 0) {
                self->undoGroup++;
            }
            groupId = self->undoGroup;
        }
        EditorUndoEntry* undo = self->undoPool.back();
        self->undoPool.pop_back();
        TrackPiece* slotPiece = self->pieces[slot];
        undo->action = 1;
        const VecFx32& ppos = slotPiece->getPos();
        undo->pos.x = ppos.x;
        undo->pos.y = ppos.y;
        undo->pos.z = ppos.z;
        undo->pieceId = slotPiece->id;
        undo->rot = slotPiece->rotation;
        undo->groupId = groupId;
        editorGridPushUndo(self, undo);
        clearRedo(self);
    }

    TrackPiece* slotPiece = self->pieces[slot];
    BOOL restorePillar = FALSE;
    TrackPiece* above = NULL;
    u8 pid = (u8)slotPiece->id;
    TrackPieceInfo* pinfo;
    u8 fullCost = slotPiece->fullEnvCost;
    if (slotPiece->id == 57 && raceSetup->environment == 2) {
        const VecFx32& ppos = slotPiece->getPos();
        VecFx32 abovePos;
        abovePos.x = ppos.x;
        abovePos.y = ppos.y;
        abovePos.z = ppos.z;
        abovePos.y += 16 * FX32_ONE;
        above = editorGridPieceAt(self, &abovePos);
        if (above != NULL && above->pillars != 0) {
            restorePillar = TRUE;
        }
    }

    if (self->pieces[slot]->pillars != 0) {
        s32 sub2 = 0;
        s32 sub1 = 0;
        TrackPieceCatalog* cat = trackPieceCatalog;
        pinfo = cat->getPiece(piece->id);
        if (cat->hasCombo(piece->id)) {
            s32 y = piece->gridPos.y;
            if (y >= 16) {
                y = 15;
            }
            if (pinfo->envCost > 5) {
                sub2 += pillarCostByHeight[y];
                sub1 += pillarCostByHeight[y];
            } else {
                sub2 += pillarCostByHeight[y] * 2;
                sub1 += pillarCostByHeight[y] * 2;
            }
        }
        self->cost -= sub1;
        self->envCost -= sub2;
    }

    delete self->pieces[slot];
    self->pieces[slot] = NULL;
    self->pieceCount--;

    if (restorePillar) {
        trackPieceUpdatePillars(above, &above->position, 1);
        s32 ax, ay, az;
        trackPieceGetGridPos(above, &ax, &ay, &az);
        s32 y;
        u8 aboveSlot = self->grid[ay][ax][az];
        for (y = 0; y < ay; y++) {
            self->grid[y][ax][az] = aboveSlot;
        }
    }

    s32 count = 0;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL && (u32)self->pieces[i]->id == pid) {
            count++;
        }
    }
    if (count == 0) {
        self->unusedIds.push_back(pid);
        self->unloadTimer = 300;
    }

    pinfo = trackPieceCatalog->getPiece(pid);
    self->cost -= pinfo->cost;
    self->envCost -= (fullCost != 0) ? pinfo->envCost : 1;
    editorUiUpdateMeter(editorUi);
    return TRUE;
}

// EVIDENCE: the next undo group id (never 0), as editorGridAddPiece/editorGridRemovePiece make for group 0. Was
//   func_ov002_0212574c.
extern "C" u16 editorGridNewUndoGroup(EditorGrid* self) {
    self->undoGroup++;
    if (self->undoGroup == 0) {
        self->undoGroup++;
    }
    return self->undoGroup;
}

// EVIDENCE: removes every piece (in puzzle mode only the ones not fixed, giving their stock back) and empties the
//   undo and redo stacks; the destructor calls it with forceAll. Was func_ov002_0212547c.
extern "C" void editorGridClear(EditorGrid* self, BOOL forceAll) {
    if (forceAll || raceSetup->mode != 7) {
        for (s32 i = 0; i < 127; i++) {
            if (self->pieces[i] != NULL) {
                delete self->pieces[i];
                self->pieces[i] = NULL;
            }
        }
        memset(self->pieces, 0, sizeof(self->pieces));
        memset(self->grid, 0, sizeof(self->grid));
        self->pieceCount = 0;
        self->cost = 0;
        self->envCost = 0;
        self->unusedIds.clear();
    } else {
        for (s32 i = 0; i < 127; i++) {
            if (self->pieces[i] != NULL && !self->pieces[i]->fixed) {
                editorUiOnPieceRemoved(editorUi, self->pieces[i]);
                editorGridRemovePiece(self, self->pieces[i], FALSE, 0);
            }
        }
    }

    for (s32 i = 0; i < self->undoStack.size(); i++) {
        EditorUndoEntry* undo = self->undoStack[i];
        self->undoPool.push_back(undo);
    }
    self->undoStack.clear();
    editorUiEnableUndo(editorUi, 0);

    clearRedo(self);

    if (!forceAll) {
        editorUiUpdateMeter(editorUi);
    }
}

#pragma dont_inline on
// EVIDENCE: the piece whose slot is in the grid cell at pos, or NULL. Was func_ov002_02125414.
extern "C" TrackPiece* editorGridPieceAt(EditorGrid* self, VecFx32* pos) {
    s32 gx, gy, gz;
    if (editorGridToCell(self, pos, &gx, &gy, &gz)) {
        u8 slot = self->grid[gy][gx][gz];
        if (slot != 0) {
            return self->pieces[slot];
        }
    }
    return NULL;
}
#pragma dont_inline reset

// EVIDENCE: the first placed piece that is a start or a multilap piece (trackPieceIsStart / trackPieceIsMultilap).
//   Was func_ov002_021253b8.
extern "C" TrackPiece* editorGridFindStart(EditorGrid* self) {
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL) {
            if (trackPieceIsStart(self->pieces[i]) || trackPieceIsMultilap(self->pieces[i])) {
                return self->pieces[i];
            }
        }
    }
    return NULL;
}

// EVIDENCE: whether the grid cell at pos holds a piece. Was func_ov002_02125360.
extern "C" BOOL editorGridIsOccupied(EditorGrid* self, VecFx32* pos) {
    s32 gx, gy, gz;
    editorGridToCell(self, pos, &gx, &gy, &gz);
    return self->grid[gy][gx][gz] != 0;
}

// EVIDENCE: cost as 0..10 of its limit 260 (rounded); editorUiUpdateMeter takes the highest of this, the env
//   cost level and the piece count's. Was func_ov002_021252d8.
//   Workbench sessions 20261210-141258/141300: with editorGridEnvCostLevel, called only by editorUiUpdateMeter, once
//   for each of the 11 pieces editorGridAddPiece put in the grid when the editor opened a track (f5175..5176).
extern "C" s32 editorGridCostLevel(EditorGrid* self) {
    fx32 cur = (fx32)(self->cost * FX32_ONE + 0.5);
    fx32 ratio = FX_Div(cur, 260 * FX32_ONE);
    fx32 scaled = FX_Mul(ratio, 10 * FX32_ONE) + 0x800;
    if (scaled < 0) {
        scaled = 0;
    } else if (scaled >= 10 * FX32_ONE) {
        scaled = 10 * FX32_ONE;
    }
    return scaled >> FX32_SHIFT;
}

// EVIDENCE: envCost as 0..10 of envCostLimits[environment] (rounded); editorUiUpdateMeter. Was
//   func_ov002_02125208.
//   Workbench sessions 20261210-141258/141300: see editorGridCostLevel (same caller, same 11 calls).
extern "C" s32 editorGridEnvCostLevel(EditorGrid* self) {
    fx32 maxCost = (fx32)(envCostLimits[raceSetup->environment] * FX32_ONE + 0.5);
    fx32 cur = (fx32)(self->envCost * FX32_ONE + 0.5);
    fx32 ratio = (maxCost != 0) ? FX_Div(cur, maxCost) : 0;
    fx32 scaled = FX_Mul(ratio, 10 * FX32_ONE) + 0x800;
    if (scaled < 0) {
        scaled = 0;
    } else if (scaled >= 10 * FX32_ONE) {
        scaled = 10 * FX32_ONE;
    }
    return scaled >> FX32_SHIFT;
}

// EVIDENCE: whether the piece's shape, rotated, fits inside the 20 x 20 x 20 grid at its place. Was
//   func_ov002_02125124.
extern "C" BOOL editorGridFits(EditorGrid* self, TrackPiece* piece) {
    s32 gx, gy, gz;
    if (!editorGridToCell(self, &piece->position, &gx, &gy, &gz)) {
        return FALSE;
    }
    TrackPieceShape* shape = trackPieceCatalog->getShape(piece->shapeId);
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (piece->rotation == 1 || piece->rotation == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }
    if (gy + shape->sy > 20) {
        return FALSE;
    }
    if (gz < 0 || gz + (sz - 1) >= 20) {
        return FALSE;
    }
    if (gx < sx - 1 || gx >= 20) {
        return FALSE;
    }
    return TRUE;
}

// EVIDENCE: the first other piece in a cell the piece's shape (and pillars) would fill, or NULL. Was
//   func_ov002_02124f30.
extern "C" TrackPiece* editorGridFindOverlap(EditorGrid* self, TrackPiece* piece) {
    s32 gx, gy, gz;
    editorGridToCell(self, &piece->position, &gx, &gy, &gz);
    TrackPieceShape* shape = trackPieceCatalog->getShape(piece->shapeId);
    const u8* occ = rotateShapeGrid(piece->rotation, shape);
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (piece->rotation == 1 || piece->rotation == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }

    s32 idx;
    s32 origY = gy;
    s32 yCount = (piece->pillars != 0) ? gy : 0;
    while (yCount >= 0) {
        idx = 0;
        for (s32 y = 0; y < shape->sy; y++) {
            for (s32 z = 0; z < sz; z++) {
                for (s32 x = 1 - sx; x <= 0; x++) {
                    if (occ[idx] != 0) {
                        u8 slot = self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)];
                        if (slot != 0) {
                            if (raceSetup->environment == 2 && piece->id == 45 &&
                                self->pieces[slot]->id == 57 && origY > yCount) {
                                return NULL;
                            }
                            if (self->pieces[slot] != piece) {
                                return self->pieces[slot];
                            }
                        }
                    }
                    idx++;
                }
            }
        }
        yCount--;
        gy--;
    }
    return NULL;
}

// EVIDENCE: whether the piece's shape (and pillars) would cover a fixed piece (TrackPiece::fixed, set by editorGridAddPieces'
//   `locked`). Was func_ov002_02124d94.
extern "C" BOOL editorGridOverlapsFixed(EditorGrid* self, TrackPiece* piece) {
    s32 gx, gy, gz;
    editorGridToCell(self, &piece->position, &gx, &gy, &gz);
    TrackPieceShape* shape = trackPieceCatalog->getShape(piece->shapeId);
    const u8* occ = rotateShapeGrid(piece->rotation, shape);
    s32 idx;
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (piece->rotation == 1 || piece->rotation == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }

    s32 yCount = (piece->pillars != 0) ? gy : 0;
    while (yCount >= 0) {
        idx = 0;
        for (s32 y = 0; y < shape->sy; y++) {
            for (s32 z = 0; z < sz; z++) {
                for (s32 x = 1 - sx; x <= 0; x++) {
                    if (occ[idx] != 0) {
                        u8 slot = self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)];
                        if (slot != 0 && self->pieces[slot]->fixed != 0) {
                            return TRUE;
                        }
                    }
                    idx++;
                }
            }
        }
        yCount--;
        gy--;
    }
    return FALSE;
}

// EVIDENCE: whether no piece may be added: 126 pieces, or (outside puzzle mode and while progression's first byte is
//   0) a cost at its limit; the editor UI blinks the meter and refuses a piece while it is TRUE. Was
//   func_ov002_02124d00.
extern "C" BOOL editorGridIsFull(EditorGrid* self) {
    BOOL full = (self->pieceCount >= 126);
    if (raceSetup->mode != 7 && *progression == 0) {
        if (!full) {
            full = (self->cost >= 260);
        }
        if (!full) {
            // REVISIT: the no-op `env = (s32)env;` (a second assignment with a cast) gives the ROM's registers
            // (env r3, count r2); one assignment, every operand/local order, types and helpers give them swapped.
            s32 env = raceSetup->environment;
            env = (s32)env;
            full = (self->envCost >= envCostLimits[env]);
        }
    }
    return full;
}

// EVIDENCE: pushes an entry on undoStack (dropping the oldest at 35) and enables the undo button
//   (editorUiEnableUndo). Was func_ov002_02124ba4.
extern "C" void editorGridPushUndo(EditorGrid* self, EditorUndoEntry* entry) {
    self->undoStack.push_back(entry);
    if (self->undoStack.size() >= 35) {
        EditorUndoEntry* first = self->undoStack[0];
        self->undoStack.erase(self->undoStack.begin());
        self->undoPool.push_back(first);
    }
    editorUiEnableUndo(editorUi, 1);
}

// EVIDENCE: the undo button (id 11): pops undoStack and does the reverse (an add removed, a remove re-added), pushes
//   it on redoStack, and repeats while the next entry has the same groupId. Was func_ov002_02124954.
extern "C" void editorGridUndo(EditorGrid* self) {
    if (self->undoStack.empty()) {
        return;
    }
    EditorUndoEntry* entry = self->undoStack.back();
    self->undoStack.pop_back();
    if (self->undoStack.empty()) {
        editorUiEnableUndo(editorUi, 0);
    }
    switch (entry->action) {
    case 0: {
        TrackPiece* piece = editorGridFindUndoPiece(self, entry);
        if (raceSetup->mode == 7) {
            editorUiOnPieceRemoved(editorUi, piece);
        }
        editorGridRemovePiece(self, piece, FALSE, entry->groupId);
        pushRedo(self, entry);
        break;
    }
    case 1: {
        TrackPiece* piece = new TrackPiece(entry->pieceId, &entry->pos, entry->rot);
        editorGridAddPiece(self, piece, FALSE, entry->groupId);
        pushRedo(self, entry);
        editorUiOnPiecePlaced(editorUi, piece);
        break;
    }
    }
    if (!self->undoStack.empty()) {
        EditorUndoEntry* next = self->undoStack.back();
        if (next->groupId == entry->groupId) {
            editorGridUndo(self);
        }
    }
}

// EVIDENCE: the redo button (id 12): pops redoStack, does it again and pushes it back on undoStack, a group at a
//   time. Was func_ov002_021247e8.
extern "C" void editorGridRedo(EditorGrid* self) {
    if (self->redoStack.empty()) {
        return;
    }
    EditorUndoEntry* entry = self->redoStack.back();
    self->redoStack.pop_back();
    if (self->redoStack.empty()) {
        editorUiEnableRedo(editorUi, 0);
    }
    switch (entry->action) {
    case 0: {
        TrackPiece* piece = new TrackPiece(entry->pieceId, &entry->pos, entry->rot);
        editorUiOnPiecePlaced(editorUi, piece);
        editorGridAddPiece(self, piece, FALSE, entry->groupId);
        editorGridPushUndo(self, entry);
        break;
    }
    case 1: {
        TrackPiece* piece = editorGridFindUndoPiece(self, entry);
        if (raceSetup->mode == 7) {
            editorUiOnPieceRemoved(editorUi, piece);
        }
        editorGridRemovePiece(self, piece, FALSE, entry->groupId);
        editorGridPushUndo(self, entry);
        break;
    }
    }
    if (!self->redoStack.empty()) {
        EditorUndoEntry* next = self->redoStack.back();
        if (next->groupId == entry->groupId) {
            editorGridRedo(self);
        }
    }
}

// EVIDENCE: sets showPieceMarkers and calls trackPieceUpdateMarkers on every piece. Was func_ov002_021247a8.
extern "C" void editorGridUpdateMarkers(EditorGrid* self, u8 flag) {
    showPieceMarkers = flag;
    for (s32 i = 0; i < 127; i++) {
        if (self->pieces[i] != NULL) {
            trackPieceUpdateMarkers(self->pieces[i]);
        }
    }
}

// EVIDENCE: whether a piece with the same id is in a cell next to (or at) one of the piece's cells on its level; such
//   a piece costs its full envCost. Was func_ov002_0212464c.
extern "C" BOOL editorGridHasSameNeighbour(EditorGrid* self, TrackPiece* piece) {
    s32 y;
    const GridPos& gp = piece->gridPos;
    u8 pid = (u8)piece->id;
    for (y = gp.y; y < gp.y + 1; y++) {
        for (s32 x = 0; x < 20; x++) {
            for (s32 z = 0; z < 20; z++) {
                u8 slot = self->grid[y][x][z];
                if (slot != 0 && self->pieces[slot] == piece) {
                    s32 xMin = (x > 0) ? (x - 1) : x;
                    s32 zMin = (z > 0) ? (z - 1) : z;
                    s32 xMax = xMin + 2;
                    s32 zMax = zMin + 2;
                    if (xMax >= 20) {
                        xMax = 19;
                    }
                    if (zMax >= 20) {
                        zMax = 19;
                    }
                    for (s32 nx = xMin; nx <= xMax; nx++) {
                        for (s32 nz = zMin; nz <= zMax; nz++) {
                            u8 nslot = self->grid[y][nx][nz];
                            if (nslot != 0 && self->pieces[nslot] != piece &&
                                self->pieces[nslot]->id == pid) {
                                return TRUE;
                            }
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

static inline fx32 fxSign(fx32 v) {
    if (v < 0) return -0xfff;
    if (v > 0) return FX32_ONE;
    return 0;
}

#pragma dont_inline on
// EVIDENCE: a world position to a grid cell (x / 32, y / 8, z / 32 units); FALSE outside the 20 x 20 x 20 grid. Was
//   func_ov002_02124540.
extern "C" BOOL editorGridToCell(
    EditorGrid* self, VecFx32* pos, s32* outX, s32* outY, s32* outZ) {
    if (fxSign(pos->x) == -0xfff || fxSign(pos->y) == -0xfff || fxSign(pos->z) == -0xfff) {
        return FALSE;
    }
    *outX = FX_Div(pos->x, 32 * FX32_ONE) >> FX32_SHIFT;
    *outY = FX_Div(pos->y, 8 * FX32_ONE) >> FX32_SHIFT;
    *outZ = FX_Div(pos->z, 32 * FX32_ONE) >> FX32_SHIFT;
    if (*outX >= 20 || *outY >= 20 || *outZ >= 20) {
        return FALSE;
    }
    return TRUE;
}
#pragma dont_inline reset

// EVIDENCE: the placed piece an undo entry is about: the one in the entry's cell, or in the first cell its shape
//   fills. Was func_ov002_0212437c.
extern "C" TrackPiece* editorGridFindUndoPiece(
    EditorGrid* self, EditorUndoEntry* entry) {
    TrackPieceInfo* pinfo = trackPieceCatalog->getPiece(entry->pieceId);
    TrackPieceShape* shape = trackPieceCatalog->getShape(pinfo->shapeId);
    s32 gx, gy, gz;
    editorGridToCell(self, &entry->pos, &gx, &gy, &gz);
    if (shape->unk_0b == 0) {
        return self->pieces[self->grid[gy][gx][gz]];
    }
    u8 rot = entry->rot;
    const u8* occ = rotateShapeGrid(rot, shape);
    s32 idx = 0;
    s32 sx = shape->sx;
    s32 sz = shape->sz;
    if (rot == 1 || rot == 3) {
        sx = shape->sz;
        sz = shape->sx;
    }
    for (s32 y = 0; y < shape->sy; y++) {
        for (s32 z = 0; z < sz; z++) {
            for (s32 x = 1 - sx; x <= 0; x++) {
                if (occ[idx] != 0 && self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)] != 0) {
                    return self->pieces[self->grid[(u32)(gy + y)][(u32)(gx + x)][(u32)(gz + z)]];
                }
                idx++;
            }
        }
    }
    return NULL;
}
