// The editor grid's global and C functions (editorGrid*, src/overlay2/ov002_editor_grid.cpp), and the finish line
// part's functions that are in the same object (finishLinePart*; FinishLineTrigger, src/overlay2/ov002_race_track.cpp,
// calls them). Light: the classes are only named here (src/overlay2/ov002_editor_grid.h has EditorGrid, and includes
// this file).
// REVISIT: editorGridAddPieces (std::vector<TrackPiece*>*) is declared in the owner only: src/editor/track_editor.cpp
//   passes a std::vector<u32> and keeps its own declaration.
#ifndef OV002_EDITOR_GRID_DECLS_H
#define OV002_EDITOR_GRID_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct EditorGrid;
struct EditorUndoEntry;
struct TrackPiece;
struct Trigger;
struct FinishLineTriggerPart;

extern "C" {
extern EditorGrid* editorGrid;

// FinishLineTrigger's part (empty but for onEnter, which reports the finish to raceTrackOnFinishLine). The parameters
// are the caller's (src/overlay2/ov002_race_track.cpp); the bodies do not read them.
void finishLinePartInit(FinishLineTriggerPart* p, Trigger* base, const char* name, const MtxFx43* m);
void finishLinePartOnEnter(FinishLineTriggerPart* p, int i);
void finishLinePartOnStay(FinishLineTriggerPart* p, int i);
void finishLinePartOnLeave(FinishLineTriggerPart* p, int i);
void finishLinePartUpdate(FinishLineTriggerPart* p);
void finishLinePartReset(FinishLineTriggerPart* p, const MtxFx43* m);
void finishLinePartSetPosition(FinishLineTriggerPart* p, const VecFx32* v);
void finishLinePartSetMatrix(FinishLineTriggerPart* p, const MtxFx43* m);

void editorGridUpdate(EditorGrid* self);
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

#endif
