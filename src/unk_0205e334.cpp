// 0x0205e334..0x02060598 (.text), 0x020d3860..0x020d3880 (.init), 0x020db5f8 (.ctor), 0x020deacc..0x020decf8
// (.data), 0x020f5734..0x020f57bc (.bss): one translation unit, Thumb.
//
// CollisionWorld (src/unk_0205e334.h), the object behind 0x020f57b4
// (CollisionWorldHolder<CollisionWorldBase>::s_instance): the shapes of src/unk_0205d438.h made in their pools
// (createSphere..createTrimeshWithGrid), tested in pairs by type through shapePairTests (collideShapes, collideShape),
// against segments (castSegment, and queueSegment/castQueuedSegments for the segments of a frame) and drawn through
// debugDraw. The object's functions come in the reverse of their order here, after the copies of the inline functions
// its vtable needs.
// Names (batch 24) carry their evidence in src/unk_0205e334.h and src/unk_0205d438.h; the rest are placeholders.
#include <nitro.h>
#include <string.h>

#include "unk_02046e5c.h"
// The 12th table (src/unk_02046e5c.h): its s_instance is this object's 0x020f57b8. See src/unk_02069814.cpp.
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
// EVIDENCE: ResourceTable<CollisionMeshTable>. Was Unk_020f57b8_Table.
typedef ResourceTable<CollisionMeshTable> CollisionMeshResourceTable;
// REVISIT: stand-in (no code, no data). Template copies come out in the order their classes are instantiated, and
// the ROM has the table's vector code (0x0205f55c..) before the shapes' vector's; naming the class here, before
// unk_0205e334.h, does that. What instantiated it first in the original is not known (a header?).
enum { Unk_0205e334_tablesize = sizeof(CollisionMeshResourceTable) };
#include "unk_0205e334.h"
#include "unk_020f5728.h"
#include "unk_020567e0_impl.h"

// The pair tests the constructor sets (src/unk_02079064.cpp, src/unk_0207c090.cpp).
extern "C" BOOL collideSphereSphere(CollisionShape* a, CollisionShape* b, CollisionHit* hit, u8 swap);
extern "C" BOOL collideSphereBox(CollisionShape* shape, CollisionShape* box, CollisionHit* hit, u8 swap);
extern "C" BOOL collideSphereTrimesh(CollisionShape* sphere, CollisionShape* trimesh, CollisionHit* hit, u8 swap);
extern "C" void trimeshCreateGrid(TrimeshPrimitive* self, u32 cellsX, u32 cellsY, u32 cellsZ);

// The shapes' pools (their files define them).
extern "C" ObjectPool spherePrimitivePool;
extern "C" ObjectPool box3dPrimitivePool;
extern "C" ObjectPool plane3dPrimitivePool;
extern "C" ObjectPool trimeshPrimitivePool;
extern "C" std::vector<u32> candidateTriangles;


ShapePairTest shapePairTests[4][4];

// ---- the shapes made here: a plane, a sphere (vtables 0x020deb28, 0x020deb88) and a box (another object's) ----
// EVIDENCE: each is deleted into the pool named after it (src/unk_0206daa8.cpp): "dsSpherePrimitive" (0x020dfd12),
//   "dsPlane3dPrimitive" (0x020dfd35), "dsBox3dPrimitive" (0x020dfd24); createSphere/createPlane/createBox make them.
//   Were Unk_020deb88, Unk_020deb28, Unk_020e0d14.

// REVISIT: the sphere's class is defined before the plane's, and both destructors inline in the class, only for
// the ROM's order: their destructor copies (0x0205f4ac..) come sphere then plane, after the interface's, and the
// thunks (0x020604a8..) likewise. With out-of-class destructors they came after the interface's in the other order.
struct SpherePrimitive : SphereShape {
    SpherePrimitive(fx32 radius_, u32 mask_) : SphereShape(radius_, mask_) {}
    virtual ~SpherePrimitive() {}
    static void operator delete(void* p, size_t size) { poolFree(&spherePrimitivePool, p, size, size); }
};

struct Plane3dPrimitive : PlaneShape {
    Plane3dPrimitive(const VecFx32* normal_, fx32 offset_, u32 mask_, s32 surface_) : PlaneShape(normal_, offset_, mask_, surface_) {}
    virtual ~Plane3dPrimitive() {}
    static void operator delete(void* p, size_t size) { poolFree(&plane3dPrimitivePool, p, size, size); }
};

struct Box3dPrimitive : BoxShape {
    Box3dPrimitive(const VecFx32* half, u32 mask_) : BoxShape(half, mask_) {}
    virtual ~Box3dPrimitive();
    virtual BOOL intersectSegment(const CollisionSegment* seg, CollisionHit* hit);
};


// ---- CollisionWorld ----

CollisionWorld::CollisionWorld() : unk_3C(0), unk_40(0) {
    memset(shapePairTests, 0, sizeof(shapePairTests));
    shapePairTests[0][0].test = collideSphereSphere;
    shapePairTests[0][0].swap = 0;
    shapePairTests[0][1].test = collideSphereBox;
    shapePairTests[0][1].swap = 0;
    shapePairTests[0][2].test = collideSphereTrimesh;
    shapePairTests[0][2].swap = 0;
    poolFree(&trimeshPrimitivePool, poolAlloc(&trimeshPrimitivePool, 0x2a0, 0x2a0), 0x2a0, 0x2a0);
    poolFree(&box3dPrimitivePool, poolAlloc(&box3dPrimitivePool, 0x94, 0x94), 0x94, 0x94);
    poolFree(&spherePrimitivePool, poolAlloc(&spherePrimitivePool, 0x68, 0x68), 0x68, 0x68);
    poolFree(&plane3dPrimitivePool, poolAlloc(&plane3dPrimitivePool, 0x6c, 0x6c), 0x6c, 0x6c);
    candidateTriangles.reserve(0x100);
    shapes.reserve(0x40);
    queuedSegments.reserve(0x10);
    CollisionMeshResourceTable::reserve(0x180);
}

CollisionWorld::~CollisionWorld() {}

CollisionShape* CollisionWorld::createSphere(fx32 radius, u32 mask) {
    return new (spherePrimitivePool) SpherePrimitive(radius, mask);
}

CollisionShape* CollisionWorld::createBox(const VecFx32* half, u32 mask) {
    return new (box3dPrimitivePool) Box3dPrimitive(half, mask);
}

CollisionShape* CollisionWorld::createPlane(const VecFx32* normal, fx32 offset, u32 mask, s32 surface) {
    return new (plane3dPrimitivePool) Plane3dPrimitive(normal, offset, mask, surface);
}

CollisionShape* CollisionWorld::createTrimesh(const NameId<GraphicsNames>& name, u32 mask) {
    return new (trimeshPrimitivePool) TrimeshPrimitive(name, mask);
}

CollisionShape* CollisionWorld::createTrimeshWithGrid(const NameId<GraphicsNames>& name, u32 cellsX, u32 cellsY, u32 cellsZ, u32 mask) {
    TrimeshPrimitive* trimesh = new (trimeshPrimitivePool) TrimeshPrimitive(name, mask);
    trimeshCreateGrid(trimesh, cellsX, cellsY, cellsZ);
    return trimesh;
}

// REVISIT: the shapes' type (CollisionShape::type) is declared volatile only for this function: read volatile, the
// two types are loaded at their statements, before the table's address, as in the ROM, and that register pressure
// gives the ROM's allocation (b moved to r5, hit to r2 at entry). With plain reads the loads are sunk into the
// index and hit stays in r3 (27 rows); about 570 other shapes (two-dimensional and flat indexings, row pointers,
// dummy assignments, pragmas) gave 6 to 33 rows.
// Reading only this function's two loads through `*(volatile u32*)&` gives the same code.
static inline BOOL testShapePair(CollisionShape* a, CollisionShape* b, CollisionHit* hit) {
    u32 ta = a->type;
    u32 tb = b->type;
    ShapePairTest* shapePairTest = &shapePairTests[ta][tb];
    if (shapePairTest->test != 0) {
        bool n = shapePairTest->swap == 0;
        CollisionShape* p = n ? a : b;
        CollisionShape* q = n ? b : a;
        if (shapePairTest->test(p, q, hit, shapePairTest->swap)) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL CollisionWorld::collideShapes(CollisionShape* a, CollisionShape* b, CollisionHit* hit) {
    return testShapePair(a, b, hit);
}

BOOL CollisionWorld::castSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits, u32 mask, u32 exclude) {
    u32 n = shapes.size();
    if (n != 0) {
        RefPtr<CollisionShape>* shape = &shapes[0];
        BOOL ret = FALSE;
        CollisionHit hit;
        CollisionHit* ph = hits != 0 ? &hit : 0;
        for (int i = n - 1; i >= 0; i--) {
            CollisionShape* other = shape[i].ptr;
            if ((other->mask & mask) != 0 && (other->mask & exclude) == 0 && other->intersectSegment(seg, ph)) {
                if (ph != 0) {
                    hits->push_back(hit);
                    ret = TRUE;
                } else {
                    return TRUE;
                }
            }
        }
        return ret;
    }
    return FALSE;
}

void CollisionWorld::setQueryMasks(u32 mask, u32 exclude) {
    queryMask = mask;
    queryExclude = exclude;
}

void CollisionWorld::queueSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits) {
    u32 n = queuedSegments.size();
    queuedSegments.resize(n + 1);
    QueuedSegment& queuedSegment = queuedSegments[n];
    queuedSegment.segment = *seg;
    queuedSegment.hits = hits;
    if (n != 0) {
        if (queuedMin.x > seg->start.x) {
            queuedMin.x = seg->start.x;
        } else if (queuedMax.x < seg->start.x) {
            queuedMax.x = seg->start.x;
        }
        if (queuedMin.y > seg->start.y) {
            queuedMin.y = seg->start.y;
        } else if (queuedMax.y < seg->start.y) {
            queuedMax.y = seg->start.y;
        }
        if (queuedMin.z > seg->start.z) {
            queuedMin.z = seg->start.z;
        } else if (queuedMax.z < seg->start.z) {
            queuedMax.z = seg->start.z;
        }
    } else {
        queuedMin.x = seg->start.x;
        queuedMin.y = seg->start.y;
        queuedMin.z = seg->start.z;
        queuedMax.x = seg->start.x;
        queuedMax.y = seg->start.y;
        queuedMax.z = seg->start.z;
    }
    VecFx32 w;
    w.x = seg->dir.x;
    w.y = seg->dir.y;
    w.z = seg->dir.z;
    w.x = FX_MulInline(w.x, seg->length);
    w.y = FX_MulInline(w.y, seg->length);
    w.z = FX_MulInline(w.z, seg->length);
    w.x += seg->start.x;
    w.y += seg->start.y;
    w.z += seg->start.z;
    fx32 x = w.x;
    fx32 y = w.y;
    fx32 z = w.z;
    if (queuedMin.x > x) {
        queuedMin.x = x;
    } else if (queuedMax.x < x) {
        queuedMax.x = x;
    }
    if (queuedMin.y > y) {
        queuedMin.y = y;
    } else if (queuedMax.y < y) {
        queuedMax.y = y;
    }
    if (queuedMin.z > z) {
        queuedMin.z = z;
    } else if (queuedMax.z < z) {
        queuedMax.z = z;
    }
}

BOOL CollisionWorld::castQueuedSegments() {
    BOOL ret = FALSE;
    u32 n = queuedSegments.size();
    u32 count = shapes.size();
    if (count != 0 && n != 0) {
        RefPtr<CollisionShape>* shape = &shapes[0];
        CollisionHit hit;
        for (int i = count - 1; i >= 0; i--) {
            CollisionShape* other = shape[i].ptr;
            if ((other->mask & queryMask) != 0 && (other->mask & queryExclude) == 0) {
                if (other->type == 2) {
                    if (((TrimeshPrimitive*)other)->intersectQueuedSegments(&queuedSegments, &queuedMin, &queuedMax)) {
                        ret = TRUE;
                    }
                } else {
                    for (u32 j = 0; j < n; j++) {
                        QueuedSegment& queuedSegment = queuedSegments[j];
                        CollisionHit* ph = queuedSegment.hits != 0 ? &hit : 0;
                        if (other->intersectSegment(&queuedSegment.segment, ph)) {
                            if (ph != 0) {
                                queuedSegment.hits->push_back(hit);
                            }
                            ret = TRUE;
                        }
                    }
                }
            }
        }
    }
    queuedSegments.clear();
    return ret;
}

BOOL CollisionWorld::collideShape(CollisionShape* shape, CollisionHit* hit, u32 mask, u32 exclude) {
    u32 n = shapes.size();
    if (n != 0) {
    RefPtr<CollisionShape>* slot = &shapes[0];
    BOOL ret = FALSE;
    u32 shapeType = shape->type;
    u32 i;
    for (i = 0; i < n; i++) {
        CollisionShape* other = slot->ptr;
        if ((other->mask & mask) != 0 && (other->mask & exclude) == 0 && shape != other) {
            ShapePairTest& shapePairTest = shapePairTests[shapeType][other->type];
            if (shapePairTest.test != 0) {
                bool inOrder = shapePairTest.swap == 0;
                CollisionShape* x = inOrder ? shape : other;
                CollisionShape* y = inOrder ? other : shape;
                if (shapePairTest.test(x, y, hit, shapePairTest.swap)) {
                    if (hit != 0) {
                        ret = TRUE;
                    } else {
                        return TRUE;
                    }
                }
            }
        }
        slot++;
    }
    return ret;
    }
    return FALSE;
}

void CollisionWorld::addShape(CollisionShape* shape) {
    shapes.push_back(shape);
}

void CollisionWorld::removeShape(CollisionShape* shape) {
    u32 n = shapes.size();
    if (n == 0) {
        return;
    }
    RefPtr<CollisionShape>* slots = &shapes[0];
    for (u32 i = 0; i < n; i++) {
        if (slots[i].ptr == shape) {
            u32 last = n - 1;
            if (i < last) {
                slots[i] = slots[last];
            }
            shapes.resize(n - 1);
            return;
        }
    }
}

void CollisionWorld::removeAllShapes() {
    shapes.clear();
    CollisionMeshResourceTable::releaseAll();
    CollisionMeshResourceTable* table = CollisionMeshResourceTable::Single::getInstance();
    // REVISIT: an empty walk of the table's list: the ROM's loop has no body left (a debug print compiled out?).
    for (std::list<ResourceListEntry>::iterator it = table->loadedList.begin(); it != table->loadedList.end(); ++it) {
    }
}

void CollisionWorld::releaseMeshes() {
    CollisionMeshResourceTable::releaseAll();
}

// NOTE: three fx32 with a constructor; nothing in this file uses it (a leftover or a stand-in), so its role is not
//   shown. Kept as a placeholder.
struct Unk_0205e334_V {
    Unk_0205e334_V(fx32 x_, fx32 y_, fx32 z_) : x(x_), y(y_), z(z_) {}
    fx32 x, y, z;
};

static inline void Unk_0205e334_scale(fx32* r, fx32 w, fx32 x, fx32 y, fx32 z) {
    r[0] = FX_MUL(x, w);
    r[1] = FX_MUL(y, w);
    r[2] = FX_MUL(z, w);
}

static inline void Unk_0205e334_row(fx32* r, fx32 x, fx32 y, fx32 z) {
    r[0] = x;
    r[1] = y;
    r[2] = z;
}

void CollisionWorld::drawDebug(u32 center, u32 withGrid) {
    u32 i;
    DebugDraw* draw;
    // REVISIT: the rows' values as scalars declared up here (not in their case) only for the ROM's stack slots.
    fx32 y0, z0, y2, z2;
    fx32 x0, x2;
    u32 n = shapes.size();
    if (::debugDraw == 0) {
        ::debugDraw = new DebugDraw();
    }
    draw = ::debugDraw;
    for (i = 0; i < n; i++) {
        CollisionShape* shape = shapes[i].ptr;
        draw->color = DebugColor();
        switch (shape->type) {
        case 0: {
            const VecFx32* shapeCenter = &((SphereShape*)shape)->center;
            draw->addSphere(shapeCenter, ((const fx32*)shapeCenter)[3]);
            break;
        }
        case 1: {
            BoxShape* box = (BoxShape*)shape;
            const VecFx32* shapeCenter = &box->center;
            MtxFx43 matrix;
            z0 = -shapeCenter[2].z;
            y0 = -shapeCenter[2].y;
            // REVISIT: x0/x2 assigned twice (copy, then negate) only so the negation is computed at its statement,
            // before the half size is loaded, as in the ROM; `x0 = -shapeCenter[2].x` folds it into the product.
            x0 = shapeCenter[2].x;
            x0 = -x0;
            {
                fx32 w = shapeCenter[1].x * 2;
                matrix._00 = FX_MUL(x0, w);
                matrix._01 = FX_MUL(y0, w);
                matrix._02 = FX_MUL(z0, w);
            }
            {
                fx32 w = shapeCenter[1].y * 2;
                Unk_0205e334_row(&matrix._10, FX_MUL(shapeCenter[3].x, w), FX_MUL(shapeCenter[3].y, w), FX_MUL(shapeCenter[3].z, w));
            }
            z2 = -shapeCenter[4].z;
            y2 = -shapeCenter[4].y;
            x2 = shapeCenter[4].x;
            x2 = -x2;
            {
                fx32 w = shapeCenter[1].z * 2;
                matrix._20 = FX_MUL(x2, w);
                matrix._21 = FX_MUL(y2, w);
                matrix._22 = FX_MUL(z2, w);
            }
            matrix._30 = shapeCenter->x;
            matrix._31 = shapeCenter->y;
            matrix._32 = shapeCenter->z;
            draw->addBox(&matrix);
            break;
        }
        case 2:
            ((TrimeshShape*)shape)->drawDebug(center, withGrid);
            break;
        }
    }
}
