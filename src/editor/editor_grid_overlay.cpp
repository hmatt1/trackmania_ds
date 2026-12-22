// 0x020d1ff8..0x020d2f14 (.text), 0x020e52cc..0x020e5354 (.data): one translation unit, all ARM code.
// EditorGridOverlay, the particle system that TrackEditor (src/editor/track_editor.cpp) keeps in its gridOverlay: it draws a
// box at a piece's place (drawPieceBox, drawSelectionBox, drawBoxFaces) and a grid of lines (drawGrid,
// drawGridLines) with immediate G3 commands. See docs/2026-12-09_object_020d1ff8_notes.md.
#include <nitro.h>

#include "editor_grid_overlay.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: local views of the owner (TrackEditor, defined in src/editor/track_editor.cpp) and of its pieces (TrackPiece,
// defined in src/overlay2/ov002_track_editor_pieces.cpp; src/editor/track_editor.cpp has its own copy), read through casts; neither class
// is in a header yet. Only what this file reads.

// EVIDENCE: a view of TrackPiece (TrackEditor's newPiece/selectedPiece/hoverPiece). Was Unk_020d1ff8_Piece.
struct TrackPieceView {
    s32 unk_00;
    u32 shapeId;  // Was unk_04. piece shape ID passed to getShape().
    u8 unk_08[0x20];
    VecFx32 position;  // See src/overlay2/ov002_track_editor_pieces.cpp (TrackPiece). Was unk_28.
    u8 unk_34[0x68];
    const VecFx32& getPosition() const { return position; }  // EVIDENCE: returns position. Was getUnk28.
    u8 rotation;  // Was unk_9C. piece rotation (0..3 quarter turns).
};

// EVIDENCE: a view of TrackEditor (editMode, newPiece, selectedPiece, hoverPiece). Was Unk_020d1ff8_Owner.
struct TrackEditorView {
    u8 unk_00[0xa8];
    s32 editMode;  // See src/editor/track_editor.cpp. Was unk_A8.
    u8 unk_AC[0x104 - 0xac];
    TrackPieceView* newPiece;  // See src/editor/track_editor.cpp. Was unk_104.
    TrackPieceView* selectedPiece;  // See src/editor/track_editor.cpp. Was unk_108.
    TrackPieceView* hoverPiece;  // See src/editor/track_editor.cpp. Was unk_10C.
};

// EVIDENCE: a view of TrackPieceShape (sx, sy, sz). Was Unk_02126f2c_Info.
struct TrackPieceShapeView {
    u8 unk_00[8];
    u8 sx;  // See src/editor/track_editor.cpp (TrackPieceShape). Was unk_08.
    u8 sy;  // See TrackPieceShape. Was unk_09.
    u8 sz;  // See TrackPieceShape. Was unk_0A.
};

extern "C" {
extern void* editorGrid;
extern void* trackPieceCatalog;
BOOL editorGridFits(void* grid, TrackPieceView* p);
TrackPieceView* editorGridFindOverlap(void* grid, TrackPieceView* p);
}
struct TrackPieceCatalog {
    TrackPieceShapeView* getShape(s32 shapeId);
};

// ---- the unit ----

// REVISIT: a macro, expanded in drawPieceBox and drawSelectionBox. The same code as an inline function leaves the
// 64-bit multiply's narrowing as a call. One fx64 temporary reused for the three scales, with the two zeros after
// the store for the first row and before it for the other two, is what gives the ROM's order of the zero stores.
#define UNK_020D1FF8_MTX(m, p)                                                                         \
    TrackPieceShapeView* info = ((TrackPieceCatalog*)trackPieceCatalog)->getShape((p)->shapeId); \
    int w = info->sx;                                                            \
    int d = info->sz;                                                            \
    if ((p)->rotation == 1 || (p)->rotation == 3) {                                      \
        w = info->sz;                                                            \
        d = info->sx;                                                            \
    }                                                                                \
    fx64 t = (fx32)(w * FX32_ONE + 0.5);                                                          \
    (m)._00 = (fx32)((t * (16 * FX32_ONE) + 0x800) >> FX32_SHIFT);                                \
    (m)._01 = 0;                                                                                  \
    (m)._02 = 0;                                                                                  \
    t = (fx32)(d * FX32_ONE + 0.5);                                                               \
    (m)._20 = 0;                                                                                  \
    (m)._21 = 0;                                                                                  \
    (m)._22 = (fx32)((t * (16 * FX32_ONE) + 0x800) >> FX32_SHIFT);                                \
    t = (fx32)(info->sy * FX32_ONE + 0.5);                                                    \
    (m)._10 = 0;                                                                                  \
    (m)._12 = 0;                                                                                  \
    (m)._11 = (fx32)((t * (8 * FX32_ONE) + 0x800) >> FX32_SHIFT);                                 \
    const VecFx32& pos = (p)->getPosition();                                         \
    (m)._30 = pos.x;                                                                 \
    (m)._31 = pos.y;                                                                 \
    (m)._32 = pos.z;                                                                 \
    if (w >= 2) {                                                                    \
        (m)._30 -= FX_MUL((fx32)((w - 1) * FX32_ONE + 0.5), 16 * FX32_ONE);          \
    }                                                                                \
    if (d >= 2) {                                                                    \
        (m)._32 += FX_MUL((fx32)((d - 1) * FX32_ONE + 0.5), 16 * FX32_ONE);          \
    }

EditorGridOverlay::EditorGridOverlay(TrackEditor* owner)
    : editor(owner), showBox(0), showGrid(0), unk_1A(0), alpha(0), alphaRising(1) {}

void EditorGridOverlay::draw(VecFx32* right, VecFx32* up) {
    if (!showBox) {
        return;
    }
    if (alphaRising) {
        alpha += 0x4cd;
        if (alpha > 0xf000) {
            alpha = 0xf000;
            alphaRising = 0;
        }
    } else {
        alpha -= 0x4cd;
        if (alpha < 0x1000) {
            alpha = 0x1000;
            alphaRising = 1;
        }
    }
    drawSelectionBox();
    if (showGrid) {
        drawGrid();
    }
    showBox = 0;
}

// REVISIT: the name is a placeholder. Reading the global through an inline function is what puts the pointer in r4
// in drawSelectionBox; a plain local takes r8.
inline void* getEditorGrid() {
    return editorGrid;
}

void EditorGridOverlay::drawSelectionBox() {
    TrackEditorView* view = (TrackEditorView*)editor;
    s32 mode = view->editMode;
    void* grid = getEditorGrid();
    TrackPieceView* selected = view->selectedPiece;
    TrackPieceView* hovered = view->hoverPiece;
    TrackPieceView* placing = view->newPiece;
    MtxFx43 box;
    if (mode == 1 && placing == 0) {
        return;
    }
    if (hovered != 0) {
        drawPieceBox((TrackPiece*)hovered);
        return;
    }
    if (mode == 3 && selected == 0) {
        return;
    }
    BOOL ok = FALSE;
    if (mode == 1 || (mode == 3 && selected != 0)) {
        if (selected == 0) {
            selected = placing;
        }
        UNK_020D1FF8_MTX(box, selected)
        ok = !editorGridFits(grid, selected);
        if (!ok) {
            ok = editorGridFindOverlap(grid, selected) != 0;
        }
    } else {
        box._00 = 16 * FX32_ONE;
        box._01 = 0;
        box._02 = 0;
        box._10 = 0;
        box._11 = 8 * FX32_ONE;
        box._12 = 0;
        box._20 = 0;
        box._21 = 0;
        box._22 = 16 * FX32_ONE;
        box._30 = boxPos.x;
        box._31 = boxPos.y;
        box._32 = boxPos.z;
    }
    GXRgb color;
    if (ok) {
        color = 0x253f;
    } else {
        color = 0x7d29;
    }
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 16, 0);
    G3_MaterialColorDiffAmb(color, color, TRUE);
    G3_PushMtx();
    G3_MultMtx43(&box);
    drawBoxFaces(FALSE);
    G3_PopMtx(1);
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 0, 0);
    G3_MaterialColorDiffAmb(0x6f7b, 0x6f7b, TRUE);
    G3_PushMtx();
    G3_MultMtx43(&box);
    G3_Color(0x6f7b);
    drawBoxFaces(FALSE);
    G3_PopMtx(1);
    if (boxPos.y > 3 * FX32_ONE) {
        G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_DECAL, GX_CULL_NONE, 0, 0, 0);
        G3_MaterialColorDiffAmb(0x6f7b, 0x6f7b, TRUE);
        box._10 = 0;
        box._11 = FX32_ONE;
        box._12 = 0;
        box._31 = FX32_ONE;
        G3_PushMtx();
        G3_MultMtx43(&box);
        G3_Color(0x6f7b);
        G3_Begin(GX_BEGIN_QUADS);
        G3_Vtx(-FX16_ONE, FX16_ONE, -FX16_ONE);
        G3_Vtx(-FX16_ONE, FX16_ONE, FX16_ONE);
        G3_Vtx(FX16_ONE, FX16_ONE, FX16_ONE);
        G3_Vtx(FX16_ONE, FX16_ONE, -FX16_ONE);
        G3_End();
        G3_PopMtx(1);
    }
}

void EditorGridOverlay::drawPieceBox(TrackPiece* piece) {
    TrackPieceView* view = (TrackPieceView*)piece;
    MtxFx43 matrix;
    UNK_020D1FF8_MTX(matrix, view)
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, alpha >> FX32_SHIFT, 0);
    G3_MaterialColorDiffAmb(0x3e0, 0x3e0, TRUE);
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    drawBoxFaces(TRUE);
    G3_PopMtx(1);
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 0, 0);
    G3_MaterialColorDiffAmb(0x6f7b, 0x6f7b, TRUE);
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    G3_Color(0x6f7b);
    drawBoxFaces(FALSE);
    G3_PopMtx(1);
}

void EditorGridOverlay::drawBoxFaces(BOOL top) {
    G3_Begin(GX_BEGIN_QUADS);
    G3_Vtx(FX16_ONE, -0x23d, FX16_ONE);
    G3_Vtx(FX16_ONE, FX16_ONE, FX16_ONE);
    G3_Vtx(-FX16_ONE, FX16_ONE, FX16_ONE);
    G3_Vtx(-FX16_ONE, -0x23d, FX16_ONE);

    G3_Vtx(-FX16_ONE, -0x23d, -FX16_ONE);
    G3_Vtx(-FX16_ONE, FX16_ONE, -FX16_ONE);
    G3_Vtx(FX16_ONE, FX16_ONE, -FX16_ONE);
    G3_Vtx(FX16_ONE, -0x23d, -FX16_ONE);

    G3_Vtx(-FX16_ONE, -0x23d, FX16_ONE);
    G3_Vtx(-FX16_ONE, FX16_ONE, FX16_ONE);
    G3_Vtx(-FX16_ONE, FX16_ONE, -FX16_ONE);
    G3_Vtx(-FX16_ONE, -0x23d, -FX16_ONE);

    G3_Vtx(FX16_ONE, -0x23d, -FX16_ONE);
    G3_Vtx(FX16_ONE, FX16_ONE, -FX16_ONE);
    G3_Vtx(FX16_ONE, FX16_ONE, FX16_ONE);
    G3_Vtx(FX16_ONE, -0x23d, FX16_ONE);
    if (top) {
        G3_Vtx(-FX16_ONE, FX16_ONE, -FX16_ONE);
        G3_Vtx(-FX16_ONE, FX16_ONE, FX16_ONE);
        G3_Vtx(FX16_ONE, FX16_ONE, FX16_ONE);
        G3_Vtx(FX16_ONE, FX16_ONE, -FX16_ONE);
    }
    G3_Vtx(-FX16_ONE, -0x23d, FX16_ONE);
    G3_Vtx(-FX16_ONE, -0x23d, -FX16_ONE);
    G3_Vtx(FX16_ONE, -0x23d, -FX16_ONE);
    G3_Vtx(FX16_ONE, -0x23d, FX16_ONE);
    G3_End();
}

void EditorGridOverlay::drawGrid() {
    MtxFx43 matrix;
    MTX_Identity43(&matrix);
    matrix._00 = 32 * FX32_ONE;
    matrix._22 = 32 * FX32_ONE;
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 16, 0);
    G3_MaterialColorDiffAmb(0x3def, 0x3def, TRUE);
    matrix._30 = -0xffff;
    matrix._32 = -0xffff;
    matrix._31 = boxPos.y;
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Scale(4 * FX32_ONE, FX32_ONE, 4 * FX32_ONE);
    G3_Vtx(0, 0x1ccd, 0);
    G3_Vtx(0, 0x1ccd, 0x5000);
    G3_Vtx(0x5000, 0x1ccd, 0x5000);
    G3_Vtx(0x5000, 0x1ccd, 0);
    G3_End();
    G3_PopMtx(1);
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 0, 0);
    G3_MaterialColorDiffAmb(0x6f7b, 0x6f7b, TRUE);
    G3_Color(0x6f7b);
    // REVISIT: two double locals; the ROM converts 176.0 and 464.0 to fx32 at run time (_dfix of 720896.5 and
    // 1900544.5), which a literal or a const does not do.
    double A = 176.0;
    double B = 464.0;
    matrix._30 = FX32_CONST(A);
    matrix._32 = FX32_CONST(A);
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    drawGridLines();
    G3_PopMtx(1);
    matrix._30 = FX32_CONST(A);
    matrix._32 = FX32_CONST(B);
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    drawGridLines();
    G3_PopMtx(1);
    matrix._30 = FX32_CONST(B);
    matrix._32 = FX32_CONST(A);
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    drawGridLines();
    G3_PopMtx(1);
    matrix._30 = FX32_CONST(B);
    matrix._32 = FX32_CONST(B);
    G3_PushMtx();
    G3_MultMtx43(&matrix);
    drawGridLines();
    G3_PopMtx(1);
}

// REVISIT: the name is a placeholder. The conversion goes through an inline function returning int, which keeps
// the ROM's lsl/asr #16 then lsl/lsr #16.
inline int intToFx16(int i) {
    return (fx16)(i * FX32_ONE + 0.5);
}

void EditorGridOverlay::drawGridLines() {
    G3_Begin(GX_BEGIN_QUADS);
    for (s16 i = -6; i < 5; i += 2) {
        G3_Vtx(intToFx16(i), 0x2000, -0x5fff);
        G3_Vtx(intToFx16(i), 0x2000, 0x5000);
        G3_Vtx(intToFx16(i + 1), 0x2000, 0x5000);
        G3_Vtx(intToFx16(i + 1), 0x2000, -0x5fff);
    }
    for (s16 i = -6; i < 5; i += 2) {
        G3_Vtx(-0x5fff, 0x2000, intToFx16(i));
        G3_Vtx(-0x5fff, 0x2000, intToFx16(i + 1));
        G3_Vtx(0x5000, 0x2000, intToFx16(i + 1));
        G3_Vtx(0x5000, 0x2000, intToFx16(i));
    }
    G3_End();
}

EditorGridOverlay::~EditorGridOverlay() {}

BOOL EditorGridOverlay::hasCustomDraw() {
    return TRUE;
}

void EditorGridOverlay::update(u32 frame) {}
