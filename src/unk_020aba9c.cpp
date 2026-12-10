// 0x020aba9c..0x020abbc8 (.text): ARM.
//
// The constructor and destructor of Unk_020abae4, the camera of kind 1 (src/unk_020aacb0.h, src/unk_020aacb0.cpp).
// REVISIT: this file and src/unk_020aacb0.cpp are one object in the ROM (0x020aacb0..0x020abbc8), split around vf7
// (0x020aaf88), which is still the ROM's code (its draft is docs/drafts/unk_020aacb0_vf7.cpp.txt).
// The functions come in the reverse of their order here.
#include <nitro.h>

#include "unk_02097eb0.h"

#include <nitro/code32.h>

// Here so that the class's inline functions are ARM.
#include "unk_020aacb0.h"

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

#include <nitro/codereset.h>
