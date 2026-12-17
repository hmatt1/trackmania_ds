// 0x02069814..0x0206daa8 (.text), 0x020df910..0x020dfbe0 (.data), 0x020fbde8 (.bss): one translation unit, Thumb.
//
// CollisionMesh, the objects of the 12th table (CollisionMeshTable, tag GraphicsNames): a collision mesh loaded from
// "graphics/<name>.hzc" (the name without a trailing "_dup"): vertices (unk_14, a copy in unk_20), triangles
// (unk_2C), a material index per triangle (unk_44) and the materials (unk_50: a name and a table of typed values
// parsed from "type(name)=value, ..."), the triangles' normals (unk_E8, and as s16 in unk_F4), and a uniform grid
// (unk_5C: cell counts, origin, sizes) whose cells (unk_C8) list their triangles (unk_BC). The object's functions
// come in the reverse of their order here, then the copies.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>

#include "unk_02046e5c.h"
#include "unk_020dd150.h"
#include "unk_020f5720.h"
#include "unk_020f5728.h"

// The 12th table (its other functions are in the object at 0x0205e334).
// EVIDENCE: its loader (CollisionMeshTable::create) reads "graphics/<name>.hzc". Was Unk_020f57b8.
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)

#include "unk_020df9c0.h"

// The triangle being added to the cells (func_02069ca8 sets it for func_02069be4).
static u32 data_020fbde8;

// The tables' objects' destructor (declared in src/unk_02046e5c.h) and the base's slots, as in src/unk_02055e14.cpp.
template <class Tag>
inline Resource<Tag>::~Resource() {}

template <class Tag>
BOOL FileResource<Tag>::vf1() { return TRUE; }

template <class Tag>
BOOL FileResource<Tag>::vf6() { return unk_10; }

Unk_0203fb84_T<Resource<GraphicsNames> > CollisionMeshTable::create(const NameId<GraphicsNames>& k, BOOL) {
    Unk_0203fb84_T<CollisionMesh> p = new CollisionMesh();
    BOOL ok = p->load(const_cast<NameId<GraphicsNames>&>(k).c_str());
    p->unk_10 = 0;
    if (ok) {
        CollisionMesh* o = p.ptr;
        o->loaded = 1;
        o->vf4();
    }
    return p.ptr;
}

static BOOL func_02069b0c(u32* cell, CollisionMesh* o);

void CollisionMesh::func_0206b83c(const Unk_02069814_Seg* p, std::vector<u32>* out) {
    if (unk_C8 != 0) {
        unk_CC = out;
        Unk_02069814_Vtx e;
        e.x = p->unk_0C.x;
        e.y = p->unk_0C.y;
        e.z = p->unk_0C.z;
        fx32 len = p->unk_18;
        e.x = FX_MulInline(e.x, len);
        e.y = FX_MulInline(e.y, len);
        e.z = FX_MulInline(e.z, len);
        e.x += p->unk_00.x;
        e.y += p->unk_00.y;
        e.z += p->unk_00.z;
        Unk_02069814_Vtx s;
        s.x = p->unk_00.x;
        s.y = p->unk_00.y;
        s.z = p->unk_00.z;
        if (unk_130) {
            MTX_MultVec43(&s, &unk_100, &s);
            MTX_MultVec43(&e, &unk_100, &e);
        }
        Unk_02069814_Vtx a = s;
        a.x -= unk_5C.unk_0C.x;
        a.y -= unk_5C.unk_0C.y;
        a.z -= unk_5C.unk_0C.z;
        a.x = (fx32)((unk_5C.unk_24[0] * a.x + 0x80000000LL) >> 32);
        a.y = (fx32)((unk_5C.unk_24[1] * a.y + 0x80000000LL) >> 32);
        a.z = (fx32)((unk_5C.unk_24[2] * a.z + 0x80000000LL) >> 32);
        // REVISIT: e copied onto itself member by member through a reference, only because the ROM has that copy
        // (ldr/str x, y, z on e's own slot). `e = e` with a member-wise operator= gives the same; the original may
        // have had an inline helper (out, in) called with e twice.
        {
            const Unk_02069814_Vtx& r = e;
            e.x = r.x;
            e.y = r.y;
            e.z = r.z;
        }
        e.x -= unk_5C.unk_0C.x;
        e.y -= unk_5C.unk_0C.y;
        e.z -= unk_5C.unk_0C.z;
        e.x = (fx32)((unk_5C.unk_24[0] * e.x + 0x80000000LL) >> 32);
        e.y = (fx32)((unk_5C.unk_24[1] * e.y + 0x80000000LL) >> 32);
        e.z = (fx32)((unk_5C.unk_24[2] * e.z + 0x80000000LL) >> 32);
        func_01ffc950(&a, &e, func_02069b0c, this);
        return;
    }
    // Without the grid: every triangle.
    // REVISIT: the new size assigned in two statements and the store through begin() only for the ROM's order.
    u32 base = out->size();
    u32 n = unk_2C.size();
    u32 m = base;
    m += n;
    out->resize(m);
    for (u32 i = 0; i < n; i++) {
        out->begin()[base + i] = i;
    }
}

void CollisionMesh::func_0206b73c(const Unk_02069814_Sphere* p, std::vector<u32>* out) {
    if (unk_C8 != 0) {
        Unk_02069814_Vtx lo;
        lo.x = p->unk_00.x;
        lo.y = p->unk_00.y;
        lo.z = p->unk_00.z;
        Unk_02069814_Vtx hi;
        hi.x = p->unk_00.x;
        hi.y = p->unk_00.y;
        hi.z = p->unk_00.z;
        if (unk_130) {
            MTX_MultVec43(&lo, &unk_100, &lo);
            MTX_MultVec43(&hi, &unk_100, &hi);
        }
        lo.x -= p->unk_0C;
        lo.y -= p->unk_0C;
        lo.z -= p->unk_0C;
        hi.x += p->unk_0C;
        hi.y += p->unk_0C;
        hi.z += p->unk_0C;
        func_01ff99c0(this, &lo, &hi, out);
        return;
    }
    // Without the grid: every triangle.
    // REVISIT: the new size assigned in two statements and the store through begin() only for the ROM's order.
    u32 base = out->size();
    u32 n = unk_2C.size();
    u32 m = base;
    m += n;
    out->resize(m);
    for (u32 i = 0; i < n; i++) {
        out->begin()[base + i] = i;
    }
}

// Debug drawing: the grid's lines in the 7x7x7 cells around p, through data_020f5728.
void CollisionMesh::func_0206b42c(const VecFx32* p) {
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    Unk_020f5728* d = data_020f5728;
    d->unk_00.unk_00 = 0;
    d->unk_00.unk_04 = FX32_ONE;
    d->unk_00.unk_08 = FX32_ONE;
    d->unk_00.unk_0C = FX32_ONE;
    // Declared in the ROM's slot order (y0 sp+16, x0 sp+20, gz sp+24, z0 sp+28, x1 sp+32, y1 sp+36).
    s32 y0;
    s32 x0;
    fx32 gx;
    fx32 gy;
    fx32 gz;
    s32 z0;
    s32 x1;
    s32 y1;
    s32 z1;
    VecFx32 lo;
    VecFx32 hi;
    VecFx32 a;
    VecFx32 b;
    gx = p->x;
    gy = p->y;
    gz = p->z;
    gx -= unk_5C.unk_0C.x;
    gy -= unk_5C.unk_0C.y;
    gz -= unk_5C.unk_0C.z;
    gx = (fx32)((unk_5C.unk_24[0] * gx + 0x80000000LL) >> 32);
    gy = (fx32)((unk_5C.unk_24[1] * gy + 0x80000000LL) >> 32);
    gz = (fx32)((unk_5C.unk_24[2] * gz + 0x80000000LL) >> 32);
    x0 = gx >> FX32_SHIFT;
    y0 = gy >> FX32_SHIFT;
    z0 = gz >> FX32_SHIFT;
    x0 -= 3;
    y0 -= 3;
    z0 -= 3;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }
    x1 = x0 + 6;
    y1 = y0 + 6;
    z1 = z0 + 6;
    s32* n = (s32*)unk_5C.unk_00;
    if (x1 > n[0]) {
        x1 = n[0];
    }
    if (y1 > n[1]) {
        y1 = n[1];
    }
    if (z1 > n[2]) {
        z1 = n[2];
    }
    lo.x = (fx32)((unk_5C.unk_3C[0] * (x0 << FX32_SHIFT) + 0x80000000LL) >> 32);
    lo.y = (fx32)((unk_5C.unk_3C[1] * (y0 << FX32_SHIFT) + 0x80000000LL) >> 32);
    lo.z = (fx32)((unk_5C.unk_3C[2] * (z0 << FX32_SHIFT) + 0x80000000LL) >> 32);
    lo.x += unk_5C.unk_0C.x;
    lo.y += unk_5C.unk_0C.y;
    lo.z += unk_5C.unk_0C.z;
    hi.x = (fx32)((unk_5C.unk_3C[0] * (x1 << FX32_SHIFT) + 0x80000000LL) >> 32);
    hi.y = (fx32)((unk_5C.unk_3C[1] * (y1 << FX32_SHIFT) + 0x80000000LL) >> 32);
    hi.z = (fx32)((unk_5C.unk_3C[2] * (z1 << FX32_SHIFT) + 0x80000000LL) >> 32);
    hi.x += unk_5C.unk_0C.x;
    hi.y += unk_5C.unk_0C.y;
    hi.z += unk_5C.unk_0C.z;
    s32* step = unk_5C.unk_54;
    a = lo;
    b = hi;
    a.y = lo.y;
    b.y = lo.y;
    for (; y0 <= y1; y0++) {
        a.x = lo.x;
        b.x = lo.x;
        a.z = lo.z;
        b.z = hi.z;
        for (s32 i = x0; i <= x1; i++) {
            d->func_0205b12c(&a, &b);
            a.x += step[0];
            b.x += step[0];
        }
        b.z = lo.z;
        a.x = lo.x;
        b.x = hi.x;
        for (s32 i = z0; i <= z1; i++) {
            d->func_0205b12c(&a, &b);
            a.z += step[2];
            b.z += step[2];
        }
        a.y += step[1];
        b.y += step[1];
    }
    a.x = lo.x;
    b.x = lo.x;
    a.y = lo.y;
    b.y = hi.y;
    for (; x0 <= x1; x0++) {
        a.z = lo.z;
        b.z = lo.z;
        for (s32 i = z0; i <= z1; i++) {
            d->func_0205b12c(&a, &b);
            a.z += step[2];
            b.z += step[2];
        }
        a.x += step[0];
        b.x += step[0];
    }
}

void CollisionMesh::func_0206b3dc(u32 x, u32 y, u32 z) {
    if (unk_C8 == 0) {
        u32 n = x * y * z;
        unk_C8 = new u16[n];
        memset(unk_C8, -1, n * 2);
        u32 dims[3];
        dims[0] = x;
        dims[1] = y;
        dims[2] = z;
        func_02069ca8(dims);
    }
}

CollisionMesh::CollisionMesh() : unk_C8(0), unk_130(0) {
    MTX_Identity43(&unk_100);
}

CollisionMesh::~CollisionMesh() {
    if (unk_C8 != 0) {
        delete[] unk_C8;
        unk_C8 = 0;
    }
}

#pragma auto_inline off
// REVISIT: the ROM calls these empty functions (from func_0206b07c and func_0206ad28); the pragma stands for
// whatever kept them out of line.
BOOL CollisionMesh::func_0206b10c(u32, u32) { return FALSE; }

void CollisionMesh::func_0206b108() {}
#pragma auto_inline reset

void CollisionMesh::func_0206b07c(u32 x, u32 y, u32 z) {
    func_0206b108();
    func_0206a928();
    if (unk_C8 != 0) {
        delete[] unk_C8;
        unk_C8 = 0;
    }
    unk_BC.clear();
    func_0206b3dc(x, y, z);
}

// REVISIT: the name's copy is a C99 variable-length array (the ROM's sp adjustment with an 8-byte header is mwcc's
// VLA); whether the original turned c99 on for this function or for the whole file is not known.
#pragma c99 on
BOOL CollisionMesh::load(const char* name) {
    u32 len = strlen(name);
    char buf[len + 1];
    memset(buf, 0, len + 1);
    if (strcmp(name + len - 4, "_dup") == 0) {
        len -= 5;
    }
    strncpy(buf, name, len);
    std::string path("graphics/");
    path.append(buf);
    path.append(".hzc");
    Unk_020dd150* f = data_020f5720->vf0(path.c_str(), 1);
    BOOL ret = FALSE;
    u16 hdr[4];
    if (f->vf2() && f->vf3(hdr, 8) && hdr[0] == 0x10c) {
        unk_14.resize(hdr[1]);
        unk_20.reserve(hdr[1]);
        if (f->vf3(&unk_14[0], hdr[1] * sizeof(VecFx32))) {
            unk_2C.resize(hdr[2]);
            if (f->vf3(&unk_2C[0], hdr[2] * sizeof(Unk_02069814_Tri))) {
                func_02069824();
                s32 ncells = 0;
                f->vf3(&ncells, 4);
                if (ncells != 0) {
                    unk_C8 = new u16[ncells];
                    f->vf3(unk_C8, ncells * 2);
                    u32 dims[3];
                    VecFx32 min;
                    VecFx32 size;
                    f->vf3(dims, 0xc);
                    f->vf3(&min, 0xc);
                    f->vf3(&size, 0xc);
                    func_0207ea1c(&unk_5C, dims, &min, &size);
                    u32 nlinks = 0;
                    f->vf3(&nlinks, 4);
                    unk_BC.resize(nlinks);
                    f->vf3(&unk_BC[0], nlinks * 4);
                }
                func_0206a668(hdr, f);
                ret = TRUE;
            }
        }
    }
    delete f;
    return ret;
}
#pragma c99 reset

void CollisionMesh::func_0206ad28(const MtxFx43* m, const MtxFx43* keep) {
    u32 n = unk_14.size();
    for (u32 i = 0; i < n; i++) {
        MTX_MultVec43(&unk_14[i], m, &unk_14[i]);
    }
    func_0206b108();
    func_0206a928();
    MI_CpuCopyFast(keep, &unk_100, sizeof(MtxFx43));
    unk_130 = 1;
}

void CollisionMesh::func_0206abc0(const MtxFx43* m, const MtxFx43* keep) {
    u32 n = unk_14.size();
    if (unk_20.size() != 0) {
        unk_14.clear();
        unk_20.reserve(unk_14.size());  // after the clear: reserves 0 (as the ROM)
        for (int i = 0; i < n; i++) {
            unk_14.push_back(unk_20[i]);
        }
    } else {
        for (int i = 0; i < n; i++) {
            unk_20.push_back(unk_14[i]);
        }
    }
    func_0206ad28(m, keep);
}

void CollisionMesh::func_0206a928() {
    unk_E8.clear();
    unk_F4.clear();
    u32 n = unk_2C.size();
    unk_F4.reserve(n * 3);
    for (u32 i = 0; i < n; i++) {
        Unk_02069814_Tri& t = unk_2C[i];
        Unk_02069814_Vtx a = unk_14[t.unk_00];
        Unk_02069814_Vtx b = unk_14[t.unk_02];
        Unk_02069814_Vtx c = unk_14[t.unk_04];
        Unk_02069814_Vtx ab = b - a;
        Unk_02069814_Vtx ac = c - a;
        Unk_02069814_Vtx nrm;
        VEC_CrossProduct(&ab, &ac, &nrm);
        if (nrm.x == 0 && nrm.y == 0 && nrm.z == 0) {
            nrm.x = 0;
            nrm.y = 0;
            nrm.z = FX32_ONE;
        } else {
            VEC_Normalize(&nrm, &nrm);
        }
        unk_F4.push_back((s16)nrm.x);
        unk_F4.push_back((s16)nrm.y);
        unk_F4.push_back((s16)nrm.z);
    }
}

BOOL CollisionMesh::func_0206a668(const u16* hdr, Unk_020dd150* f) {
    if (hdr[3] != 0) {
        unk_44.resize(hdr[2]);
        if (f->vf3(&unk_44[0], hdr[2] * 2)) {
            std::string name;
            std::string values;
            unk_50.resize(hdr[3]);
            for (u32 i = 0; i < hdr[3]; i++) {
                Unk_02069814_Mat& m = unk_50[i];
                m.unk_04 = new Unk_020dfa24();
                Unk_020dfa24* t = m.unk_04.ptr;
                u16 nlen;
                f->vf3(&nlen, 2);
                name.resize(nlen);
                if (nlen != 0) {
                    f->vf3(&name.at(0), nlen);
                }
                u16 vlen;
                f->vf3(&vlen, 2);
                values.resize(vlen);
                if (vlen != 0) {
                    f->vf3(&values.at(0), vlen);
                }
                m.unk_00.assign(name.c_str());
                func_0206a1c4(t, values.c_str());
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma auto_inline off
// REVISIT: the pragma stands for whatever kept these small functions out of line in the original.
int Unk_020dfa24::func_0206a640(const Unk_02069814_Id& k, const Unk_02069814_Floats& v) {
    u32 n = v.size();
    for (u32 i = 0; i < n; i++) {
        if (v[i].unk_00 == k) {
            return i;
        }
    }
    return -1;
}

static u32 Unk_size(const Unk_02069814_Floats& v) { return v.size(); }
static void Unk_resize(Unk_02069814_Floats& v, u32 n) { v.resize(n); }
static Unk_02069814_Entry<fx32>* Unk_at(Unk_02069814_Floats& v, u32 i) { return &v[i]; }

int Unk_020dfa24::func_0206a5a8(const Unk_02069814_Id& k, const Unk_02069814_Bools& v) {
    u32 n = v.size();
    for (u32 i = 0; i < n; i++) {
        if (v[i].unk_00 == k) {
            return i;
        }
    }
    return -1;
}

static u32 Unk_size(const Unk_02069814_Bools& v) { return v.size(); }
static void Unk_resize(Unk_02069814_Bools& v, u32 n) { v.resize(n); }
static Unk_02069814_Entry<u8>* Unk_at(Unk_02069814_Bools& v, u32 i) { return &v[i]; }

int Unk_020dfa24::func_0206a510(const Unk_02069814_Id& k, const Unk_02069814_Strings& v) {
    u32 n = v.size();
    for (u32 i = 0; i < n; i++) {
        if (v[i].unk_00 == k) {
            return i;
        }
    }
    return -1;
}

static u32 Unk_size(const Unk_02069814_Strings& v) { return v.size(); }
static void Unk_resize(Unk_02069814_Strings& v, u32 n) { v.resize(n); }
static Unk_02069814_Entry<std::string>* Unk_at(Unk_02069814_Strings& v, u32 i) { return &v[i]; }
static void Unk_assign(std::string& s, const char* p) { s = p; }
#pragma auto_inline reset

static inline void Unk_copy(std::string& d, const char* s, u32 n) {
    d.replace(0, n, s, n);
    d.resize(n);
}

void CollisionMesh::func_0206a1c4(Unk_020dfa24* t, const char* str) {
    const char* s = str;
    std::string type;
    std::string name;
    std::string value;
    while (*s != 0) {
        const char* p = strchr(s, '(');
        Unk_copy(type, s, p - s);
        s = p + 1;
        const char* q = strchr(s, ')');
        Unk_copy(name, s, q - s);
        const char* v = q + 2;
        s = strchr(v, ',');
        if (s == 0) {
            s = v + strlen(v);
        }
        Unk_copy(value, v, s - v);
        if (*s != 0) {
            s++;
        }
        if (type.compare("float") == 0) {
            Unk_02069814_Id k(name.c_str());
            fx32 v = (fx32)(atof(value.c_str()) * 4096.0 + 0.5);
            int i = t->func_0206a640(k, t->unk_04);
            if (i < 0) {
                i = Unk_size(t->unk_04);
                Unk_resize(t->unk_04, i + 1);
                Unk_at(t->unk_04, i)->unk_00 = k;
            }
            Unk_at(t->unk_04, i)->unk_04 = v;
        } else if (type.compare("bool") == 0) {
            Unk_02069814_Id k(name.c_str());
            bool b = value.compare("true") == 0;
            int i = t->func_0206a5a8(k, t->unk_10);
            if (i < 0) {
                i = Unk_size(t->unk_10);
                Unk_resize(t->unk_10, i + 1);
                Unk_at(t->unk_10, i)->unk_00 = k;
            }
            Unk_at(t->unk_10, i)->unk_04 = b;
        } else if (type.compare("string") == 0) {
            Unk_02069814_Id k(name.c_str());
            const char* v = value.c_str();
            int i = t->func_0206a510(k, t->unk_1C);
            if (i < 0) {
                i = Unk_size(t->unk_1C);
                Unk_resize(t->unk_1C, i + 1);
                Unk_at(t->unk_1C, i)->unk_00 = k;
            }
            Unk_assign(Unk_at(t->unk_1C, i)->unk_04, v);
        }
    }
}

static BOOL func_02069be4(u32* cell, CollisionMesh* o);

void CollisionMesh::func_02069ca8(const u32* dims) {
    u32 n = unk_14.size();
    Unk_02069814_Vtx min = unk_14[0];
    Unk_02069814_Vtx max = unk_14[0];
    for (u32 i = 1; i < n; i++) {
        VecFx32& v = unk_14[i];
        if (v.x < min.x) {
            min.x = v.x;
        } else if (v.x > max.x) {
            max.x = v.x;
        }
        if (v.y < min.y) {
            min.y = v.y;
        } else if (v.y > max.y) {
            max.y = v.y;
        }
        if (v.z < min.z) {
            min.z = v.z;
        } else if (v.z > max.z) {
            max.z = v.z;
        }
    }
    Unk_02069814_Vtx size = max - min;
    fx64c inv = FX_InvFx64c(0x64000);
    fx32 mx = (fx32)(((fx64)inv * size.x + 0x80000000LL) >> 32);
    fx32 my = (fx32)(((fx64)inv * size.y + 0x80000000LL) >> 32);
    fx32 mz = (fx32)(((fx64)inv * size.z + 0x80000000LL) >> 32);
    min.x -= mx;
    min.y -= my;
    min.z -= mz;
    size.x += mx * 2;
    size.y += my * 2;
    size.z += mz * 2;
    func_0207ea1c(&unk_5C, dims, &min, &size);
    // The vertices in grid space (a cell is FX32_ONE).
    std::vector<Unk_02069814_Vtx> g;
    g.resize(n);
    for (u32 i = 0; i < n; i++) {
        const Unk_02069814_Vtx& s = unk_14[i];
        Unk_02069814_Vtx& p = g[i];
        p = s;
        p.x -= unk_5C.unk_0C.x;
        p.y -= unk_5C.unk_0C.y;
        p.z -= unk_5C.unk_0C.z;
        p.x = (fx32)((unk_5C.unk_24[0] * p.x + 0x80000000LL) >> 32);
        p.y = (fx32)((unk_5C.unk_24[1] * p.y + 0x80000000LL) >> 32);
        p.z = (fx32)((unk_5C.unk_24[2] * p.z + 0x80000000LL) >> 32);
    }
    // Each triangle into the cells of its bounding box that it touches.
    u32 nt = unk_2C.size();
    // REVISIT: the counter set before a guard that repeats the loop's test, only because the ROM tests `t < nt`
    // twice with t already stored; the original's loop shape is not known.
    u32 t = 0;
    if (t < nt)
    for (; t < nt; t++) {
        Unk_02069814_Tri& tr = unk_2C[t];
        data_020fbde8 = t;
        Unk_02069814_Vtx tri[3];
        tri[0] = g[tr.unk_00];
        tri[1] = g[tr.unk_02];
        tri[2] = g[tr.unk_04];
        VecFx32 corner;
        s32 c[3][3];
        c[0][0] = tri[0].x >> FX32_SHIFT;
        c[0][1] = tri[0].y >> FX32_SHIFT;
        c[0][2] = tri[0].z >> FX32_SHIFT;
        c[1][0] = tri[1].x >> FX32_SHIFT;
        c[1][1] = tri[1].y >> FX32_SHIFT;
        c[1][2] = tri[1].z >> FX32_SHIFT;
        c[2][0] = tri[2].x >> FX32_SHIFT;
        c[2][1] = tri[2].y >> FX32_SHIFT;
        c[2][2] = tri[2].z >> FX32_SHIFT;
        u32 x0 = std::min(c[0][0], std::min(c[1][0], c[2][0]));
        u32 y0 = std::min(c[0][1], std::min(c[1][1], c[2][1]));
        u32 z0 = std::min(c[0][2], std::min(c[1][2], c[2][2]));
        u32 x1 = std::max(c[0][0], std::max(c[1][0], c[2][0]));
        u32 y1 = std::max(c[0][1], std::max(c[1][1], c[2][1]));
        u32 z1 = std::max(c[0][2], std::max(c[1][2], c[2][2]));
        for (u32 x = x0; x <= x1; x++) {
            corner.x = (x << FX32_SHIFT) + FX32_HALF;
            for (u32 y = y0; y <= y1; y++) {
                corner.y = (y << FX32_SHIFT) + FX32_HALF;
                for (u32 z = z0; z <= z1; z++) {
                    corner.z = (z << FX32_SHIFT) + FX32_HALF;
                    if (func_02079064(&corner, tri)) {
                        u32 cell[3];
                        cell[0] = x;
                        cell[1] = y;
                        cell[2] = z;
                        func_02069be4(cell, this);
                    }
                }
            }
        }
    }
}

// REVISIT: the ROM calls this from func_02069ca8 (and passes no pointer to it), so something kept it out of line;
// the pragma stands for it.
#pragma auto_inline off
static BOOL func_02069be4(u32* cell, CollisionMesh* o) {
    u16 k = (u16)o->unk_BC.size();
    o->unk_BC.resize(k + 1);
    // REVISIT: the index in separate statements, only so that the compiler does not factor nx out (as the ROM).
    u32 nx = o->unk_5C.unk_00[0];
    u32 c = cell[0];
    u32 i = cell[1] * nx;
    i += cell[2] * (nx * o->unk_5C.unk_00[1]);
    c += i;
    Unk_02069814_Link& l = o->unk_BC[k];
    l.unk_00 = data_020fbde8;
    l.unk_02 = o->unk_C8[c];
    o->unk_C8[c] = k;
    return TRUE;
}
#pragma auto_inline reset

static BOOL func_02069b0c(u32* cell, CollisionMesh* o) {
    u32* d = o->unk_5C.unk_00;
    if (cell[0] < d[0] && cell[1] < d[1] && cell[2] < d[2]) {
        // REVISIT: the cells' pointer moved by the index and the index in separate statements, only for the ROM's
        // order (the pointer read first, nx not factored out).
        u16* cells = o->unk_C8;
        u32 c = cell[0];
        u32 i = cell[1] * o->unk_5C.unk_00[0];
        i += cell[2] * (o->unk_5C.unk_00[0] * o->unk_5C.unk_00[1]);
        c += i;
        cells += c;
        u32 e = *cells;
        u32 n = o->unk_CC->size();
        while (e != 0xffff) {
            Unk_02069814_Link* l = &o->unk_BC[e];
            u32 i;
            for (i = 0; i < n; i++) {
                if (l->unk_00 == (*o->unk_CC)[i]) {
                    break;
                }
            }
            if (i >= n) {
                o->unk_CC->push_back(l->unk_00);
                n++;
            }
            e = l->unk_02;
        }
    }
    return TRUE;
}

void CollisionMesh::func_02069824() {
    u32 n = unk_2C.size();
    unk_E8.reserve(n);
    unk_F4.reserve(n * 3);
    for (u32 i = 0; i < n; i++) {
        Unk_02069814_Tri& t = unk_2C[i];
        Unk_02069814_Vtx a = unk_14[t.unk_00];
        Unk_02069814_Vtx b = unk_14[t.unk_02];
        Unk_02069814_Vtx c = unk_14[t.unk_04];
        Unk_02069814_Vtx ab = b - a;
        Unk_02069814_Vtx ac = c - a;
        Unk_02069814_Vtx nrm;
        VEC_CrossProduct(&ab, &ac, &nrm);
        unk_E8.push_back(nrm);
        if (nrm.x == 0 && nrm.y == 0 && nrm.z == 0) {
            nrm.x = 0;
            nrm.y = 0;
            nrm.z = FX32_ONE;
        } else {
            VEC_Normalize(&nrm, &nrm);
        }
        unk_F4.push_back((s16)nrm.x);
        unk_F4.push_back((s16)nrm.y);
        unk_F4.push_back((s16)nrm.z);
    }
}

void CollisionMesh::vf10() {}

void CollisionMesh::vf4() {}

void CollisionMesh::vf3() {}

void CollisionMesh::vf2() {}

// ======== ITCM (0x01ff99c0 .. 0x01ff9d5c) ========
// The box query: the triangles of the grid's cells that the box lo..hi (taken through unk_100 when unk_130 is set)
// touches, each added to out once. Without the grid, every triangle (as func_0206b73c).
#include <nitro/itcm_begin.h>

// REVISIT: inline wrapper puts resize's inner int2type temporary after push_back's (0x73 vs 0x72), as in the ROM.
static inline void func_01ff99c0_resize(std::vector<u32>* v, u32 m) { v->resize(m); }

extern "C" void func_01ff99c0(CollisionMesh* o, const VecFx32* lo_, const VecFx32* hi_, std::vector<u32>* out) {
    if (o->unk_C8 != 0) {
        Unk_02069814_Vtx lo;
        lo.x = lo_->x;
        lo.y = lo_->y;
        lo.z = lo_->z;
        Unk_02069814_Vtx hi;
        hi.x = hi_->x;
        hi.y = hi_->y;
        hi.z = hi_->z;
        if (o->unk_130) {
            MTX_MultVec43(&lo, &o->unk_100, &lo);
            MTX_MultVec43(&hi, &o->unk_100, &hi);
            if (lo.x > hi.x) {
                fx32 t = lo.x;
                lo.x = hi.x;
                hi.x = t;
            }
            if (lo.y > hi.y) {
                fx32 t = lo.y;
                lo.y = hi.y;
                hi.y = t;
            }
            if (lo.z > hi.z) {
                fx32 t = lo.z;
                lo.z = hi.z;
                hi.z = t;
            }
        }
        Unk_02069814_Vtx a = lo;
        a.x -= o->unk_5C.unk_0C.x;
        a.y -= o->unk_5C.unk_0C.y;
        a.z -= o->unk_5C.unk_0C.z;
        a.x = (fx32)((o->unk_5C.unk_24[0] * a.x + 0x80000000LL) >> 32);
        a.y = (fx32)((o->unk_5C.unk_24[1] * a.y + 0x80000000LL) >> 32);
        a.z = (fx32)((o->unk_5C.unk_24[2] * a.z + 0x80000000LL) >> 32);
        Unk_02069814_Vtx b = hi;
        b.x -= o->unk_5C.unk_0C.x;
        b.y -= o->unk_5C.unk_0C.y;
        b.z -= o->unk_5C.unk_0C.z;
        b.x = (fx32)((o->unk_5C.unk_24[0] * b.x + 0x80000000LL) >> 32);
        b.y = (fx32)((o->unk_5C.unk_24[1] * b.y + 0x80000000LL) >> 32);
        b.z = (fx32)((o->unk_5C.unk_24[2] * b.z + 0x80000000LL) >> 32);
        // The box's cells: c0 the low corner's, c1 the high corner's.
        s32 c0[3];
        s32 c1[3];
        // REVISIT: only c[2] is used (z, the innermost loop's cell); as an array member it gets the ROM's stack slot
        // (after c0 and c1; a scalar comes before a's and b's members). What the original had is not known.
        s32 c[3];
        c0[0] = a.x >> FX32_SHIFT;
        c0[1] = a.y >> FX32_SHIFT;
        c0[2] = a.z >> FX32_SHIFT;
        c1[0] = b.x >> FX32_SHIFT;
        c1[1] = b.y >> FX32_SHIFT;
        c1[2] = b.z >> FX32_SHIFT;
        u32 n = out->size();
        s32* d = (s32*)o->unk_5C.unk_00;
        if (c0[0] < 0) {
            c0[0] = 0;
        }
        if (c0[0] >= d[0]) {
            c0[0] = d[0] - 1;
        }
        if (c0[1] < 0) {
            c0[1] = 0;
        }
        if (c0[1] >= d[1]) {
            c0[1] = d[1] - 1;
        }
        if (c0[2] < 0) {
            c0[2] = 0;
        }
        if (c0[2] >= d[2]) {
            c0[2] = d[2] - 1;
        }
        if (c1[0] < 0) {
            c1[0] = 0;
        }
        if (c1[0] >= d[0]) {
            c1[0] = d[0] - 1;
        }
        if (c1[1] < 0) {
            c1[1] = 0;
        }
        if (c1[1] >= d[1]) {
            c1[1] = d[1] - 1;
        }
        if (c1[2] < 0) {
            c1[2] = 0;
        }
        if (c1[2] >= d[2]) {
            c1[2] = d[2] - 1;
        }
        for (; c0[1] <= c1[1]; c0[1]++) {
            for (s32 x = c0[0]; x <= c1[0]; x++) {
                c[2] = c0[2];
                if (c[2] <= c1[2]) {
                    for (; c[2] <= c1[2]; c[2]++) {
                        u32 nx = o->unk_5C.unk_00[0];
                        u16* cells = o->unk_C8;
                        u32 i = c0[1] * nx;
                        i += c[2] * (nx * o->unk_5C.unk_00[1]);
                        u32 k = x;
                        k += i;
                        cells += k;
                        u32 e = *cells;
                        while (e != 0xffff) {
                            Unk_02069814_Link* l = &o->unk_BC[e];
                            u32 j;
                            for (j = 0; j < n; j++) {
                                if (l->unk_00 == (*out)[j]) {
                                    break;
                                }
                            }
                            if (j >= n) {
                                out->push_back(l->unk_00);
                                n++;
                            }
                            e = l->unk_02;
                        }
                    }
                }
            }
        }
        return;
    }
    // Without the grid: every triangle.
    // REVISIT: the new size assigned in two statements and the store through begin() only for the ROM's order (as in
    // func_0206b73c).
    u32 base = out->size();
    u32 n = o->unk_2C.size();
    u32 m = base;
    m += n;
    func_01ff99c0_resize(out, m);
    for (u32 i = 0; i < n; i++) {
        out->begin()[base + i] = i;
    }
}

#include <nitro/itcm_end.h>
