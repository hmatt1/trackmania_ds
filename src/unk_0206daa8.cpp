// 0x0206daa8..0x0206fe2c (.text), 0x020d38bc..0x020d3a9c (.init), 0x020dfbdc..0x020dfd5c (.data), 0x020fbdec..0x020fbee8
// (.bss): one translation unit, ARM (its header-defined inline copies Thumb).
//
// Unk_0206e6c4, the shape of type 2 (src/unk_0205d438.h's Unk_020dea38 over a collision mesh of the 12th table,
// src/unk_020df9c0.h): made in its pool by src/unk_0205e334.cpp's vf5/vf6, it tests a segment against the mesh's
// triangles near it (vf0), passes the matrix calls on to the mesh and draws the triangles near a point (vf8). Its vf9
// is ITCM code (0x01ff9d5c, another part of this object). The object also defines the four shapes' pools and the
// triangle list vf0 fills (data_020fbe2c).
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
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
inline u32 Unk_020de838_size(const std::vector<Unk_020de838_E>& v) { return v.size(); }
inline void Unk_020de838_resize(std::vector<Unk_020de838_E>& v, u32 n) { v.resize(n); }
inline Unk_020de838_E& Unk_020de838_at(std::vector<Unk_020de838_E>& v, u32 i) { return v[i]; }
inline Unk_0203fb84_T<Unk_020de838>& Unk_020de838_set(Unk_0203fb84_T<Unk_020de838>& r, Unk_020de838* p) {
    return r = p;
}

// A material's entry added to a shape's list. Inlined into the constructor, its four calls stay calls (a body is
// inlined all or nothing for its calls).
// REVISIT: the helper is a guess: the original may have had it as a member of Unk_020de838 in src/unk_0205d438.h.
// Unk_020de838_E's counted pointer is a material's value table (Unk_020dfa24), not a shape.
// The table is passed as the material's counted pointer, converted by its operator T*() at the call: with the pointer
// read into a local first (or the parameter a shape pointer), the material's address and the table's pointer take
// each other's registers (r7/r8).
// REVISIT: the parameter as Unk_020dfa24* and the cast in the body follow the entry's guessed counted-pointer type
// (src/unk_0205d438.h): with the entry's pointer as Unk_0203fb84_T<Unk_020dfa24> the cast would go.
static inline void Unk_020de838_add(Unk_020de838* s, const Unk_02069814_Id& id, Unk_020dfa24* p) {
    u32 n = Unk_020de838_size(s->unk_44);
    Unk_020de838_resize(s->unk_44, n + 1);
    Unk_020de838_E& e = Unk_020de838_at(s->unk_44, n);
    e.unk_00 = id;
    Unk_020de838_set(e.unk_04, (Unk_020de838*)(void*)p);
}

#include <nitro/code32.h>

#include "unk_0204c114_impl.h"

// The segment against one triangle (ITCM, another part of this object): the triangle as its first point's edges e1,
// e2 and the segment's start from it d; the hit when there is one and hit is not 0.
// The triangle's two edges and the segment's start from its first point are passed by value: the callers (vf0, vf9)
// build each in a register or a local and copy it into a temporary just before the call, which a pointer to a local
// does not give (the vertex type's user copy constructor makes the copy a call argument's temporary).
extern "C" BOOL func_01ffa424(const Unk_0205d438_Seg* seg, Unk_02069814_Vtx e1, Unk_02069814_Vtx e2,
                              Unk_02069814_Vtx d, Unk_0205d438_Hit* hit);
static inline Unk_02069814_Vtx Unk_0206daa8_sub(const Unk_0205d438_Vec& p, const Unk_02069814_Vtx& a) {
    Unk_02069814_Vtx r;
    r.x = p.x - a.x;
    r.z = p.z - a.z;
    r.y = p.y - a.y;
    return r;
}

// What vf8 draws within (FX32_CONST(100), set by the static initializer).
// REVISIT: the initializer through an inline function is a guess: the ROM sets it in the static initializer (0x64000),
// which a constant does not give (it goes to .data), and vf8 loads it once before its loop, which a class object
// (whose address the initializer takes) does not give.
static inline fx32 Unk_0206daa8_lim() { return FX32_CONST(100); }
static fx32 data_020fbdec = Unk_0206daa8_lim();

// The triangles vf0 tests (the mesh's segment query fills it).
// REVISIT: thin subclass so its ARM destructor (0x0206fdc8) does not collide with earlier Thumb objects'
// multidef std::vector<u32>::~vector() (in the original, those earlier objects likely held pointers/s32).
struct Unk_0206daa8_Vec : std::vector<u32> {};
extern "C" Unk_0206daa8_Vec data_020fbe2c;

// The shapes' pools.
extern "C" Unk_020fbef4 data_020fbe38;
extern "C" Unk_020fbef4 data_020fbe64;
extern "C" Unk_020fbef4 data_020fbe90;
extern "C" Unk_020fbef4 data_020fbebc;
Unk_020fbef4 data_020fbe38(8, "dsSpherePrimitive");
Unk_020fbef4 data_020fbe64(8, "dsBox3dPrimitive");
Unk_020fbef4 data_020fbe90(2, "dsPlane3dPrimitive");
Unk_020fbef4 data_020fbebc(4, "dsTrimeshPrimitive");
// REVISIT: dead-stripped 24-byte stand-in for an unreferenced header/VTT item in mwcc's data-sort batch so the
// five .bss destructor-chain blocks land in the ROM's heapsort order.
static u8 Unk_0206daa8_bss_batch_pad[24];
Unk_0206daa8_Vec data_020fbe2c;

static inline Unk_020f5728* Unk_020f5728_get() {
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    return data_020f5728;
}

static inline CollisionMesh* Unk_0206e6c4_mesh(Unk_0206e6c4* s) { return (CollisionMesh*)s->unk_54.p.ptr; }

Unk_0206e6c4::Unk_0206e6c4(NameId<GraphicsNames> k, u32 v) : Unk_020dea38(2, v), unk_50(k) {
    unk_54 = CollisionMeshResourceTable::Single::getInstance()->get(unk_50, 0);
    std::vector<Unk_02069814_Mat>& mats = Unk_0206e6c4_mesh(this)->unk_50;
    u32 n = mats.size();
    for (u32 i = 0; i < n; i++) {
        Unk_02069814_Mat& mat = mats[i];
        Unk_020de838_add(this, mat.unk_00, mat.unk_04);
    }
}

Unk_0206e6c4::~Unk_0206e6c4() {}

BOOL Unk_0206e6c4::vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit) {
    Unk_0205d438_Hit* ph;
    u32 best_i;
    CollisionMesh* m;
    u32 n;
    s16* nrm;
    Unk_02069814_Tri* tris;
    if (unk_54.p.ptr != 0 && unk_54.p.ptr != 0 && unk_54.p.ptr->loaded) {
        m = Unk_0206e6c4_mesh(this);
        data_020fbe2c.clear();
        m->func_0206b83c((const Unk_02069814_Seg*)seg, &data_020fbe2c);
        n = data_020fbe2c.size();
        Unk_02069814_Vtx* v = &*m->unk_14.begin();
        nrm = &*m->unk_F4.begin();
        tris = &*m->unk_2C.begin();
        best_i = (u32)-1;
        Unk_0205d438_Hit h;
        Unk_0205d438_Hit best;
        ph = hit != 0 ? &h : 0;
        for (u32 i = 0; i < n; i++) {
            u32 t = data_020fbe2c[i];
            Unk_02069814_Tri* tri = &tris[t];
            Unk_02069814_Vtx& a = v[tri->unk_00];
            Unk_02069814_Vtx d;
            d.z = seg->unk_00.z - a.z;
            d.y = seg->unk_00.y - a.y;
            d.x = seg->unk_00.x - a.x;
            Unk_02069814_Vtx& b = v[tri->unk_02];
            Unk_02069814_Vtx e1;
            e1.z = b.z - a.z;
            e1.y = b.y - a.y;
            e1.x = b.x - a.x;
            Unk_02069814_Vtx& c = v[tri->unk_04];
            Unk_02069814_Vtx e2;
            e2.z = c.z - a.z;
            e2.x = c.x - a.x;
            e2.y = c.y - a.y;
            if (func_01ffa424(seg, e1, e2, d, ph)) {
                if (ph != 0) {
                    if ((s32)best_i < 0 || h.unk_00 < best.unk_00) {
                        best.unk_00 = h.unk_00;
                        best.unk_14.x = nrm[t * 3];
                        best.unk_14.y = nrm[t * 3 + 1];
                        best.unk_14.z = nrm[t * 3 + 2];
                        best_i = i;
                    }
                } else {
                    return TRUE;
                }
            }
        }
        if ((s32)best_i >= 0) {
            hit->unk_00 = best.unk_00;
            hit->unk_14 = best.unk_14;
            hit->unk_04 = 0;
            hit->unk_08 = seg->unk_0C;
            fx32 dist = best.unk_00;
            hit->unk_08.x = FX_MulInline(hit->unk_08.x, dist);
            hit->unk_08.y = FX_MulInline(hit->unk_08.y, dist);
            hit->unk_08.z = FX_MulInline(hit->unk_08.z, dist);
            hit->unk_08.x += seg->unk_00.x;
            hit->unk_08.y += seg->unk_00.y;
            hit->unk_08.z += seg->unk_00.z;
            hit->unk_24 = this;
            if (unk_44.size() == 0) {
                hit->unk_20 = -1;
            } else {
                hit->unk_20 = m->unk_44[data_020fbe2c[best_i]];
            }
            return TRUE;
        }
    }
    return FALSE;
}

void Unk_0206e6c4::func_0206dd68(u32 a, u32 b) {
    if (unk_54.p.ptr != 0 && unk_54.p.ptr != 0 && unk_54.p.ptr->loaded) {
        Unk_0206e6c4_mesh(this)->func_0206abc0((const MtxFx43*)a, (const MtxFx43*)b);
    }
}

void Unk_0206e6c4::vf3(u32 a, u32 b) {
    if (unk_54.p.ptr != 0 && unk_54.p.ptr != 0 && unk_54.p.ptr->loaded) {
        Unk_0206e6c4_mesh(this)->func_0206ad28((const MtxFx43*)a, (const MtxFx43*)b);
    }
}

void Unk_0206e6c4::vf4(u32 a, u32 b) {
    if (unk_54.p.ptr != 0 && unk_54.p.ptr != 0 && unk_54.p.ptr->loaded) {
        Unk_0206e6c4_mesh(this)->func_0206b10c(a, b);
    }
}

void Unk_0206e6c4::vf5(u32 a, u32 b, u32 c) {
    if (unk_54.p.ptr != 0 && unk_54.p.ptr != 0 && unk_54.p.ptr->loaded) {
        Unk_0206e6c4_mesh(this)->func_0206b07c(a, b, c);
    }
}

void Unk_0206e6c4::vf8(u32 a, u32 b) {
    const VecFx32* p = (const VecFx32*)a;
    CollisionMesh* m = Unk_0206e6c4_mesh(this);
    u16 n = m->unk_2C.size();
    Unk_02069814_Tri* t = &*m->unk_2C.begin();
    Unk_02069814_Vtx* v = &*m->unk_14.begin();
    Unk_020f5728* d = Unk_020f5728_get();
    Unk_020f5728_Col cols[4] = {
        Unk_020f5728_Col(FX32_CONST(0.45), FX32_CONST(0.45), FX32_CONST(0.45), FX32_ONE),
        Unk_020f5728_Col(FX32_CONST(0.35), FX32_CONST(0.35), FX32_CONST(0.35), FX32_ONE),
        Unk_020f5728_Col(FX32_CONST(0.3), FX32_CONST(0.3), FX32_CONST(0.3), FX32_ONE),
        Unk_020f5728_Col(FX32_CONST(0.4), FX32_CONST(0.4), FX32_CONST(0.4), FX32_ONE),
    };
    int k = 0;
    d->unk_00 = cols[k++];
    // REVISIT: the guard and the do-while only give the ROM's place for the limit's load (after the n == 0 test, kept
    // in a register through the loop); a for loop loads it before the test (11 differing rows). The original may have
    // had another loop shape.
    u32 i = 0;
    if (i < n) {
    fx32 lim = data_020fbdec;
    do {
        Unk_02069814_Vtx& a0 = v[t->unk_00];
        Unk_02069814_Vtx& a1 = v[t->unk_02];
        Unk_02069814_Vtx& a2 = v[t->unk_04];
        if (MATH_ABS(p->x - a0.x) <= lim && MATH_ABS(p->y - a0.y) <= lim && MATH_ABS(p->z - a0.z) <= lim) {
            d->func_0205ae14(&a0, &a1, &a2);
            d->unk_00 = cols[k];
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
        m->func_0206b42c(p);
    }
}

extern "C" void func_0206daa8(Unk_0206e6c4* p, u32 a, u32 b, u32 c) {
    Unk_0206e6c4_mesh(p)->func_0206b3dc(a, b, c);
}

// ======== ITCM (0x01ff9d5c .. 0x01ffa7c0) ========
#include <nitro/itcm_begin.h>

// The segment against one triangle (its edges e1, e2 and the segment's start from its first point d): the
// determinant against the segment's direction, the two barycentric tests, the distance within the segment's length;
// the hit's distance from the hardware divider (1 << 56 over the determinant), started early and read at the end.
BOOL func_01ffa424(const Unk_0205d438_Seg* seg, Unk_02069814_Vtx e1_, Unk_02069814_Vtx e2_,
                              Unk_02069814_Vtx d_, Unk_0205d438_Hit* hit) {
    const VecFx32* e1 = &e1_;
    const VecFx32* e2 = &e2_;
    const VecFx32* d = &d_;
    VecFx32 n;
    VEC_CrossProduct(e1, e2, &n);
    fx64 det = (fx64)seg->unk_0C.x * n.x + (fx64)seg->unk_0C.y * n.y + (fx64)seg->unk_0C.z * n.z;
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
    fx64 u = -((fx64)seg->unk_0C.x * qx + (fx64)seg->unk_0C.y * qy + (fx64)seg->unk_0C.z * qz);
    if (u >= 0) {
        fx64 r1 = (fx64)e1->x * d->y;
        fx64 r2 = (fx64)e1->z * d->y;
        fx64 r3 = (fx64)e1->z * d->x;
        fx32 rz = (fx32)((r1 - (fx64)e1->y * d->x + 0x800) >> FX32_SHIFT);
        fx32 rx = (fx32)(((fx64)e1->y * d->z - r2 + 0x800) >> FX32_SHIFT);
        fx32 ry = (fx32)((r3 - (fx64)e1->x * d->z + 0x800) >> FX32_SHIFT);
        fx64 v = -((fx64)seg->unk_0C.z * rz + ((fx64)seg->unk_0C.x * rx + (fx64)seg->unk_0C.y * ry));
        if (v >= 0 && u + v <= ndet) {
            // Through the parameter, not the alias: the ROM loads d's components again here (through d's register,
            // r4) instead of keeping the ones the cross products loaded; with the alias they are reused.
            // REVISIT: two ways of reading d (alias and parameter) only to get that reload; what the original wrote
            // is not known (another type's view of d, or the cross products through an inline taking a reference).
            fx64 w = (fx64)d_.x * n.x + (fx64)d_.y * n.y + (fx64)d_.z * n.z;
            // The length first: the ROM's umull/mla take it as the first operand.
            fx64 lim = ((fx64)seg->unk_18 * ndet) >> FX32_SHIFT;
            if (w >= -lim && w <= lim) {
                if (hit != 0) {
                    // CP_GetDivResult64 waits itself (one wait loop, as in the ROM).
                    hit->unk_00 = (fx32)((w * CP_GetDivResult64()) >> 44);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL Unk_0206e6c4::vf9(std::vector<Unk_020deacc_Seg>* segs, VecFx32* lo, VecFx32* hi) {
    BOOL ret = FALSE;
    CollisionMesh* m = Unk_0206e6c4_mesh(this);
    u32 n = segs->size();
    if (unk_54.p.ptr != 0 && unk_54.p.ptr != 0 && unk_54.p.ptr->loaded && n != 0) {
        data_020fbe2c.clear();
        func_01ff99c0(m, lo, hi, &data_020fbe2c);
        Unk_0205d438_Hit h;
        for (u32 i = 0; i < n; i++) {
            Unk_020deacc_Seg& s = (*segs)[i];
            Unk_0206e6c4_58& e = unk_58[i];
            e.unk_00 = -1;
            e.unk_2C = (u32)(s.unk_1C != 0 ? &h : 0);
        }
        u32 nt = data_020fbe2c.size();
        Unk_02069814_Vtx* v = &*m->unk_14.begin();
        s16* nrm = &*m->unk_F4.begin();
        Unk_02069814_Tri* tris = &*m->unk_2C.begin();
        for (u32 k = 0; k < nt; k++) {
            u32 t = data_020fbe2c[k];
            Unk_02069814_Tri* tri = &tris[t];
            Unk_02069814_Vtx& a = v[tri->unk_00];
            Unk_02069814_Vtx& b = v[tri->unk_02];
            Unk_02069814_Vtx e1;
            e1.x = b.x - a.x;
            e1.y = b.y - a.y;
            e1.z = b.z - a.z;
            Unk_02069814_Vtx& c = v[tri->unk_04];
            Unk_02069814_Vtx e2;
            e2.x = c.x - a.x;
            e2.y = c.y - a.y;
            e2.z = c.z - a.z;
            for (u32 j = 0; j < n; j++) {
                Unk_020deacc_Seg& s = (*segs)[j];
                Unk_0206e6c4_58& e = unk_58[j];
                Unk_02069814_Vtx d = Unk_0206daa8_sub(s.unk_00.unk_00, v[tri->unk_00]);
                if (func_01ffa424(&s.unk_00, e1, e2, d, (Unk_0205d438_Hit*)e.unk_2C)) {
                    if (e.unk_2C != 0 && ((s32)e.unk_00 < 0 || h.unk_00 < e.unk_04.unk_00)) {
                        e.unk_00 = k;
                        e.unk_04.unk_00 = h.unk_00;
                        e.unk_04.unk_14.x = nrm[t * 3];
                        e.unk_04.unk_14.y = nrm[t * 3 + 1];
                        e.unk_04.unk_14.z = nrm[t * 3 + 2];
                    }
                    ret = TRUE;
                }
            }
        }
        if (ret) {
            for (u32 l = 0; l < n; l++) {
                Unk_020deacc_Seg& s = (*segs)[l];
                Unk_0206e6c4_58& e = unk_58[l];
                if ((s32)e.unk_00 >= 0) {
                    u32 j = s.unk_1C->size();
                    s.unk_1C->resize(j + 1);
                    Unk_0205d438_Hit& o = (*s.unk_1C)[j];
                    o.unk_00 = e.unk_04.unk_00;
                    o.unk_14 = e.unk_04.unk_14;
                    o.unk_04 = 0;
                    o.unk_08 = s.unk_00.unk_0C;
                    fx32 dist = e.unk_04.unk_00;
                    o.unk_08.x = FX_MulInline(o.unk_08.x, dist);
                    o.unk_08.y = FX_MulInline(o.unk_08.y, dist);
                    o.unk_08.z = FX_MulInline(o.unk_08.z, dist);
                    o.unk_08.x += s.unk_00.unk_00.x;
                    o.unk_08.y += s.unk_00.unk_00.y;
                    o.unk_08.z += s.unk_00.unk_00.z;
                    o.unk_24 = this;
                    if (unk_44.size() == 0) {
                        o.unk_20 = -1;
                    } else {
                        o.unk_20 = m->unk_44[data_020fbe2c[e.unk_00]];
                    }
                }
            }
        }
    }
    data_020fbe2c.clear();
    return ret;
}

#include <nitro/itcm_end.h>
