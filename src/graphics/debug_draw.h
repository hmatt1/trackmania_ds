// debugDraw: an object (0x40 bytes) made on first use by Application and the graphics manager. It holds a
// colour (four fx32, all FX32_ONE after clear) and four lists of entries, each stamped with the colour when it is
// added: lines, ellipses, boxes and triangles. clear empties them. src/graphics/debug_draw.cpp has the functions,
// src/graphics/debug_draw_render.cpp draws them.
#ifndef UNK_020F5728_H
#define UNK_020F5728_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/mi/memory.h>
#include <vector>

// REVISIT: the colour, point and matrix classes are shaped by the code, not known: user copy constructors make the
// entries' copies member by member (as in the ROM) and make the 0x34-byte entries' push_back too big to inline (the
// ROM calls it, 0x0205ae68 and 0x0205b06c) while the 0x28-byte entries' is inlined. The colour's default
// constructor (FX32_ONE) shows in each local entry; the points take a VecFx32 by assignment.
// EVIDENCE: drawDebug* make GX_RGB(r * 31, g * 31, b * 31) of the first three and use the fourth as the triangles'
//   polygon alpha (an entry is not drawn when it is 0). Was Unk_020f5728_Col.
struct DebugColor {
    fx32 r;  // EVIDENCE: see above. Was unk_00.
    fx32 g;  // EVIDENCE: see above. Was unk_04.
    fx32 b;  // EVIDENCE: see above. Was unk_08.
    fx32 a;  // EVIDENCE: see above. Was unk_0C.

    DebugColor() : r(FX32_ONE), g(FX32_ONE), b(FX32_ONE), a(FX32_ONE) {}
    // src/collision/trimesh_primitive.cpp's colours.
    DebugColor(fx32 r_, fx32 g_, fx32 b_, fx32 a_) : r(r_), g(g_), b(b_), a(a_) {}
    DebugColor(const DebugColor& other) : r(other.r), g(other.g), b(other.b), a(other.a) {}
};

// EVIDENCE: a point in an entry. Was Unk_020f5728_Vec.
struct DebugPoint {
    fx32 x;
    fx32 y;
    fx32 z;

    DebugPoint() {}
    DebugPoint(const DebugPoint& other) : x(other.x), y(other.y), z(other.z) {}
    DebugPoint& operator=(const VecFx32& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};

// EVIDENCE: drawDebugLines draws each from `from` to `to` (0x28 bytes). Was Unk_020f5728_10.
struct DebugLine {
    DebugColor color;  // EVIDENCE: the entry's colour. Was unk_00.
    DebugPoint from;  // EVIDENCE: the line's start. Was unk_10.
    DebugPoint to;  // EVIDENCE: the line's end. Was unk_1C.
};

// EVIDENCE: drawDebugEllipse draws centre + axisA cos t + axisB sin t; addSphere adds three (0x34 bytes). Was
//   Unk_020f5728_1C.
struct DebugEllipse {
    DebugColor color;  // EVIDENCE: the entry's colour. Was unk_00.
    DebugPoint center;  // EVIDENCE: see above. Was unk_10.
    DebugPoint axisA;  // EVIDENCE: see above. Was unk_1C.
    DebugPoint axisB;  // EVIDENCE: see above. Was unk_28.
};

// EVIDENCE: a matrix copied with MI_CpuCopyFast. Was Unk_020f5728_Mtx.
struct DebugMatrix {
    MtxFx43 mtx;  // EVIDENCE: the matrix. Was unk_00.

    DebugMatrix() {}
    DebugMatrix(const DebugMatrix& other) { MI_CpuCopyFast(&other.mtx, &mtx, sizeof(MtxFx43)); }
    DebugMatrix& operator=(const MtxFx43& m) {
        MI_CpuCopyFast(&m, &mtx, sizeof(MtxFx43));
        return *this;
    }
};

// EVIDENCE: drawDebugBoxes draws the unit box through the matrix (0x40 bytes). Was Unk_020f5728_28.
struct DebugBox {
    DebugColor color;  // EVIDENCE: the entry's colour. Was unk_00.
    DebugMatrix matrix;  // EVIDENCE: the box's matrix (G3_MultMtx43). Was unk_10.
};

// EVIDENCE: drawDebugTriangles draws a filled triangle a, b, c (0x34 bytes). Was Unk_020f5728_34.
struct DebugTriangle {
    DebugColor color;  // EVIDENCE: the entry's colour. Was unk_00.
    DebugPoint a;  // EVIDENCE: the first vertex. Was unk_10.
    DebugPoint b;  // EVIDENCE: the second vertex. Was unk_1C.
    DebugPoint c;  // EVIDENCE: the third vertex. Was unk_28.
};

// EVIDENCE: the debug shapes drawn once a frame by drawDebugShapes (src/graphics/debug_draw_render.cpp): the collision world's
//   drawDebug adds its spheres and boxes, TrimeshPrimitive its triangles, CollisionMesh its grid lines. Was
//   Unk_020f5728.
struct DebugDraw {
    DebugColor color;  // EVIDENCE: copied into each entry added. Was unk_00.
    std::vector<DebugLine> lines;  // EVIDENCE: addLine's. Was unk_10.
    std::vector<DebugEllipse> ellipses;  // EVIDENCE: addEllipse's. Was unk_1C.
    std::vector<DebugBox> boxes;  // EVIDENCE: addBox's. Was unk_28.
    std::vector<DebugTriangle> triangles;  // EVIDENCE: addTriangle's. Was unk_34.

    DebugDraw();
    // EVIDENCE: the colour back to white and the four lists emptied. Was func_0205b1e0.
    void clear();
    // EVIDENCE: adds a DebugLine a..b in the colour (alpha not 0). Was func_0205b12c.
    void addLine(const VecFx32* from, const VecFx32* to);
    // EVIDENCE: adds three axis ellipses of radius s around p (the collision world's spheres). Was func_0205afc0.
    void addSphere(const VecFx32* center, fx32 radius);
    // EVIDENCE: adds a DebugBox (the collision world's boxes, scaled by the half sizes * 2). Was func_0205af28.
    void addBox(const MtxFx43* matrix);
    // EVIDENCE: adds a DebugTriangle (TrimeshPrimitive::drawDebug's triangles). Was func_0205ae14.
    void addTriangle(const VecFx32* a, const VecFx32* b, const VecFx32* c);
    // EVIDENCE: adds a DebugEllipse (centre a, axes b and c). Was func_0205b018.
    void addEllipse(const VecFx32* center, const VecFx32* axisA, const VecFx32* axisB);
};

// EVIDENCE: the DebugDraw object, made on first use. Was data_020f5728.
extern "C" DebugDraw* debugDraw;

#endif
