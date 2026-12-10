// 0x020abbc8..0x020abe68 (.text), 0x020e2aac..0x020e2b7c (.data: the vtable, the string pool): ARM.
//
// Unk_020ac75c (src/unk_020abbc8.h), the camera of kind 2 (src/unk_02097eb0.h; overlay 2's Unk_027e0bac makes it):
// a chase camera. Its settings are read from the script "config/cameras": the table in "cameras" whose key is the name
// func_02094c00(data_020ffc58) gives holds "Chase2Height", "Chase2Distance", ...; the fields are named after their
// keys. vf7 (0x020abe68, between this object and src/unk_020ac714.cpp, still the ROM's code; its draft is
// docs/drafts/unk_020abbc8_vf7.cpp.txt) turns the camera's forward row (unk_74) toward the car's, keeps the distance
// (unk_80) between "Chase2Distance" and that times "Chase2DistanceMultiplier" by the car's speed, swings the camera
// round (unk_84, up to pi) after a second of driving backward, and raises it (unk_A0) after the car has been in the
// air.
// REVISIT: this file and src/unk_020ac714.cpp are one object in the ROM (0x020abbc8..0x020ac838), split around vf7.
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
#include "unk_020abbc8.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" const char* func_02094c00(Unk_020ffc58* p);

// ---- the unit ----

void Unk_020ac75c::vf6() {
    Unk_020e1afc::vf6();
    unk_68 = 0;
    unk_84 = 0;
    unk_AC = 0;
    unk_80 = distance;
    unk_A0 = 0;
    unk_8C = 0;
    unk_88 = 0;
    unk_A4 = 0;
    unk_A8 = 0;
    unk_74.x = 0;
    unk_74.y = 0;
    unk_74.z = FX32_ONE;
}

void Unk_020ac75c::func_020abbd8() {
    Unk_020ffc58* list = data_020ffc58;
    Unk_02060598_Ptr script = Unk_02060a0c::getInstance()->func_02060598(Unk_02044310("config/cameras"));
    Unk_02053a78 cameras = script->getGlobal("cameras");
    if (cameras.type == 4) {
        for (Unk_02053a78 key = cameras.first(); key.type != 0; key = cameras.next(key)) {
            Unk_02053a78 camera = cameras.get(key);
            BOOL found = Unk_020069b8(key.toString()) == Unk_020069b8(func_02094c00(list));
            if (found) {
                height = camera.getNumber("Chase2Height");
                distance = camera.getNumber("Chase2Distance");
                unk_2C = camera.getNumber("Chase2FOV");
                directionDamp = camera.getNumber("Chase2DirectionDamp");
                directionDampInAir = camera.getNumber("Chase2DirectionDampInAir");
                distanceMultiplier = camera.getNumber("Chase2DistanceMultiplier");
                lookAtOffset = camera.getNumber("Chase2LookAtOffset");
            }
        }
    }
}

#include <nitro/codereset.h>
