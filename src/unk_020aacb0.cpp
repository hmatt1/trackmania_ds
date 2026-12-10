// 0x020aacb0..0x020aaf88 (.text), 0x020e29c0..0x020e2aac (.data: the vtable, the string pool): ARM.
//
// Unk_020abae4 (src/unk_020aacb0.h), the camera of kind 1 (src/unk_02097eb0.h; overlay 2's Unk_027e0bac makes it):
// a chase camera, Unk_020ac75c's (src/unk_020abbc8.h) with an up row of its own. Its settings are read from the
// script "config/cameras": the table in "cameras" whose key is the name func_02094c00(data_020ffc58) gives holds
// "Chase1Height", "Chase1Distance", ...; the fields are named after their keys. vf7 (0x020aaf88, between this object
// and src/unk_020aba9c.cpp, still the ROM's code; its draft is docs/drafts/unk_020aacb0_vf7.cpp.txt) works as
// Unk_020ac75c's, and also turns the up row (unk_80) toward the car's by "Chase1UpDamp" (toward the world's up when
// the car is upside down in the air, when the camera also moves out by unk_B4), pulls it upright by "Chase1RollDamp",
// and turns the view round it.
// REVISIT: this file and src/unk_020aba9c.cpp are one object in the ROM (0x020aacb0..0x020abbc8), split around vf7.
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

// Here so that the class's inline functions are ARM.
#include "unk_020aacb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" const char* func_02094c00(Unk_020ffc58* p);

// ---- the unit ----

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
