// 0x0205e334..0x02060598 (.text), 0x020d3860..0x020d3880 (.init), 0x020db5f8 (.ctor), 0x020deacc..0x020decf8
// (.data), 0x020f5734..0x020f57bc (.bss): one translation unit, Thumb.
//
// Unk_020deacc (src/unk_0205e334.h), the object behind 0x020f57b4 (Unk_020dec44_T<Unk_020debe8>::s_instance): the
// shapes of src/unk_0205d438.h made in their pools (vf2..vf6), tested in pairs by type through data_020f5734 (vf7,
// vf12), against segments (vf8, and vf10/vf11 for the segments of a frame) and drawn through data_020f5728 (vf17). The
// object's functions come in the reverse of their order here, after the copies of the inline functions its vtable
// needs.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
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

// The pair tests NitroMain's object sets (another object's functions).
extern "C" BOOL func_02079450(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit, u8 swap);
extern "C" BOOL func_0207c090(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit, u8 swap);
extern "C" BOOL func_020791c0(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit, u8 swap);
extern "C" void func_0206daa8(Unk_0206e6c4* p, u32 a, u32 b, u32 c);

// The shapes' pools (their files define them).
extern "C" Unk_020fbef4 data_020fbe38;
extern "C" Unk_020fbef4 data_020fbe64;
extern "C" Unk_020fbef4 data_020fbe90;
extern "C" Unk_020fbef4 data_020fbebc;
extern "C" std::vector<u32> data_020fbe2c;


Unk_020f5734 data_020f5734[4][4];

// ---- the shapes made here: a plane, a sphere (vtables 0x020deb28, 0x020deb88) and a box (another object's) ----

// REVISIT: the sphere's class is defined before the plane's, and both destructors inline in the class, only for
// the ROM's order: their destructor copies (0x0205f4ac..) come sphere then plane, after the interface's, and the
// thunks (0x020604a8..) likewise. With out-of-class destructors they came after the interface's in the other order.
struct Unk_020deb88 : Unk_020de8f8 {
    Unk_020deb88(fx32 r, u32 mask) : Unk_020de8f8(r, mask) {}
    virtual ~Unk_020deb88() {}
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fbe38, p, size, size); }
};

struct Unk_020deb28 : Unk_020de8b8 {
    Unk_020deb28(const VecFx32* n, fx32 d, u32 mask, s32 v) : Unk_020de8b8(n, d, mask, v) {}
    virtual ~Unk_020deb28() {}
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fbe90, p, size, size); }
};

struct Unk_020e0d14 : Unk_020de978 {
    Unk_020e0d14(const VecFx32* half, u32 mask) : Unk_020de978(half, mask) {}
    virtual ~Unk_020e0d14();
    virtual BOOL vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit);
};


// ---- Unk_020deacc ----

Unk_020deacc::Unk_020deacc() : unk_3C(0), unk_40(0) {
    memset(data_020f5734, 0, sizeof(data_020f5734));
    data_020f5734[0][0].unk_00 = func_02079450;
    data_020f5734[0][0].unk_04 = 0;
    data_020f5734[0][1].unk_00 = func_0207c090;
    data_020f5734[0][1].unk_04 = 0;
    data_020f5734[0][2].unk_00 = func_020791c0;
    data_020f5734[0][2].unk_04 = 0;
    func_0207a6e4(&data_020fbebc, func_0207a784(&data_020fbebc, 0x2a0, 0x2a0), 0x2a0, 0x2a0);
    func_0207a6e4(&data_020fbe64, func_0207a784(&data_020fbe64, 0x94, 0x94), 0x94, 0x94);
    func_0207a6e4(&data_020fbe38, func_0207a784(&data_020fbe38, 0x68, 0x68), 0x68, 0x68);
    func_0207a6e4(&data_020fbe90, func_0207a784(&data_020fbe90, 0x6c, 0x6c), 0x6c, 0x6c);
    data_020fbe2c.reserve(0x100);
    unk_04.reserve(0x40);
    unk_10.reserve(0x10);
    CollisionMeshResourceTable::reserve(0x180);
}

Unk_020deacc::~Unk_020deacc() {}

Unk_020de838* Unk_020deacc::vf2(fx32 r, u32 mask) {
    return new (data_020fbe38) Unk_020deb88(r, mask);
}

Unk_020de838* Unk_020deacc::vf3(const VecFx32* half, u32 mask) {
    return new (data_020fbe64) Unk_020e0d14(half, mask);
}

Unk_020de838* Unk_020deacc::vf4(const VecFx32* n, fx32 d, u32 mask, s32 v) {
    return new (data_020fbe90) Unk_020deb28(n, d, mask, v);
}

Unk_020de838* Unk_020deacc::vf5(const NameId<GraphicsNames>& k, u32 v) {
    return new (data_020fbebc) Unk_0206e6c4(k, v);
}

Unk_020de838* Unk_020deacc::vf6(const NameId<GraphicsNames>& k, u32 a, u32 b, u32 c, u32 v) {
    Unk_0206e6c4* p = new (data_020fbebc) Unk_0206e6c4(k, v);
    func_0206daa8(p, a, b, c);
    return p;
}

// REVISIT: the shapes' type (Unk_020de838::unk_04) is declared volatile only for this function: read volatile, the
// two types are loaded at their statements, before the table's address, as in the ROM, and that register pressure
// gives the ROM's allocation (b moved to r5, hit to r2 at entry). With plain reads the loads are sunk into the
// index and hit stays in r3 (27 rows); about 570 other shapes (two-dimensional and flat indexings, row pointers,
// dummy assignments, pragmas) gave 6 to 33 rows.
// Reading only this function's two loads through `*(volatile u32*)&` gives the same code.
static inline BOOL Unk_0205e334_test(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit) {
    u32 ta = a->unk_04;
    u32 tb = b->unk_04;
    Unk_020f5734* e = &data_020f5734[ta][tb];
    if (e->unk_00 != 0) {
        bool n = e->unk_04 == 0;
        Unk_020de838* p = n ? a : b;
        Unk_020de838* q = n ? b : a;
        if (e->unk_00(p, q, hit, e->unk_04)) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Unk_020deacc::vf7(Unk_020de838* a, Unk_020de838* b, Unk_0205d438_Hit* hit) {
    return Unk_0205e334_test(a, b, hit);
}

BOOL Unk_020deacc::vf8(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits, u32 mask, u32 exclude) {
    u32 n = unk_04.size();
    if (n != 0) {
        Unk_0203fb84_T<Unk_020de838>* p = &unk_04[0];
        BOOL ret = FALSE;
        Unk_0205d438_Hit h;
        Unk_0205d438_Hit* ph = hits != 0 ? &h : 0;
        for (int i = n - 1; i >= 0; i--) {
            Unk_020de838* s = p[i].ptr;
            if ((s->unk_08 & mask) != 0 && (s->unk_08 & exclude) == 0 && s->vf0(seg, ph)) {
                if (ph != 0) {
                    hits->push_back(h);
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

void Unk_020deacc::vf9(u32 mask, u32 exclude) {
    unk_1C = mask;
    unk_20 = exclude;
}

void Unk_020deacc::vf10(const Unk_0205d438_Seg* seg, std::vector<Unk_0205d438_Hit>* hits) {
    u32 n = unk_10.size();
    unk_10.resize(n + 1);
    Unk_020deacc_Seg& e = unk_10[n];
    e.unk_00 = *seg;
    e.unk_1C = hits;
    if (n != 0) {
        if (unk_24.x > seg->unk_00.x) {
            unk_24.x = seg->unk_00.x;
        } else if (unk_30.x < seg->unk_00.x) {
            unk_30.x = seg->unk_00.x;
        }
        if (unk_24.y > seg->unk_00.y) {
            unk_24.y = seg->unk_00.y;
        } else if (unk_30.y < seg->unk_00.y) {
            unk_30.y = seg->unk_00.y;
        }
        if (unk_24.z > seg->unk_00.z) {
            unk_24.z = seg->unk_00.z;
        } else if (unk_30.z < seg->unk_00.z) {
            unk_30.z = seg->unk_00.z;
        }
    } else {
        unk_24.x = seg->unk_00.x;
        unk_24.y = seg->unk_00.y;
        unk_24.z = seg->unk_00.z;
        unk_30.x = seg->unk_00.x;
        unk_30.y = seg->unk_00.y;
        unk_30.z = seg->unk_00.z;
    }
    VecFx32 w;
    w.x = seg->unk_0C.x;
    w.y = seg->unk_0C.y;
    w.z = seg->unk_0C.z;
    w.x = FX_MulInline(w.x, seg->unk_18);
    w.y = FX_MulInline(w.y, seg->unk_18);
    w.z = FX_MulInline(w.z, seg->unk_18);
    w.x += seg->unk_00.x;
    w.y += seg->unk_00.y;
    w.z += seg->unk_00.z;
    fx32 x = w.x;
    fx32 y = w.y;
    fx32 z = w.z;
    if (unk_24.x > x) {
        unk_24.x = x;
    } else if (unk_30.x < x) {
        unk_30.x = x;
    }
    if (unk_24.y > y) {
        unk_24.y = y;
    } else if (unk_30.y < y) {
        unk_30.y = y;
    }
    if (unk_24.z > z) {
        unk_24.z = z;
    } else if (unk_30.z < z) {
        unk_30.z = z;
    }
}

BOOL Unk_020deacc::vf11() {
    BOOL ret = FALSE;
    u32 n = unk_10.size();
    u32 m = unk_04.size();
    if (m != 0 && n != 0) {
        Unk_0203fb84_T<Unk_020de838>* p = &unk_04[0];
        Unk_0205d438_Hit h;
        for (int i = m - 1; i >= 0; i--) {
            Unk_020de838* s = p[i].ptr;
            if ((s->unk_08 & unk_1C) != 0 && (s->unk_08 & unk_20) == 0) {
                if (s->unk_04 == 2) {
                    if (((Unk_0206e6c4*)s)->vf9(&unk_10, &unk_24, &unk_30)) {
                        ret = TRUE;
                    }
                } else {
                    for (u32 j = 0; j < n; j++) {
                        Unk_020deacc_Seg& e = unk_10[j];
                        Unk_0205d438_Hit* ph = e.unk_1C != 0 ? &h : 0;
                        if (s->vf0(&e.unk_00, ph)) {
                            if (ph != 0) {
                                e.unk_1C->push_back(h);
                            }
                            ret = TRUE;
                        }
                    }
                }
            }
        }
    }
    unk_10.clear();
    return ret;
}

BOOL Unk_020deacc::vf12(Unk_020de838* s, Unk_0205d438_Hit* hit, u32 mask, u32 exclude) {
    u32 n = unk_04.size();
    if (n != 0) {
    Unk_0203fb84_T<Unk_020de838>* p = &unk_04[0];
    BOOL ret = FALSE;
    u32 t = s->unk_04;
    u32 i;
    for (i = 0; i < n; i++) {
        Unk_020de838* o = p->ptr;
        if ((o->unk_08 & mask) != 0 && (o->unk_08 & exclude) == 0 && s != o) {
            Unk_020f5734& e = data_020f5734[t][o->unk_04];
            if (e.unk_00 != 0) {
                bool b = e.unk_04 == 0;
                Unk_020de838* x = b ? s : o;
                Unk_020de838* y = b ? o : s;
                if (e.unk_00(x, y, hit, e.unk_04)) {
                    if (hit != 0) {
                        ret = TRUE;
                    } else {
                        return TRUE;
                    }
                }
            }
        }
        p++;
    }
    return ret;
    }
    return FALSE;
}

void Unk_020deacc::vf13(Unk_020de838* s) {
    unk_04.push_back(s);
}

void Unk_020deacc::vf14(Unk_020de838* s) {
    u32 n = unk_04.size();
    if (n == 0) {
        return;
    }
    Unk_0203fb84_T<Unk_020de838>* p = &unk_04[0];
    for (u32 i = 0; i < n; i++) {
        if (p[i].ptr == s) {
            u32 last = n - 1;
            if (i < last) {
                p[i] = p[last];
            }
            unk_04.resize(n - 1);
            return;
        }
    }
}

void Unk_020deacc::vf15() {
    unk_04.clear();
    CollisionMeshResourceTable::releaseAll();
    CollisionMeshResourceTable* t = CollisionMeshResourceTable::Single::getInstance();
    // REVISIT: an empty walk of the table's list: the ROM's loop has no body left (a debug print compiled out?).
    for (std::list<Unk_020f3614_0C>::iterator it = t->loadedList.begin(); it != t->loadedList.end(); ++it) {
    }
}

void Unk_020deacc::vf16() {
    CollisionMeshResourceTable::releaseAll();
}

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

void Unk_020deacc::vf17(u32 a, u32 b) {
    u32 i;
    Unk_020f5728* d;
    // REVISIT: the rows' values as scalars declared up here (not in their case) only for the ROM's stack slots.
    fx32 y0, z0, y2, z2;
    fx32 x0, x2;
    u32 n = unk_04.size();
    if (data_020f5728 == 0) {
        data_020f5728 = new Unk_020f5728();
    }
    d = data_020f5728;
    for (i = 0; i < n; i++) {
        Unk_020de838* s = unk_04[i].ptr;
        d->unk_00 = Unk_020f5728_Col();
        switch (s->unk_04) {
        case 0: {
            const VecFx32* c = &((Unk_020de8f8*)s)->unk_50;
            d->func_0205afc0(c, ((const fx32*)c)[3]);
            break;
        }
        case 1: {
            Unk_020de978* p = (Unk_020de978*)s;
            const VecFx32* c = &p->unk_50;
            MtxFx43 m;
            z0 = -c[2].z;
            y0 = -c[2].y;
            // REVISIT: x0/x2 assigned twice (copy, then negate) only so the negation is computed at its statement,
            // before the half size is loaded, as in the ROM; `x0 = -c[2].x` folds it into the product.
            x0 = c[2].x;
            x0 = -x0;
            {
                fx32 w = c[1].x * 2;
                m._00 = FX_MUL(x0, w);
                m._01 = FX_MUL(y0, w);
                m._02 = FX_MUL(z0, w);
            }
            {
                fx32 w = c[1].y * 2;
                Unk_0205e334_row(&m._10, FX_MUL(c[3].x, w), FX_MUL(c[3].y, w), FX_MUL(c[3].z, w));
            }
            z2 = -c[4].z;
            y2 = -c[4].y;
            x2 = c[4].x;
            x2 = -x2;
            {
                fx32 w = c[1].z * 2;
                m._20 = FX_MUL(x2, w);
                m._21 = FX_MUL(y2, w);
                m._22 = FX_MUL(z2, w);
            }
            m._30 = c->x;
            m._31 = c->y;
            m._32 = c->z;
            d->func_0205af28(&m);
            break;
        }
        case 2:
            ((Unk_020dea38*)s)->vf8(a, b);
            break;
        }
    }
}
