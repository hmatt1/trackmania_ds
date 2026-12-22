// 0x0207c090..0x0207cce0 (.text): one translation unit, Thumb.
// Sphere-vs-OBB collision test (shapePairTests[0][1].unk_00 in src/collision/collision_world.cpp).
// The object's functions come in the reverse of their order here.
// The type and field names below (sphere, box, centre, radius, half size, axes, depth) are read from the
// arithmetic only: a point is moved into a frame of three axes, its absolute coordinates are compared with
// three extents, and a squared distance with a squared radius. No string or caller names them.
#include <nitro.h>
#include <stdlib.h>
#include <vector>

#include "collision_shape.h"
#include "fx_vec3_impl.h"

// Three fx32s read by index (sphereBoxInside's penetration depths).
// REVISIT: not the game's vector (FxVec3, src/collision/fx_vec3.h): FxVec3 read through a pointer ((&v.x)[i] or vecElem)
// instead of this int operator[] changes sphereBoxInside's code (2026-12-17). What the original had is not known.
struct Vec3 {
    fx32 x;
    fx32 y;
    fx32 z;
    fx32& operator[](int i) { return (&x)[i]; }
    const fx32& operator[](int i) const { return (&x)[i]; }
};

struct SphereGeom {
    FxVec3 center;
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
    CollisionHit* hit;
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

static inline void setHitPos(const SphereGeom* sphere, const FxVec3* normal, CollisionHit* hit, fx32 offset) {
    fx64 d = offset;
    fx32 oz = sphere->center.z - (fx32)((normal->z * d + 0x800) >> 12);
    fx32 oy = sphere->center.y - (fx32)((normal->y * d + 0x800) >> 12);
    fx32 ox = sphere->center.x - (fx32)((normal->x * d + 0x800) >> 12);
    VEC_Set((VecFx32*)&hit->point, ox, oy, oz);
}

// EVIDENCE: sphereBoxLocal's case of the centre inside the box on all three axes: the hit along the axis of least
//   penetration. Was func_0207cc00.
extern "C" BOOL sphereBoxInside(SphereBoxCtx* ctx) {
    if (ctx->hit != NULL) {
        Vec3 pen;
        fx32 radius = ctx->sphere->radius;
        VEC_Set((VecFx32*)&pen,
                ctx->box->halfSize.x + radius - ctx->absCenter.x,
                ctx->box->halfSize.y + radius - ctx->absCenter.y,
                ctx->box->halfSize.z + radius - ctx->absCenter.z);
        u32 minAxis = 0;
        for (u32 i = 1; i < 3; i++) {
            if (pen[i] < pen[minAxis]) {
                minAxis = i;
            }
        }
        ctx->depth = pen[minAxis];
        VEC_Set((VecFx32*)&ctx->hit->normal, 0, 0, 0);
        ctx->hit->depth = ctx->depth;
        if (vecElem(ctx->negCenter, minAxis) > 0) {
            vecElem(ctx->hit->normal, minAxis) = -FX32_ONE;
            vecElem(ctx->hit->point, minAxis) =
                (ctx->sphere->radius + vecElem(ctx->sphere->center, minAxis)) - ctx->depth;
        } else {
            vecElem(ctx->hit->normal, minAxis) = FX32_ONE;
            vecElem(ctx->hit->point, minAxis) =
                ctx->depth + (vecElem(ctx->sphere->center, minAxis) - ctx->sphere->radius);
        }
        u32 a1 = (0x01000201 >> (minAxis * 8)) & 0xFF;
        vecElem(ctx->hit->point, a1) = vecElem(ctx->sphere->center, a1);
        u32 a2 = (0x01000201 >> (a1 * 8)) & 0xFF;
        vecElem(ctx->hit->point, a2) = vecElem(ctx->sphere->center, a2);
    }
    return TRUE;
}

// EVIDENCE: the case of the centre outside the box on one axis (axis0): a face contact. Was func_0207cb60.
extern "C" BOOL sphereBoxFace(SphereBoxCtx* ctx) {
    u32 axis = ctx->axis0;
    fx32 maxDist = ctx->sphere->radius + vecElem(ctx->box->halfSize, axis);
    // REVISIT: the index is read from the context again here (ctx->axis0, not axis): with the local the
    // compiler shares ctx + axis * 4 with negCenter's access below, which the ROM does not.
    if (maxDist >= vecElem(ctx->absCenter, ctx->axis0)) {
        if (ctx->hit != NULL) {
            ctx->depth = maxDist - vecElem(ctx->absCenter, ctx->axis0);
            ctx->hit->depth = ctx->depth;
            ctx->hit->point = ctx->sphere->center;
            VEC_Set((VecFx32*)&ctx->hit->normal, 0, 0, 0);
            if (vecElem(ctx->negCenter, axis) > 0) {
                vecElem(ctx->hit->normal, axis) = -FX32_ONE;
                vecElem(ctx->hit->point, axis) += ctx->sphere->radius - ctx->depth;
            } else {
                vecElem(ctx->hit->normal, axis) = FX32_ONE;
                vecElem(ctx->hit->point, axis) -= ctx->sphere->radius - ctx->depth;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: the case of the centre outside on two axes (axis0, axis1): the distance to an edge. Was func_0207c944.
extern "C" BOOL sphereBoxEdge(SphereBoxCtx* ctx) {
    u32 axis0 = ctx->axis0;
    u32 axis1 = ctx->axis1;
    fx32 d0;
    fx32 d1;
    d1 = vecElem(ctx->absCenter, axis1) - vecElem(ctx->box->halfSize, axis1);
    d0 = vecElem(ctx->absCenter, axis0) - vecElem(ctx->box->halfSize, axis0);
    fx64 d1_64 = d1;
    fx64 distSq = (fx64)d0 * d0 + d1_64 * d1_64;
    CP_SetSqrt64((u64)distSq);
    if ((fx64)ctx->sphere->radius * ctx->sphere->radius >= distSq) {
        if (ctx->hit != NULL) {
            if (distSq != 0) {
                fx32 dist = (fx32)CP_GetSqrtResult32();
                ctx->depth = ctx->sphere->radius - dist;
                if (vecElem(ctx->negCenter, axis0) < 0) {
                    d0 = -d0;
                }
                if (vecElem(ctx->negCenter, axis1) < 0) {
                    d1 = -d1;
                }
                fx64c invDist = FX_InvFx64c(dist);
                vecElem(ctx->hit->normal, axis0) = -FX_Mul32x64cInline(d0, invDist);
                vecElem(ctx->hit->normal, axis1) = -FX_Mul32x64cInline(d1, invDist);
                u32 a2 = (0x01000201 >> (axis1 * 8)) & 0xFF;
                vecElem(ctx->hit->normal, a2) = 0;
                ctx->hit->depth = ctx->depth;
                ctx->hit->point = ctx->sphere->center;
                fx32 offset = ctx->sphere->radius - ctx->depth;
                vecElem(ctx->hit->point, axis0) -= (fx32)(((fx64)offset * vecElem(ctx->hit->normal, axis0)) >> 12);
                vecElem(ctx->hit->point, axis1) -= (fx32)(((fx64)offset * vecElem(ctx->hit->normal, axis1)) >> 12);
            } else {
                ctx->depth = ctx->sphere->radius;
                ctx->hit->point = ctx->sphere->center;
                VEC_Set((VecFx32*)&ctx->hit->normal, 0, 0, 0);
                ctx->hit->depth = ctx->depth;
                if (vecElem(ctx->negCenter, axis0) > 0) {
                    vecElem(ctx->hit->normal, axis0) = FX32_ONE;
                    vecElem(ctx->hit->point, axis0) += ctx->sphere->radius - (ctx->depth >> 1);
                } else {
                    vecElem(ctx->hit->normal, axis0) = -FX32_ONE;
                    vecElem(ctx->hit->point, axis0) -= ctx->sphere->radius - (ctx->depth >> 1);
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: the case of the centre outside on all three axes: the distance to a corner. Was func_0207c708.
extern "C" BOOL sphereBoxCorner(SphereBoxCtx* ctx) {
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
                ctx->hit->depth = ctx->depth;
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
                VecFx32* n = (VecFx32*)&ctx->hit->normal;
                n->x = FX_Mul32x64cInline(dx, invDist);
                n->y = FX_Mul32x64cInline(dy, invDist);
                n->z = FX_Mul32x64cInline(dz, invDist);
                const SphereGeom* sphere = ctx->sphere;
                VecFx32* hitNormal = (VecFx32*)&ctx->hit->normal;
                VEC_Set((VecFx32*)&ctx->hit->point,
                        sphere->center.x - FX_MUL(hitNormal->x, sphere->radius - ctx->depth),
                        sphere->center.y - FX_MUL(hitNormal->y, sphere->radius - ctx->depth),
                        sphere->center.z - FX_MUL(hitNormal->z, sphere->radius - ctx->depth));
            } else {
                ctx->depth = ctx->sphere->radius;
                ctx->hit->depth = ctx->depth;
                ctx->hit->point = ctx->sphere->center;
                if (ctx->negCenter.x > 0) {
                    VEC_Set((VecFx32*)&ctx->hit->normal, FX32_ONE, 0, 0);
                    ctx->hit->point.x += ctx->sphere->radius - (ctx->depth >> 1);
                } else {
                    VEC_Set((VecFx32*)&ctx->hit->normal, -FX32_ONE, 0, 0);
                    ctx->hit->point.x -= ctx->sphere->radius - (ctx->depth >> 1);
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

// EVIDENCE: the sphere in the box's frame: counts the axes on which the centre is outside the half size and calls
//   sphereBoxInside / Face / Edge / Corner; collideSphereBox calls it. Was func_0207c5f8.
extern "C" BOOL sphereBoxLocal(const BoxGeom* box, const SphereGeom* sphere, CollisionHit* hit, fx32* outDepth) {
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
        if (sphereBoxInside(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    case 1:
        if (sphereBoxFace(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    case 2:
        if (sphereBoxEdge(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    case 3:
        if (sphereBoxCorner(&ctx)) {
            *outDepth = ctx.depth;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// EVIDENCE: the pair test CollisionWorld sets for a sphere and a box (shapePairTests[0][1]). Was func_0207c090.
extern "C" BOOL collideSphereBox(CollisionShape* shape, CollisionShape* box, std::vector<CollisionHit>* hits, BOOL swap) {
    const SphereGeom* sphere = (const SphereGeom*)&((SphereShape*)shape)->center;
    const BoxGeom* bx = (const BoxGeom*)&((BoxShape*)box)->center;
    fx64 dy = sphere->center.y - bx->center.y;
    fx64 dx = sphere->center.x - bx->center.x;
    fx64 dz = sphere->center.z - bx->center.z;
    SphereGeom localSphere;
    VEC_Set((VecFx32*)&localSphere.center,
            (fx32)((dz * bx->axes[0].z + (dx * bx->axes[0].x + dy * bx->axes[0].y) + 0x800) >> 12),
            (fx32)((dz * bx->axes[1].z + (dx * bx->axes[1].x + dy * bx->axes[1].y) + 0x800) >> 12),
            (fx32)((dz * bx->axes[2].z + (dx * bx->axes[2].x + dy * bx->axes[2].y) + 0x800) >> 12));
    localSphere.radius = sphere->radius;

    CollisionHit hit;
    CollisionHit* hitPtr = (hits != NULL) ? &hit : NULL;
    fx32 depth;
    if (sphereBoxLocal(bx, &localSphere, hitPtr, &depth)) {
        if (hitPtr != NULL) {
            fx64 a1z = bx->axes[1].z;
            fx64 py0 = hitPtr->point.y;
            fx64 a0z = bx->axes[0].z;
            fx64 px0 = hitPtr->point.x;
            fx64 a2z = bx->axes[2].z;
            fx64 pz0 = hitPtr->point.z;
            fx32 pz = (fx32)((pz0 * a2z + (px0 * a0z + py0 * a1z) + 0x800) >> 12);
            fx64 a1y = bx->axes[1].y;
            fx64 a0y = bx->axes[0].y;
            fx64 a2y = bx->axes[2].y;
            fx32 py = (fx32)((pz0 * a2y + (px0 * a0y + py0 * a1y) + 0x800) >> 12);
            fx64 a1x = bx->axes[1].x;
            fx64 a0x = bx->axes[0].x;
            fx64 a2x = bx->axes[2].x;
            fx32 px = (fx32)((pz0 * a2x + (px0 * a0x + py0 * a1x) + 0x800) >> 12);

            fx64 ny0 = hitPtr->normal.y;
            fx64 nx0 = hitPtr->normal.x;
            fx64 nz0 = hitPtr->normal.z;
            fx32 nz = (fx32)((nz0 * a2z + (nx0 * a0z + ny0 * a1z) + 0x800) >> 12);
            fx32 ny = (fx32)((nz0 * a2y + (nx0 * a0y + ny0 * a1y) + 0x800) >> 12);
            fx32 nx = (fx32)((nz0 * a2x + (nx0 * a0x + ny0 * a1x) + 0x800) >> 12);

            hitPtr->depth = depth;
            if (!swap) {
                hitPtr->point.x = px;
                hitPtr->point.y = py;
                hitPtr->point.z = pz;
                hitPtr->point.x += bx->center.x;
                hitPtr->point.y += bx->center.y;
                hitPtr->point.z += bx->center.z;
                hitPtr->normal.x = nx;
                hitPtr->normal.y = ny;
                hitPtr->normal.z = nz;
                hitPtr->shape = box;
                hitPtr->surface = box->materials.size() - 1;
            } else {
                hitPtr->normal.x = -nx;
                hitPtr->normal.y = -ny;
                hitPtr->normal.z = -nz;
                hitPtr->point.x = px;
                hitPtr->point.y = py;
                hitPtr->point.z = pz;
                hitPtr->point.x += bx->center.x;
                hitPtr->point.y += bx->center.y;
                hitPtr->point.z += bx->center.z;
                fx64 d = depth;
                fx32 oz = (fx32)((hitPtr->normal.z * d + 0x800) >> 12);
                fx32 oy = (fx32)((hitPtr->normal.y * d + 0x800) >> 12);
                fx32 ox = (fx32)((hitPtr->normal.x * d + 0x800) >> 12);
                hitPtr->point.x += ox;
                hitPtr->point.y += oy;
                hitPtr->point.z += oz;
                hitPtr->shape = shape;
                hitPtr->surface = shape->materials.size() - 1;
            }
            hits->push_back(*hitPtr);
        }
        return TRUE;
    }
    return FALSE;
}
