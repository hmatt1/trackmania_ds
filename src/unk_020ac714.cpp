// 0x020ac714..0x020ac838 (.text): ARM.
//
// The constructor and destructor of Unk_020ac75c, the camera of kind 2 (src/unk_020abbc8.h, src/unk_020abbc8.cpp).
// REVISIT: this file and src/unk_020abbc8.cpp are one object in the ROM (0x020abbc8..0x020ac838), split around vf7
// (0x020abe68), which is still the ROM's code (its draft is docs/drafts/unk_020abbc8_vf7.cpp.txt).
// The functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_02097eb0.h"

#include <nitro/code32.h>

// Here so that the class's inline functions are ARM.
#include "unk_020abbc8.h"

Unk_020ac75c::Unk_020ac75c() : Unk_020e1afc(2) {
    unk_68 = 0;
    height = 0x2a00;
    distance = 0x6333;
    directionDamp = 0xa000;
    directionDampInAir = 0x9b000;
    distanceMultiplier = 0x1266;
    lookAtOffset = 0x4800;
    unk_A0 = 0;
    unk_A8 = 0;
    unk_2C = 0x32000;
    func_020abbd8();
    vf6();
}

Unk_020ac75c::~Unk_020ac75c() {}

#include <nitro/codereset.h>
