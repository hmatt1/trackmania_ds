// EditorGrid (editorGrid, overlay 2, 0x2180 bytes): the track editor's grid of pieces. src/overlay2/ov002_editor_grid.cpp
// has its functions (editorGrid*, C linkage) and says what it is.
#ifndef OV002_EDITOR_GRID_H
#define OV002_EDITOR_GRID_H

#include <nitro/types.h>

#include <vector>

struct TrackPiece;  // src/overlay2/ov002_track_piece.cpp
struct EditorUndoEntry;  // src/overlay2/ov002_editor_grid.cpp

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

#include "ov002_editor_grid_decls.h"

#endif
