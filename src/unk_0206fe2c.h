// The plane through three points (src/unk_0206fe2c.cpp), and its type, which the .pvs object's sets hold.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#ifndef UNK_0206FE2C_H
#define UNK_0206FE2C_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

// A plane (a normal and a distance), made from three points by planeFromPoints.
// EVIDENCE: the plane type of PvsViewVolume::planes (its only user). Was Unk_020598f8_Plane.
// REVISIT: four scalars with a member-wise copy constructor: that is what makes the sets' copies scalar copies
// and vector<Set>::push_back too big to inline (the ROM calls 0x02059150). The original's types are not known.
struct PvsPlane {
    fx32 x;
    fx32 y;
    fx32 z;
    fx32 d;

    PvsPlane() {}
    PvsPlane(const PvsPlane& o) : x(o.x), y(o.y), z(o.z), d(o.d) {}
    // The point's distance from the plane (negative: behind it).
    fx32 distanceTo(fx32 px, fx32 py, fx32 pz) const {
        return d + (fx32)(((fx64)x * px + (fx64)y * py + (fx64)z * pz + 0x800) >> 12);
    }
};

// EVIDENCE: the normal of (c - a) x (b - a) normalized and the distance putting a on the plane
//   (src/unk_0206fe2c.cpp). Was func_0206fe2c.
extern "C" PvsPlane* planeFromPoints(PvsPlane* p, const VecFx32* a, const VecFx32* b,
                                             const VecFx32* c);

#endif
