// 0x02079064..0x02079684 (.text), 0x020d3d68..0x020d3d98 (.init), 0x020db62c (.ctor), 0x020fc18c..0x020fc1b0 (.bss):
// one translation unit, Thumb.
//
// Collision tests: sphere-vs-sphere (collideSphereSphere), sphere-vs-trimesh (collideSphereTrimesh), and
// triangle-vs-unit-cube (triangleOverlapsUnitCube). The three unit-axis statics are initialized in .init.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_02046e5c.h"
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
typedef ResourceTable<CollisionMeshTable> CollisionMeshResourceTable;
#include "unk_0205e334.h"
#include "unk_020df9c0.h"

extern "C" std::vector<u32> candidateTriangles;

// EVIDENCE: the vector type of the collision tests (collideSphereSphere, collideSphereTrimesh, triangleOverlapsUnitCube). Was Unk_02079064_Vec.
struct CollideVec {
    fx32 x;
    fx32 y;
    fx32 z;
    CollideVec() {}
    CollideVec(fx32 vx, fx32 vy, fx32 vz) : x(vx), y(vy), z(vz) {}
    CollideVec(const CollideVec& other) : x(other.x), y(other.y), z(other.z) {}
    CollideVec operator-() const { return CollideVec(-x, -y, -z); }
};

// EVIDENCE: a plane (normal n, distance d), what clipPolygonToPlane clips against. Was Unk_02079064_Plane.
struct CollidePlane {
    CollideVec n;
    fx32 d;
    CollidePlane(const CollideVec& normal, fx32 dist) : n(normal), d(dist) {}
};

// REVISIT: wrapper struct keeps the three translated triangle vertices on the stack at sp+12..44 as in the ROM;
// a bare array or three locals is scalarized by mwcc.
// EVIDENCE: the three translated triangle vertices. Was Unk_02079064_Tri.
struct CollideTriangle {
    CollideVec v[3];
};

// EVIDENCE: clipPolygonToPlane's polygon (count, up to 16 vertices). Was Unk_02079064_Poly.
struct ClipPolygon {
    u32 count;
    CollideVec verts[16];
};

extern "C" BOOL clipPolygonToPlane(ClipPolygon* dst, const ClipPolygon* src, const CollidePlane* plane);
extern "C" void closestPointOnTriangle(VecFx32* out, const VecFx32* tri, const VecFx32* point);

// EVIDENCE: the unit X axis: triangleOverlapsUnitCube clips the triangle to the planes +-X at 0.5. Was data_020fc18c.
static CollideVec cubeAxisX(FX32_ONE, 0, 0);
// EVIDENCE: the unit Y axis, as cubeAxisX. Was data_020fc198.
static CollideVec cubeAxisY(0, FX32_ONE, 0);
// EVIDENCE: the unit Z axis, as cubeAxisX. Was data_020fc1a4.
static CollideVec cubeAxisZ(0, 0, FX32_ONE);

// Sphere against sphere (shapePairTests[0][0]).
// EVIDENCE: the pair test CollisionWorld sets for two spheres: centre distance <= the radii's sum, the hit's normal,
//   depth and point. Was func_02079450.
// REVISIT: rsum is declared as fx64 at the top so mwcc assigns it the 64-bit stack slot sp+20..24 before sa (sp+28).
extern "C" BOOL collideSphereSphere(CollisionShape* a, CollisionShape* b, std::vector<CollisionHit>* hits, u8 swap) {
    fx64 rsum;
    CollisionSphere* sa = (CollisionSphere*)&((SphereShape*)a)->center;
    CollisionSphere* sb = (CollisionSphere*)&((SphereShape*)b)->center;
    fx32 x = sa->center.x;
    fx32 y = sa->center.y;
    fx32 z = sa->center.z;
    x -= sb->center.x;
    y -= sb->center.y;
    z -= sb->center.z;
    fx64 Y = y;
    fx64 X = x;
    fx64 Z = z;
    fx64 dist2 = X * X + Y * Y + Z * Z;
    CP_SetDiv64_64((u64)FX32_ONE << 44, dist2);
    CP_SetSqrt64((u64)(dist2 << 2));
    rsum = sa->radius + sb->radius;
    if (dist2 <= rsum * rsum) {
        if (hits != 0) {
            CollisionHit hit;
            hit.shape = swap ? a : b;
            hit.surface = (swap ? a : b)->materials.size() - 1;
            fx32 d2 = (s32)CP_GetSqrtResult32();
            s64 inv = CP_GetDivResult64();
            s64 scale = inv * d2;
            hit.normal.x = (fx32)((scale * x) >> 45);
            hit.normal.y = (fx32)((scale * y) >> 45);
            hit.normal.z = (fx32)((scale * z) >> 45);
            hit.depth = rsum - (d2 >> 1);
            hit.point.x = sb->center.x + ((sb->radius * hit.normal.x) >> 12);
            hit.point.y = sb->center.y + ((sb->radius * hit.normal.y) >> 12);
            hit.point.z = sb->center.z + ((sb->radius * hit.normal.z) >> 12);
            hits->push_back(hit);
        }
        return TRUE;
    }
    return FALSE;
}

// REVISIT: inline bool helper keeps closest.x/y from being CSE-spilled across the 64-bit multiplies in collideSphereTrimesh.
static inline bool Unk_020791c0_inSphere(const CollisionSphere* sphere, const VecFx32* point) {
    fx64 Y = point->y - sphere->center.y;
    fx64 X = point->x - sphere->center.x;
    fx64 Z = point->z - sphere->center.z;
    fx64 R = sphere->radius;
    return X * X + Y * Y + Z * Z <= R * R;
}

// Sphere against collision mesh (shapePairTests[0][2]).
// EVIDENCE: the pair test for a sphere and a trimesh: each candidate triangle's closest point inside the sphere is a
//   hit with the triangle's normal and surface. Was func_020791c0.
// REVISIT: mats, found, i, tris are declared at the top and tris reads unk_2C's data pointer directly so the spilled
// locals land in the ROM's slot order (sp+28..48); tri[4] matches the 48-byte slot before closest (sp+96..144).
extern "C" BOOL collideSphereTrimesh(CollisionShape* sphere, CollisionShape* trimesh, std::vector<CollisionHit>* hits, u8 swap) {
    s16* mats;
    BOOL found;
    u32 i;
    CollisionTriangle* tris;
    CollisionSphere* sphereGeom = (CollisionSphere*)&((SphereShape*)sphere)->center;
    CollisionMesh* mesh = (CollisionMesh*)((TrimeshPrimitive*)trimesh)->mesh.p.ptr;
    tris = *(CollisionTriangle**)&mesh->triangles;
    CollisionVertex* verts = &*mesh->vertices.begin();
    VecFx16* normals = (VecFx16*)&*mesh->normals.begin();
    candidateTriangles.clear();
    mesh->queryTrianglesInSphere(sphereGeom, &candidateTriangles);
    u32 count = candidateTriangles.size();
    mats = mesh->materials.size() != 0 ? &mesh->triangleSurfaces[0] : 0;
    found = FALSE;
    VecFx32 tri[4];
    VecFx32 closest;
    CollisionHit hit;
    bool notSwap = swap == 0;
    hit.shape = notSwap ? trimesh : sphere;
    if (swap != 0) {
        hit.surface = sphere->materials.size() - 1;
    }
    for (i = 0; i < count; ++i) {
        CollisionTriangle* triangle = &tris[candidateTriangles[i]];
        tri[0] = verts[triangle->v0];
        tri[1] = verts[triangle->v1];
        tri[2] = verts[triangle->v2];
        closestPointOnTriangle(&closest, tri, &sphereGeom->center);
        if (Unk_020791c0_inSphere(sphereGeom, &closest)) {
            if (hits != 0) {
                hit.depth = 0;
                hit.point.x = closest.x;
                hit.point.y = closest.y;
                hit.point.z = closest.z;
                VecFx16* n = &normals[candidateTriangles[i]];
                hit.normal.x = n->x;
                hit.normal.y = n->y;
                hit.normal.z = n->z;
                if (swap == 0) {
                    if (mats != 0) {
                        hit.surface = mats[candidateTriangles[i]];
                    } else {
                        hit.surface = -1;
                    }
                }
                hits->push_back(hit);
                found = TRUE;
            } else {
                return TRUE;
            }
        }
    }
    return found;
}

// Triangle against the unit cube centred at center (six plane clips via clipPolygonToPlane).
// EVIDENCE: buildGrid links a triangle into a cell when this is TRUE for the cell's centre. Was func_02079064.
extern "C" BOOL triangleOverlapsUnitCube(const VecFx32* center, const VecFx32* tri) {
    CollideTriangle t;
    t.v[0] = CollideVec(tri[0].x - center->x, tri[0].y - center->y, tri[0].z - center->z);
    t.v[1] = CollideVec(tri[1].x - center->x, tri[1].y - center->y, tri[1].z - center->z);
    t.v[2] = CollideVec(tri[2].x - center->x, tri[2].y - center->y, tri[2].z - center->z);
    ClipPolygon polyA;
    ClipPolygon polyB;
    polyA.count = 3;
    polyA.verts[0] = t.v[0];
    polyA.verts[1] = t.v[1];
    polyA.verts[2] = t.v[2];
    if (clipPolygonToPlane(&polyB, &polyA, &CollidePlane(cubeAxisX, FX32_HALF)) &&
        clipPolygonToPlane(&polyA, &polyB, &CollidePlane(-cubeAxisX, FX32_HALF)) &&
        clipPolygonToPlane(&polyB, &polyA, &CollidePlane(cubeAxisY, FX32_HALF)) &&
        clipPolygonToPlane(&polyA, &polyB, &CollidePlane(-cubeAxisY, FX32_HALF)) &&
        clipPolygonToPlane(&polyB, &polyA, &CollidePlane(cubeAxisZ, FX32_HALF)) &&
        clipPolygonToPlane(&polyA, &polyB, &CollidePlane(-cubeAxisZ, FX32_HALF))) {
        return TRUE;
    }
    return FALSE;
}
