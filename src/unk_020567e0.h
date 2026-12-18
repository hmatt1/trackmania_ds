// FxVec3, the game's vector: a VecFx32 with the vector operations. Its copy constructor's copy (0x02056f54, Thumb)
// and the other copies from 0x02056e48 are src/unk_020567e0.cpp's; every unit that uses the class includes this.
// The larger members (operator=, normalize, cross, orthogonalize) are only declared here: their inline definitions
// are in src/unk_020567e0_impl.h, which a unit includes where its copies of them are compiled (ARM after
// nitro/code32.h, Thumb before), as src/unk_020a58ac.h does inside its code32.h block.
#ifndef UNK_020567E0_H
#define UNK_020567E0_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_vec.h>

// EVIDENCE: a VecFx32 with the vector operations (-=, *= fx32, dot, normalize, orthogonalize) whose copies
//   (0x02056e48..) many objects share (CarPhysics, the cameras, overlay 2); one class: the units that use it had
//   their own copies of it, each with the members it needed, and each builds the same with this one (also those that
//   had no user copy constructor or operator=: a copy and an assignment give the same code either way there).
//   Was Unk_020738a0_Vec.
// What the units' trials showed about the operators (2026-12-17):
// - operator*(fx32) built by the constructor (arguments evaluated z, y, x) is the form src/unk_02098040.cpp,
//   src/unk_020aacb0.cpp, src/unk_020abbc8.cpp, src/unk_020ac838.cpp and src/unk_ov002_0211f2e4.cpp need, so it is
//   the member here; src/unk_ov002_021108dc.cpp's update needs a scale written field by field instead (see there)
//   and src/unk_020a58ac.h a scalar-first template that stays a call.
// - a - b, built by the constructor, stays in each unit (on VecFx32 in five, on FxVec3 in src/unk_020567e0.cpp and
//   src/unk_ov002_021108dc.cpp, the same code): a free operator-(VecFx32, VecFx32) here collides with PvsVector's
//   (src/unk_020598f8.h, which src/unk_02046e5c.h brings to src/unk_02071d9c.cpp).
// REVISIT: PvsVector (src/unk_020598f8.h) and TrackEditorVec (src/unk_020986dc.cpp) are vectors of the same shape
// (constructor-built + and -) that may be this class; merging them is not tried yet. Whether the original's
// subtraction was a member or a free function is not known.
struct FxVec3 : VecFx32 {
    FxVec3() {}
    FxVec3(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    FxVec3(const FxVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    FxVec3& operator=(const FxVec3& o);

    FxVec3& operator+=(const FxVec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    FxVec3& operator-=(const FxVec3& o) {
        x -= o.x;
        y -= o.y;
        z -= o.z;
        return *this;
    }
    FxVec3& operator*=(fx32 s) {
        x = FX_MulInline(x, s);
        y = FX_MulInline(y, s);
        z = FX_MulInline(z, s);
        return *this;
    }
    FxVec3 operator*(fx32 s) const {
        return FxVec3(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
    FxVec3 operator/(fx32 d) const {
        return *this * FX_Inv(d);
    }
    FxVec3 operator-() const {
        return FxVec3(-x, -y, -z);
    }

    fx32 dot(const FxVec3& other) const {
        return FX32_CAST(((s64)x * other.x + (s64)y * other.y + (s64)z * other.z + 0x800LL) >> FX32_SHIFT);
    }
    fx32 lenSq() const {
        return dot(*this);
    }

    FxVec3& normalize();
    FxVec3 cross(const FxVec3& b) const;
    void orthogonalize(const FxVec3& o);
};

#endif
