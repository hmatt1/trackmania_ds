// 0x0207c090..0x0207cce0 (.text): one translation unit, Thumb.
// Sphere-vs-OBB collision test (data_020f5734[0][1].unk_00 in src/unk_0205e334.cpp).
// The object's functions come in the reverse of their order here.
// The type and field names below (sphere, box, centre, radius, half size, axes, depth) are read from the
// arithmetic only: a point is moved into a frame of three axes, its absolute coordinates are compared with
// three extents, and a squared distance with a squared radius. No string or caller names them.
#include <nitro.h>
#include <stdlib.h>
#include <vector>

#include "unk_0205d438.h"

struct Vec3 {
    fx32 x;
    fx32 y;
    fx32 z;
    fx32& operator[](int i) { return (&x)[i]; }
    const fx32& operator[](int i) const { return (&x)[i]; }
};

struct SphereGeom {
    Unk_0205d438_Vec center;
    fx32 radius;
};

struct BoxGeom {
    VecFx32 center;
    VecFx32 halfSize;
    VecFx32 axes[3];
};

struct SphereBoxCtx {
    const BoxGeom* box;
    const SphereGeom* sphere;
    Unk_0205d438_Hit* hit;
    u32 axis0;
    u32 axis1;
    VecFx32 negCenter;
    VecFx32 absCenter;
    fx32 depth;
};

static inline fx32& vecElem(VecFx32& v, u32 i) {
    return (&v.x)[i];
}

static inline const fx32& vecElem(const VecFx32& v, u32 i) {
    return (&v.x)[i];
}

static inline fx32& vecElem(Unk_0205d438_Vec& v, u32 i) {
    return (&v.x)[i];
}

static inline const fx32& vecElem(const Unk_0205d438_Vec& v, u32 i) {
    return (&v.x)[i];
}

static inline void setHitPos(const SphereGeom* s, const Unk_0205d438_Vec* n, Unk_0205d438_Hit* hit, fx32 offset) {
    fx64 d = offset;
    fx32 oz = s->center.z - (fx32)((n->z * d + 0x800) >> 12);
    fx32 oy = s->center.y - (fx32)((n->y * d + 0x800) >> 12);
    fx32 ox = s->center.x - (fx32)((n->x * d + 0x800) >> 12);
    VEC_Set((VecFx32*)&hit->unk_08, ox, oy, oz);
}

extern "C" BOOL func_0207cc00(SphereBoxCtx* ctx) {
    if (ctx->hit != NULL) {
        Vec3 pen;
        fx32 r = ctx->sphere->radius;
        VEC_Set((VecFx32*)&pen,
                ctx->box->halfSize.x + r - ctx->absCenter.x,
                ctx->box->halfSize.y + r - ctx->absCenter.y,
                ctx->box->halfSize.z + r - ctx->absCenter.z);
        u32 minAxis = 0;
        for (u32 i = 1; i < 3; i++) {
            if (pen[i] < pen[minAxis]) {
                minAxis = i;
            }
        }
        ctx->depth = pen[minAxis];
        VEC_Set((VecFx32*)&ctx->hit->unk_14, 0, 0, 0);
        ctx->hit->unk_04 = ctx->depth;
        if (vecElem(ctx->negCenter, minAxis) > 0) {
            vecElem(ctx->hit->unk_14, minAxis) = -FX32_ONE;
            vecElem(ctx->hit->unk_08, minAxis) =
                (ctx->sphere->radius + vecElem(ctx->sphere->center, minAxis)) - ctx->depth;
        } else {
            vecElem(ctx->hit->unk_14, minAxis) = FX32_ONE;
            vecElem(ctx->hit->unk_08, minAxis) =
                ctx->depth + (vecElem(ctx->sphere->center, minAxis) - ctx->sphere->radius);
        }
        u32 a1 = (0x01000201 >> (minAxis * 8)) & 0xFF;
        vecElem(ctx->hit->unk_08, a1) = vecElem(ctx->sphere->center, a1);
        u32 a2 = (0x01000201 >> (a1 * 8)) & 0xFF;
        vecElem(ctx->hit->unk_08, a2) = vecElem(ctx->sphere->center, a2);
    }
    return TRUE;
}

extern "C" BOOL func_0207cb60(SphereBoxCtx* ctx) {
    u32 axis = ctx->axis0;
    fx32 maxDist = ctx->sphere->radius + vecElem(ctx->box->halfSize, axis);
    // REVISIT: the index is read from the context again here (ctx->axis0, not axis): with the local the
    // compiler shares ctx + axis * 4 with negCenter's access below, which the ROM does not.
    if (maxDist >= vecElem(ctx->absCenter, ctx->axis0)) {
        if (ctx->hit != NULL) {
            ctx->depth = maxDist - vecElem(ctx->absCenter, ctx->axis0);
            ctx->hit->unk_04 = ctx->depth;
            ctx->hit->unk_08 = ctx->sphere->center;
            VEC_Set((VecFx32*)&ctx->hit->unk_14, 0, 0, 0);
            if (vecElem(ctx->negCenter, axis) > 0) {
                vecElem(ctx->hit->unk_14, axis) = -FX32_ONE;
                vecElem(ctx->hit->unk_08, axis) += ctx->sphere->radius - ctx->depth;
            } else {
                vecElem(ctx->hit->unk_14, axis) = FX32_ONE;
                vecElem(ctx->hit->unk_08, axis) -= ctx->sphere->radius - ctx->depth;
            }
        }
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL func_0207c944(SphereBoxCtx* ctx) {
    u32 a0 = ctx->axis0;
    u32 a1 = ctx->axis1;
    fx32 d0;
    fx32 d1;
    d1 = vecElem(ctx->absCenter, a1) - vecElem(ctx->box->halfSize, a1);
    d0 = vecElem(ctx->absCenter, a0) - vecElem(ctx->box->halfSize, a0);
    fx64 d1_64 = d1;
    fx64 distSq = (fx64)d0 * d0 + d1_64 * d1_64;
    CP_SetSqrt64((u64)distSq);
    if ((fx64)ctx->sphere->radius * ctx->sphere->radius >= distSq) {
        if (ctx->hit != NULL) {
            if (distSq != 0) {
                fx32 dist = (fx32)CP_GetSqrtResult32();
                ctx->depth = ctx->sphere->radius - dist;
                if (vecElem(ctx->negCenter, a0) < 0) {
                    d0 = -d0;
                }
                if (vecElem(ctx->negCenter, a1) < 0) {
                    d1 = -d1;
                }
                fx64c invDist = FX_InvFx64c(dist);
                vecElem(ctx->hit->unk_14, a0) = -FX_Mul32x64cInline(d0, invDist);
                vecElem(ctx->hit->unk_14, a1) = -FX_Mul32x64cInline(d1, invDist);
                u32 a2 = (0x01000201 >> (a1 * 8)) & 0xFF;
                vecElem(ctx->hit->unk_14, a2) = 0;
                ctx->hit->unk_04 = ctx->depth;
                ctx->hit->unk_08 = ctx->sphere->center;
                fx32 offset = ctx->sphere->radius - ctx->depth;
                vecElem(ctx->hit->unk_08, a0) -= (fx32)(((fx64)offset * vecElem(ctx->hit->unk_14, a0)) >> 12);
                vecElem(ctx->hit->unk_08, a1) -= (fx32)(((fx64)offset * vecElem(ctx->hit->unk_14, a1)) >> 12);
            } else {
                ctx->depth = ctx->sphere->radius;
                ctx->hit->unk_08 = ctx->sphere->center;
                VEC_Set((VecFx32*)&ctx->hit->unk_14, 0, 0, 0);
                ctx->hit->unk_04 = ctx->depth;
                if (vecElem(ctx->negCenter, a0) > 0) {
                    vecElem(ctx->hit->unk_14, a0) = FX32_ONE;
                    vecElem(ctx->hit->unk_08, a0) += ctx->sphere->radius - (ctx->depth >> 1);
                } else {
                    vecElem(ctx->hit->unk_14, a0) = -FX32_ONE;
                    vecElem(ctx->hit->unk_08, a0) -= ctx->sphere->radius - (ctx->depth >> 1);
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL func_0207c708(SphereBoxCtx* ctx) {
    fx32 dx;
    fx32 dy;
    fx32 dz;
    dz = ctx->box->halfSize.z - ctx->absCenter.z;
    dy = ctx->box->halfSize.y - ctx->absCenter.y;
    dx = ctx->box->halfSize.x - ctx->absCenter.x;
    fx64 Y = dy;
    fx64 X = dx;
    fx64 distSq = (fx64)dz * dz + (X * X + Y * Y);
    CP_SetSqrt64((u64)distSq);
    if ((fx64)ctx->sphere->radius * ctx->sphere->radius >= distSq) {
        if (ctx->hit != NULL) {
            if (distSq != 0) {
                fx32 dist = (fx32)CP_GetSqrtResult32();
                ctx->depth = ctx->sphere->radius - dist;
                ctx->hit->unk_04 = ctx->depth;
                if (ctx->negCenter.x < 0) {
                    dx = -dx;
                }
                if (ctx->negCenter.y < 0) {
                    dy = -dy;
                }
                if (ctx->negCenter.z < 0) {
                    dz = -dz;
                }
                fx64c invDist = FX_InvFx64c(dist);
                VecFx32* n = (VecFx32*)&ctx->hit->unk_14;
                n->x = FX_Mul32x64cInline(dx, invDist);
                n->y = FX_Mul32x64cInline(dy, invDist);
                n->z = FX_Mul32x64cInline(dz, invDist);
                const SphereGeom* s = ctx->sphere;
                VecFx32* n2 = (VecFx32*)&ctx->hit->unk_14;
                VEC_Set((VecFx32*)&ctx->hit->unk_08,
                        s->center.x - FX_MUL(n2->x, s->radius - ctx->depth),
                        s->center.y - FX_MUL(n2->y, s->radius - ctx->depth),
                        s->center.z - FX_MUL(n2->z, s->radius - ctx->depth));
            } else {
                ctx->depth = ctx->sphere->radius;
                ctx->hit->unk_04 = ctx->depth;
                ctx->hit->unk_08 = ctx->sphere->center;
                if (ctx->negCenter.x > 0) {
                    VEC_Set((VecFx32*)&ctx->hit->unk_14, FX32_ONE, 0, 0);
                    ctx->hit->unk_08.x += ctx->sphere->radius - (ctx->depth >> 1);
                } else {
                    VEC_Set((VecFx32*)&ctx->hit->unk_14, -FX32_ONE, 0, 0);
                    ctx->hit->unk_08.x -= ctx->sphere->radius - (ctx->depth >> 1);
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL func_0207c5f8(const BoxGeom* box, const SphereGeom* sphere, Unk_0205d438_Hit* hit, fx32* outDepth) {
    SphereBoxCtx ctx;
    ctx.box = box;
    ctx.sphere = sphere;
    ctx.hit = hit;
    VEC_Set((VecFx32*)&ctx.negCenter, -sphere->center.x, -sphere->center.y, -sphere->center.z);
    VEC_Set((VecFx32*)&ctx.absCenter, labs(ctx.negCenter.x), labs(ctx.negCenter.y), labs(ctx.negCenter.z));
    u32 count;
    if (ctx.absCenter.x <= box->halfSize.x) {
        if (ctx.absCenter.y <= box->halfSize.y) {
            if (ctx.absCenter.z <= box->halfSize.z) {
                count = 0;
            } else {
                count = 1;
                ctx.axis0 = 2;
            }
        } else {
            if (ctx.absCenter.z <= box->halfSize.z) {
                count = 1;
                ctx.axis0 = 1;
            } else {
                count = 2;
                ctx.axis0 = 1;
                ctx.axis1 = 2;
            }
        }
    } else {
        if (ctx.absCenter.y <= box->halfSize.y) {
            if (ctx.absCenter.z <= box->halfSize.z) {
                count = 1;
                ctx.axis0 = 0;
            } else {
                count = 2;
                ctx.axis0 = 2;
                ctx.axis1 = 0;
            }
        } else {
            if (ctx.absCenter.z <= box->halfSize.z) {
                count = 2;
                ctx.axis0 = 0;
                ctx.axis1 = 1;
            } else {
                count = 3;
            }
        }
    }
    switch (count) {
    case 0:
        if (func_0207cc00(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    case 1:
        if (func_0207cb60(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    case 2:
        if (func_0207c944(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    case 3:
        if (func_0207c708(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

extern "C" BOOL func_0207c090(Unk_020de838* a, Unk_020de838* b, std::vector<Unk_0205d438_Hit>* hits, BOOL swap) {
    const SphereGeom* s = (const SphereGeom*)&((Unk_020de8f8*)a)->unk_50;
    const BoxGeom* bx = (const BoxGeom*)&((Unk_020de978*)b)->unk_50;
    fx64 dy = s->center.y - bx->center.y;
    fx64 dx = s->center.x - bx->center.x;
    fx64 dz = s->center.z - bx->center.z;
    SphereGeom localSphere;
    VEC_Set((VecFx32*)&localSphere.center,
            (fx32)((dz * bx->axes[0].z + (dx * bx->axes[0].x + dy * bx->axes[0].y) + 0x800) >> 12),
            (fx32)((dz * bx->axes[1].z + (dx * bx->axes[1].x + dy * bx->axes[1].y) + 0x800) >> 12),
            (fx32)((dz * bx->axes[2].z + (dx * bx->axes[2].x + dy * bx->axes[2].y) + 0x800) >> 12));
    localSphere.radius = s->radius;

    Unk_0205d438_Hit hit;
    Unk_0205d438_Hit* hitPtr = (hits != NULL) ? &hit : NULL;
    fx32 depth;
    if (func_0207c5f8(bx, &localSphere, hitPtr, &depth)) {
        if (hitPtr != NULL) {
            fx64 a1z = bx->axes[1].z;
            fx64 py0 = hitPtr->unk_08.y;
            fx64 a0z = bx->axes[0].z;
            fx64 px0 = hitPtr->unk_08.x;
            fx64 a2z = bx->axes[2].z;
            fx64 pz0 = hitPtr->unk_08.z;
            fx32 pz = (fx32)((pz0 * a2z + (px0 * a0z + py0 * a1z) + 0x800) >> 12);
            fx64 a1y = bx->axes[1].y;
            fx64 a0y = bx->axes[0].y;
            fx64 a2y = bx->axes[2].y;
            fx32 py = (fx32)((pz0 * a2y + (px0 * a0y + py0 * a1y) + 0x800) >> 12);
            fx64 a1x = bx->axes[1].x;
            fx64 a0x = bx->axes[0].x;
            fx64 a2x = bx->axes[2].x;
            fx32 px = (fx32)((pz0 * a2x + (px0 * a0x + py0 * a1x) + 0x800) >> 12);

            fx64 ny0 = hitPtr->unk_14.y;
            fx64 nx0 = hitPtr->unk_14.x;
            fx64 nz0 = hitPtr->unk_14.z;
            fx32 nz = (fx32)((nz0 * a2z + (nx0 * a0z + ny0 * a1z) + 0x800) >> 12);
            fx32 ny = (fx32)((nz0 * a2y + (nx0 * a0y + ny0 * a1y) + 0x800) >> 12);
            fx32 nx = (fx32)((nz0 * a2x + (nx0 * a0x + ny0 * a1x) + 0x800) >> 12);

            hitPtr->unk_04 = depth;
            if (!swap) {
                hitPtr->unk_08.x = px;
                hitPtr->unk_08.y = py;
                hitPtr->unk_08.z = pz;
                hitPtr->unk_08.x += bx->center.x;
                hitPtr->unk_08.y += bx->center.y;
                hitPtr->unk_08.z += bx->center.z;
                hitPtr->unk_14.x = nx;
                hitPtr->unk_14.y = ny;
                hitPtr->unk_14.z = nz;
                hitPtr->unk_24 = b;
                hitPtr->unk_20 = b->unk_44.size() - 1;
            } else {
                hitPtr->unk_14.x = -nx;
                hitPtr->unk_14.y = -ny;
                hitPtr->unk_14.z = -nz;
                hitPtr->unk_08.x = px;
                hitPtr->unk_08.y = py;
                hitPtr->unk_08.z = pz;
                hitPtr->unk_08.x += bx->center.x;
                hitPtr->unk_08.y += bx->center.y;
                hitPtr->unk_08.z += bx->center.z;
                fx64 d = depth;
                fx32 oz = (fx32)((hitPtr->unk_14.z * d + 0x800) >> 12);
                fx32 oy = (fx32)((hitPtr->unk_14.y * d + 0x800) >> 12);
                fx32 ox = (fx32)((hitPtr->unk_14.x * d + 0x800) >> 12);
                hitPtr->unk_08.x += ox;
                hitPtr->unk_08.y += oy;
                hitPtr->unk_08.z += oz;
                hitPtr->unk_24 = a;
                hitPtr->unk_20 = a->unk_44.size() - 1;
            }
            hits->push_back(*hitPtr);
        }
        return TRUE;
    }
    return FALSE;
}
