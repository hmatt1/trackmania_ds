// 0x020774f0..0x0207789c (.text), 0x01ffb7c0..0x01ffc744 (.itcm), 0x020d3cb0..0x020d3d20 (.init), 0x020db624
// (.ctor), 0x020db3f0..0x020db3fc (.rodata), 0x020e06d0..0x020e0724 (.data), 0x020fc118..0x020fc150 (.bss): one
// translation unit, Thumb, then ARM from the ITCM part on (the static initializer and the template copies are ARM).
//
// ParticleContext (src/unk_020774f0.h) and the particles' drawing (drawVisualParticles, which the ITCM frame code calls
// with the VisualParticles to draw). The object's functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_020774f0.h"
#include "unk_0204c114_impl.h"
#include "nns_g3d_glb.h"

extern "C" void modelAcquireTextures(Resource<GraphicsNames>* self);
extern "C" void modelReleaseTextures(Resource<GraphicsNames>* self);

extern u8 data_027e049c;  // the mirror flag (the frame code's)

// EVIDENCE: the pool of ParticleContext, named "dsParticleContext" here. Was data_020fc124.
ObjectPool particleContextPool(0x1c, "dsParticleContext");

ParticleContext::ParticleContext(const NameId<GraphicsNames>& modelName_)
    : model(0), texture(0), texFormat(0), texSizeS(0), texSizeT(0), width(0), height(0), textureFound(0) {
    modelName = modelName_;
    modelHandle = Table::Single::getInstance()->get(modelName_, TRUE);
    particleContextFindTexture(this);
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

// EVIDENCE: takes the context's model when loaded and finds its widest bound texture, its format and size (unk_08,
//   unk_10..unk_24), then sets unk_28. Was func_020775f8.
extern "C" void particleContextFindTexture(ParticleContext* self) {
    self->model = (Model*)(Resource<GraphicsNames>*)self->modelHandle.p;
    Model* model = self->model;
    if (model != 0 && self->modelHandle.isLoaded()) {
        modelAcquireTextures(self->model);
        std::vector<RefPtr<Texture> >& textures = self->model->textures;
        if (textures.size() != 0) {
            u32 best = 0;
            s16 w = 0;
            for (int i = 0; i < textures.size(); i++) {
                s16 x = textures[i]->extraParam & 0x7ff;
                if (x > w) {
                    w = x;
                    best = i;
                }
            }
            self->texture = textures[best];
        }
        if (self->texture == 0) {
            return;
        }
        self->width = (s16)(self->texture->extraParam & 0x7ff);
        self->height = (s16)((self->texture->extraParam >> 11) & 0x7ff);
        self->texFormat = (self->texture->texImageParam & 0x1c000000) >> 26;
        switch (self->width) {
        case 8:
            self->texSizeS = 0;
            break;
        case 16:
            self->texSizeS = 1;
            break;
        case 32:
            self->texSizeS = 2;
            break;
        case 64:
            self->texSizeS = 3;
            break;
        case 128:
            self->texSizeS = 4;
            break;
        case 256:
            self->texSizeS = 5;
            break;
        case 512:
            self->texSizeS = 6;
            break;
        }
        switch (self->height) {
        case 8:
            self->texSizeT = 0;
            break;
        case 16:
            self->texSizeT = 1;
            break;
        case 32:
            self->texSizeT = 2;
            break;
        case 64:
            self->texSizeT = 3;
            break;
        case 128:
            self->texSizeT = 4;
            break;
        case 256:
            self->texSizeT = 5;
            break;
        case 512:
            self->texSizeT = 6;
            break;
        }
        self->width <<= 12;
        self->height <<= 12;
        self->textureFound = 1;
        return;
    }
    if (model == 0 || !model->isLoading()) {
        self->textureFound = 1;
    }
}

ParticleContext::~ParticleContext() {
    if (model != 0) {
        modelReleaseTextures(model);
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

// EVIDENCE: G3_TexImageParam/G3_TexPlttBase with the context's texture (or no texture, returning FALSE). Was
//   func_01ffc658.
extern "C" BOOL particleContextBindTexture(ParticleContext* self, BOOL trns) {
    if (!self->textureFound) {
        particleContextFindTexture(self);
    }
    Texture* texture = self->texture;
    if (texture == 0 || self->width == 0 || self->height == 0) {
        G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_ST, GX_TEXFLIP_NONE,
                         GX_TEXPLTTCOLOR0_USE, 0);
        return FALSE;
    }
    u32 tex = (texture->texVramKey & 0xffff) << 3;
    u32 pltt = (texture->plttVramKey & 0xffff) << 3;
    G3_TexImageParam((GXTexFmt)self->texFormat, GX_TEXGEN_TEXCOORD, (GXTexSizeS)self->texSizeS, (GXTexSizeT)self->texSizeT,
                     GX_TEXREPEAT_ST, GX_TEXFLIP_NONE, trns ? GX_TEXPLTTCOLOR0_TRNS : GX_TEXPLTTCOLOR0_USE, tex);
    G3_TexPlttBase(pltt, (GXTexFmt)self->texFormat);
    return TRUE;
}

// The particle quads' vector.
// REVISIT: not the game's vector (FxVec3, src/unk_020567e0.h): this class's + and - are members, and as free
// functions (on it or on VecFx32, as FxVec3 has them) the quad corners' code below changes (2026-12-17); its
// FX_MUL scale and the copies build the same as FxVec3's. Whether the original had such a class is not known.
struct PVec : VecFx32 {
    PVec() {}
    PVec(fx32 x_, fx32 y_, fx32 z_) { x = x_; y = y_; z = z_; }
    PVec operator*(fx32 s) const { return PVec(FX_MUL(x, s), FX_MUL(y, s), FX_MUL(z, s)); }
    PVec operator+(const PVec& b) const { return PVec(x + b.x, y + b.y, z + b.z); }
    PVec operator-(const PVec& b) const { return PVec(x - b.x, y - b.y, z - b.z); }
};
static inline PVec operator*(const VecFx32& a, fx32 s) { return PVec(FX_MUL(a.x, s), FX_MUL(a.y, s), FX_MUL(a.z, s)); }

// EVIDENCE: the frame code (src/unk_02046e5c.cpp) calls it with the VisualParticles (layer elements of type 4) to
//   draw: for each, the system's particles as camera-facing quads, then its own draw. Was func_01ffb7c0.
extern "C" void drawVisualParticles(u32 frame, MtxFx43* cameraMatrix, std::vector<u32>* particles) {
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
    fx32 ax = cameraMatrix->_20;
    fx32 ay = cameraMatrix->_21;
    fx32 az = cameraMatrix->_22;
    MTX_MultVec33(&up, (const MtxFx33*)cameraMatrix, &up);
    VecFx32 right;
    VecFx32 u;
    u.x = up.x;
    u.y = up.y;
    u.z = up.z;
    right.x = -(fx32)(((fx64)ay * up.z - (fx64)az * up.y + 0x800) >> 12);
    right.y = -(fx32)(((fx64)az * up.x - (fx64)ax * up.z + 0x800) >> 12);
    right.z = -(fx32)(((fx64)ax * up.y - (fx64)ay * up.x + 0x800) >> 12);

    u32 alpha = 0xff;
    u8 polyid = 0xff;
    BOOL begun = FALSE;
    std::vector<VisualParticle*>& pv = *(std::vector<VisualParticle*>*)particles;
    u32 n = pv.size();
    for (u32 i = 0; i < n; i++) {
        VisualParticle* element;
        ParticleContext* context;
        u32 np;
        BOOL tex;
        Particle** pp;
        u32 j;
        fx32 s0, s1, t0, t1;
        ParticleSystem* system;
        element = pv[i];
        system = visualParticleGetSystem(element);
        if (system != 0 && element->visible && !system->isHidden()) {
            context = (ParticleContext*)element->context;
            if (context != 0 && context->modelName.id != element->textureName.id) {
                delete context;
                context = 0;
            }
            if (context == 0) {
                context = new ParticleContext(element->textureName);
                element->context = context;
            }
            system->update(frame);
            np = system->particles.size();
            if (np != 0) {
                G3_MaterialColorDiffAmb(0, 0, FALSE);
                G3_MaterialColorSpecEmi(0, 0, FALSE);
                G3_PushMtx();
                if (data_027e049c) {
                    G3_Translate(-element->posX, element->posY, element->posZ);
                } else {
                    G3_Translate(element->posX, element->posY, element->posZ);
                }
                G3_Scale(element->scaleX, element->scaleY, element->scaleZ);
                tex = particleContextBindTexture(context, FALSE);
                // REVISIT: the vector's data pointer, read again for every particle through its address.
                pp = (Particle**)&system->particles;
                for (j = 0; j < np; j++) {
                    Particle* particle = &(*pp)[j];
                    if (particle->visible) {
                        s0 = 0;
                        s1 = 0;
                        t0 = 0;
                        t1 = 0;
                        if (tex) {
                            s0 = FX_MUL(particle->u0, context->width);
                            t0 = FX_MUL(particle->v0, context->height);
                            s1 = FX_MUL(particle->u1, context->width);
                            t1 = FX_MUL(particle->v1, context->height);
                        }
                        if (alpha != particle->alpha || polyid != particle->polyid || !begun) {
                            if (begun) {
                                G3_End();
                            }
                            begun = TRUE;
                            alpha = particle->alpha;
                            polyid = particle->polyid;
                            G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, polyid, alpha, 0);
                            G3_Begin(GX_BEGIN_QUADS);
                        }
                        G3_Color(particle->color);
                        PVec A, B;
                        if (particle->angle != 0) {
                            fx32 sn = FX_SinIdx(Unk_radToIdx(particle->angle));
                            fx32 cs = FX_CosIdx(Unk_radToIdx(particle->angle));
                            PVec U = u * particle->size;
                            PVec R = right * particle->size;
                            A = R * cs - U * sn;
                            B = U * cs + R * sn;
                        } else {
                            A = right * particle->size;
                            B = u * particle->size;
                        }
                        VecFx32 v0, v1;
                        v0.x = particle->x - (A.x >> 1) + (B.x >> 1);
                        v0.y = particle->y - (A.y >> 1) + (B.y >> 1);
                        v0.z = particle->z - (A.z >> 1) + (B.z >> 1);
                        v1.x = v0.x + A.x;
                        v1.y = v0.y + A.y;
                        v1.z = v0.z + A.z;
                        fx32 x2, y2, z2, x3, y3, z3;
                        if (particle->trail) {
                            fx32 dx = particle->x - particle->px;
                            fx32 dy = particle->y - particle->py;
                            fx32 dz = particle->z - particle->pz;
                            fx32 halfSize = particle->size >> 1;
                            x3 = dx + FX_MUL(A.x, -halfSize);
                            y3 = dy + FX_MUL(A.y, -halfSize);
                            z3 = dz + FX_MUL(A.z, -halfSize);
                            x2 = dx + FX_MUL(A.x, halfSize);
                            y2 = dy + FX_MUL(A.y, halfSize);
                            z2 = dz + FX_MUL(A.z, halfSize);
                        } else if (particle->stretched) {
                            // REVISIT: p->stretch (s16) vs st (fx32) keeps both smull pairs unshared with B.* first.
                            fx32 st = particle->stretch;
                            x2 = v1.x - FX_MUL(B.x, particle->stretch);
                            y2 = v1.y - FX_MUL(B.y, particle->stretch);
                            z2 = v1.z - FX_MUL(B.z, particle->stretch);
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
            if (system->hasCustomDraw()) {
                G3_MaterialColorDiffAmb(0, 0, FALSE);
                G3_MaterialColorSpecEmi(0, 0, FALSE);
                G3_PushMtx();
                if (!system->setupOwnMatrix()) {
                    G3_Translate(element->posX, element->posY, element->posZ);
                    G3_Scale(element->scaleX, element->scaleY, element->scaleZ);
                }
                particleContextBindTexture(context, TRUE);
                system->draw(&right, &u);
                G3_PopMtx(1);
            }
        }
    }
}

#include <nitro/itcm_end.h>
