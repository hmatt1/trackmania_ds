// Overlay 2, 0x02110e78..0x02110f80 (.text): ARM code.
//
// Unk_ov002_0211171c (src/unk_ov002_0211171c.h), a player that drives a recorded ghost: vf14, vf8 and vf5. vf8 takes
// the last race's recording (data_020ffc60->unk_14) when unk_D0 is -1 and starts it reading.
// REVISIT: this file and src/unk_ov002_0211149c.cpp are one object in the ROM (0x02110e78..0x02111758), split around
// vf9 (0x02110f80), which is still the ROM's code (its draft is docs/drafts/unk_ov002_02110e78_vf9.cpp.txt).
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02110e78_notes.md.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"

#include <nitro/code32.h>

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {};

#include "unk_ov002_0211171c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The recordings (src/unk_0209d598.cpp); only what this file uses.
struct Unk_020ffc60 {
    u8 unk_00[0x14];
    Unk_Ptr<Unk_0209f3d8> unk_14;  // the last race's
};

extern "C" Unk_020ffc60* data_020ffc60;

// ---- the unit ----

void Unk_ov002_0211171c::vf14() {
    vf4(0);
}

void Unk_ov002_0211171c::vf8() {
    Unk_ov002_02110e00::vf8();
    if (unk_D0 == -1) {
        unk_D4 = data_020ffc60->unk_14.ptr;
        if (unk_D4.ptr) {
            unk_D4.ptr->func_0209f148(1, 0, 0);
        }
    } else if (unk_D4.ptr) {
        unk_D4.ptr->func_0209f2e4();
        unk_D4.ptr->func_0209f148(1, 0, 0);
    }
    unk_B5 = 1;
}

void Unk_ov002_0211171c::vf5() {
    unk_B5 = 0;
}
