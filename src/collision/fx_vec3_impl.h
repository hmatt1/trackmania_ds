// FxVec3's larger inline members (the class is src/collision/fx_vec3.h). Compiled in the mode in effect where this is
// included: a unit includes it before nitro/code32.h for Thumb copies, after it for ARM ones.
#ifndef UNK_020567E0_IMPL_H
#define UNK_020567E0_IMPL_H

#include "fx_vec3.h"

inline FxVec3& FxVec3::operator=(const FxVec3& o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
}

inline FxVec3& FxVec3::normalize() {
    if (x == 0 && y == 0 && z == 0) {
        x = 0;
        y = 0;
        z = FX32_ONE;
    } else {
        VEC_Normalize(this, this);
    }
    return *this;
}

inline FxVec3 FxVec3::cross(const FxVec3& b) const {
    FxVec3 d;
    d.x = FX32_CAST(((s64)y * b.z - (s64)z * b.y + 0x800LL) >> FX32_SHIFT);
    d.y = FX32_CAST(((s64)z * b.x - (s64)x * b.z + 0x800LL) >> FX32_SHIFT);
    d.z = FX32_CAST(((s64)x * b.y - (s64)y * b.x + 0x800LL) >> FX32_SHIFT);
    return d;
}

inline void FxVec3::orthogonalize(const FxVec3& o) {
    FxVec3 tmp(o);
    tmp.normalize();
    tmp *= dot(tmp);
    *this -= tmp;
    normalize();
}

#endif
