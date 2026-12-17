// 0x0206daa8..0x0206fe2c (.text), 0x020d38bc..0x020d3a9c (.init), 0x020dfbdc..0x020dfd5c (.data), 0x020fbdec..0x020fbee8
// (.bss): one translation unit, ARM (its header-defined inline copies Thumb).
//
// TrimeshPrimitive, the shape of type 2 (src/unk_0205d438.h's TrimeshShape over a collision mesh of the 12th table,
// src/unk_020df9c0.h): made in its pool by src/unk_0205e334.cpp's createTrimesh/createTrimeshWithGrid, it tests a
// segment against the mesh's triangles near it (intersectSegment), passes the matrix calls on to the mesh and draws the
// triangles near a point (debugDraw). Its intersectQueuedSegments is ITCM code (0x01ff9d5c, another part of this
// object). The object also defines the four shapes' pools and the triangle list the queries fill (candidateTriangles).
// Names are placeholders except where an EVIDENCE comment gives the reason for one (see also src/unk_0205e334.h).
#include <nitro.h>
#include <string.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_02046e5c.h"
// The 12th table (its other functions are in the objects at 0x0205e334 and 0x02069814).
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
typedef ResourceTable<CollisionMeshTable> CollisionMeshResourceTable;
#include "unk_0205e334.h"
#include "unk_020df9c0.h"
#include "unk_020f5728.h"

// The vector's size, resize and element, and the counted pointer's assignment, as non-template functions read in
// Thumb: the ROM has these four as Thumb copies (0x0206ea4c, 0x0206e9c0, 0x0206e9b8, 0x0206e96c) while the vector's
// other copies are ARM, and every template copy takes the mode at the end of the file (docs/2026-11-30_mwcc_
// compiler_behaviour.md, "ARM and Thumb").
// REVISIT: the wrappers are a guess at what the original had (non-template members of a class read in Thumb, such as
// a vector class of the shapes' header, would do the same); their names are ours.
inline u32 shapeMaterialsSize(const std::vector<ShapeMaterial>& v) { return v.size(); }
inline void shapeMaterialsResize(std::vector<ShapeMaterial>& v, u32 n) { v.resize(n); }
inline ShapeMaterial& shapeMaterialsAt(std::vector<ShapeMaterial>& v, u32 i) { return v[i]; }
inline Unk_0203fb84_T<CollisionShape>& setShapeMaterialProperties(Unk_0203fb84_T<CollisionShape>& r, CollisionShape* p) {
    return r = p;
}

// A material's entry added to a shape's list. Inlined into the constructor, its four calls stay calls (a body is
// inlined all or nothing for its calls).
// REVISIT: the helper is a guess: the original may have had it as a member of CollisionShape in src/unk_0205d438.h.
// ShapeMaterial's counted pointer is a material's value table (MaterialProperties), not a shape.
// The table is passed as the material's counted pointer, converted by its operator T*() at the call: with the pointer
// read into a local first (or the parameter a shape pointer), the material's address and the table's pointer take
// each other's registers (r7/r8).
// REVISIT: the parameter as MaterialProperties* and the cast in the body follow the entry's guessed counted-pointer type
// (src/unk_0205d438.h): with the entry's pointer as Unk_0203fb84_T<MaterialProperties> the cast would go.
static inline void addShapeMaterial(CollisionShape* s, const Unk_02069814_Id& id, MaterialProperties* p) {
    u32 n = shapeMaterialsSize(s->materials);
    shapeMaterialsResize(s->materials, n + 1);
    ShapeMaterial& e = shapeMaterialsAt(s->materials, n);
    e.name = id;
    setShapeMaterialProperties(e.properties, (CollisionShape*)(void*)p);
}

#include <nitro/code32.h>

#include "unk_0204c114_impl.h"

// The segment against one triangle (ITCM, another part of this object): the triangle as its first point's edges e1,
// e2 and the segment's start from it d; the hit when there is one and hit is not 0.
// The triangle's two edges and the segment's start from its first point are passed by value: the callers
// (intersectSegment, intersectQueuedSegments)
// build each in a register or a local and copy it into a temporary just before the call, which a pointer to a local
// does not give (the vertex type's user copy constructor makes the copy a call argument's temporary).
extern "C" BOOL intersectSegmentTriangle(const CollisionSegment* seg, CollisionVertex e1, CollisionVertex e2,
                              CollisionVertex d, CollisionHit* hit);
static inline CollisionVertex Unk_0206daa8_sub(const Unk_0205d438_Vec& p, const CollisionVertex& a) {
    CollisionVertex r;
    r.x = p.x - a.x;
    r.z = p.z - a.z;
    r.y = p.y - a.y;
    return r;
}

// EVIDENCE: debugDraw adds only the triangles whose first vertex is within this of the point on each axis
//   (FX32_CONST(100), set by the static initializer). Was data_020fbdec.
// REVISIT: the initializer through an inline function is a guess: the ROM sets it in the static initializer (0x64000),
// which a constant does not give (it goes to .data), and debugDraw loads it once before its loop, which a class object
// (whose address the initializer takes) does not give.
static inline fx32 Unk_0206daa8_lim() { return FX32_CONST(100); }
static fx32 debugDrawRange = Unk_0206daa8_lim();

// EVIDENCE: the indices of the triangles a query gives (queryTrianglesAlongSegment, collisionMeshQueryBox,
//   queryTrianglesInSphere) that intersectSegment, intersectQueuedSegments and collideSphereTrimesh then test. Was
//   data_020fbe2c (the list type Unk_0206daa8_Vec).
// REVISIT: thin subclass so its ARM destructor (0x0206fdc8) does not collide with earlier Thumb objects'
// multidef std::vector<u32>::~vector() (in the original, those earlier objects likely held pointers/s32).
struct TriangleIndexList : std::vector<u32> {};
extern "C" TriangleIndexList candidateTriangles;

// EVIDENCE: the shapes' pools, by the names they are made with ("dsSpherePrimitive" ..). Were data_020fbe38,
//   data_020fbe64, data_020fbe90, data_020fbebc.
extern "C" Unk_020fbef4 spherePrimitivePool;
extern "C" Unk_020fbef4 box3dPrimitivePool;
extern "C" Unk_020fbef4 plane3dPrimitivePool;
extern "C" Unk_020fbef4 trimeshPrimitivePool;
Unk_020fbef4 spherePrimitivePool(8, "dsSpherePrimitive");
Unk_020fbef4 box3dPrimitivePool(8, "dsBox3dPrimitive");
Unk_020fbef4 plane3dPrimitivePool(2, "dsPlane3dPrimitive");
Unk_020fbef4 trimeshPrimitivePool(4, "dsTrimeshPrimitive");
// REVISIT: dead-stripped 24-byte stand-in for an unreferenced header/VTT item in mwcc's data-sort batch so the
// five .bss destructor-chain blocks land in the ROM's heapsort order.
static u8 Unk_0206daa8_bss_batch_pad[24];
TriangleIndexList candidateTriangles;

static inline DebugDraw* getDebugDraw() {
    if (debugDraw == 0) {
        debugDraw = new DebugDraw();
    }
    return debugDraw;
}

static inline CollisionMesh* trimeshMesh(TrimeshPrimitive* s) { return (CollisionMesh*)s->mesh.p.ptr; }

TrimeshPrimitive::TrimeshPrimitive(NameId<GraphicsNames> k, u32 v) : TrimeshShape(2, v), name(k) {
    mesh = CollisionMeshResourceTable::Single::getInstance()->get(name, 0);
    std::vector<CollisionMeshMaterial>& mats = trimeshMesh(this)->materials;
    u32 n = mats.size();
    for (u32 i = 0; i < n; i++) {
        CollisionMeshMaterial& mat = mats[i];
        addShapeMaterial(this, mat.name, mat.properties);
    }
}

TrimeshPrimitive::~TrimeshPrimitive() {}

BOOL TrimeshPrimitive::intersectSegment(const CollisionSegment* seg, CollisionHit* hit) {
    CollisionHit* ph;
    u32 best_i;
    CollisionMesh* m;
    u32 n;
    s16* nrm;
    CollisionTriangle* tris;
    if (mesh.p.ptr != 0 && mesh.p.ptr != 0 && mesh.p.ptr->loaded) {
        m = trimeshMesh(this);
        candidateTriangles.clear();
        m->queryTrianglesAlongSegment((const CollisionMeshSegment*)seg, &candidateTriangles);
        n = candidateTriangles.size();
        CollisionVertex* v = &*m->vertices.begin();
        nrm = &*m->normals.begin();
        tris = &*m->triangles.begin();
        best_i = (u32)-1;
        CollisionHit h;
        CollisionHit best;
        ph = hit != 0 ? &h : 0;
        for (u32 i = 0; i < n; i++) {
            u32 t = candidateTriangles[i];
            CollisionTriangle* tri = &tris[t];
            CollisionVertex& a = v[tri->v0];
            CollisionVertex d;
            d.z = seg->start.z - a.z;
            d.y = seg->start.y - a.y;
            d.x = seg->start.x - a.x;
            CollisionVertex& b = v[tri->v1];
            CollisionVertex e1;
            e1.z = b.z - a.z;
            e1.y = b.y - a.y;
            e1.x = b.x - a.x;
            CollisionVertex& c = v[tri->v2];
            CollisionVertex e2;
            e2.z = c.z - a.z;
            e2.x = c.x - a.x;
            e2.y = c.y - a.y;
            if (intersectSegmentTriangle(seg, e1, e2, d, ph)) {
                if (ph != 0) {
                    if ((s32)best_i < 0 || h.distance < best.distance) {
                        best.distance = h.distance;
                        best.normal.x = nrm[t * 3];
                        best.normal.y = nrm[t * 3 + 1];
                        best.normal.z = nrm[t * 3 + 2];
                        best_i = i;
                    }
                } else {
                    return TRUE;
                }
            }
        }
        if ((s32)best_i >= 0) {
            hit->distance = best.distance;
            hit->normal = best.normal;
            hit->depth = 0;
            hit->point = seg->dir;
            fx32 dist = best.distance;
            hit->point.x = FX_MulInline(hit->point.x, dist);
            hit->point.y = FX_MulInline(hit->point.y, dist);
            hit->point.z = FX_MulInline(hit->point.z, dist);
            hit->point.x += seg->start.x;
            hit->point.y += seg->start.y;
            hit->point.z += seg->start.z;
            hit->shape = this;
            if (materials.size() == 0) {
                hit->surface = -1;
            } else {
                hit->surface = m->triangleSurfaces[candidateTriangles[best_i]];
            }
            return TRUE;
        }
    }
    return FALSE;
}

void TrimeshPrimitive::transformMeshFromOriginal(u32 a, u32 b) {
    if (mesh.p.ptr != 0 && mesh.p.ptr != 0 && mesh.p.ptr->loaded) {
        trimeshMesh(this)->transformFromOriginal((const MtxFx43*)a, (const MtxFx43*)b);
    }
}

void TrimeshPrimitive::transform(u32 a, u32 b) {
    if (mesh.p.ptr != 0 && mesh.p.ptr != 0 && mesh.p.ptr->loaded) {
        trimeshMesh(this)->transform((const MtxFx43*)a, (const MtxFx43*)b);
    }
}

void TrimeshPrimitive::vf4(u32 a, u32 b) {
    if (mesh.p.ptr != 0 && mesh.p.ptr != 0 && mesh.p.ptr->loaded) {
        trimeshMesh(this)->func_0206b10c(a, b);
    }
}

void TrimeshPrimitive::rebuildGrid(u32 a, u32 b, u32 c) {
    if (mesh.p.ptr != 0 && mesh.p.ptr != 0 && mesh.p.ptr->loaded) {
        trimeshMesh(this)->rebuildGrid(a, b, c);
    }
}

void TrimeshPrimitive::debugDraw(u32 a, u32 b) {
    const VecFx32* p = (const VecFx32*)a;
    CollisionMesh* m = trimeshMesh(this);
    u16 n = m->triangles.size();
    CollisionTriangle* t = &*m->triangles.begin();
    CollisionVertex* v = &*m->vertices.begin();
    DebugDraw* d = getDebugDraw();
    DebugColor cols[4] = {
        DebugColor(FX32_CONST(0.45), FX32_CONST(0.45), FX32_CONST(0.45), FX32_ONE),
        DebugColor(FX32_CONST(0.35), FX32_CONST(0.35), FX32_CONST(0.35), FX32_ONE),
        DebugColor(FX32_CONST(0.3), FX32_CONST(0.3), FX32_CONST(0.3), FX32_ONE),
        DebugColor(FX32_CONST(0.4), FX32_CONST(0.4), FX32_CONST(0.4), FX32_ONE),
    };
    int k = 0;
    d->color = cols[k++];
    // REVISIT: the guard and the do-while only give the ROM's place for the limit's load (after the n == 0 test, kept
    // in a register through the loop); a for loop loads it before the test (11 differing rows). The original may have
    // had another loop shape.
    u32 i = 0;
    if (i < n) {
    fx32 lim = debugDrawRange;
    do {
        CollisionVertex& a0 = v[t->v0];
        CollisionVertex& a1 = v[t->v1];
        CollisionVertex& a2 = v[t->v2];
        if (MATH_ABS(p->x - a0.x) <= lim && MATH_ABS(p->y - a0.y) <= lim && MATH_ABS(p->z - a0.z) <= lim) {
            d->addTriangle(&a0, &a1, &a2);
            d->color = cols[k];
            k++;
            if (k > 3) {
                k = 0;
            }
        }
        i++;
        t++;
    } while (i < n);
    }
    if (b) {
        m->debugDrawGrid(p);
    }
}

// EVIDENCE: the mesh's createGrid with the three cell counts (createTrimeshWithGrid calls it). Was func_0206daa8.
extern "C" void trimeshCreateGrid(TrimeshPrimitive* p, u32 a, u32 b, u32 c) {
    trimeshMesh(p)->createGrid(a, b, c);
}

// ======== ITCM (0x01ff9d5c .. 0x01ffa7c0) ========
#include <nitro/itcm_begin.h>

// EVIDENCE: the segment against one triangle (the determinant against the normal, two barycentric tests, the
//   distance within the length). Was func_01ffa424.
// The segment against one triangle (its edges e1, e2 and the segment's start from its first point d): the
// determinant against the segment's direction, the two barycentric tests, the distance within the segment's length;
// the hit's distance from the hardware divider (1 << 56 over the determinant), started early and read at the end.
BOOL intersectSegmentTriangle(const CollisionSegment* seg, CollisionVertex e1_, CollisionVertex e2_,
                              CollisionVertex d_, CollisionHit* hit) {
    const VecFx32* e1 = &e1_;
    const VecFx32* e2 = &e2_;
    const VecFx32* d = &d_;
    VecFx32 n;
    VEC_CrossProduct(e1, e2, &n);
    fx64 det = (fx64)seg->dir.x * n.x + (fx64)seg->dir.y * n.y + (fx64)seg->dir.z * n.z;
    fx64 ndet;
    if (det < -16) {
        ndet = -det;
    } else {
        return FALSE;
    }
    CP_SetDiv64_64((u64)1 << 56, (u64)ndet);
    // REVISIT: the first two products hoisted into locals so mwcc schedules e2's loads before d.z.
    fx64 p1 = (fx64)d->x * e2->y;
    fx64 p2 = (fx64)d->z * e2->y;
    fx32 qz = (fx32)((p1 - (fx64)d->y * e2->x + 0x800) >> FX32_SHIFT);
    fx32 qx = (fx32)(((fx64)d->y * e2->z - p2 + 0x800) >> FX32_SHIFT);
    fx32 qy = (fx32)(((fx64)d->z * e2->x - (fx64)d->x * e2->z + 0x800) >> FX32_SHIFT);
    fx64 u = -((fx64)seg->dir.x * qx + (fx64)seg->dir.y * qy + (fx64)seg->dir.z * qz);
    if (u >= 0) {
        fx64 r1 = (fx64)e1->x * d->y;
        fx64 r2 = (fx64)e1->z * d->y;
        fx64 r3 = (fx64)e1->z * d->x;
        fx32 rz = (fx32)((r1 - (fx64)e1->y * d->x + 0x800) >> FX32_SHIFT);
        fx32 rx = (fx32)(((fx64)e1->y * d->z - r2 + 0x800) >> FX32_SHIFT);
        fx32 ry = (fx32)((r3 - (fx64)e1->x * d->z + 0x800) >> FX32_SHIFT);
        fx64 v = -((fx64)seg->dir.z * rz + ((fx64)seg->dir.x * rx + (fx64)seg->dir.y * ry));
        if (v >= 0 && u + v <= ndet) {
            // Through the parameter, not the alias: the ROM loads d's components again here (through d's register,
            // r4) instead of keeping the ones the cross products loaded; with the alias they are reused.
            // REVISIT: two ways of reading d (alias and parameter) only to get that reload; what the original wrote
            // is not known (another type's view of d, or the cross products through an inline taking a reference).
            fx64 w = (fx64)d_.x * n.x + (fx64)d_.y * n.y + (fx64)d_.z * n.z;
            // The length first: the ROM's umull/mla take it as the first operand.
            fx64 lim = ((fx64)seg->length * ndet) >> FX32_SHIFT;
            if (w >= -lim && w <= lim) {
                if (hit != 0) {
                    // CP_GetDivResult64 waits itself (one wait loop, as in the ROM).
                    hit->distance = (fx32)((w * CP_GetDivResult64()) >> 44);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL TrimeshPrimitive::intersectQueuedSegments(std::vector<QueuedSegment>* segs, VecFx32* lo, VecFx32* hi) {
    BOOL ret = FALSE;
    CollisionMesh* m = trimeshMesh(this);
    u32 n = segs->size();
    if (mesh.p.ptr != 0 && mesh.p.ptr != 0 && mesh.p.ptr->loaded && n != 0) {
        candidateTriangles.clear();
        collisionMeshQueryBox(m, lo, hi, &candidateTriangles);
        CollisionHit h;
        for (u32 i = 0; i < n; i++) {
            QueuedSegment& s = (*segs)[i];
            TrimeshQueuedHit& e = queuedHits[i];
            e.triangle = -1;
            e.hitOut = (u32)(s.hits != 0 ? &h : 0);
        }
        u32 nt = candidateTriangles.size();
        CollisionVertex* v = &*m->vertices.begin();
        s16* nrm = &*m->normals.begin();
        CollisionTriangle* tris = &*m->triangles.begin();
        for (u32 k = 0; k < nt; k++) {
            u32 t = candidateTriangles[k];
            CollisionTriangle* tri = &tris[t];
            CollisionVertex& a = v[tri->v0];
            CollisionVertex& b = v[tri->v1];
            CollisionVertex e1;
            e1.x = b.x - a.x;
            e1.y = b.y - a.y;
            e1.z = b.z - a.z;
            CollisionVertex& c = v[tri->v2];
            CollisionVertex e2;
            e2.x = c.x - a.x;
            e2.y = c.y - a.y;
            e2.z = c.z - a.z;
            for (u32 j = 0; j < n; j++) {
                QueuedSegment& s = (*segs)[j];
                TrimeshQueuedHit& e = queuedHits[j];
                CollisionVertex d = Unk_0206daa8_sub(s.segment.start, v[tri->v0]);
                if (intersectSegmentTriangle(&s.segment, e1, e2, d, (CollisionHit*)e.hitOut)) {
                    if (e.hitOut != 0 && ((s32)e.triangle < 0 || h.distance < e.hit.distance)) {
                        e.triangle = k;
                        e.hit.distance = h.distance;
                        e.hit.normal.x = nrm[t * 3];
                        e.hit.normal.y = nrm[t * 3 + 1];
                        e.hit.normal.z = nrm[t * 3 + 2];
                    }
                    ret = TRUE;
                }
            }
        }
        if (ret) {
            for (u32 l = 0; l < n; l++) {
                QueuedSegment& s = (*segs)[l];
                TrimeshQueuedHit& e = queuedHits[l];
                if ((s32)e.triangle >= 0) {
                    u32 j = s.hits->size();
                    s.hits->resize(j + 1);
                    CollisionHit& o = (*s.hits)[j];
                    o.distance = e.hit.distance;
                    o.normal = e.hit.normal;
                    o.depth = 0;
                    o.point = s.segment.dir;
                    fx32 dist = e.hit.distance;
                    o.point.x = FX_MulInline(o.point.x, dist);
                    o.point.y = FX_MulInline(o.point.y, dist);
                    o.point.z = FX_MulInline(o.point.z, dist);
                    o.point.x += s.segment.start.x;
                    o.point.y += s.segment.start.y;
                    o.point.z += s.segment.start.z;
                    o.shape = this;
                    if (materials.size() == 0) {
                        o.surface = -1;
                    } else {
                        o.surface = m->triangleSurfaces[candidateTriangles[e.triangle]];
                    }
                }
            }
        }
    }
    candidateTriangles.clear();
    return ret;
}

#include <nitro/itcm_end.h>
