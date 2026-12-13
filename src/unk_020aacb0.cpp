// 0x020aacb0..0x020abbc8 (.text, ARM), 0x020e29c0..0x020e2aac (.data): Unk_020abae4, the camera of kind 1 (Chase1).
#include <nitro.h>

#include "unk_02097eb0.h"
#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
const char* func_02094c00(Unk_020ffc58* p);
void func_01ff9748(MtxFx43* m, const VecFx32* t, const VecFx32* s, const VecFx32* r);
}

// ---- the unit ----

// The game's vector (src/unk_020a58ac.h and src/unk_02098040.cpp have the same class).
// REVISIT: the operators are guessed (as in src/unk_02098040.cpp): built by the constructor, whose arguments are
// evaluated z, y, x.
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
    Unk_020738a0_Vec& operator=(const Unk_020738a0_Vec& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    Unk_020738a0_Vec& operator+=(const Unk_020738a0_Vec& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
    Unk_020738a0_Vec& operator*=(fx32 s) {
        x = FX_MulInline(x, s);
        y = FX_MulInline(y, s);
        z = FX_MulInline(z, s);
        return *this;
    }
    Unk_020738a0_Vec operator*(fx32 s) const {
        return Unk_020738a0_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
    Unk_020738a0_Vec operator/(fx32 d) const {
        return *this * FX_Inv(d);
    }
    Unk_020738a0_Vec operator-() const {
        return Unk_020738a0_Vec(-x, -y, -z);
    }
    fx32 dot(const Unk_020738a0_Vec& o) const {
        return FX32_CAST(((s64)x * o.x + (s64)y * o.y + (s64)z * o.z + 0x800LL) >> FX32_SHIFT);
    }
    Unk_020738a0_Vec& normalize() {
        if (x == 0 && y == 0 && z == 0) {
            x = 0;
            y = 0;
            z = FX32_ONE;
        } else {
            VEC_Normalize(this, this);
        }
        return *this;
    }
};

typedef Unk_020738a0_Vec V;

static inline V operator-(const VecFx32& a, const VecFx32& b) {
    return V(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline V operator+(const VecFx32& a, const VecFx32& b) {
    return V(a.x + b.x, a.y + b.y, a.z + b.z);
}

// A row of the target matrix as the game's vector.
#define ROW(v) (*(const V*)&(v))

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as in src/unk_0205383c.cpp.
static inline int Unk_radToIdx(fx32 rad) {
    bool neg = rad < 0;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

struct Unk_020abae4 : Unk_020e1afc {
    u8 unk_68;  // set once unk_74 and unk_80 have been taken from the car
    fx32 height;
    fx32 distance;
    V unk_74;  // the forward row, following the car's
    V unk_80;  // the up row, following the car's
    fx32 unk_8C;  // the distance
    fx32 unk_90;  // the swing round the up axis (0..pi)
    s32 unk_94;
    s32 unk_98;
    fx32 directionDamp;
    fx32 directionDampInAir;
    fx32 upDamp;
    fx32 distanceMultiplier;
    fx32 lookAtOffset;
    fx32 rollDamp;
    fx32 unk_B4;  // extra distance while upside down in the air (0..3.0)
    fx32 unk_B8;  // how far the camera is raised
    s32 unk_BC;  // frames in the air (0..200)
    s32 unk_C0;  // frames driving backward
    u8 unk_C4;  // set while driving backward

    Unk_020abae4();
    virtual int vf11() { return 1; }
    virtual int vf3() { return 1; }
    virtual ~Unk_020abae4();
    virtual void vf6();
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    void func_020aacc0();
};

Unk_020abae4::Unk_020abae4() : Unk_020e1afc(1) {
    unk_68 = 0;
    height = 0x2a00;
    distance = 0x6333;
    directionDamp = 0xa000;
    directionDampInAir = 0x9b000;
    upDamp = 0x2000;
    distanceMultiplier = 0x1266;
    lookAtOffset = 0x4800;
    rollDamp = 0;
    unk_B8 = 0;
    unk_C0 = 0;
    unk_2C = 0x32000;
    func_020aacc0();
    vf6();
}

Unk_020abae4::~Unk_020abae4() {}

void Unk_020abae4::vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    Unk_020e1afc::vf7(target, vel, flag);
    if (!unk_68) {
        unk_74 = ROW(target->unk_18);
        unk_80 = ROW(target->unk_0C);
        unk_68 = 1;
    }
    V step = (ROW(target->unk_18) - unk_74) / (flag ? directionDampInAir : directionDamp);
    unk_74 = unk_74 + step;
    unk_74.normalize();
    if (unk_74.dot(ROW(target->unk_18)) < 0) {
        unk_74 = ROW(target->unk_00).dot(unk_74) < 0 ? -ROW(target->unk_00) : ROW(target->unk_00);
    }
    V up = ROW(target->unk_0C);
    if (up.y < -0x132 && flag) {
        up = V(0, FX32_ONE, 0);
        unk_B4 += 0xa4;
    } else {
        up.x /= 2;
        up.z /= 2;
        up.normalize();
        unk_B4 -= 0xf6;
    }
    if (unk_B4 < 0) {
        unk_B4 = 0;
    }
    if (unk_B4 > 0x3000) {
        unk_B4 = 0x3000;
    }
    V upStep = (up - unk_80) / upDamp;
    unk_80 = unk_80 + upStep;
    unk_80.normalize();
    if (rollDamp) {
        fx32 y = unk_80.y;
        fx32 z = unk_80.z;
        fx32 x = unk_80.x;
        fx32 dx = rollDamp * -x;
        fx32 dy = rollDamp * (FX32_ONE - y);
        fx32 dz = rollDamp * -z;
        unk_80.x = x + (dx >> FX32_SHIFT);
        unk_80.y = y + (dy >> FX32_SHIFT);
        unk_80.z = z + (dz >> FX32_SHIFT);
    }
    fx32 mag = VEC_Mag(vel);
    fx32 d = distance + FX_MUL(mag, 0xcdu);
    fx32 max = FX_MulInline(distance, distanceMultiplier);
    if (d > max) {
        d = max;
    }
    unk_8C += FX_MulInline(d - unk_8C, 0x100);
    fx32 fwd = ((const V*)vel)->dot(ROW(target->unk_18));
    if (unk_C4 && fwd > 0x266) {
        unk_C4 = 0;
    } else if (!unk_C4 && fwd < -0x28cc) {
        unk_C4 = 1;
    }
    if (unk_C4) {
        unk_C0++;
    } else {
        unk_C0 = 0;
    }
    if (unk_C0 > 60) {
        unk_90 += 0x98;
    } else {
        unk_90 -= 0x98;
    }
    if (unk_90 < 0) {
        unk_90 = 0;
    }
    if (unk_90 > 0x3244) {
        unk_90 = 0x3244;
    }
    if (vf2()) {
        MtxFx43 rot;
        fx32 ang = unk_90;
        const VecFx32* axis = &unk_80;
        MTX_RotAxis43(&rot, axis, FX_SinIdx(Unk_radToIdx(ang)), FX_CosIdx(Unk_radToIdx(ang)));
        V a = unk_74 * -(unk_8C + unk_B4);
        MTX_MultVec33(&a, (MtxFx33*)&rot, &a);
        V off = a;
        off += unk_80 * height;
        V pos = ROW(target->unk_24) + off;
        V b = unk_74 * lookAtOffset;
        MTX_MultVec33(&b, (MtxFx33*)&rot, &b);
        V look = pos + b;
        if (look.y < 0x59a) {
            look.y = 0x59a;
        }
        if (pos.y < 0xd9a) {
            V d1 = look - pos;
            fx32 len = VEC_Mag(&d1);
            V n1(look.x - pos.x, look.y - 0xd9a, look.z - pos.z);
            n1.normalize();
            n1 *= len;
            pos = look - n1;
        }
        if (flag == 1 && unk_BC > 15 && pos.y - height / 2 < target->unk_24.y) {
            unk_B8 += 0x15c;
        } else {
            unk_B8 -= 0x11f;
        }
        if (unk_B8 < 0) {
            unk_B8 = 0;
        }
        if (unk_B8 > 0x2400) {
            unk_B8 = 0x2400;
        }
        if (unk_B8 != 0) {
            V d2 = look - pos;
            fx32 len = VEC_Mag(&d2);
            fx32 py = pos.y;
            py += unk_B8;
            V n2(look.x - pos.x, look.y - py, look.z - pos.z);
            n2.normalize();
            n2 *= len;
            pos = look - n2;
        }
        func_01ff9748(&unk_38, &pos, &look, &unk_80);
    }
    if (flag) {
        unk_BC++;
    } else {
        unk_BC--;
    }
    if (unk_BC < 0) {
        unk_BC = 0;
    }
    if (unk_BC > 200) {
        unk_BC = 200;
    }
}

void Unk_020abae4::vf6() {
    Unk_020e1afc::vf6();
    unk_68 = 0;
    unk_90 = 0;
    unk_C4 = 0;
    unk_8C = distance;
    unk_B8 = 0;
    unk_98 = 0;
    unk_94 = 0;
    unk_B4 = 0;
    unk_BC = 0;
    unk_C0 = 0;
    unk_80.x = 0;
    unk_80.y = FX32_ONE;
    unk_80.z = 0;
    unk_74.x = 0;
    unk_74.y = 0;
    unk_74.z = FX32_ONE;
}

void Unk_020abae4::func_020aacc0() {
    Unk_020ffc58* list = data_020ffc58;
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/cameras"));
    Unk_02053a78 cameras = script->getGlobal("cameras");
    if (cameras.type == 4) {
        for (Unk_02053a78 key = cameras.first(); key.type != 0; key = cameras.next(key)) {
            Unk_02053a78 camera = cameras.get(key);
            BOOL found = Unk_020069b8(key.toString()) == Unk_020069b8(func_02094c00(list));
            if (found) {
                height = camera.getNumber("Chase1Height");
                distance = camera.getNumber("Chase1Distance");
                unk_2C = camera.getNumber("Chase1FOV");
                directionDamp = camera.getNumber("Chase1DirectionDamp");
                directionDampInAir = camera.getNumber("Chase1DirectionDampInAir");
                upDamp = camera.getNumber("Chase1UpDamp");
                rollDamp = camera.getNumber("Chase1RollDamp");
                distanceMultiplier = camera.getNumber("Chase1DistanceMultiplier");
                lookAtOffset = camera.getNumber("Chase1LookAtOffset");
            }
        }
    }
}

#include <nitro/codereset.h>
