// Overlay 2, 0x0210a6e8..0x0210af48 (.text), 0x0212b688..0x0212b72c (.rodata): one translation unit, all ARM code.
//
// RoadPainter (0x2c bytes): the puzzle/track editor's road painter (src/editor/track_editor.cpp's TrackEditor::roadPainter).
// While the stylus drags over the grid (roadPainterPaint, the new and the previous grid position) it lays road
// pieces: the piece under the old position is replaced by the one that joins it to its neighbours in the direction
// of the move, and a new piece goes under the new position. family is the first id of the chosen piece family (0:
// the default family through the table defaultRoadPieceKinds), allowedFamilies the families allowed per environment.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what a
// thing is.
#include <nitro.h>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A track piece (src/overlay2/ov002_collision_world_base.cpp has more of it).
struct TrackPiece {
    s32 id;  // piece id See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_00.
    u8 unk_04[0x9c - 0x04];
    u8 rotation;  // rotation (0..3) See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9C.
    u8 collisionEnabled;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9D.
    u8 raised;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9E.
    u8 fixed;  // See src/overlay2/ov002_track_editor_pieces.cpp. Was unk_9F.
    u8 unk_A0[0xc0 - 0xa0];

    TrackPiece(u32 id_, VecFx32* pos, int rot);
    ~TrackPiece();
};

// The grid's undo record (src/overlay2/ov002_collision_world_base.cpp).
struct EditorUndoEntry {
    s32 action;
    VecFx32 pos;
    u32 pieceId;
    u8 rot;
};

struct EditorGrid;

struct RaceSetup {
    u8 unk_00[0x20];
    s32 environment;  // environment See src/race/race_setup.cpp. Was unk_20.
};

extern "C" {
extern EditorGrid* editorGrid;
extern RaceSetup* raceSetup;

u16 editorGridNewUndoGroup(EditorGrid* self);
TrackPiece* editorGridFindOverlap(EditorGrid* self, TrackPiece* piece);
BOOL editorGridRemovePiece(EditorGrid* self, TrackPiece* piece, BOOL recordUndo, u16 groupId);
EditorUndoEntry* editorGridAddPiece(EditorGrid* self, TrackPiece* piece, BOOL recordUndo,
                                              u16 groupId);
TrackPiece* editorGridPieceAt(EditorGrid* self, VecFx32* pos);
void trackPieceRotate(TrackPiece* piece, int dir);
}

// ---- the unit ----

// Per rotation, the directions (bit 0: +z, 1: -x, 2: -z, 3: +x) each of the four kinds of piece joins.
// EVIDENCE: by rotation and kind, the directions a road piece joins; roadPainterMakeJoiningPiece matches against it.
//   Was data_ov002_0212b688.
static const u8 roadPieceJoins[4][4] = {
    {0x0a, 0x06, 0x0d, 0x0f},
    {0x05, 0x03, 0x0e, 0x0f},
    {0x0a, 0x09, 0x07, 0x0f},
    {0x05, 0x0c, 0x0b, 0x0f},
};

// The default family's piece id of each kind.
// EVIDENCE: the default family's piece id of each kind (roadPainterMakeJoiningPiece). Was data_ov002_0212b698.
static const u32 defaultRoadPieceIds[4] = {2, 1, 6, 3};

// The kind of each piece id of the default family.
// EVIDENCE: the kind of each piece id of the default road family. Was data_ov002_0212b6a8.
static const u8 defaultRoadPieceKinds[0x84] = {0, 1, 0, 3, 1, 1, 2};

// EVIDENCE: the editor's draw mode (TrackEditor::editMode 0, EditorUi button 7): roadPainterPaint lays and joins road
//   pieces along the stylus' path (each with an undo group); TrackEditor makes it in enter and resets it when the
//   stylus is lifted. Was Unk_0209d25c_58.
struct RoadPainter {
    u8 noPreviousPos;  // EVIDENCE: set by the reset (roadPainterReset); roadPainterPaint takes no direction from old while set, then clears it. Was unk_00.
    u8 changed;  // EVIDENCE: roadPainterPaint sets it when it adds a piece; TrackEditor then marks the track modified on release. Was unk_01.
    u8 family;  // EVIDENCE: roadPainterSetFamily: the chosen family's first piece id (0: the default family); the pieces laid are family + kind. Was unk_02.
    u8 allowedFamilies[3][10];  // EVIDENCE: per environment, the piece ids roadPainterSetFamily accepts (rally: 45, 34). Was unk_03.
    EditorUndoEntry* prevUndo;  // Was unk_24. the undo entry for prevPiece; roadPainterPaint rotates prevPiece and copies its rotation into prevUndo->rot, then clears both. REVISIT: no writer found for either field; nothing sets them non-null in src/.
    TrackPiece* prevPiece;  // Was unk_28. the piece waiting for a rotation fix; roadPainterPaint rotates it when the next step is along z, then clears it. REVISIT: no writer found; nothing sets it non-null in src/.

    RoadPainter();
};

extern "C" {
void roadPainterClearOverlaps(RoadPainter* self, TrackPiece* piece);
void roadPainterReset(RoadPainter* self);
BOOL roadPainterIsSamePiece(RoadPainter* self, TrackPiece* a, TrackPiece* b);
TrackPiece* roadPainterMakeJoiningPiece(RoadPainter* self, VecFx32* pos, int dir);
void roadPainterPaint(RoadPainter* self, VecFx32* pos, VecFx32* old);
void roadPainterSetFamily(RoadPainter* self, u8 family);
}

static inline void roadPainterResetState(RoadPainter* self) {  // Was Unk_0209d25c_58_reset.
    self->noPreviousPos = 1;
    self->changed = 0;
    self->prevPiece = 0;
    self->prevUndo = 0;
}

RoadPainter::RoadPainter() : noPreviousPos(1), changed(0), prevUndo(0), prevPiece(0) {
    family = 0;
    for (int i = 0; i < 10; i++) {
        allowedFamilies[0][i] = 0;
        allowedFamilies[1][i] = 0;
        allowedFamilies[2][i] = 0;
    }
    allowedFamilies[2][0] = 45;
    allowedFamilies[2][1] = 34;
    roadPainterResetState(this);
}

// EVIDENCE: the piece family to paint with (family): the chosen piece if it is one of the environment's allowed
//   families (allowedFamilies), else the default (0); TrackEditor::setEditMode(1) passes EditorUi's chosen piece. Was
//   func_ov002_0210ae80.
void roadPainterSetFamily(RoadPainter* self, u8 family) {
    self->family = 0;
    if (family == 0) {
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (family == self->allowedFamilies[(u8)raceSetup->environment][i]) {
            self->family = family;
            return;
        }
    }
}

// Puts piece where existing is (or nothing is): existing stays when it is the same piece the same way round.
// REVISIT: an inline function because the ROM has its code twice (after both branches that set piece).
static inline void roadPainterPut(RoadPainter* self, EditorGrid* grid, TrackPiece* existing,  // Was Unk_0209d25c_58_put.
                                       TrackPiece* piece) {
    if (existing != 0) {
        if (!roadPainterIsSamePiece(self, existing, piece)) {
            u16 k = editorGridNewUndoGroup(grid);
            roadPainterClearOverlaps(self, piece);
            editorGridAddPiece(grid, piece, 1, k);
            self->changed = 1;
        } else {
            delete piece;
        }
    } else {
        roadPainterClearOverlaps(self, piece);
        editorGridAddPiece(grid, piece, 1, 0);
        self->changed = 1;
    }
}

// EVIDENCE: one step of the stylus from old to pos in draw mode (TrackEditor::handleInput): replaces the piece at old
//   by the one joining it in the move's direction and lays a piece at pos. Was func_ov002_0210ab34.
void roadPainterPaint(RoadPainter* self, VecFx32* pos, VecFx32* old) {
    // REVISIT: dir declared before grid (register order).
    u8 dir = 0;
    EditorGrid* grid = editorGrid;
    if (self->noPreviousPos == 0) {
        if (pos->x < old->x) {
            dir = 2;
        } else if (pos->x > old->x) {
            dir = 8;
        } else if (pos->z < old->z) {
            dir = 4;
        } else if (pos->z > old->z) {
            dir = 1;
        }
    }
    self->noPreviousPos = 0;
    if (self->prevPiece != 0) {
        if (dir == 1 || dir == 4) {
            trackPieceRotate(self->prevPiece, 0);
            self->prevUndo->rot = self->prevPiece->rotation;
        }
        self->prevPiece = 0;
        self->prevUndo = 0;
    }
    TrackPiece* piece = roadPainterMakeJoiningPiece(self, old, dir);
    if (piece != 0) {
        TrackPiece* oldPiece = editorGridPieceAt(grid, old);
        if (oldPiece != 0) {
            if (!roadPainterIsSamePiece(self, oldPiece, piece)) {
                u16 k = editorGridNewUndoGroup(grid);
                editorGridRemovePiece(grid, oldPiece, 1, k);
                editorGridAddPiece(grid, piece, 1, k);
                self->changed = 1;
            } else {
                delete piece;
            }
        } else {
            editorGridAddPiece(grid, piece, 1, 0);
            self->changed = 1;
        }
    }
    piece = roadPainterMakeJoiningPiece(self, pos, 0);
    TrackPiece* pieceHere = editorGridPieceAt(grid, pos);
    if (piece != 0) {
        roadPainterPut(self, grid, pieceHere, piece);
    } else {
        if (self->family != 0) {
            piece = new TrackPiece(self->family, pos, 0);
        } else {
            piece = new TrackPiece(2, pos, 0);
        }
        if (dir == 4 || dir == 1) {
            trackPieceRotate(piece, 0);
        }
        roadPainterPut(self, grid, pieceHere, piece);
    }
}

static inline u8 roadPainterKind(RoadPainter* self, TrackPiece* piece) {  // Was Unk_0209d25c_58_kind.
    u8 base = self->family;
    if (base != 0) {
        return piece->id - base;
    }
    return defaultRoadPieceKinds[piece->id];
}

// EVIDENCE: collects the directions the four neighbours of pos (and dir) join towards pos and makes the piece of
//   the family that joins exactly those (roadPieceJoins by rotation and kind), or 0; roadPainterPaint lays it.
//   Was func_ov002_0210a86c.
TrackPiece* roadPainterMakeJoiningPiece(RoadPainter* self, VecFx32* pos, int dir) {
    u8 dirs = dir;
    VecFx32 neighbourPos;
    EditorGrid* grid;
    TrackPiece* neighbour;

    neighbourPos = *pos;
    grid = editorGrid;
    neighbourPos.z -= 0x20000;
    neighbour = editorGridPieceAt(grid, &neighbourPos);
    if (neighbour != 0) {
        dirs |= roadPieceJoins[neighbour->rotation][roadPainterKind(self, neighbour)] & 4;
    }
    neighbourPos = *pos;
    neighbourPos.x += 0x20000;
    neighbour = editorGridPieceAt(grid, &neighbourPos);
    if (neighbour != 0) {
        dirs |= roadPieceJoins[neighbour->rotation][roadPainterKind(self, neighbour)] & 8;
    }
    neighbourPos = *pos;
    neighbourPos.z += 0x20000;
    neighbour = editorGridPieceAt(grid, &neighbourPos);
    if (neighbour != 0) {
        dirs |= roadPieceJoins[neighbour->rotation][roadPainterKind(self, neighbour)] & 1;
    }
    neighbourPos = *pos;
    neighbourPos.x -= 0x20000;
    neighbour = editorGridPieceAt(grid, &neighbourPos);
    if (neighbour != 0) {
        dirs |= roadPieceJoins[neighbour->rotation][roadPainterKind(self, neighbour)] & 2;
    }
    if (dirs != 0) {
        for (u8 rotation = 0; rotation < 4; rotation++) {
            for (u8 k = 0; k < 4; k++) {
                if (dirs == roadPieceJoins[rotation][k]) {
                    TrackPiece* n;
                    if (self->family != 0) {
                        u8 id = k + self->family;
                        n = new TrackPiece(id, pos, rotation);
                    } else {
                        n = new TrackPiece(defaultRoadPieceIds[k], pos, rotation);
                    }
                    trackPieceRotate(n, 1);
                    trackPieceRotate(n, 1);
                    return n;
                }
            }
        }
    }
    return 0;
}

// EVIDENCE: TRUE when b is a's piece the same way round (a straight either way along its axis, a cross any way);
//   roadPainterPaint then keeps a and deletes b. Was func_ov002_0210a790.
BOOL roadPainterIsSamePiece(RoadPainter* self, TrackPiece* a, TrackPiece* b) {
    if (a->id != b->id) {
        return FALSE;
    }
    u8 base = self->family;
    BOOL straight;
    if (base != 0) {
        straight = a->id - base == 0;
    } else {
        straight = a->id == 2;
    }
    if (straight) {
        switch (a->rotation) {
        case 0:
        case 2:
            return b->rotation == 0 || b->rotation == 2;
        case 1:
        case 3:
            return b->rotation == 1 || b->rotation == 3;
        }
    }
    if (base != 0) {
        if (a->id - base == 3) {
            return TRUE;
        }
    } else if (a->id == 3) {
        return TRUE;
    }
    return a->rotation == b->rotation;
}

// EVIDENCE: forgets the previous position and the changed flag (noPreviousPos = 1, changed = 0); TrackEditor calls it on
//   release, restart and when leaving draw mode. Was func_ov002_0210a774.
void roadPainterReset(RoadPainter* self) {
    roadPainterResetState(self);
}

// REVISIT: the ROM calls it from roadPainterPaint; with -inline auto it would be inlined there.
#pragma auto_inline off
// EVIDENCE: removes (with undo) the pieces the new piece overlaps (editorGridFindOverlap), stopping at a fixed one.
//   Was func_ov002_0210a6e8.
void roadPainterClearOverlaps(RoadPainter* self, TrackPiece* piece) {
    EditorGrid* grid = editorGrid;
    u16 undoGroup = editorGridNewUndoGroup(grid);
    BOOL ok = TRUE;
    if (editorGridFindOverlap(grid, piece)) {
        for (TrackPiece* overlap = editorGridFindOverlap(grid, piece); overlap != 0; overlap = editorGridFindOverlap(grid, piece)) {
            if (overlap->fixed) {
                ok = FALSE;
                break;
            }
            editorGridRemovePiece(grid, overlap, 1, undoGroup);
        }
    }
    // REVISIT: the ROM tests ok after the loop and returns nothing (r0 is not set): an early return with nothing
    // after it. Probably the end of a longer function in the original.
    if (!ok) {
        return;
    }
}
#pragma auto_inline reset
