// The object of src/collision/collision_world.cpp (0x0205e334..0x02060598): CollisionWorld, the one object behind 0x020f57b4
// (NitroMain makes it), which holds the collision shapes of src/collision/collision_shape.h, tests segments and shapes against
// them through a table of pair tests by type (shapePairTests), makes the shapes in their pools and draws them through
// debugDraw (drawDebug). Other code reaches it through that pointer (0x020f57b4) and the interface CollisionWorldBase.
#ifndef UNK_0205E334_H
#define UNK_0205E334_H

#include <nitro.h>
#include <vector>

// The 12th table (its loader is src/collision/collision_mesh.cpp's; its s_instance is src/collision/collision_world.cpp's 0x020f57b8).
// src/graphics/graphics_manager.h (no include guard) has to be read first: every file that reads this header includes it.
// NOTE: declared here, before the shapes' header, and instantiated by the handle's typedef: src/unk_0205e334.o has the
//   table's vector code (0x0205f55c..) before the shapes' (ShapeMaterial's) vector code, which needs
//   ResourceTable<CollisionMeshTable> instantiated before src/collision/collision_shape.h's classes (template copies come in the
//   order their classes are instantiated). Each file that read this header declared the table itself right before
//   it, and src/collision/collision_world.cpp had a sizeof stand-in for the order; one declaration here gives every one of
//   them the same object (src/collision/trimesh_primitive.cpp reads src/collision/collision_shape.h itself first, as TrimeshPrimitive's file).
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
// EVIDENCE: ResourceTable<CollisionMeshTable>. Was Unk_020f57b8_Table.
typedef ResourceTable<CollisionMeshTable> CollisionMeshResourceTable;
// EVIDENCE: what CollisionMeshResourceTable::get hands out (TrimeshPrimitive::mesh).
typedef CollisionMeshResourceTable::Handle CollisionMeshHandle;

#include "collision_shape.h"
#include "visual.h"

// Was Unk_020deacc_SegIn.
typedef CollisionSegment QueuedSegmentIn;
// Was Unk_020deacc_Hit.
typedef CollisionHit QueuedHit;

// EVIDENCE: an entry of shapePairTests, indexed by the two shapes' types: test tests the pair, with the two shapes
//   swapped when swap is set. CollisionWorld's constructor fills three of the sixteen (sphere against sphere, box and
//   trimesh: collideSphereSphere, collideSphereBox, collideSphereTrimesh). Was Unk_020f5734.
struct ShapePairTest {
    // NOTE: hits is declared CollisionHit* but the tests (collideSphereSphere/Box/Trimesh) take it as a
    //   std::vector<CollisionHit>* and push their hits onto it (0: test only); the type is kept for the codegen.
    BOOL (*test)(CollisionShape* a, CollisionShape* b, CollisionHit* hits, u8 swap);  // EVIDENCE: see above. Was unk_00.
    u8 swap;  // EVIDENCE: the shapes are passed b, a when set (collideShapes). Was unk_04.
    ShapePairTest() {}
};
// EVIDENCE: the pair tests by [type][type] (collideShapes, collideShape). Was data_020f5734.
extern ShapePairTest shapePairTests[4][4];

// EVIDENCE: a segment queued by queueSegment and the list its hits go to (castQueuedSegments). Was Unk_020deacc_Seg.
struct QueuedSegment {
    CollisionSegment segment;  // EVIDENCE: the copy of queueSegment's segment. Was unk_00.
    std::vector<CollisionHit>* hits;  // EVIDENCE: where castQueuedSegments pushes its hits (0: test only). Was unk_1C.
};

// EVIDENCE: TrimeshPrimitive's best hit so far for one queued segment (0x30 bytes, intersectQueuedSegments). Was
//   Unk_0206e6c4_58.
struct TrimeshQueuedHit {
    u32 triangle;  // EVIDENCE: the index in candidateTriangles of the nearest triangle hit (-1: none). Was unk_00.
    CollisionHit hit;  // EVIDENCE: that hit's distance and normal. Was unk_04.
    u32 hitOut;  // EVIDENCE: the hit buffer passed to the triangle test, 0 when the segment has no hit list. Was unk_2C.
};

extern "C" ObjectPool trimeshPrimitivePool;

// EVIDENCE: the shape of type 2 (0x2a0 bytes) from the pool named "dsTrimeshPrimitive" (trimeshPrimitivePool,
//   src/collision/trimesh_primitive.cpp): a triangle mesh, a collision mesh of the 12th table, and twelve queued hits. Overlay 2's
//   track pieces make one per piece (createTrimesh). Was Unk_0206e6c4.
struct TrimeshPrimitive : TrimeshShape {
    NameId<GraphicsNames> name;  // EVIDENCE: the collision mesh's name (createTrimesh's k). Was unk_50.
    CollisionMeshHandle mesh;  // EVIDENCE: the CollisionMesh got by name. Was unk_54.
    TrimeshQueuedHit queuedHits[12];  // EVIDENCE: one per queued segment (intersectQueuedSegments). Was unk_58.

    TrimeshPrimitive(NameId<GraphicsNames> name_, u32 mask_);
    virtual ~TrimeshPrimitive();
    virtual BOOL intersectSegment(const CollisionSegment* seg, CollisionHit* hit);
    virtual void transform(u32 matrix_, u32 inverseMatrix);
    virtual void vf4(u32 a, u32 b);
    virtual void rebuildGrid(u32 cellsX, u32 cellsY, u32 cellsZ);
    virtual void drawDebug(u32 center, u32 withGrid);
    // EVIDENCE: all queued segments at once against the mesh's triangles in the box lo..hi; the nearest hit of each
    //   to its list (castQueuedSegments calls it for type 2). Was vf9 (ITCM 0x01ff9d5c).
    virtual BOOL intersectQueuedSegments(std::vector<QueuedSegment>* segs, VecFx32* lo, VecFx32* hi);
    // EVIDENCE: CollisionMesh::transformFromOriginal on the loaded mesh. Was func_0206dd68.
    void transformMeshFromOriginal(u32 matrix_, u32 inverseMatrix);
    static void operator delete(void* p, size_t size) { poolFree(&trimeshPrimitivePool, p, size, size); }
};

// EVIDENCE: the base keeps its s_instance (0x020f57b4, the object's .bss) pointing at the collision world while it
//   lives (vtable 0x020dec44); named as the other holders (SoundSystemHolder, WirelessLayerHolder). Was
//   Unk_020dec44_T.
// REVISIT: a guess that the pointer is the template's static member: as a plain global it is sorted with the file's
// other data and comes before the pair-test table, as a class template static it comes after it, as in the ROM.
// The backup object's base (src/io/game_card_backup.cpp, cardBackup) may be the same.
template <class T>
struct CollisionWorldHolder {
    static T* s_instance;
    CollisionWorldHolder() { s_instance = (T*)this; }
    virtual ~CollisionWorldHolder() { s_instance = 0; }
};
template <class T>
T* CollisionWorldHolder<T>::s_instance;

// EVIDENCE: the collision world's interface (vtable 0x020debe8: slots 2..20 pure); CarPhysics and overlay 2 call it
//   through CollisionWorldHolder<CollisionWorldBase>::s_instance. Was Unk_020debe8.
class CollisionWorldBase : public CollisionWorldHolder<CollisionWorldBase> {
public:
    // REVISIT: declared (inline) only for the order of the destructor copies (0x0205f4ac..: the base's D0, then
    // this class's D1, D0); left implicit, they came after the shapes'.
    virtual ~CollisionWorldBase() {}
    virtual CollisionShape* createSphere(fx32 radius, u32 mask) = 0;
    virtual CollisionShape* createBox(const VecFx32* half, u32 mask) = 0;
    virtual CollisionShape* createPlane(const VecFx32* normal, fx32 offset, u32 mask, s32 surface) = 0;
    virtual CollisionShape* createTrimesh(const NameId<GraphicsNames>& name, u32 mask) = 0;
    virtual CollisionShape* createTrimeshWithGrid(const NameId<GraphicsNames>& name, u32 cellsX, u32 cellsY, u32 cellsZ, u32 mask) = 0;
    // NOTE: collideShapes/collideShape pass hits to the pair tests, which treat it as a std::vector<CollisionHit>*
    //   (see ShapePairTest::test); the declared type is kept.
    virtual BOOL collideShapes(CollisionShape* a, CollisionShape* b, CollisionHit* hits) = 0;
    virtual BOOL castSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits, u32 mask, u32 exclude) = 0;
    virtual void setQueryMasks(u32 mask, u32 exclude) = 0;
    virtual void queueSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits) = 0;
    virtual BOOL castQueuedSegments() = 0;
    virtual BOOL collideShape(CollisionShape* shape, CollisionHit* hits, u32 mask, u32 exclude) = 0;
    virtual void addShape(CollisionShape* shape) = 0;
    virtual void removeShape(CollisionShape* shape) = 0;
    virtual void removeAllShapes() = 0;
    virtual void releaseMeshes() = 0;
    virtual void drawDebug(u32 center, u32 withGrid) = 0;
    virtual void vf18(u8 v) = 0;
    virtual u8 vf19() = 0;
    virtual u32 vf20() = 0;
};

// EVIDENCE: the collision world (vtable 0x020deacc): makes the shapes in their "ds*Primitive" pools, holds them, tests
//   them in pairs and against segments: CarPhysics::castWheelRay queues its wheels' rays here (queueSegment) and
//   updateContacts casts them (castQueuedSegments). Was Unk_020deacc.
class CollisionWorld : public CollisionWorldBase {
public:
    std::vector<RefPtr<CollisionShape> > shapes;  // EVIDENCE: addShape pushes, removeShape erases. Was unk_04.
    // EVIDENCE: the segments of this frame: queueSegment adds, castQueuedSegments tests and empties. Was unk_10.
    std::vector<QueuedSegment> queuedSegments;
    u32 queryMask;  // EVIDENCE: setQueryMasks' mask: a shape is tested when its mask has one of these bits. Was unk_1C.
    u32 queryExclude;  // EVIDENCE: setQueryMasks' exclude: a shape is skipped when its mask has one of these. Was unk_20.
    VecFx32 queuedMin;  // EVIDENCE: the queued segments' low bound (queueSegment). Was unk_24.
    VecFx32 queuedMax;  // EVIDENCE: the queued segments' high bound (queueSegment). Was unk_30.
    u8 unk_3C;  // NOTE: set by vf18, read by vf19; no caller of either seen.
    u32 unk_40;  // NOTE: read by vf20, 0 from the constructor; no caller seen.

    CollisionWorld();
    virtual ~CollisionWorld();
    // EVIDENCE: slots 2..6 make a SpherePrimitive, Box3dPrimitive, Plane3dPrimitive or TrimeshPrimitive in its pool
    //   (createTrimeshWithGrid also builds the mesh's grid, trimeshCreateGrid). Were vf2..vf6.
    // EVIDENCE: collideShapes (vf7): the pair test of shapePairTests for two shapes; castSegment (vf8): the segment
    //   against every shape of the masks now, hits pushed; setQueryMasks (vf9): the masks of the queued casts;
    //   queueSegment (vf10) / castQueuedSegments (vf11): queue a segment for this frame / test them all, a trimesh all
    //   at once; collideShape (vf12): one shape against every other one of the masks; addShape (vf13) /
    //   removeShape (vf14) / removeAllShapes (vf15) also releasing the meshes / releaseMeshes (vf16) through
    //   CollisionMeshTable::releaseAll; drawDebug (vf17) every shape to debugDraw, the DebugDraw object (it was named
    //   debugDraw before F18). Were vf7..vf17.
    virtual CollisionShape* createSphere(fx32 radius, u32 mask);
    virtual CollisionShape* createBox(const VecFx32* half, u32 mask);
    virtual CollisionShape* createPlane(const VecFx32* normal, fx32 offset, u32 mask, s32 surface);
    virtual CollisionShape* createTrimesh(const NameId<GraphicsNames>& name, u32 mask);
    virtual CollisionShape* createTrimeshWithGrid(const NameId<GraphicsNames>& name, u32 cellsX, u32 cellsY, u32 cellsZ, u32 mask);
    virtual BOOL collideShapes(CollisionShape* a, CollisionShape* b, CollisionHit* hits);
    virtual BOOL castSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits, u32 mask, u32 exclude);
    virtual void setQueryMasks(u32 mask, u32 exclude);
    virtual void queueSegment(const CollisionSegment* seg, std::vector<CollisionHit>* hits);
    virtual BOOL castQueuedSegments();
    virtual BOOL collideShape(CollisionShape* shape, CollisionHit* hits, u32 mask, u32 exclude);
    virtual void addShape(CollisionShape* shape);
    virtual void removeShape(CollisionShape* shape);
    virtual void removeAllShapes();
    virtual void releaseMeshes();
    virtual void drawDebug(u32 center, u32 withGrid);
    virtual void vf18(u8 v) { unk_3C = v; }
    virtual u8 vf19() { return unk_3C; }
    virtual u32 vf20() { return unk_40; }
};

#endif
