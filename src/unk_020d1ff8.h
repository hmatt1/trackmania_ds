// EditorGridOverlay: a particle system (ParticleSystem) that draws a box at a piece's place and a grid of lines
// (src/unk_020d1ff8.cpp). TrackEditor (src/unk_020986dc.cpp) creates it and keeps it in its unk_128.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D1FF8_H
#define UNK_020D1FF8_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02077390.h"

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

    void func_020d290c();
    void func_020d261c(TrackPiece* p);
    void func_020d24e0(BOOL top);
    void func_020d2288();
    void func_020d20c4();
};

#endif
