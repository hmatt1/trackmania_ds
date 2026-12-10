// 0x020774f0..0x0207789c (.text), 0x01ffb7c0..0x01ffc744 (.itcm), 0x020d3cb0..0x020d3d20 (.init), 0x020db624
// (.ctor), 0x020db3f0..0x020db3fc (.rodata), 0x020e06d0..0x020e0724 (.data), 0x020fc118..0x020fc150 (.bss): one
// translation unit, Thumb, then ARM from the ITCM part on (the static initializer and the template copies are ARM).
//
// dsParticleContext (src/unk_020774f0.h) and the particles' drawing (func_01ffb7c0, which the ITCM frame code calls
// with the elVisualParticles to draw). The object's functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_020774f0.h"
#include "unk_0204c114_impl.h"
#include "nns_g3d_glb.h"

extern "C" void func_020548b4(Unk_0204ce98_T<Unk_020f35f0>* p);
extern "C" void func_020548cc(Unk_0204ce98_T<Unk_020f35f0>* p);

extern u8 data_027e049c;  // the mirror flag (the frame code's)

Unk_020fbef4 data_020fc124(0x1c, "dsParticleContext");

dsParticleContext::dsParticleContext(const Unk_020069b8_T<Unk_020f35f0>& k)
    : unk_04(0), unk_08(0), unk_10(0), unk_14(0), unk_18(0), unk_20(0), unk_24(0), unk_28(0) {
    unk_1C = k;
    unk_0C = Table::Single::getInstance()->func_0204c114(k, TRUE);
    func_020775f8(this);
}

static inline s32 Unk_texSize(s32 n) {
    s32 r;
    switch (n) {
    case 8:
        r = 0;
        break;
    case 16:
        r = 1;
        break;
    case 32:
        r = 2;
        break;
    case 64:
        r = 3;
        break;
    case 128:
        r = 4;
        break;
    case 256:
        r = 5;
        break;
    case 512:
        r = 6;
        break;
    }
    return r;
}

extern "C" void func_020775f8(dsParticleContext* c) {
    c->unk_04 = (Unk_02054d08*)(Unk_0204ce98_T<Unk_020f35f0>*)c->unk_0C.p;
    Unk_02054d08* m = c->unk_04;
    if (m != 0 && c->unk_0C.func_isLoaded()) {
        func_020548b4(c->unk_04);
        std::vector<Unk_0203fb84_T<dsTexture> >& v = c->unk_04->unk_14;
        if (v.size() != 0) {
            u32 best = 0;
            s16 w = 0;
            for (int i = 0; i < v.size(); i++) {
                s16 x = v[i]->unk_2C & 0x7ff;
                if (x > w) {
                    w = x;
                    best = i;
                }
            }
            c->unk_08 = v[best];
        }
        if (c->unk_08 == 0) {
            return;
        }
        c->unk_20 = (s16)(c->unk_08->unk_2C & 0x7ff);
        c->unk_24 = (s16)((c->unk_08->unk_2C >> 11) & 0x7ff);
        c->unk_10 = (c->unk_08->unk_28 & 0x1c000000) >> 26;
        switch (c->unk_20) {
        case 8:
            c->unk_14 = 0;
            break;
        case 16:
            c->unk_14 = 1;
            break;
        case 32:
            c->unk_14 = 2;
            break;
        case 64:
            c->unk_14 = 3;
            break;
        case 128:
            c->unk_14 = 4;
            break;
        case 256:
            c->unk_14 = 5;
            break;
        case 512:
            c->unk_14 = 6;
            break;
        }
        switch (c->unk_24) {
        case 8:
            c->unk_18 = 0;
            break;
        case 16:
            c->unk_18 = 1;
            break;
        case 32:
            c->unk_18 = 2;
            break;
        case 64:
            c->unk_18 = 3;
            break;
        case 128:
            c->unk_18 = 4;
            break;
        case 256:
            c->unk_18 = 5;
            break;
        case 512:
            c->unk_18 = 6;
            break;
        }
        c->unk_20 <<= 12;
        c->unk_24 <<= 12;
        c->unk_28 = 1;
        return;
    }
    if (m == 0 || !m->vf6()) {
        c->unk_28 = 1;
    }
}

dsParticleContext::~dsParticleContext() {
    if (unk_04 != 0) {
        func_020548cc(unk_04);
    }
}

// ======== ITCM ========
#include <nitro/itcm_begin.h>
#include <nitro/code32.h>

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi).
static inline int Unk_radToIdx(fx32 rad) {
    BOOL neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

extern "C" BOOL func_01ffc658(dsParticleContext* c, BOOL trns) {
    if (!c->unk_28) {
        func_020775f8(c);
    }
    dsTexture* t = c->unk_08;
    if (t == 0 || c->unk_20 == 0 || c->unk_24 == 0) {
        G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_ST, GX_TEXFLIP_NONE,
                         GX_TEXPLTTCOLOR0_USE, 0);
        return FALSE;
    }
    u32 tex = (t->unk_30 & 0xffff) << 3;
    u32 pltt = (t->unk_34 & 0xffff) << 3;
    G3_TexImageParam((GXTexFmt)c->unk_10, GX_TEXGEN_TEXCOORD, (GXTexSizeS)c->unk_14, (GXTexSizeT)c->unk_18,
                     GX_TEXREPEAT_ST, GX_TEXFLIP_NONE, trns ? GX_TEXPLTTCOLOR0_TRNS : GX_TEXPLTTCOLOR0_USE, tex);
    G3_TexPlttBase(pltt, (GXTexFmt)c->unk_10);
    return TRUE;
}

struct PVec : VecFx32 {
    PVec() {}
    PVec(fx32 x_, fx32 y_, fx32 z_) { x = x_; y = y_; z = z_; }
    PVec operator*(fx32 s) const { return PVec(FX_MUL(x, s), FX_MUL(y, s), FX_MUL(z, s)); }
    PVec operator+(const PVec& b) const { return PVec(x + b.x, y + b.y, z + b.z); }
    PVec operator-(const PVec& b) const { return PVec(x - b.x, y - b.y, z - b.z); }
};
static inline PVec operator*(const VecFx32& a, fx32 s) { return PVec(FX_MUL(a.x, s), FX_MUL(a.y, s), FX_MUL(a.z, s)); }

extern "C" void func_01ffb7c0(u32 frame, MtxFx43* m, std::vector<u32>* v) {
    VecFx32 scale = {FX32_ONE, FX32_ONE, FX32_ONE};
    VecFx32 trans = {0, 0, 0};
    MtxFx43 rot;
    MTX_Identity43(&rot);
    NNS_G3dGlbSetBaseRot((const MtxFx33*)&rot);
    NNS_G3dGlbSetBaseScale(&scale);
    NNS_G3dGlbSetBaseTrans(&trans);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    G3_MtxMode(GX_MTXMODE_TEXTURE);
    G3_Identity();
    G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(FALSE);

    VecFx32 up;
    up.y = FX32_ONE;
    up.x = 0;
    up.z = 0;
    fx32 ax = m->_20;
    fx32 ay = m->_21;
    fx32 az = m->_22;
    MTX_MultVec33(&up, (const MtxFx33*)m, &up);
    VecFx32 r;
    VecFx32 u;
    u.x = up.x;
    u.y = up.y;
    u.z = up.z;
    r.x = -(fx32)(((fx64)ay * up.z - (fx64)az * up.y + 0x800) >> 12);
    r.y = -(fx32)(((fx64)az * up.x - (fx64)ax * up.z + 0x800) >> 12);
    r.z = -(fx32)(((fx64)ax * up.y - (fx64)ay * up.x + 0x800) >> 12);

    u32 alpha = 0xff;
    u8 polyid = 0xff;
    BOOL begun = FALSE;
    std::vector<elVisualParticle*>& pv = *(std::vector<elVisualParticle*>*)v;
    u32 n = pv.size();
    for (u32 i = 0; i < n; i++) {
        elVisualParticle* e;
        dsParticleContext* c;
        u32 np;
        BOOL tex;
        Unk_02077374_P** pp;
        u32 j;
        fx32 s0, s1, t0, t1;
        Unk_02077374_Sys* s;
        e = pv[i];
        s = func_02077374(e);
        if (s != 0 && e->unk_10 && !s->vf4()) {
            c = (dsParticleContext*)e->unk_0C;
            if (c != 0 && c->unk_1C.id != e->unk_14.id) {
                delete c;
                c = 0;
            }
            if (c == 0) {
                c = new dsParticleContext(e->unk_14);
                e->unk_0C = c;
            }
            s->vf0(frame);
            np = s->unk_04.size();
            if (np != 0) {
                G3_MaterialColorDiffAmb(0, 0, FALSE);
                G3_MaterialColorSpecEmi(0, 0, FALSE);
                G3_PushMtx();
                if (data_027e049c) {
                    G3_Translate(-e->unk_1C, e->unk_20, e->unk_24);
                } else {
                    G3_Translate(e->unk_1C, e->unk_20, e->unk_24);
                }
                G3_Scale(e->unk_28, e->unk_2C, e->unk_30);
                tex = func_01ffc658(c, FALSE);
                // REVISIT: the vector's data pointer, read again for every particle through its address.
                pp = (Unk_02077374_P**)&s->unk_04;
                for (j = 0; j < np; j++) {
                    Unk_02077374_P* p = &(*pp)[j];
                    if (p->visible) {
                        s0 = 0;
                        s1 = 0;
                        t0 = 0;
                        t1 = 0;
                        if (tex) {
                            s0 = FX_MUL(p->u0, c->unk_20);
                            t0 = FX_MUL(p->v0, c->unk_24);
                            s1 = FX_MUL(p->u1, c->unk_20);
                            t1 = FX_MUL(p->v1, c->unk_24);
                        }
                        if (alpha != p->alpha || polyid != p->polyid || !begun) {
                            if (begun) {
                                G3_End();
                            }
                            begun = TRUE;
                            alpha = p->alpha;
                            polyid = p->polyid;
                            G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, polyid, alpha, 0);
                            G3_Begin(GX_BEGIN_QUADS);
                        }
                        G3_Color(p->color);
                        PVec A, B;
                        if (p->angle != 0) {
                            fx32 sn = FX_SinIdx(Unk_radToIdx(p->angle));
                            fx32 cs = FX_CosIdx(Unk_radToIdx(p->angle));
                            PVec U = u * p->size;
                            PVec R = r * p->size;
                            A = R * cs - U * sn;
                            B = U * cs + R * sn;
                        } else {
                            A = r * p->size;
                            B = u * p->size;
                        }
                        VecFx32 v0, v1;
                        v0.x = p->x - (A.x >> 1) + (B.x >> 1);
                        v0.y = p->y - (A.y >> 1) + (B.y >> 1);
                        v0.z = p->z - (A.z >> 1) + (B.z >> 1);
                        v1.x = v0.x + A.x;
                        v1.y = v0.y + A.y;
                        v1.z = v0.z + A.z;
                        fx32 x2, y2, z2, x3, y3, z3;
                        if (p->trail) {
                            fx32 dx = p->x - p->px;
                            fx32 dy = p->y - p->py;
                            fx32 dz = p->z - p->pz;
                            fx32 h = p->size >> 1;
                            x3 = dx + FX_MUL(A.x, -h);
                            y3 = dy + FX_MUL(A.y, -h);
                            z3 = dz + FX_MUL(A.z, -h);
                            x2 = dx + FX_MUL(A.x, h);
                            y2 = dy + FX_MUL(A.y, h);
                            z2 = dz + FX_MUL(A.z, h);
                        } else if (p->stretched) {
                            // REVISIT: p->stretch (s16) vs st (fx32) keeps both smull pairs unshared with B.* first.
                            fx32 st = p->stretch;
                            x2 = v1.x - FX_MUL(B.x, p->stretch);
                            y2 = v1.y - FX_MUL(B.y, p->stretch);
                            z2 = v1.z - FX_MUL(B.z, p->stretch);
                            x3 = v0.x - FX_MUL(B.x, st);
                            y3 = v0.y - FX_MUL(B.y, st);
                            z3 = v0.z - FX_MUL(B.z, st);
                        } else {
                            x2 = v1.x - B.x;
                            y2 = v1.y - B.y;
                            z2 = v1.z - B.z;
                            x3 = v0.x - B.x;
                            y3 = v0.y - B.y;
                            z3 = v0.z - B.z;
                        }
                        if (data_027e049c) {
                            v0.x = -v0.x;
                            v1.x = -v1.x;
                            x2 = -x2;
                            x3 = -x3;
                        }
                        if (tex) {
                            G3_TexCoord(s1, t0);
                        }
                        G3_Vtx((fx16)v0.x, (fx16)v0.y, (fx16)v0.z);
                        if (tex) {
                            G3_TexCoord(s0, t0);
                        }
                        G3_Vtx((fx16)v1.x, (fx16)v1.y, (fx16)v1.z);
                        if (tex) {
                            G3_TexCoord(s0, t1);
                        }
                        G3_Vtx((fx16)x2, (fx16)y2, (fx16)z2);
                        if (tex) {
                            G3_TexCoord(s1, t1);
                        }
                        G3_Vtx((fx16)x3, (fx16)y3, (fx16)z3);
                    }
                }
                if (begun) {
                    G3_End();
                }
                G3_PopMtx(1);
                begun = FALSE;
            }
            if (s->vf1()) {
                G3_MaterialColorDiffAmb(0, 0, FALSE);
                G3_MaterialColorSpecEmi(0, 0, FALSE);
                G3_PushMtx();
                if (!s->vf2()) {
                    G3_Translate(e->unk_1C, e->unk_20, e->unk_24);
                    G3_Scale(e->unk_28, e->unk_2C, e->unk_30);
                }
                func_01ffc658(c, TRUE);
                s->vf3(&r, &u);
                G3_PopMtx(1);
            }
        }
    }
}

#include <nitro/itcm_end.h>
