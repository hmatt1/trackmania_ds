// EditorGridOverlay: a particle system (Unk_02077374_Sys) that draws a box at a piece's place and a grid of lines
// (src/unk_020d1ff8.cpp). PuzzleMode (src/unk_020986dc.cpp) creates it and keeps it in its unk_128.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D1FF8_H
#define UNK_020D1FF8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02077390.h"

struct PuzzleMode;
struct TrackPiece;

// EVIDENCE: what the editor draws over its grid: a box (blinking alpha) at the held or chosen piece's place and,
//   when the owner asks, the grid's lines; PuzzleMode (the editor) makes it in enter and sets showBox in its
//   update. Was Unk_0209d25c_128.
struct EditorGridOverlay : Unk_02077374_Sys {
    PuzzleMode* editor;  // EVIDENCE: the owner, PuzzleMode (the editor), read for its pieces and grid. Was unk_14.
    u8 showBox;            // EVIDENCE: set by the owner each frame it wants the box drawn; vf3 clears it. Was unk_18.
    u8 showGrid;           // EVIDENCE: draw the grid of lines too (vf3). Was unk_19.
    u8 unk_1A;
    VecFx32 boxPos;        // EVIDENCE: where the box goes when the owner has no piece for it. Was unk_1C.
    fx32 alpha;            // EVIDENCE: the box's polygon alpha (G3_PolygonAttr), going between 1 and 15. Was unk_28.
    u8 alphaRising;        // EVIDENCE: alpha goes up while set, down while clear (vf3). Was unk_2C.

    EditorGridOverlay(PuzzleMode* owner);
    virtual ~EditorGridOverlay();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual void vf3(VecFx32* right, VecFx32* up);

    void func_020d290c();
    void func_020d261c(TrackPiece* p);
    void func_020d24e0(BOOL top);
    void func_020d2288();
    void func_020d20c4();
};

#endif
