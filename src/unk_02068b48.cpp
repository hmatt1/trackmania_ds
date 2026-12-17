// 0x02068b48..0x02069814 (.text), 0x020db3e4..0x020db3f0 (.rodata): one translation unit, Thumb.
//
// Drawing debugDraw's four lists (src/unk_020f5728.h) with the geometry engine's immediate commands, once a frame
// (drawDebugShapes, from the graphics manager's frame code): the lines from the first point, the ellipses as 15 lines
// around their centre, the boxes' matrices as a box of lines and the triangles filled. A line is a triangle whose
// first two vertices are the same. The object's functions come in the reverse of their order here.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>

#include "unk_02046e5c.h"
#include "unk_020f5728.h"
#include "unk_020598f8.h"
#include "nns_g3d_glb.h"

extern "C" GraphicsManager* graphicsManagerObject;

void drawDebugLines(void);
void drawDebugEllipse(const VecFx32* c, const VecFx32* a, const VecFx32* b, const DebugColor* col);
void drawDebugBoxes(void);
void drawDebugTriangles(void);

static inline DebugDraw* getDebugDraw() {
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    return debugDraw;
}

static inline Unk_020598f8_Vec operator*(const VecFx32& v, fx32 s) {
    return Unk_020598f8_Vec(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

static inline fx32 Unk_abs(fx32 a) { return a < 0 ? -a : a; }

static inline fx32 Unk_max(fx32 a, fx32 b) { return a > b ? a : b; }

// A colour's red, green and blue as a GXRgb.
static inline GXRgb Unk_rgb(const DebugColor& c) {
    return (GXRgb)GX_RGB(c.r * 31 >> FX32_SHIFT, c.g * 31 >> FX32_SHIFT, c.b * 31 >> FX32_SHIFT);
}

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_0205383c.cpp.
static inline int Unk_radToIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// EVIDENCE: when any of debugDraw's lists has entries, sets the camera and the geometry engine's state and draws the
//   four lists (drawDebugLines .. drawDebugTriangles). Was func_020696e8.
extern "C" void drawDebugShapes(void) {
    DebugDraw* d = getDebugDraw();
    if (d->ellipses.size() != 0 || d->lines.size() != 0 || d->boxes.size() != 0 || d->triangles.size() != 0) {
        if (graphicsManagerObject->unk_008 != 0) {
            graphicsManagerObject->func_01ff8484((Camera*)graphicsManagerObject->unk_008, 0);
        }
        G3X_AlphaTest(FALSE, 0);
        G3X_AlphaBlend(TRUE);
        G3X_EdgeMarking(FALSE);
        MtxFx33 rot;
        MTX_Identity33(&rot);
        NNS_G3dGlbSetBaseRot(&rot);
        VecFx32 scale = {FX32_ONE, FX32_ONE, FX32_ONE};
        VecFx32 trans = {0, 0, 0};
        NNS_G3dGlbSetBaseScale(&scale);
        NNS_G3dGlbSetBaseTrans(&trans);
        NNS_G3dGlbFlushP();
        NNS_G3dGlbFlushP();
        NNS_G3dGeFlushBuffer();
        drawDebugLines();
        d = getDebugDraw();
        std::vector<DebugEllipse>& v = d->ellipses;
        u32 n = v.size();
        for (u32 i = 0; i < n; i++) {
            DebugEllipse& e = v[i];
            drawDebugEllipse((const VecFx32*)&e.center, (const VecFx32*)&e.axisA, (const VecFx32*)&e.axisB, &e.color);
        }
        drawDebugBoxes();
        drawDebugTriangles();
    }
}

// EVIDENCE: debugDraw's lines, each a degenerate triangle from `from` to `to`. Was func_02069528.
void drawDebugLines(void) {
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, 0);
    DebugDraw* d = getDebugDraw();
    std::vector<DebugLine>& v = d->lines;
    u32 n = v.size();
    for (u32 i = 0; i < n; i++) {
        DebugLine* e = &v[i];
        fx32 dx, dy, dz;
        dz = e->to.z - e->from.z;
        dy = e->to.y - e->from.y;
        dx = e->to.x - e->from.x;
        fx32 m = Unk_max(Unk_abs(dx), Unk_abs(dy));
        m = Unk_max(m, Unk_abs(dz));
        if (m != 0) {
            GXRgb rgb = Unk_rgb(e->color);
            G3_MaterialColorDiffAmb(rgb, rgb, TRUE);
            G3_PushMtx();
            G3_Translate(e->from.x, e->from.y, e->from.z);
            G3_Scale(m, m, m);
            fx64c inv = FX_InvFx64c(m);
            G3_Begin(GX_BEGIN_TRIANGLES);
            G3_Vtx(0, 0, 0);
            G3_Vtx(0, 0, 0);
            G3_Vtx((fx16)FX_Mul32x64cInline(dx, inv), (fx16)FX_Mul32x64cInline(dy, inv),
                   (fx16)FX_Mul32x64cInline(dz, inv));
            G3_End();
            G3_PopMtx(1);
        }
    }
}

// A vector into three scalars, z first.
static inline void Unk_set(fx32& x, fx32& y, fx32& z, const Unk_020598f8_Vec& v) {
    z = v.z;
    y = v.y;
    x = v.x;
}

// REVISIT: the points are scalars (fx32 p0x, ...): the compiler gives the stack slots of scalars first, in the order
// of their declarations, and those of structs after them, so with vectors p0, step, a0, a1 and t come out in other
// slots. a0 and a1 are declared z, y, x, the vectors go into them through Unk_set, and each sum has the sine's term
// on the left; only that gives the ROM's slots and operand order. The original may have had its own vector type or
// macros working on components.
// EVIDENCE: c + a cos t + b sin t for 15 steps of t as lines. Was func_02069074.
void drawDebugEllipse(const VecFx32* c, const VecFx32* a, const VecFx32* b, const DebugColor* col) {
    int i;
    fx32 p0x, p0y, p0z;
    fx32 step;
    fx32 a0z, a0y, a0x;
    fx32 a1z, a1y, a1x;
    fx32 t;
    if (col->a == 0) {
        return;
    }
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, 0);
    fx32 s = Unk_max(VEC_Mag(a), VEC_Mag(b));
    if (s == 0) {
        return;
    }
    GXRgb rgb = Unk_rgb(*col);
    G3_MaterialColorDiffAmb(rgb, rgb, TRUE);
    G3_PushMtx();
    G3_Translate(c->x, c->y, c->z);
    G3_Scale(s, s, s);
    G3_Begin(GX_BEGIN_TRIANGLES);
    Unk_020598f8_Vec ua = *a * FX_Inv(s);
    Unk_020598f8_Vec ub = *b * FX_Inv(s);
    step = FX_Div(0x6488, 15);
    for (i = 0, t = 0; i < 15; i++) {
        fx32 t1 = t + step;
        Unk_set(a0x, a0y, a0z, ua * FX_CosIdx(Unk_radToIdx(t)));
        Unk_set(p0x, p0y, p0z, ub * FX_SinIdx(Unk_radToIdx(t)) + Unk_020598f8_Vec(a0x, a0y, a0z));
        Unk_set(a1x, a1y, a1z, ua * FX_CosIdx(Unk_radToIdx(t1)));
        Unk_020598f8_Vec p1 = ub * FX_SinIdx(Unk_radToIdx(t1)) + Unk_020598f8_Vec(a1x, a1y, a1z);
        G3_Vtx((fx16)p0x, (fx16)p0y, (fx16)p0z);
        G3_Vtx((fx16)p0x, (fx16)p0y, (fx16)p0z);
        G3_Vtx((fx16)p1.x, (fx16)p1.y, (fx16)p1.z);
        t += step;
    }
    G3_End();
    G3_PopMtx(1);
}

// One line of the box: a triangle from p to p to q (coordinates +-H).
#define H 0x800
#define UNK_LINE(x0, y0, z0, x1, y1, z1) \
    G3_Vtx(x0, y0, z0);                  \
    G3_Vtx(x0, y0, z0);                  \
    G3_Vtx(x1, y1, z1)

// EVIDENCE: the unit box's edges (16 lines) through each box's matrix. Was func_02068e0c.
void drawDebugBoxes(void) {
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, 0);
    DebugDraw* d = getDebugDraw();
    std::vector<DebugBox>& v = d->boxes;
    u32 n = v.size();
    // REVISIT: the ROM tests i < n twice before the first round (cmp, bhi; cmp, bhi); only this outer test with i
    // already 0 gives it. The original may have had another loop shape or a macro here.
    u32 i = 0;
    if (i < n) {
    for (; i < n; i++) {
        DebugBox& e = v[i];
        GXRgb rgb = Unk_rgb(e.color);
        G3_MaterialColorDiffAmb(rgb, rgb, TRUE);
        G3_PushMtx();
        G3_MultMtx43(&e.matrix.mtx);
        G3_Begin(GX_BEGIN_TRIANGLES);
        UNK_LINE(H, H, H, H, -H, H);
        UNK_LINE(H, H, H, H, H, -H);
        UNK_LINE(H, -H, -H, H, -H, H);
        UNK_LINE(H, -H, -H, H, H, -H);
        UNK_LINE(H, H, H, H, -H, H);
        UNK_LINE(H, H, H, -H, H, H);
        UNK_LINE(-H, -H, H, H, -H, H);
        UNK_LINE(-H, -H, H, -H, H, H);
        UNK_LINE(-H, H, -H, -H, -H, -H);
        UNK_LINE(H, H, H, -H, H, H);
        UNK_LINE(-H, H, -H, H, H, -H);
        UNK_LINE(-H, H, -H, -H, H, H);
        UNK_LINE(H, -H, H, H, -H, -H);
        UNK_LINE(H, -H, H, -H, -H, H);
        UNK_LINE(-H, -H, -H, H, -H, -H);
        UNK_LINE(-H, -H, -H, -H, -H, H);
        G3_End();
        G3_PopMtx(1);
    }
    }
}

#undef UNK_LINE
#undef H

// EVIDENCE: debugDraw's triangles, filled, with the colour's alpha. Was func_02068b48.
void drawDebugTriangles(void) {
    DebugDraw* d = getDebugDraw();
    std::vector<DebugTriangle>& v = d->triangles;
    u32 n = v.size();
    for (u32 i = 0; i < n; i++) {
        DebugTriangle& e = v[i];
        G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 62, (u8)(e.color.a * 31 >> FX32_SHIFT), 0);
        GXRgb rgb = Unk_rgb(e.color);
        G3_MaterialColorDiffAmb(rgb, rgb, TRUE);
        G3_PushMtx();
        G3_Translate(e.a.x, e.a.y, e.a.z);
        Unk_020598f8_Vec a(e.b.x - e.a.x, e.b.y - e.a.y, e.b.z - e.a.z);
        Unk_020598f8_Vec b(e.c.x - e.a.x, e.c.y - e.a.y, e.c.z - e.a.z);
        Unk_020598f8_Vec c(e.c.x - e.b.x, e.c.y - e.b.y, e.c.z - e.b.z);
        fx32 s = Unk_max(VEC_Mag(&a), VEC_Mag(&b));
        s = Unk_max(s, VEC_Mag(&c));
        s = FX_Div(s, 0x7fd7);
        if (s < FX32_ONE) {
            G3_Scale(FX32_ONE, FX32_ONE, FX32_ONE);
        } else {
            G3_Scale(s, s, s);
            fx32 inv = s == 0 ? 0 : FX_Div(FX32_ONE, s);
            a.x = FX_MulInline(a.x, inv);
            a.y = FX_MulInline(a.y, inv);
            a.z = FX_MulInline(a.z, inv);
            b.x = FX_MulInline(b.x, inv);
            b.y = FX_MulInline(b.y, inv);
            b.z = FX_MulInline(b.z, inv);
        }
        G3_Begin(GX_BEGIN_TRIANGLES);
        G3_Vtx(0, 0, 0);
        // REVISIT: the ROM truncates each coordinate to 16 bits unsigned before G3_Vtx's fx16 parameter takes it
        // (u16, then s16, then u16 again); the original may have kept the scaled vectors in u16 fields.
        G3_Vtx((u16)a.x, (u16)a.y, (u16)a.z);
        G3_Vtx((u16)b.x, (u16)b.y, (u16)b.z);
        G3_End();
        G3_PopMtx(1);
    }
}
