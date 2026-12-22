// The collision mesh of the 12th table (src/collision/collision_mesh.cpp): CollisionMesh and its parts. The shape of type 2
// (src/collision/trimesh_primitive.cpp) reads it. Include after src/graphics/graphics_manager.h (which has no include guard).
#ifndef UNK_020DF9C0_H
#define UNK_020DF9C0_H

#include <nitro.h>
#include <string>
#include <vector>

#include "file_stream.h"
#include "collision_grid.h"

typedef NameId<CameraNames> CameraNameId;

// EVIDENCE: one "type(name)=value" of a material's string (parseMaterialValues): the name's id and the value. Was
//   Unk_02069814_Entry (and its vectors Unk_02069814_Floats/_Bools/_Strings).
template <class V>
struct MaterialProperty {
    CameraNameId name;  // EVIDENCE: the "(name)" part. Was unk_00.
    V value;  // EVIDENCE: the value after '=', as fx32, bool ("true") or string. Was unk_04.
};

typedef std::vector<MaterialProperty<fx32> > MaterialFloats;
typedef std::vector<MaterialProperty<u8> > MaterialBools;
typedef std::vector<MaterialProperty<std::string> > MaterialStrings;

// EVIDENCE: a material's values (0x30 bytes, vtable 0x020dfa24): "float", "bool" and "string" values by name, parsed
//   from the .hzc's "type(name)=value, ..." (parseMaterialValues). Was Unk_020dfa24.
struct MaterialProperties : virtual RefCounted {
    MaterialFloats floats;  // EVIDENCE: the "float" values. Was unk_04.
    MaterialBools bools;  // EVIDENCE: the "bool" values. Was unk_10.
    MaterialStrings strings;  // EVIDENCE: the "string" values. Was unk_1C.

    virtual ~MaterialProperties() {}

    // EVIDENCE: the index of the entry named k in v, -1 if none (parseMaterialValues). Were func_0206a640,
    //   func_0206a5a8, func_0206a510.
    int findFloat(const CameraNameId& name, const MaterialFloats& properties);
    int findBool(const CameraNameId& name, const MaterialBools& properties);
    int findString(const CameraNameId& name, const MaterialStrings& properties);
};

// EVIDENCE: a triangle of the .hzc (6 bytes): three indices into CollisionMesh::vertices. Was Unk_02069814_Tri.
struct CollisionTriangle {
    u16 v0;  // EVIDENCE: the first vertex (the edges are taken from it). Was unk_00.
    u16 v1;  // EVIDENCE: the second vertex. Was unk_02.
    u16 v2;  // EVIDENCE: the third vertex. Was unk_04.
};

// EVIDENCE: a vertex of the .hzc (load reads them as VecFx32). Was Unk_02069814_Vtx.
// A vertex: a point copied member by member.
// REVISIT: guessed: a user copy constructor makes the vectors' copies (0x0206c0a0, 0x0206c114) copy one word at a
// time, as the ROM's; the original's vertex type is not known.
struct CollisionVertex : VecFx32 {
    CollisionVertex() {}
    CollisionVertex(const CollisionVertex& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    CollisionVertex operator-(const CollisionVertex& o) const {
        CollisionVertex r(*this);
        r.x -= o.x;
        r.y -= o.y;
        r.z -= o.z;
        return r;
    }
};

// EVIDENCE: an entry of a grid cell's list (addTriangleToCell links them, the queries walk them). Was
//   Unk_02069814_Link.
struct GridCellLink {
    u16 triangle;  // EVIDENCE: the triangle's index. Was unk_00.
    u16 next;  // EVIDENCE: the next entry of the cell, 0xffff none. Was unk_02.
};

// EVIDENCE: a material of the .hzc (loadMaterials): its name and its values. Was Unk_02069814_Mat.
struct CollisionMeshMaterial {
    CameraNameId name;  // EVIDENCE: the name string read before the values. Was unk_00.
    RefPtr<MaterialProperties> properties;  // EVIDENCE: the parsed values. Was unk_04.
};

extern "C" BOOL triangleOverlapsUnitCube(const VecFx32* center, const VecFx32* tri);

struct CollisionMesh;
// EVIDENCE: a sphere: queryTrianglesInSphere's box is center +- radius; collideSphereSphere reads a SphereShape's
//   centre and radius through it. Was Unk_02069814_Sphere.
struct CollisionSphere {
    VecFx32 center;  // EVIDENCE: see above. Was unk_00.
    fx32 radius;  // EVIDENCE: see above. Was unk_0C.
};
// EVIDENCE: CollisionSegment as the mesh's segment query takes it (start, dir, length). Was Unk_02069814_Seg.
struct CollisionMeshSegment {
    VecFx32 start;  // EVIDENCE: as CollisionSegment::start. Was unk_00.
    VecFx32 dir;  // EVIDENCE: as CollisionSegment::dir. Was unk_0C.
    fx32 length;  // EVIDENCE: as CollisionSegment::length. Was unk_18.
};
// The ITCM query (another object's): the grid's cells in a box. The one along a segment is walkGridSegment
// (src/collision/collision_grid.h).
// EVIDENCE: the triangles of the grid cells the box lo..hi touches, each added to out once (src/collision/collision_mesh.cpp).
//   Was func_01ff99c0.
extern "C" void collisionMeshQueryBox(CollisionMesh* self, const VecFx32* lo, const VecFx32* hi, std::vector<u32>* out);
// EVIDENCE: load reads "graphics/<name>.hzc": vertices, triangles, materials and a grid of cells, which the
//   collision queries walk (src/collision/collision_mesh.cpp); CollisionMeshTable's object. Was Unk_020df9c0.
struct CollisionMesh : FileResource<GraphicsNames> {
    std::vector<CollisionVertex> vertices;  // EVIDENCE: the .hzc's points (hdr[1] of them). Was unk_14.
    // EVIDENCE: a copy of the vertices kept by transformFromOriginal, then copied back before each transform. Was unk_20.
    std::vector<CollisionVertex> originalVertices;
    std::vector<CollisionTriangle> triangles;  // EVIDENCE: the .hzc's triangles (hdr[2] of them). Was unk_2C.
    std::vector<CollisionVertex> unk_38;
    // EVIDENCE: one s16 per triangle read before the materials; a hit's surface is this triangle's (CarPhysics: the
    //   wheel's surface). Was unk_44.
    std::vector<s16> triangleSurfaces;
    std::vector<CollisionMeshMaterial> materials;  // EVIDENCE: hdr[3] names and value strings (loadMaterials). Was unk_50.
    CollisionGrid grid;  // EVIDENCE: initCollisionGrid's cell counts, origin and size. Was unk_5C.
    std::vector<GridCellLink> cellLinks;  // EVIDENCE: the cells' list entries (addTriangleToCell). Was unk_BC.
    u16* cells;  // EVIDENCE: per cell its first GridCellLink, 0xffff none (0: no grid, every triangle). Was unk_C8.
    std::vector<u32>* queryResult;  // EVIDENCE: the segment query's out, for collectCellTriangles. Was unk_CC.
    std::vector<CollisionVertex> unk_D0;
    std::vector<CollisionVertex> unk_DC;
    std::vector<CollisionVertex> faceNormals;  // EVIDENCE: each triangle's cross product (computeNormals). Was unk_E8.
    std::vector<s16> normals;  // EVIDENCE: each triangle's unit normal as 3 s16 (the hits' normal). Was unk_F4.
    // EVIDENCE: the queries take their points through it when hasQueryTransform (transform's second matrix). Was unk_100.
    MtxFx43 queryTransform;
    u8 hasQueryTransform;  // EVIDENCE: set by transform. Was unk_130.

    CollisionMesh();
    virtual ~CollisionMesh();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name_);
    virtual void freeFileData();

    // EVIDENCE: each triangle's cross product to faceNormals and its normalized s16 copy to normals (load). Was
    //   func_02069824.
    void computeNormals();
    // EVIDENCE: the vertices' bounds plus a margin as the grid, each triangle linked into the cells it overlaps
    //   (triangleOverlapsUnitCube). Was func_02069ca8.
    void buildGrid(const u32* dims);
    // EVIDENCE: parses "type(name)=value, ..." ("float", "bool", "string") into t. Was func_0206a1c4.
    void parseMaterialValues(MaterialProperties* properties, const char* str);
    // EVIDENCE: the per-triangle surfaces and hdr[3] materials (name, value string) of the .hzc. Was func_0206a668.
    BOOL loadMaterials(const u16* hdr, FileStream* file);
    // EVIDENCE: normals again from the (transformed) vertices. Was func_0206a928.
    void recomputeNormals();
    // EVIDENCE: keeps (first call) or restores originalVertices, then transform. Was func_0206abc0.
    void transformFromOriginal(const MtxFx43* matrix, const MtxFx43* inverseMatrix);
    // EVIDENCE: every vertex times m, normals again, inverseMatrix kept as queryTransform (the only caller passes the track piece's inverseMatrix: segments and boxes are taken into the mesh's frame through it; param was keep). Was func_0206ad28.
    void transform(const MtxFx43* matrix, const MtxFx43* inverseMatrix);
    // EVIDENCE: normals again, the cells and links freed, createGrid. Was func_0206b07c.
    void rebuildGrid(u32 x, u32 y, u32 z);
    void func_0206b108();
    BOOL func_0206b10c(u32 a, u32 b);
    // EVIDENCE: allocates x*y*z empty cells (when there are none) and buildGrid. Was func_0206b3dc.
    void createGrid(u32 x, u32 y, u32 z);
    // EVIDENCE: the grid's lines in the 7x7x7 cells around p as debugDraw lines. Was func_0206b42c.
    void debugDrawGrid(const VecFx32* point);
    // EVIDENCE: the triangles of the cells the sphere's box touches (collisionMeshQueryBox). Was func_0206b73c.
    void queryTrianglesInSphere(const CollisionSphere* sphere, std::vector<u32>* out);
    // EVIDENCE: the triangles of the cells along the segment (walkGridSegment, collectCellTriangles). Was func_0206b83c.
    void queryTrianglesAlongSegment(const CollisionMeshSegment* segment, std::vector<u32>* out);
};

#endif
