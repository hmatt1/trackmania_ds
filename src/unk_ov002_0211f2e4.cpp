// Overlay 2, 0x0211f2e4..0x0211fa40 (.text), 0x0212da6c..0x0212db20 (.data: the vtable, the string pool): one
// translation unit, all ARM code.
//
// Unk_ov002_0211f8b4, the camera of kind 3 (src/unk_02097eb0.h; overlay 2's Unk_027e0bac makes one of each kind, this
// one with the constructor's switch over kinds 0..10): a camera fixed to the car, at camPos looking at camTarget in
// the car's frame. Kind 3 reads its place from the script "config/cameras", as src/unk_020abbc8.cpp does: the table
// in "cameras" whose key is the name func_02094c00(data_020ffc58) gives holds "BumperCamPos", "BumperCamTarget",
// "BumperCamFOV" and "BumperCamUpDamp" ("BonnetCam..." for the other branch, which kind 3 never takes); the fields are
// named after their keys. vf7 raises the up row by upDamp and, with unk_84 set, moves the camera 0.15 along it.
// The functions come in the reverse of their order here, after the copies of the class's inline functions. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02097eb0.h"
#include "unk_020069b8.h"
#include "unk_02053a78.h"
#include "unk_02060598.h"
#include "unk_02060a0c.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" const char* func_02094c00(Unk_020ffc58* p);
extern "C" void func_02057654(MtxFx43* dst, const VecFx32* pos, const VecFx32* dir, const VecFx32* up);

// The game's vector, as src/unk_02098040.cpp has it (here built from a VecFx32).
// REVISIT: operator- and operator* are guessed, as there: built by the constructor, they give vf7's code.
struct Unk_020738a0_Vec : VecFx32 {
    Unk_020738a0_Vec() {}
    Unk_020738a0_Vec(fx32 x_, fx32 y_, fx32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Unk_020738a0_Vec(const VecFx32& o) {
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
    Unk_020738a0_Vec operator*(fx32 s) const {
        return Unk_020738a0_Vec(FX_MulInline(x, s), FX_MulInline(y, s), FX_MulInline(z, s));
    }
};

inline Unk_020738a0_Vec operator-(const VecFx32& a, const VecFx32& b) {
    return Unk_020738a0_Vec(a.x - b.x, a.y - b.y, a.z - b.z);
}

// ---- the unit ----

struct Unk_ov002_0211f8b4 : Unk_020e1afc {
    VecFx32 camPos;
    VecFx32 camTarget;
    fx32 upDamp;
    u8 unk_84;  // REVISIT: nothing in this unit sets it; with it set vf7 moves the camera along the up row.

    Unk_ov002_0211f8b4(s32 kind);
    virtual ~Unk_ov002_0211f8b4() {}
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual int vf11();
    void func_ov002_0211f334();
};

Unk_ov002_0211f8b4::Unk_ov002_0211f8b4(s32 kind) : Unk_020e1afc(kind) {
    camPos.x = 0;
    camPos.y = 0;
    camPos.z = -0xefff;
    camTarget.x = 0;
    camTarget.y = 0;
    camTarget.z = 0;
    upDamp = 0;
    unk_84 = 0;
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
        break;
    case 6:
        camPos.x = 0;
        camPos.y = FX32_CONST(5);
        camPos.z = -0x1fff;
        break;
    case 7:
        camPos.x = -0x4fff;
        camPos.y = FX32_CONST(2);
        camPos.z = 0;
        break;
    case 8:
        camPos.x = FX32_CONST(5);
        camPos.y = FX32_CONST(2);
        camPos.z = 0;
        break;
    case 9:
        camPos.x = 0;
        camPos.y = FX32_CONST(2);
        camPos.z = FX32_CONST(5);
        break;
    case 10:
        camPos.x = 0;
        camPos.y = FX32_CONST(2.25);
        camPos.z = -0x4fff;
        break;
    case 3:
        camPos.x = 0;
        camPos.y = 0;
        camPos.z = FX32_CONST(2.35);
        camTarget.x = 0;
        camTarget.y = 0;
        camTarget.z = FX32_CONST(2.5);
        break;
    }
    func_ov002_0211f334();
}

// REVISIT: the locals are declared at the top in this order for their stack slots (up lowest, p highest), and the
// copy to unk_14 goes through the vector's constructor (all three fields loaded, then stored); what the original
// wrote is not known.
void Unk_ov002_0211f8b4::vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag) {
    Unk_020738a0_Vec up;
    Unk_020738a0_Vec pos;
    Unk_020738a0_Vec up2;
    VecFx32 t;
    VecFx32 p;
    Unk_020e1afc::vf7(target, vel, flag);
    p.x = camPos.x;
    p.y = camPos.y;
    p.z = camPos.z;
    MTX_MultVec43(&p, (const MtxFx43*)target, &p);
    unk_14 = Unk_020738a0_Vec(p);
    t.x = camTarget.x;
    t.y = camTarget.y;
    t.z = camTarget.z;
    MTX_MultVec43(&t, (const MtxFx43*)target, &t);
    // unk_20..unk_28 (the base's) hold the direction to the target.
    *(VecFx32*)&unk_20 = t - unk_14;
    if (unk_04 == 3) {
        up.x = target->unk_0C.x;
        up.y = target->unk_0C.y;
        up.z = target->unk_0C.z;
        pos.x = unk_14.x;
        pos.y = unk_14.y;
        pos.z = unk_14.z;
        if (upDamp != 0 && !unk_84) {
            up.y += upDamp;
            if (up.x == 0 && up.y == 0 && up.z == 0) {
                up.x = 0;
                up.y = 0;
                up.z = FX32_ONE;
            } else {
                VEC_Normalize(&up, &up);
            }
        }
        if (unk_84) {
            pos += up * FX32_CONST(0.15);
        }
        if (up.y < 0 && pos.y < FX32_ONE) {
            pos.y = FX32_ONE;
        }
        func_02057654(&unk_38, &pos, (const VecFx32*)&unk_20, &up);
    } else {
        up2 = Unk_020738a0_Vec(0, FX32_ONE, 0);
        func_02057654(&unk_38, &unk_14, (const VecFx32*)&unk_20, &up2);
    }
}

void Unk_ov002_0211f8b4::func_ov002_0211f334() {
    if (unk_04 != 3) {
        return;
    }
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/cameras"));
    Unk_020ffc58* list = data_020ffc58;
    Unk_02053a78 cameras = script->getGlobal("cameras");
    if (cameras.type == 4) {
        for (Unk_02053a78 key = cameras.first(); key.type != 0; key = cameras.next(key)) {
            Unk_02053a78 camera = cameras.get(key);
            BOOL found = Unk_020069b8(key.toString()) == Unk_020069b8(func_02094c00(list));
            if (found) {
                if (unk_04 == 3) {
                    *(Unk_020704ec_Result*)&camPos = camera.get("BumperCamPos").func_020704ec();
                    *(Unk_020704ec_Result*)&camTarget = camera.get("BumperCamTarget").func_020704ec();
                    unk_2C = camera.getNumber("BumperCamFOV");
                    upDamp = camera.getNumber("BumperCamUpDamp");
                } else {
                    *(Unk_020704ec_Result*)&camPos = camera.get("BonnetCamPos").func_020704ec();
                    *(Unk_020704ec_Result*)&camTarget = camera.get("BonnetCamTarget").func_020704ec();
                    unk_2C = camera.getNumber("BonnetCamFOV");
                    upDamp = 0;
                }
            }
        }
    }
}

int Unk_ov002_0211f8b4::vf11() {
    return 1;
}

#include <nitro/codereset.h>
