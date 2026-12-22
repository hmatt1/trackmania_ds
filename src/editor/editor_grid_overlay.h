// EditorGridOverlay: a particle system (ParticleSystem) that draws a box at a piece's place and a grid of lines
// (src/editor/editor_grid_overlay.cpp). TrackEditor (src/editor/track_editor.cpp) creates it and keeps it in its gridOverlay.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D1FF8_H
#define UNK_020D1FF8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "visual_particle.h"

struct TrackEditor;
struct TrackPiece;

// EVIDENCE: what the editor draws over its grid: a box (blinking alpha) at the held or chosen piece's place and,
//   when the owner asks, the grid's lines; TrackEditor (the editor) makes it in enter and sets showBox in its
//   update. Was Unk_0209d25c_128.
struct EditorGridOverlay : ParticleSystem {
    TrackEditor* editor;  // EVIDENCE: the owner, TrackEditor (the editor), read for its pieces and grid. Was unk_14.
    u8 showBox;            // EVIDENCE: set by the owner each frame it wants the box drawn; draw clears it. Was unk_18.
    u8 showGrid;           // EVIDENCE: draw the grid of lines too (draw). Was unk_19.
    u8 unk_1A;
    VecFx32 boxPos;        // EVIDENCE: where the box goes when the owner has no piece for it. Was unk_1C.
    fx32 alpha;            // EVIDENCE: the box's polygon alpha (G3_PolygonAttr), going between 1 and 15. Was unk_28.
    u8 alphaRising;        // EVIDENCE: alpha goes up while set, down while clear (draw). Was unk_2C.

    EditorGridOverlay(TrackEditor* owner);
    virtual ~EditorGridOverlay();
    virtual void update(u32 frame);
    virtual BOOL hasCustomDraw();
    virtual void draw(VecFx32* right, VecFx32* up);

    // EVIDENCE: draw calls it every frame: the box at the editor's hover piece (drawPieceBox), its selected or new
    //   piece, or boxPos, coloured by editorGridFits/editorGridFindOverlap. Was func_020d290c.
    void drawSelectionBox();
    // EVIDENCE: a box the size of the piece's shape (getShape, turned by its rotation) at its place, alpha blinking.
    //   Was func_020d261c.
    void drawPieceBox(TrackPiece* piece);
    // EVIDENCE: the box's four side quads, and a fifth on top when top is set. Was func_020d24e0.
    void drawBoxFaces(BOOL top);
    // EVIDENCE: draw calls it when showGrid: a quad scaled 4,1,4 then drawGridLines at four places. Was func_020d2288.
    void drawGrid();
    // EVIDENCE: six quads along x and six along z (the grid's lines). Was func_020d20c4.
    void drawGridLines();
};

#endif
