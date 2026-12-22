// FxVec3, the game's vector: a VecFx32 with the vector operations. Its copy constructor's copy (0x02056f54, Thumb)
// and the other copies from 0x02056e48 are src/collision/matrix_math.cpp's; every unit that uses the class includes this.
// The larger members (operator=, normalize, cross, orthogonalize) are only declared here: their inline definitions
// are in src/collision/fx_vec3_impl.h, which a unit includes where its copies of them are compiled (ARM after
// nitro/code32.h, Thumb before), as src/car/car_physics.h does inside its code32.h block.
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
//   Was Unk_020738a0_Vec, Unk_0209d25c_Vec, Unk_020704ec_Result.
// The per-unit vector classes that were the same three fx32s and build the same with this one have been replaced by
// it (2026-12-17: PvsVector, TrackEditorVec, LocalPlayerVec, RaceTrackVec, SpringCameraVec, WorldSoundPos,
// ParticleVec, FineSmokeVec, PlayerCarVec, CollideVec, TrackPieceVec, TrackSceneVec, CollisionVec, LuaVec3); a unit
// that assigns one includes src/collision/fx_vec3_impl.h for operator=. Where a VecFx32 stood for one through a
// converting constructor, the unit reads it as an FxVec3 through a cast (this class has no conversion).
// What the units' trials showed about the operators (2026-12-17):
// - operator*(fx32) built by the constructor (arguments evaluated z, y, x) is the form src/race/spring_camera.cpp,
//   src/race/chase1_camera.cpp, src/race/chase2_camera.cpp, src/race/pull_back_camera.cpp and src/overlay2/ov002_sound_source_handler.cpp need, so it is
//   the member here; src/overlay2/ov002_player.cpp's update needs a scale written field by field instead (see there)
//   and src/car/car_physics.h a scalar-first template that stays a call. src/graphics/debug_draw_render.cpp scales a VecFx32 with the
//   free operator* below.
// - a + b and a - b are free functions on VecFx32 below, built by the constructor (src/resources/pvs_data.cpp,
//   src/graphics/debug_draw_render.cpp, src/race/chase1_camera.cpp, src/race/chase2_camera.cpp and others). Two units need them on FxVec3
//   instead and have their own (src/editor/track_editor.cpp, src/race/car_recording.cpp); with both forms here the first two
//   change. Two units need members and keep their own classes: src/collision/collision_geometry.cpp's GeometryVec (+) and
//   src/graphics/particle_context.cpp's PVec (+ and -); a member + here changes src/race/chase1_camera.cpp and src/race/chase2_camera.cpp.
// REVISIT: whether the original's + and - were members or free functions, and on which type, is not known: no one
// form builds every unit (above).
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

inline FxVec3 operator+(const VecFx32& a, const VecFx32& b) {
    return FxVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline FxVec3 operator-(const VecFx32& a, const VecFx32& b) {
    return FxVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline FxVec3 operator*(const VecFx32& v, fx32 s) {
    return FxVec3(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

#endif
