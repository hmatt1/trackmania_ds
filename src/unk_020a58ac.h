// Unk_020a58ac (0x3fc bytes): the object the vehicle settings make per vehicle (src/unk_020a863c.cpp,
// Unk_020ffca8::func_020a876c, from an id). Its own functions are src/unk_020a58ac.cpp (0x020a5320..0x020a6050);
// the functions 0x020a0350..0x020a5320 (not decompiled yet) work on it too, and func_020a5320 calls them in turn
// once a frame.
//
// What the code shows: unk_D4 is a matrix (four rows; func_020a5320 makes one of the first three rows again from the
// other two, a different one each frame, and copies the matrix to unk_298); unk_154 and unk_1B4 are two arrays of
// eight lists of src/unk_0205d438.h's hits; unk_244 holds four Unk_020a58ac_244 (func_020a5320 calls each one's
// func_01fff404 twice); unk_2CC is a random number generator (src/unk_0205d1ac.h); unk_318 the id it was made with,
// unk_3FA set when that id is "desert", unk_3FB when it is "rally".
// Field types come from the constructor's and func_020a5528's stores (word, byte); the gaps are fields neither sets.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020A58AC_H
#define UNK_020A58AC_H

#include <nitro.h>
#include <vector>

#include "unk_020069b8.h"
#include "unk_0205d1ac.h"
#include "unk_0205d438.h"

// normalize, cross and operator= are called, not inlined, in func_020a5320: the compiler does not inline a call made
// inside a function it inlines (Unk_020a58ac_Mtx::fixRow there; docs/2026-12-09_object_020a0330_notes.md).

// The game's vector (src/unk_020567e0.cpp has the same class; its normalize is the copy the link keeps).
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    Unk_020738a0_Vec& operator+=(const Unk_020738a0_Vec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    fx32 dot(const Unk_020738a0_Vec& o) const {
        return FX32_CAST(((s64)x * o.x + (s64)y * o.y + (s64)z * o.z + 0x800LL) >> FX32_SHIFT);
    }
    Unk_020738a0_Vec& operator=(const Unk_020738a0_Vec& o);
    Unk_020738a0_Vec& normalize();
    Unk_020738a0_Vec cross(const Unk_020738a0_Vec& b) const;
};

// ARM code in the ROM (copies after func_020a5320; the normalize the link keeps is src/unk_020567e0.cpp's, Thumb).
#include <nitro/code32.h>
inline Unk_020738a0_Vec& Unk_020738a0_Vec::operator=(const Unk_020738a0_Vec& o) {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
}

inline Unk_020738a0_Vec& Unk_020738a0_Vec::normalize() {
    if (x == 0 && y == 0 && z == 0) {
        x = 0;
        y = 0;
        z = FX32_ONE;
    } else {
        VEC_Normalize(this, this);
    }
    return *this;
}

inline Unk_020738a0_Vec Unk_020738a0_Vec::cross(const Unk_020738a0_Vec& b) const {
    Unk_020738a0_Vec d;
    d.x = FX32_CAST(((s64)y * b.z - (s64)z * b.y + 0x800LL) >> FX32_SHIFT);
    d.y = FX32_CAST(((s64)z * b.x - (s64)x * b.z + 0x800LL) >> FX32_SHIFT);
    d.z = FX32_CAST(((s64)x * b.y - (s64)y * b.x + 0x800LL) >> FX32_SHIFT);
    return d;
}
#include <nitro/codereset.h>

// A vector scaled (0x020a5ca4, which 0x020a0350..0x020a5320 call).
// REVISIT: a function template (not declared inline: the callers keep the call) because its copy is the first of the
// late template copies, before std::vector's; what it really was is not known.
template <class T>
Unk_020738a0_Vec operator*(T s, const Unk_020738a0_Vec& v) {
    return Unk_020738a0_Vec(FX_MulInline(v.x, s), FX_MulInline(v.y, s), FX_MulInline(v.z, s));
}

// A matrix as four rows.
struct Unk_020a58ac_Mtx {
    Unk_020738a0_Vec row0;
    Unk_020738a0_Vec row1;
    Unk_020738a0_Vec row2;
    Unk_020738a0_Vec row3;

    // One of the first three rows made again from the other two (func_020a5320, a different one each frame).
    void fixRow(s32 i) {
        switch (i) {
        case 0:
            row2.normalize();
            break;
        case 1:
            row0 = row1.cross(row2);
            break;
        case 2:
            row0.normalize();
            break;
        case 3:
            row1 = row2.cross(row0);
            break;
        }
    }
};

// Five words and a byte; func_020a5528 copies unk_00 to unk_18.
struct Unk_020a58ac_00 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u8 unk_14;
    Unk_020a58ac_00() : unk_00(0), unk_04(0), unk_08(0), unk_0C(0), unk_10(0), unk_14(0) {}
};

// The objects in unk_244 (0x48 bytes; constructor 0x020a037c, func_020a0350 resets them, the destructor 0x020a0378 is
// empty).
struct Unk_020a58ac_244 {
    u8 unk_00;
    Unk_020738a0_Vec unk_04;  // the contact normal (0x020a1550 copies the hit's)
    Unk_020738a0_Vec unk_10;
    Unk_020738a0_Vec unk_1C;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;

    Unk_020a58ac_244(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b, s32 v30, s32 v34, s32 v3C, s32 v40);
    ~Unk_020a58ac_244();
    void func_020a0350();
    void func_01fff25c(fx32 speed);
    Unk_020738a0_Vec func_01fff308(const Unk_020a58ac_Mtx& m);
    s32 func_01fff35c();  // unk_28 kept between unk_3C and unk_40
    Unk_020738a0_Vec func_01fff384(const Unk_020a58ac_Mtx& m);
    void func_01fff404();
};

// Overlay 2's object at unk_304: the wheels' and the car's models? (0x020a25a8 gives it each wheel's matrix.)
struct Unk_020a58ac_304 {
    u8 unk_00[0x27c];
    fx32 unk_27C;  // 0x020a17c0 raises the corners' segments by half of it
    u8 unk_280[0x28c - 0x280];
    fx32 unk_28C;
    fx32 unk_290;
    u8 unk_294[0x2b8 - 0x294];
    fx32 unk_2B8;  // 0x020a35c0 gives it the tilt unk_3AC

    void func_0210bfb8(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v);
    void func_0210c00c(int i, const MtxFx43* m);
};

// Overlay 2's object at unk_308 (its destructor 0x02112ef8).
struct Unk_020a58ac_308 {
    u8 unk_00[0x10];
    u8 unk_10;  // set: overlay 2's player does not call 0x021127c0
    u8 unk_11[0x34 - 0x11];
    s32 unk_34;
    u8 unk_38[0x3c - 0x38];
    fx32 unk_3C;  // the rear wheels' spin (0x020a25a8 turns them by it when it is faster than the car)
    fx32 unk_40;
    s32 unk_44;
    u8 unk_48[0x4c - 0x48];
    fx32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    u8 unk_58[0x6c - 0x58];
    fx32 unk_6C;
    u8 unk_70[0x78 - 0x70];

    Unk_020a58ac_308(const struct Unk_020ffca8_Car* car);
    ~Unk_020a58ac_308();
    void func_02112eac(const struct Unk_020ffca8_Car* car);
    s32 func_0211265c();
    void func_021127e0(fx32 a, fx32 b, fx32 c);
    void func_02112b08();
};

struct Unk_020a58ac {
    Unk_020a58ac_00 unk_000;
    Unk_020a58ac_00 unk_018;
    fx32 unk_030;
    fx32 unk_034;
    s32 unk_038;
    s32 unk_03C;
    s32 unk_040;
    s32 unk_044;
    s32 unk_048;
    s32 unk_04C;
    s32 unk_050;
    fx32 unk_054;
    s32 unk_058;
    s32 unk_05C;
    s32 unk_060;
    s32 unk_064;
    s32 unk_068;
    s32 unk_06C;
    s32 unk_070;
    s32 unk_074;
    s32 unk_078;
    s32 unk_07C;
    s32 unk_080;
    s32 unk_084;
    s32 unk_088;
    s32 unk_08C;
    s32 unk_090;
    s32 unk_094;
    Unk_020738a0_Vec unk_098;  // the front wheel (left side; the right one is the same with x negated)
    Unk_020738a0_Vec unk_0A4;  // the rear wheel
    Unk_020738a0_Vec unk_0B0;
    Unk_020738a0_Vec unk_0BC;
    s32 unk_0C8;
    s32 unk_0CC;
    s32 unk_0D0;
    Unk_020a58ac_Mtx unk_0D4;
    u8 unk_104;
    u8 unk_105;
    u8 unk_106[4];
    s32 unk_10C;
    s32 unk_110;
    s32 unk_114;
    u8 unk_118;
    s32 unk_11C;
    s32 unk_120;
    s32 unk_124;
    s32 unk_128;
    s32 unk_12C;
    s32 unk_130;
    s32 unk_134;
    s32 unk_138;
    s32 unk_13C;
    s32 unk_140;
    s32 unk_144;
    s32 unk_148;
    s32 unk_14C;
    s32 unk_150;
    std::vector<Unk_0205d438_Hit> unk_154[8];
    std::vector<Unk_0205d438_Hit> unk_1B4[8];
    u8 unk_214;  // set by 0x020a17c0 when the wheels touch down
    fx32 unk_218;
    fx32 unk_21C;
    s32 unk_220;
    s32 unk_224;
    s32 unk_228;
    s32 unk_22C;
    s32 unk_230;
    s32 unk_234;
    s32 unk_238;
    s32 unk_23C;
    s32 unk_240;
    std::vector<Unk_020a58ac_244*> unk_244;
    s32 unk_250;
    u8 unk_254;
    s32 unk_258;
    s32 unk_25C;
    s32 unk_260;
    s32 unk_264;
    s32 unk_268;
    s32 unk_26C;
    u8 unk_270;
    s32 unk_274;
    s32 unk_278;
    u8 unk_27C;
    s32 unk_280;
    s32 unk_284;
    s32 unk_288;
    s32 unk_28C;
    s32 unk_290;
    s32 unk_294;
    Unk_020a58ac_Mtx unk_298;
    s32 unk_2C8;
    Unk_0205d3d4 unk_2CC;
    s32 unk_2E0;  // which row func_020a5320 makes again (0..3)
    s32 unk_2E4;
    s32 unk_2E8;
    s32 unk_2EC;
    s32 unk_2F0;
    u8 unk_2F4;
    s32 unk_2F8;
    s32 unk_2FC;  // func_020a5320 counts it up
    s32 unk_300;
    Unk_020a58ac_304* unk_304;
    Unk_020a58ac_308* unk_308;
    u8 unk_30C;
    s32 unk_310;
    u8 unk_314;
    u8 unk_315;  // the vehicle settings call func_020a5320 while it is set
    Unk_020069b8 unk_318;
    s32 unk_31C;
    s32 unk_320;
    s32 unk_324;
    fx32 unk_328;
    s32 unk_32C;
    s32 unk_330;
    s32 unk_334;
    u8 unk_338;
    u8 unk_339;
    u8 unk_33A;
    fx32 unk_33C;
    fx32 unk_340;
    fx32 unk_344;
    fx32 unk_348;
    fx32 unk_34C;
    Unk_020738a0_Vec unk_350;  // unk_228 when func_020a0444 started
    Unk_020738a0_Vec unk_35C;  // row 2 then
    u8 unk_368;
    u8 unk_369;
    u8 unk_36A;
    u8 unk_36B;
    u8 unk_36C;
    u8 unk_36D[0x370 - 0x36d];
    Unk_020738a0_Vec unk_370;  // the chassis' right front corner
    Unk_020738a0_Vec unk_37C;  // left front
    Unk_020738a0_Vec unk_388;  // right rear
    Unk_020738a0_Vec unk_394;  // left rear
    s32 unk_3A0;
    fx32 unk_3A4;
    s32 unk_3A8;
    s32 unk_3AC;
    s32 unk_3B0;
    s32 unk_3B4;
    s32 unk_3B8;
    s32 unk_3BC;
    s32 unk_3C0;
    s32 unk_3C4;
    s32 unk_3C8;
    s32 unk_3CC;
    s32 unk_3D0;
    s32 unk_3D4;
    s32 unk_3D8;
    s32 unk_3DC;
    s32 unk_3E0;
    s32 unk_3E4;
    s32 unk_3E8;
    u8 unk_3EC;
    s32 unk_3F0;
    s32 unk_3F4;
    u8 unk_3F8;
    u8 unk_3F9;
    u8 unk_3FA;  // the id is "desert"
    u8 unk_3FB;  // the id is "rally"

    Unk_020a58ac(const Unk_020069b8& id);
    ~Unk_020a58ac();
    void func_020a5320();
    void func_020a5528();

    // 0x020a0350..0x020a5320 (not decompiled yet).
    void func_020a074c();
    void func_020a0444();
    void func_020a13e8(int i, const Unk_020738a0_Vec& to, const Unk_020738a0_Vec& from);
    u8 func_020a1550(Unk_020a58ac_244* w, const std::vector<Unk_0205d438_Hit>& hits);
    void func_020a15f0(Unk_020a58ac_244* w, std::vector<Unk_0205d438_Hit>* hits);
    void func_020a17c0();
    void func_020a0a74(int i, const Unk_020738a0_Vec& p);
    void func_020a25a8();
    void func_020a2238(const Unk_020069b8& id);
    void func_020a2e18(const Unk_020069b8& id);
    void func_020a2e48(const MtxFx43* m, BOOL update);
    void func_020a2f1c();
    void func_020a32a4();
    void func_020a35c0();
    void func_020a3fe4();
    void func_020a49a0();
    fx32 func_020a4f4c();
    void func_020a5024();
};

#endif
