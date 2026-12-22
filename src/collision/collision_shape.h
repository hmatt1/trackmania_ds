// The collision shapes of src/collision/collision_shape.cpp (0x0205d438..0x0205e334): CollisionShape with a matrix, a forwarding
// pointer and a list of materials, and the shapes under it, each tested against a segment (intersectSegment) or a point
// (containsPoint). The pooled shapes the collision world makes (src/collision/collision_world.cpp: SpherePrimitive,
// Box3dPrimitive, Plane3dPrimitive; src/collision/trimesh_primitive.cpp: TrimeshPrimitive) derive from SphereShape, BoxShape,
// PlaneShape and TrimeshShape. Every one derives virtually from the counted base RefCounted (src/core/ref_counted.h).
#ifndef UNK_0205D438_H
#define UNK_0205D438_H

#include <nitro.h>
#include <vector>

#include "ref_counted.h"
#include "name_table.h"
#include "fx_vec3.h"

struct CollisionShape;
struct ObjectPool;

// The pools of the sphere, box and plane shapes (src/collision/trimesh_primitive.cpp defines them, with
// trimeshPrimitivePool, which src/collision/collision_world.h declares).
extern "C" {
extern ObjectPool spherePrimitivePool;
extern ObjectPool box3dPrimitivePool;
extern ObjectPool plane3dPrimitivePool;
}

// The points and directions of segments and hits are the game's vector, FxVec3 (src/collision/fx_vec3.h; this header had
// its own copy, CollisionVec).
// NOTE: the ROM copies segments and hits a word at a time (a plain VecFx32 is copied with ldmia/stmia), and the
//   hit list's push_back is too big to inline at its two calls (0x0205ea80): FxVec3's copy constructor and
//   operator= give both.

// EVIDENCE: what intersectSegment and the collision world's castSegment/queueSegment test: CarPhysics::castWheelRay
//   fills it with the wheel's point, -row 1 (down) and a length; the hit's point is start + dir * distance (every
//   shape's test). Was Unk_0205d438_Seg.
struct CollisionSegment {
    FxVec3 start;  // EVIDENCE: the point the hit's distance is measured from. Was unk_00.
    FxVec3 dir;  // EVIDENCE: unit direction (castCornerSegment divides by the length). Was unk_0C.
    fx32 length;  // EVIDENCE: hits beyond it are rejected (sphere t < length, triangle w <= length). Was unk_18.
};

// EVIDENCE: what intersectSegment and the pair tests write on a hit; CarPhysics::setWheelContact reads the distance and
//   normal, updateWheels the surface. Was Unk_0205d438_Hit.
struct CollisionHit {
    fx32 distance;  // EVIDENCE: along the segment (point = start + dir * distance); setWheelContact: 0x1800 - it. Was unk_00.
    s32 depth;  // EVIDENCE: the sphere pair test's rsum - centre distance (0 for segments). Was unk_04.
    FxVec3 point;  // EVIDENCE: start + dir * distance; the closest point in the sphere tests. Was unk_08.
    FxVec3 normal;  // EVIDENCE: the triangle's/plane's normal; setWheelContact copies it to contactNormal. Was unk_14.
    s32 surface;  // EVIDENCE: the triangle's surface (CollisionMesh::triangleSurfaces) or the plane's; updateWheels sets
                  //   wheels[i]->surface from it. Was unk_20.
    RefPtr<CollisionShape> shape;  // EVIDENCE: the shape hit (each test stores `this`). Was unk_24.

    // src/collision/collision_world.cpp makes them (its hit lists).
    inline CollisionHit();
};

// EVIDENCE: an entry of CollisionShape::materials (8 bytes): TrimeshPrimitive's constructor copies each of its mesh's
//   CollisionMeshMaterial (name, MaterialProperties) into one. Was Unk_020de838_E.
// REVISIT: the counted pointer's type is a guess: only its virtual base is seen (its release reads the base's offset).
struct ShapeMaterial {
    NameId<CameraNames> name;  // EVIDENCE: the material's name (CollisionMeshMaterial::name). Was unk_00.
    RefPtr<CollisionShape> properties;  // EVIDENCE: the material's MaterialProperties. Was unk_04.
};

// EVIDENCE: the base (vtable 0x020de838) of what the collision world (src/collision/collision_world.cpp) holds and tests in pairs by
//   type; its derived pools are named "dsSpherePrimitive" .. "dsTrimeshPrimitive" (src/collision/trimesh_primitive.cpp). A matrix
//   (setMatrix copies it in and passes it on to unk_40) and a list of materials. intersectSegment and containsPoint are
//   pure. Was Unk_020de838.
struct CollisionShape : virtual RefCounted {
    volatile u32 type;  // EVIDENCE: 0 sphere, 1 box, 2 trimesh, 3 plane (the constructors; shapePairTests index). Was unk_04.
    u32 mask;  // EVIDENCE: tested against the collision world's query masks (castSegment, setQueryMasks). Was unk_08.
    u32 unk_0C;
    MtxFx43 matrix;  // EVIDENCE: setMatrix copies its argument here. Was unk_10.
    // NOTE: the slots 2..5 are passed on to this shape when it is set; nothing seen in the ROM's code sets it.
    RefPtr<CollisionShape> childShape;  // EVIDENCE: setMatrix/transform/vf4/rebuildGrid cascade to it (the child shape). Was unk_40.
    // EVIDENCE: a hit's surface is the index of the last one (sphere, box) or the triangle's. Was unk_44.
    std::vector<ShapeMaterial> materials;

    // The constructors are src/collision/collision_world.cpp's (inlined into its derived classes' base constructors there).
    CollisionShape(u32 type_, u32 mask_) : type(type_), mask(mask_), unk_0C(0) { MTX_Identity43(&matrix); }

    // EVIDENCE: the segment against the shape; the hit's distance, point, normal, surface and shape when hit is not 0
    //   (each override). Was vf0.
    virtual BOOL intersectSegment(const CollisionSegment* seg, CollisionHit* hit) = 0;
    // EVIDENCE: the sphere's |p - centre| <= radius, the box's three projections within the half sizes. Was vf1.
    virtual BOOL containsPoint(const VecFx32* point) = 0;
    // EVIDENCE: copies the matrix into `matrix`; the sphere and box take their centre (and axes) from it. Was vf2.
    virtual void setMatrix(MtxFx43* matrix_) {
        MI_CpuCopyFast(matrix_, &matrix, sizeof(MtxFx43));
        if (childShape) {
            childShape->setMatrix(matrix_);
        }
    }
    // EVIDENCE: TrimeshPrimitive's override transforms its mesh's vertices (CollisionMesh::transform). Was vf3.
    virtual void transform(u32 matrix_, u32 inverseMatrix) {
        if (childShape) {
            childShape->transform(matrix_, inverseMatrix);
        }
    }
    virtual void vf4(u32 a, u32 b) {
        if (childShape) {
            childShape->vf4(a, b);
        }
    }
    // NOTE: TrimeshPrimitive's override calls CollisionMesh's empty vf4 slot function (0x0206b10c, returns FALSE).
    // EVIDENCE: TrimeshPrimitive's override rebuilds its mesh's grid with the three cell counts. Was vf5.
    virtual void rebuildGrid(u32 cellsX, u32 cellsY, u32 cellsZ) {
        if (childShape) {
            childShape->rebuildGrid(cellsX, cellsY, cellsZ);
        }
    }
    virtual ~CollisionShape() {}
};

inline CollisionHit::CollisionHit() : distance(-1), surface(-1), shape(0) {}

// CollisionShape again, with nothing of its own (vtable 0x020dea7c, VTT 0x020deabc).
// EVIDENCE: the common base of the sphere, box and plane shapes (types 0, 1, 3), the shapes that are not a mesh:
//   TrimeshShape (type 2) derives from CollisionShape directly. Named by that structure only; nothing tells what it
//   adds. Was Unk_020dea7c.
// REVISIT: every class below declares its destructor only because that gives the ROM's order of the destructor copies
// (several subsets do; all of them is the uniform choice). The classes stand in the order sphere, box, plane,
// TrimeshShape: their vtables and VTTs are made in the reverse of that order (each class: its vtable, its bases'
// construction vtables, its VTT; CollisionShape's own vtable last), and that order, sorted by size, is the ROM's
// .data. A model of the sort (MSL's heapsort, sizes only) with three header items before them gives the ROM's order
// from this one and from no other class order.
struct NonMeshShape : CollisionShape {
    NonMeshShape(u32 type_, u32 mask_) : CollisionShape(type_, mask_) {}
    virtual ~NonMeshShape() {}
};

// EVIDENCE: a sphere (vtable 0x020de8f8, type 0): the segment test solves the quadratic for |p - centre| = radius;
//   the pool of its pooled form is "dsSpherePrimitive". Was Unk_020de8f8.
struct SphereShape : NonMeshShape {
    SphereShape(fx32 radius_, u32 mask_) : NonMeshShape(0, mask_) {
        center.x = 0;
        center.y = 0;
        center.z = 0;
        radius = radius_;
    }
    virtual ~SphereShape() {}
    VecFx32 center;  // EVIDENCE: the matrix's translation (setMatrix). Was unk_50.
    fx32 radius;  // EVIDENCE: radius of createSphere; containsPoint: |p - centre|^2 <= radius^2. Was unk_5C.

    virtual BOOL intersectSegment(const CollisionSegment* seg, CollisionHit* hit);
    virtual BOOL containsPoint(const VecFx32* point);
    virtual void setMatrix(MtxFx43* matrix_);
};

// EVIDENCE: a box (vtable 0x020de978, type 1): containsPoint compares p's projections on three axes with three
//   half sizes; the pool of its pooled form is "dsBox3dPrimitive". Was Unk_020de978.
struct BoxShape : NonMeshShape {
    BoxShape(const VecFx32* half, u32 mask_) : NonMeshShape(1, mask_) {
        halfSize = *half;
        center.x = 0;
        center.y = 0;
        center.z = 0;
        axes[0].x = FX32_ONE;
        axes[0].y = 0;
        axes[0].z = 0;
        axes[1].x = 0;
        axes[1].y = FX32_ONE;
        axes[1].z = 0;
        axes[2].x = 0;
        axes[2].y = 0;
        axes[2].z = FX32_ONE;
    }
    virtual ~BoxShape() {}
    VecFx32 center;  // EVIDENCE: the matrix's translation (setMatrix). Was unk_50.
    VecFx32 halfSize;  // EVIDENCE: createBox's half; the projections' limits (containsPoint). Was unk_5C.
    VecFx32 axes[3];  // EVIDENCE: the matrix's rows (0 and 2 negated); the projections' axes. Was unk_68.

    virtual BOOL containsPoint(const VecFx32* point);
    virtual void setMatrix(MtxFx43* matrix_);
};

// EVIDENCE: a plane through the origin (vtable 0x020de8b8, type 3): the segment test finds where n . p changes sign;
//   the pool of its pooled form is "dsPlane3dPrimitive". Was Unk_020de8b8.
struct PlaneShape : NonMeshShape {
    PlaneShape(const VecFx32* normal_, fx32 offset_, u32 mask_, s32 surface_) : NonMeshShape(3, mask_), surface(surface_) {
        normal = *normal_;
        offset = offset_;
    }
    virtual ~PlaneShape() {}
    VecFx32 normal;  // EVIDENCE: the dot products' vector and the hit's normal. Was unk_50.
    // NOTE: createPlane's d; the segment test does not read it (the plane goes through the origin). Was unk_5C.
    fx32 offset;
    s32 surface;  // EVIDENCE: copied to the hit's surface; overlay 2's ground plane passes 1 or 3. Was unk_60.

    virtual BOOL intersectSegment(const CollisionSegment* seg, CollisionHit* hit);
    virtual BOOL containsPoint(const VecFx32* point);
};

// EVIDENCE: the base of TrimeshPrimitive (type 2, "dsTrimeshPrimitive"): CollisionShape with containsPoint (FALSE), its
//   own copies of slots 2..5, and a new pure slot drawDebug (vtable 0x020dea38, VTT 0x020de760). Was Unk_020dea38.
// REVISIT: slots 2..5 have the same code as CollisionShape's but are functions of their own (0x0205d984..0x0205d9bc), so
// the class overrides them; written out again here. A macro or a template the original shared would explain it.
struct TrimeshShape : CollisionShape {
    // src/collision/trimesh_primitive.cpp's shape of type 2 (inlined there).
    TrimeshShape(u32 type_, u32 mask_) : CollisionShape(type_, mask_) {}
    virtual ~TrimeshShape() {}
    virtual BOOL containsPoint(const VecFx32* point);
    virtual void setMatrix(MtxFx43* matrix_);
    virtual void transform(u32 matrix_, u32 inverseMatrix);
    virtual void vf4(u32 a, u32 b);
    virtual void rebuildGrid(u32 cellsX, u32 cellsY, u32 cellsZ);
    // EVIDENCE: the collision world's drawDebug calls it for type 2; TrimeshPrimitive's adds the triangles near point a
    //   (and the grid when b) to debugDraw (the DebugDraw object). Was vf8, then debugDraw.
    virtual void drawDebug(u32 center, u32 withGrid) = 0;
};

#endif
