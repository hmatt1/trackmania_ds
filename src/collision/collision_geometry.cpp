// 0x0207acdc..0x0207bdbc (.text), 0x020e0cf4..0x020e0d54 (.data): one translation unit, Thumb.
//
// Geometry helpers (polygon clipping against a plane, closest point on a triangle) and the box shape Box3dPrimitive
// (segment-box intersection via Liang-Barsky slab clipping).
#include <nitro.h>

#include "collision_shape.h"
#include "visual.h"
#include "fx_vec3_impl.h"

extern "C" ObjectPool box3dPrimitivePool;

// EVIDENCE: BoxShape's centre, half sizes and axes as intersectSegmentBox reads them (Box3dPrimitive passes its
//   center). Was Unk_0207b86c_Box.
struct OrientedBox {
    VecFx32 center;  // EVIDENCE: the segment's start is taken off it. Was unk_00.
    VecFx32 halfSize;  // EVIDENCE: the slabs' half widths. Was unk_0C.
    VecFx32 axes[3];  // EVIDENCE: the slabs' directions, the hit normal is one of them. Was unk_18.
};

// EVIDENCE: a convex polygon of up to 16 points, clipPolygonToPlane's input and output. Was Unk_0207acdc_Poly.
struct ClipPolygon {
    u32 count;
    VecFx32 verts[16];
};

// EVIDENCE: the plane n . p + d >= 0 that clipPolygonToPlane keeps. Was Unk_0207acdc_Plane.
struct ClipPlane {
    VecFx32 n;
    fx32 d;
};

struct Box3dPrimitive : BoxShape {
    Box3dPrimitive(const VecFx32* half, u32 mask_) : BoxShape(half, mask_) {}
    virtual ~Box3dPrimitive();
    virtual BOOL intersectSegment(const CollisionSegment* seg, CollisionHit* hit);
    static void operator delete(void* p, size_t size) { poolFree(&box3dPrimitivePool, p, size, size); }
};

static inline fx32 dotFx(const VecFx32& a, const VecFx32& b) {
    return (fx32)(((fx64)a.x * b.x + (fx64)a.y * b.y + (fx64)a.z * b.z) >> 12);
}

// EVIDENCE: one slab of a Liang-Barsky clip: narrows t0..t1 by numer / denom, records the face that raised t0, FALSE
//   when the interval empties. Was func_0207bcb0.
extern "C" BOOL clipSlab(fx32 denom, fx32 numer, fx32* t0, fx32* t1, s32 face, s32* hitFace) {
    if (denom > 0) {
        if ((fx64)denom * (*t1) < ((fx64)numer << 12)) {
            return FALSE;
        }
        if ((fx64)denom * (*t0) < ((fx64)numer << 12)) {
            *t0 = ((fx64)numer << 12) / denom;
            *hitFace = face;
        }
        return TRUE;
    } else if (denom < 0) {
        if ((fx64)denom * (*t0) < ((fx64)numer << 12)) {
            return FALSE;
        }
        if ((fx64)denom * (*t1) < ((fx64)numer << 12)) {
            *t1 = ((fx64)numer << 12) / denom;
        }
        return TRUE;
    } else {
        return numer <= 0;
    }
}

// EVIDENCE: the segment in the box's frame clipped by its six slabs (clipSlab); the hit's distance t0, point and the
//   entered face's normal. Was func_0207b86c.
extern "C" BOOL intersectSegmentBox(fx32 t0, fx32 t1, const CollisionSegment* seg, const OrientedBox* box,
                              CollisionHit* hit) {
    VecFx32 diff;
    diff.x = seg->start.x - box->center.x;
    diff.y = seg->start.y - box->center.y;
    diff.z = seg->start.z - box->center.z;

    VecFx32 bOrigin;
    bOrigin.z = dotFx(diff, box->axes[2]);
    bOrigin.y = dotFx(diff, box->axes[1]);
    bOrigin.x = dotFx(diff, box->axes[0]);

    VecFx32 dir;
    dir.x = seg->dir.x;
    dir.y = seg->dir.y;
    dir.z = seg->dir.z;

    VecFx32 bDir;
    bDir.z = dotFx(dir, box->axes[2]);
    bDir.y = dotFx(dir, box->axes[1]);
    bDir.x = dotFx(dir, box->axes[0]);

    fx32 saveT0 = t0;
    fx32 saveT1 = t1;
    s32 hitFace = -1;

    if (clipSlab(bDir.x, -bOrigin.x - box->halfSize.x, &t0, &t1, 0, &hitFace) &&
        clipSlab(-bDir.x, bOrigin.x - box->halfSize.x, &t0, &t1, 1, &hitFace) &&
        clipSlab(bDir.y, -bOrigin.y - box->halfSize.y, &t0, &t1, 2, &hitFace) &&
        clipSlab(-bDir.y, bOrigin.y - box->halfSize.y, &t0, &t1, 3, &hitFace) &&
        clipSlab(bDir.z, -bOrigin.z - box->halfSize.z, &t0, &t1, 4, &hitFace) &&
        clipSlab(-bDir.z, bOrigin.z - box->halfSize.z, &t0, &t1, 5, &hitFace)) {
        if (t0 != saveT0 || t1 != saveT1) {
            if (hit != 0) {
                switch (hitFace) {
                case 0:
                    VEC_Set((VecFx32*)&hit->normal, -box->axes[0].x, -box->axes[0].y, -box->axes[0].z);
                    break;
                case 1:
                    hit->normal.x = box->axes[0].x;
                    hit->normal.y = box->axes[0].y;
                    hit->normal.z = box->axes[0].z;
                    break;
                case 2:
                    VEC_Set((VecFx32*)&hit->normal, -box->axes[1].x, -box->axes[1].y, -box->axes[1].z);
                    break;
                case 3:
                    hit->normal.x = box->axes[1].x;
                    hit->normal.y = box->axes[1].y;
                    hit->normal.z = box->axes[1].z;
                    break;
                case 4:
                    VEC_Set((VecFx32*)&hit->normal, -box->axes[2].x, -box->axes[2].y, -box->axes[2].z);
                    break;
                case 5:
                    hit->normal.x = box->axes[2].x;
                    hit->normal.y = box->axes[2].y;
                    hit->normal.z = box->axes[2].z;
                    break;
                }
                hit->depth = 0;
                hit->point = seg->dir;
                // REVISIT: copying t0 into a non-addressed local avoids reloading t0 after each store
                // (likely an inline vector *= fx32 operator in the original).
                fx32 s = t0;
                hit->point.x = FX_MulInline(hit->point.x, s);
                hit->point.y = FX_MulInline(hit->point.y, s);
                hit->point.z = FX_MulInline(hit->point.z, s);
                hit->point.x += seg->start.x;
                hit->point.y += seg->start.y;
                hit->point.z += seg->start.z;
                hit->distance = t0;
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Box3dPrimitive::intersectSegment(const CollisionSegment* seg, CollisionHit* hit) {
    if (intersectSegmentBox(0, seg->length, seg, (const OrientedBox*)&center, hit)) {
        if (hit != 0) {
            hit->shape = this;
            hit->surface = materials.size() - 1;
        }
        return TRUE;
    }
    return FALSE;
}

Box3dPrimitive::~Box3dPrimitive() {}

// REVISIT: not the game's vector (FxVec3, src/collision/fx_vec3.h): closestPointOnTriangle's final sum needs + as a
// member (a free +, on this class or on VecFx32, changes its code, 2026-12-17), and a member + in FxVec3 changes
// src/race/chase1_camera.cpp and src/race/chase2_camera.cpp; its other members, a copy constructor and operator= all build the same
// as FxVec3's. Whether the original had its own class here is not known.
// EVIDENCE: the vector type of the geometry helpers (clipping, closest point, Box3dPrimitive). Was Unk_0207aed0_Vec.
struct GeometryVec : VecFx32 {
    GeometryVec() {}
    GeometryVec(fx32 vx, fx32 vy, fx32 vz) {
        x = vx;
        y = vy;
        z = vz;
    }
    GeometryVec operator-(const GeometryVec& o) const {
        return GeometryVec(x - o.x, y - o.y, z - o.z);
    }
    GeometryVec operator+(const GeometryVec& o) const {
        return GeometryVec(x + o.x, y + o.y, z + o.z);
    }
    GeometryVec operator*(fx32 s) const {
        return GeometryVec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
    GeometryVec operator-() const {
        GeometryVec r;
        r.x = -x;
        r.y = -y;
        r.z = -z;
        return r;
    }
};

static inline void crossVec(const GeometryVec& a, const GeometryVec& b, GeometryVec* out) {
    VEC_CrossProduct(&a, &b, out);
}

// EVIDENCE: the point of the triangle tri nearest point (vertex, edge and face regions by barycentric tests);
//   collideSphereTrimesh tests it against the sphere. Was func_0207aed0.
extern "C" void closestPointOnTriangle(GeometryVec* out, const GeometryVec* tri, const GeometryVec* point) {
    // REVISIT: declared at the top and computed inline (rather than through a helper returning fx64)
    // so mwcc assigns their stack slots (sp+72..140) before the scalarized vectors (sp+144..188).
    fx64 snom, sdenom, tnom, tdenom, unom, udenom, vc, va, vb;
    GeometryVec ab = tri[1] - tri[0];
    GeometryVec ac = tri[2] - tri[0];
    GeometryVec bc = tri[2] - tri[1];

    GeometryVec ap = *point - tri[0];
    GeometryVec bp = *point - tri[1];
    GeometryVec cp = *point - tri[2];

    snom = (fx64)ap.x * ab.x + (fx64)ap.y * ab.y + (fx64)ap.z * ab.z;
    sdenom = (fx64)bp.x * (-ab.x) + (fx64)bp.y * (-ab.y) + (fx64)bp.z * (-ab.z);
    tnom = (fx64)ap.x * ac.x + (fx64)ap.y * ac.y + (fx64)ap.z * ac.z;
    tdenom = (fx64)cp.x * (-ac.x) + (fx64)cp.y * (-ac.y) + (fx64)cp.z * (-ac.z);

    if (snom <= 0 && tnom <= 0) {
        *out = tri[0];
        return;
    }

    unom = (fx64)bp.x * bc.x + (fx64)bp.y * bc.y + (fx64)bp.z * bc.z;
    udenom = (fx64)cp.x * (-bc.x) + (fx64)cp.y * (-bc.y) + (fx64)cp.z * (-bc.z);

    if (sdenom <= 0 && unom <= 0) {
        *out = tri[1];
        return;
    }
    if (tdenom <= 0 && udenom <= 0) {
        *out = tri[2];
        return;
    }

    GeometryVec n;
    VEC_CrossProduct(&ab, &ac, &n);

    GeometryVec c;
    crossVec(-ap, -bp, &c);
    vc = (fx64)n.x * c.x + (fx64)n.y * c.y + (fx64)n.z * c.z;
    if (vc <= 0 && snom >= 0 && sdenom >= 0) {
        *out = ab;
        fx32 s = (fx32)(snom / ((snom + sdenom) >> 12));
        out->x = FX_MulInline(out->x, s);
        out->y = FX_MulInline(out->y, s);
        out->z = FX_MulInline(out->z, s);
        out->x += tri[0].x;
        out->y += tri[0].y;
        out->z += tri[0].z;
        return;
    }

    crossVec(-bp, -cp, &c);
    va = (fx64)n.x * c.x + (fx64)n.y * c.y + (fx64)n.z * c.z;
    if (va <= 0 && unom >= 0 && udenom >= 0) {
        *out = bc;
        fx32 u = (fx32)(unom / ((unom + udenom) >> 12));
        out->x = FX_MulInline(out->x, u);
        out->y = FX_MulInline(out->y, u);
        out->z = FX_MulInline(out->z, u);
        out->x += tri[1].x;
        out->y += tri[1].y;
        out->z += tri[1].z;
        return;
    }

    crossVec(-cp, -ap, &c);
    vb = (fx64)n.x * c.x + (fx64)n.y * c.y + (fx64)n.z * c.z;
    if (vb <= 0 && tnom >= 0 && tdenom >= 0) {
        *out = ac;
        fx32 t = (fx32)(tnom / ((tnom + tdenom) >> 12));
        out->x = FX_MulInline(out->x, t);
        out->y = FX_MulInline(out->y, t);
        out->z = FX_MulInline(out->z, t);
        out->x += tri[0].x;
        out->y += tri[0].y;
        out->z += tri[0].z;
        return;
    }

    fx64 denom = (va + vb + vc) >> 12;
    fx32 u = (fx32)(va / denom);
    fx32 v = (fx32)(vb / denom);
    fx32 w = FX32_ONE - u - v;
    *out = (tri[0] * u + tri[1] * v) + tri[2] * w;
}

// EVIDENCE: keeps the part of polygon in on the plane's positive side (Sutherland-Hodgman step: kept vertices plus
//   the edge crossings); triangleOverlapsUnitCube clips by the cube's six faces. Was func_0207acdc.
extern "C" BOOL clipPolygonToPlane(ClipPolygon* out, const ClipPolygon* in, const ClipPlane* plane) {
    u32 i = 0;
    out->count = 0;
    u32 prev = in->count - 1;
    for (; i < in->count; i++) {
        const VecFx32* vPrev = &in->verts[prev];
        const VecFx32* vCurr = &in->verts[i];
        fx32 dPrev = dotFx(plane->n, *vPrev) + plane->d;
        fx32 dCurr = dotFx(plane->n, *vCurr) + plane->d;
        if (dPrev >= 0) {
            out->verts[out->count] = *vPrev;
            out->count++;
        }
        if (((dPrev ^ dCurr) & 0x80000000) != 0) {
            // REVISIT: ~(x - 1) and the repeated dPrev sign test match the ROM's subs/mvns abs sequence
            // (likely an abs macro evaluated twice in the original).
            fx64 t = ((fx64)((dPrev & 0x80000000) ? ~(dPrev - 1) : dPrev) << 24) /
                     (((dPrev & 0x80000000) ? ~(dPrev - 1) : dPrev) +
                      ((dCurr & 0x80000000) ? ~(dCurr - 1) : dCurr));
            out->verts[out->count].x = vPrev->x + (fx32)((t * (vCurr->x - vPrev->x)) >> 24);
            out->verts[out->count].y = vPrev->y + (fx32)((t * (vCurr->y - vPrev->y)) >> 24);
            out->verts[out->count].z = vPrev->z + (fx32)((t * (vCurr->z - vPrev->z)) >> 24);
            out->count++;
        }
        prev = i;
    }
    return out->count != 0;
}
