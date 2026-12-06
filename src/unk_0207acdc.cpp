// 0x0207acdc..0x0207bdbc (.text), 0x020e0cf4..0x020e0d54 (.data): one translation unit, Thumb.
//
// Geometry helpers (polygon clipping against a plane, closest point on a triangle) and the box shape Unk_020e0d14
// (segment-box intersection via Liang-Barsky slab clipping).
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_0205d438.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fbe64;

struct Unk_0207b86c_Box {
    VecFx32 unk_00;
    VecFx32 unk_0C;
    VecFx32 unk_18[3];
};

struct Unk_0207acdc_Poly {
    u32 count;
    VecFx32 verts[16];
};

struct Unk_0207acdc_Plane {
    VecFx32 n;
    fx32 d;
};

struct Unk_020e0d14 : Unk_020de978 {
    Unk_020e0d14(const VecFx32* half, u32 mask) : Unk_020de978(half, mask) {}
    virtual ~Unk_020e0d14();
    virtual BOOL vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit);
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fbe64, p, size, size); }
};

static inline fx32 dotFx(const VecFx32& a, const VecFx32& b) {
    return (fx32)(((fx64)a.x * b.x + (fx64)a.y * b.y + (fx64)a.z * b.z) >> 12);
}

extern "C" BOOL func_0207bcb0(fx32 denom, fx32 numer, fx32* t0, fx32* t1, s32 face, s32* hitFace) {
    if (denom > 0) {
        if ((fx64)denom * (*t1) < ((fx64)numer << 12)) {
            return FALSE;
        }
        if ((fx64)denom * (*t0) < ((fx64)numer << 12)) {
            *t0 = ((fx64)numer << 12) / denom;
            *hitFace = face;
        }
        return TRUE;
    } else if (denom < 0) {
        if ((fx64)denom * (*t0) < ((fx64)numer << 12)) {
            return FALSE;
        }
        if ((fx64)denom * (*t1) < ((fx64)numer << 12)) {
            *t1 = ((fx64)numer << 12) / denom;
        }
        return TRUE;
    } else {
        return numer <= 0;
    }
}

extern "C" BOOL func_0207b86c(fx32 t0, fx32 t1, const Unk_0205d438_Seg* seg, const Unk_0207b86c_Box* box,
                              Unk_0205d438_Hit* hit) {
    VecFx32 diff;
    diff.x = seg->unk_00.x - box->unk_00.x;
    diff.y = seg->unk_00.y - box->unk_00.y;
    diff.z = seg->unk_00.z - box->unk_00.z;

    VecFx32 bOrigin;
    bOrigin.z = dotFx(diff, box->unk_18[2]);
    bOrigin.y = dotFx(diff, box->unk_18[1]);
    bOrigin.x = dotFx(diff, box->unk_18[0]);

    VecFx32 dir;
    dir.x = seg->unk_0C.x;
    dir.y = seg->unk_0C.y;
    dir.z = seg->unk_0C.z;

    VecFx32 bDir;
    bDir.z = dotFx(dir, box->unk_18[2]);
    bDir.y = dotFx(dir, box->unk_18[1]);
    bDir.x = dotFx(dir, box->unk_18[0]);

    fx32 saveT0 = t0;
    fx32 saveT1 = t1;
    s32 hitFace = -1;

    if (func_0207bcb0(bDir.x, -bOrigin.x - box->unk_0C.x, &t0, &t1, 0, &hitFace) &&
        func_0207bcb0(-bDir.x, bOrigin.x - box->unk_0C.x, &t0, &t1, 1, &hitFace) &&
        func_0207bcb0(bDir.y, -bOrigin.y - box->unk_0C.y, &t0, &t1, 2, &hitFace) &&
        func_0207bcb0(-bDir.y, bOrigin.y - box->unk_0C.y, &t0, &t1, 3, &hitFace) &&
        func_0207bcb0(bDir.z, -bOrigin.z - box->unk_0C.z, &t0, &t1, 4, &hitFace) &&
        func_0207bcb0(-bDir.z, bOrigin.z - box->unk_0C.z, &t0, &t1, 5, &hitFace)) {
        if (t0 != saveT0 || t1 != saveT1) {
            if (hit != 0) {
                switch (hitFace) {
                case 0:
                    VEC_Set((VecFx32*)&hit->unk_14, -box->unk_18[0].x, -box->unk_18[0].y, -box->unk_18[0].z);
                    break;
                case 1:
                    hit->unk_14.x = box->unk_18[0].x;
                    hit->unk_14.y = box->unk_18[0].y;
                    hit->unk_14.z = box->unk_18[0].z;
                    break;
                case 2:
                    VEC_Set((VecFx32*)&hit->unk_14, -box->unk_18[1].x, -box->unk_18[1].y, -box->unk_18[1].z);
                    break;
                case 3:
                    hit->unk_14.x = box->unk_18[1].x;
                    hit->unk_14.y = box->unk_18[1].y;
                    hit->unk_14.z = box->unk_18[1].z;
                    break;
                case 4:
                    VEC_Set((VecFx32*)&hit->unk_14, -box->unk_18[2].x, -box->unk_18[2].y, -box->unk_18[2].z);
                    break;
                case 5:
                    hit->unk_14.x = box->unk_18[2].x;
                    hit->unk_14.y = box->unk_18[2].y;
                    hit->unk_14.z = box->unk_18[2].z;
                    break;
                }
                hit->unk_04 = 0;
                hit->unk_08 = seg->unk_0C;
                // REVISIT: copying t0 into a non-addressed local avoids reloading t0 after each store
                // (likely an inline vector *= fx32 operator in the original).
                fx32 s = t0;
                hit->unk_08.x = FX_MulInline(hit->unk_08.x, s);
                hit->unk_08.y = FX_MulInline(hit->unk_08.y, s);
                hit->unk_08.z = FX_MulInline(hit->unk_08.z, s);
                hit->unk_08.x += seg->unk_00.x;
                hit->unk_08.y += seg->unk_00.y;
                hit->unk_08.z += seg->unk_00.z;
                hit->unk_00 = t0;
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL Unk_020e0d14::vf0(const Unk_0205d438_Seg* seg, Unk_0205d438_Hit* hit) {
    if (func_0207b86c(0, seg->unk_18, seg, (const Unk_0207b86c_Box*)&unk_50, hit)) {
        if (hit != 0) {
            hit->unk_24 = this;
            hit->unk_20 = unk_44.size() - 1;
        }
        return TRUE;
    }
    return FALSE;
}

Unk_020e0d14::~Unk_020e0d14() {}

struct Unk_0207aed0_Vec : VecFx32 {
    Unk_0207aed0_Vec() {}
    Unk_0207aed0_Vec(fx32 vx, fx32 vy, fx32 vz) {
        x = vx;
        y = vy;
        z = vz;
    }
    Unk_0207aed0_Vec operator-(const Unk_0207aed0_Vec& o) const {
        return Unk_0207aed0_Vec(x - o.x, y - o.y, z - o.z);
    }
    Unk_0207aed0_Vec operator+(const Unk_0207aed0_Vec& o) const {
        return Unk_0207aed0_Vec(x + o.x, y + o.y, z + o.z);
    }
    Unk_0207aed0_Vec operator*(fx32 s) const {
        return Unk_0207aed0_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
    Unk_0207aed0_Vec operator-() const {
        Unk_0207aed0_Vec r;
        r.x = -x;
        r.y = -y;
        r.z = -z;
        return r;
    }
};

static inline void crossVec(const Unk_0207aed0_Vec& a, const Unk_0207aed0_Vec& b, Unk_0207aed0_Vec* out) {
    VEC_CrossProduct(&a, &b, out);
}

extern "C" void func_0207aed0(Unk_0207aed0_Vec* out, const Unk_0207aed0_Vec* tri, const Unk_0207aed0_Vec* p) {
    // REVISIT: declared at the top and computed inline (rather than through a helper returning fx64)
    // so mwcc assigns their stack slots (sp+72..140) before the scalarized vectors (sp+144..188).
    fx64 snom, sdenom, tnom, tdenom, unom, udenom, vc, va, vb;
    Unk_0207aed0_Vec ab = tri[1] - tri[0];
    Unk_0207aed0_Vec ac = tri[2] - tri[0];
    Unk_0207aed0_Vec bc = tri[2] - tri[1];

    Unk_0207aed0_Vec ap = *p - tri[0];
    Unk_0207aed0_Vec bp = *p - tri[1];
    Unk_0207aed0_Vec cp = *p - tri[2];

    snom = (fx64)ap.x * ab.x + (fx64)ap.y * ab.y + (fx64)ap.z * ab.z;
    sdenom = (fx64)bp.x * (-ab.x) + (fx64)bp.y * (-ab.y) + (fx64)bp.z * (-ab.z);
    tnom = (fx64)ap.x * ac.x + (fx64)ap.y * ac.y + (fx64)ap.z * ac.z;
    tdenom = (fx64)cp.x * (-ac.x) + (fx64)cp.y * (-ac.y) + (fx64)cp.z * (-ac.z);

    if (snom <= 0 && tnom <= 0) {
        *out = tri[0];
        return;
    }

    unom = (fx64)bp.x * bc.x + (fx64)bp.y * bc.y + (fx64)bp.z * bc.z;
    udenom = (fx64)cp.x * (-bc.x) + (fx64)cp.y * (-bc.y) + (fx64)cp.z * (-bc.z);

    if (sdenom <= 0 && unom <= 0) {
        *out = tri[1];
        return;
    }
    if (tdenom <= 0 && udenom <= 0) {
        *out = tri[2];
        return;
    }

    Unk_0207aed0_Vec n;
    VEC_CrossProduct(&ab, &ac, &n);

    Unk_0207aed0_Vec c;
    crossVec(-ap, -bp, &c);
    vc = (fx64)n.x * c.x + (fx64)n.y * c.y + (fx64)n.z * c.z;
    if (vc <= 0 && snom >= 0 && sdenom >= 0) {
        *out = ab;
        fx32 s = (fx32)(snom / ((snom + sdenom) >> 12));
        out->x = FX_MulInline(out->x, s);
        out->y = FX_MulInline(out->y, s);
        out->z = FX_MulInline(out->z, s);
        out->x += tri[0].x;
        out->y += tri[0].y;
        out->z += tri[0].z;
        return;
    }

    crossVec(-bp, -cp, &c);
    va = (fx64)n.x * c.x + (fx64)n.y * c.y + (fx64)n.z * c.z;
    if (va <= 0 && unom >= 0 && udenom >= 0) {
        *out = bc;
        fx32 u = (fx32)(unom / ((unom + udenom) >> 12));
        out->x = FX_MulInline(out->x, u);
        out->y = FX_MulInline(out->y, u);
        out->z = FX_MulInline(out->z, u);
        out->x += tri[1].x;
        out->y += tri[1].y;
        out->z += tri[1].z;
        return;
    }

    crossVec(-cp, -ap, &c);
    vb = (fx64)n.x * c.x + (fx64)n.y * c.y + (fx64)n.z * c.z;
    if (vb <= 0 && tnom >= 0 && tdenom >= 0) {
        *out = ac;
        fx32 t = (fx32)(tnom / ((tnom + tdenom) >> 12));
        out->x = FX_MulInline(out->x, t);
        out->y = FX_MulInline(out->y, t);
        out->z = FX_MulInline(out->z, t);
        out->x += tri[0].x;
        out->y += tri[0].y;
        out->z += tri[0].z;
        return;
    }

    fx64 denom = (va + vb + vc) >> 12;
    fx32 u = (fx32)(va / denom);
    fx32 v = (fx32)(vb / denom);
    fx32 w = FX32_ONE - u - v;
    *out = (tri[0] * u + tri[1] * v) + tri[2] * w;
}

extern "C" BOOL func_0207acdc(Unk_0207acdc_Poly* out, const Unk_0207acdc_Poly* in, const Unk_0207acdc_Plane* plane) {
    u32 i = 0;
    out->count = 0;
    u32 prev = in->count - 1;
    for (; i < in->count; i++) {
        const VecFx32* vPrev = &in->verts[prev];
        const VecFx32* vCurr = &in->verts[i];
        fx32 dPrev = dotFx(plane->n, *vPrev) + plane->d;
        fx32 dCurr = dotFx(plane->n, *vCurr) + plane->d;
        if (dPrev >= 0) {
            out->verts[out->count] = *vPrev;
            out->count++;
        }
        if (((dPrev ^ dCurr) & 0x80000000) != 0) {
            // REVISIT: ~(x - 1) and the repeated dPrev sign test match the ROM's subs/mvns abs sequence
            // (likely an abs macro evaluated twice in the original).
            fx64 t = ((fx64)((dPrev & 0x80000000) ? ~(dPrev - 1) : dPrev) << 24) /
                     (((dPrev & 0x80000000) ? ~(dPrev - 1) : dPrev) +
                      ((dCurr & 0x80000000) ? ~(dCurr - 1) : dCurr));
            out->verts[out->count].x = vPrev->x + (fx32)((t * (vCurr->x - vPrev->x)) >> 24);
            out->verts[out->count].y = vPrev->y + (fx32)((t * (vCurr->y - vPrev->y)) >> 24);
            out->verts[out->count].z = vPrev->z + (fx32)((t * (vCurr->z - vPrev->z)) >> 24);
            out->count++;
        }
        prev = i;
    }
    return out->count != 0;
}
