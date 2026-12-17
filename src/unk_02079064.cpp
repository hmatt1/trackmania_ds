// 0x02079064..0x02079684 (.text), 0x020d3d68..0x020d3d98 (.init), 0x020db62c (.ctor), 0x020fc18c..0x020fc1b0 (.bss):
// one translation unit, Thumb.
//
// Collision tests: sphere-vs-sphere (func_02079450), sphere-vs-trimesh (func_020791c0), and triangle-vs-unit-cube
// (func_02079064). The three unit-axis statics are initialized in .init.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_02046e5c.h"
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
typedef ResourceTable<CollisionMeshTable> CollisionMeshResourceTable;
#include "unk_0205e334.h"
#include "unk_020df9c0.h"

extern "C" std::vector<u32> data_020fbe2c;

struct Unk_02079064_Vec {
    fx32 x;
    fx32 y;
    fx32 z;
    Unk_02079064_Vec() {}
    Unk_02079064_Vec(fx32 vx, fx32 vy, fx32 vz) : x(vx), y(vy), z(vz) {}
    Unk_02079064_Vec(const Unk_02079064_Vec& o) : x(o.x), y(o.y), z(o.z) {}
    Unk_02079064_Vec operator-() const { return Unk_02079064_Vec(-x, -y, -z); }
};

struct Unk_02079064_Plane {
    Unk_02079064_Vec n;
    fx32 d;
    Unk_02079064_Plane(const Unk_02079064_Vec& normal, fx32 dist) : n(normal), d(dist) {}
};

// REVISIT: wrapper struct keeps the three translated triangle vertices on the stack at sp+12..44 as in the ROM;
// a bare array or three locals is scalarized by mwcc.
struct Unk_02079064_Tri {
    Unk_02079064_Vec v[3];
};

struct Unk_02079064_Poly {
    u32 count;
    Unk_02079064_Vec verts[16];
};

extern "C" BOOL func_0207acdc(Unk_02079064_Poly* dst, const Unk_02079064_Poly* src, const Unk_02079064_Plane* plane);
extern "C" void func_0207aed0(VecFx32* out, const VecFx32* tri, const VecFx32* p);

static Unk_02079064_Vec data_020fc18c(FX32_ONE, 0, 0);
static Unk_02079064_Vec data_020fc198(0, FX32_ONE, 0);
static Unk_02079064_Vec data_020fc1a4(0, 0, FX32_ONE);

// Sphere against sphere (data_020f5734[0][0]).
// REVISIT: rsum is declared as fx64 at the top so mwcc assigns it the 64-bit stack slot sp+20..24 before sa (sp+28).
extern "C" BOOL func_02079450(Unk_020de838* a, Unk_020de838* b, std::vector<Unk_0205d438_Hit>* hits, u8 swap) {
    fx64 rsum;
    Unk_02069814_Sphere* sa = (Unk_02069814_Sphere*)&((Unk_020de8f8*)a)->unk_50;
    Unk_02069814_Sphere* sb = (Unk_02069814_Sphere*)&((Unk_020de8f8*)b)->unk_50;
    fx32 x = sa->unk_00.x;
    fx32 y = sa->unk_00.y;
    fx32 z = sa->unk_00.z;
    x -= sb->unk_00.x;
    y -= sb->unk_00.y;
    z -= sb->unk_00.z;
    fx64 Y = y;
    fx64 X = x;
    fx64 Z = z;
    fx64 dist2 = X * X + Y * Y + Z * Z;
    CP_SetDiv64_64((u64)FX32_ONE << 44, dist2);
    CP_SetSqrt64((u64)(dist2 << 2));
    rsum = sa->unk_0C + sb->unk_0C;
    if (dist2 <= rsum * rsum) {
        if (hits != 0) {
            Unk_0205d438_Hit hit;
            hit.unk_24 = swap ? a : b;
            hit.unk_20 = (swap ? a : b)->unk_44.size() - 1;
            fx32 d2 = (s32)CP_GetSqrtResult32();
            s64 inv = CP_GetDivResult64();
            s64 scale = inv * d2;
            hit.unk_14.x = (fx32)((scale * x) >> 45);
            hit.unk_14.y = (fx32)((scale * y) >> 45);
            hit.unk_14.z = (fx32)((scale * z) >> 45);
            hit.unk_04 = rsum - (d2 >> 1);
            hit.unk_08.x = sb->unk_00.x + ((sb->unk_0C * hit.unk_14.x) >> 12);
            hit.unk_08.y = sb->unk_00.y + ((sb->unk_0C * hit.unk_14.y) >> 12);
            hit.unk_08.z = sb->unk_00.z + ((sb->unk_0C * hit.unk_14.z) >> 12);
            hits->push_back(hit);
        }
        return TRUE;
    }
    return FALSE;
}

// REVISIT: inline bool helper keeps closest.x/y from being CSE-spilled across the 64-bit multiplies in func_020791c0.
static inline bool Unk_020791c0_inSphere(const Unk_02069814_Sphere* s, const VecFx32* p) {
    fx64 Y = p->y - s->unk_00.y;
    fx64 X = p->x - s->unk_00.x;
    fx64 Z = p->z - s->unk_00.z;
    fx64 R = s->unk_0C;
    return X * X + Y * Y + Z * Z <= R * R;
}

// Sphere against collision mesh (data_020f5734[0][2]).
// REVISIT: mats, found, i, tris are declared at the top and tris reads unk_2C's data pointer directly so the spilled
// locals land in the ROM's slot order (sp+28..48); tri[4] matches the 48-byte slot before closest (sp+96..144).
extern "C" BOOL func_020791c0(Unk_020de838* a, Unk_020de838* b, std::vector<Unk_0205d438_Hit>* hits, u8 swap) {
    s16* mats;
    BOOL found;
    u32 i;
    Unk_02069814_Tri* tris;
    Unk_02069814_Sphere* s = (Unk_02069814_Sphere*)&((Unk_020de8f8*)a)->unk_50;
    CollisionMesh* m = (CollisionMesh*)((Unk_0206e6c4*)b)->unk_54.p.ptr;
    tris = *(Unk_02069814_Tri**)&m->unk_2C;
    Unk_02069814_Vtx* verts = &*m->unk_14.begin();
    VecFx16* normals = (VecFx16*)&*m->unk_F4.begin();
    data_020fbe2c.clear();
    m->func_0206b73c(s, &data_020fbe2c);
    u32 count = data_020fbe2c.size();
    mats = m->unk_50.size() != 0 ? &m->unk_44[0] : 0;
    found = FALSE;
    VecFx32 tri[4];
    VecFx32 closest;
    Unk_0205d438_Hit hit;
    bool notSwap = swap == 0;
    hit.unk_24 = notSwap ? b : a;
    if (swap != 0) {
        hit.unk_20 = a->unk_44.size() - 1;
    }
    for (i = 0; i < count; ++i) {
        Unk_02069814_Tri* t = &tris[data_020fbe2c[i]];
        tri[0] = verts[t->unk_00];
        tri[1] = verts[t->unk_02];
        tri[2] = verts[t->unk_04];
        func_0207aed0(&closest, tri, &s->unk_00);
        if (Unk_020791c0_inSphere(s, &closest)) {
            if (hits != 0) {
                hit.unk_04 = 0;
                hit.unk_08.x = closest.x;
                hit.unk_08.y = closest.y;
                hit.unk_08.z = closest.z;
                VecFx16* n = &normals[data_020fbe2c[i]];
                hit.unk_14.x = n->x;
                hit.unk_14.y = n->y;
                hit.unk_14.z = n->z;
                if (swap == 0) {
                    if (mats != 0) {
                        hit.unk_20 = mats[data_020fbe2c[i]];
                    } else {
                        hit.unk_20 = -1;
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

// Triangle against unit cube centered at p (six plane clips via func_0207acdc).
extern "C" BOOL func_02079064(const VecFx32* p, const VecFx32* tri) {
    Unk_02079064_Tri t;
    t.v[0] = Unk_02079064_Vec(tri[0].x - p->x, tri[0].y - p->y, tri[0].z - p->z);
    t.v[1] = Unk_02079064_Vec(tri[1].x - p->x, tri[1].y - p->y, tri[1].z - p->z);
    t.v[2] = Unk_02079064_Vec(tri[2].x - p->x, tri[2].y - p->y, tri[2].z - p->z);
    Unk_02079064_Poly polyA;
    Unk_02079064_Poly polyB;
    polyA.count = 3;
    polyA.verts[0] = t.v[0];
    polyA.verts[1] = t.v[1];
    polyA.verts[2] = t.v[2];
    if (func_0207acdc(&polyB, &polyA, &Unk_02079064_Plane(data_020fc18c, FX32_HALF)) &&
        func_0207acdc(&polyA, &polyB, &Unk_02079064_Plane(-data_020fc18c, FX32_HALF)) &&
        func_0207acdc(&polyB, &polyA, &Unk_02079064_Plane(data_020fc198, FX32_HALF)) &&
        func_0207acdc(&polyA, &polyB, &Unk_02079064_Plane(-data_020fc198, FX32_HALF)) &&
        func_0207acdc(&polyB, &polyA, &Unk_02079064_Plane(data_020fc1a4, FX32_HALF)) &&
        func_0207acdc(&polyA, &polyB, &Unk_02079064_Plane(-data_020fc1a4, FX32_HALF))) {
        return TRUE;
    }
    return FALSE;
}
