// Overlay 2, 0x0211149c..0x02111758 (.text), 0x0212d30c..0x0212d368 (.data): ARM code.
//
// Unk_ov002_0211171c (src/unk_ov002_0211171c.h), a player that drives a recorded ghost (Unk_0209f3d8,
// src/unk_0209f3d8.h): vf4, vf2, the destructor, the constructor, the vtable and the string. vf2 loads the recording
// "ghosts/<track>/<...>/<n>/<name>.bin" unless unk_D0 is -1, 3 or 4 (-1: the last race's, which vf8 takes).
// REVISIT: this file and src/unk_ov002_02110e78.cpp are one object in the ROM (0x02110e78..0x02111758), split around
// vf9 (0x02110f80), which is still the ROM's code (its draft is docs/drafts/unk_ov002_02110e78_vf9.cpp.txt).
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02110e78_notes.md.
#include <nitro.h>
#include <stdio.h>

#include "unk_020ffc58.h"

#include "unk_ov002_02110e00.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"

#include <nitro/code32.h>

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {};

#include "unk_ov002_0211171c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The vehicles' settings (src/unk_020a863c.cpp); only func_020a8700 is called here.
struct Unk_020ffca8 {
    void func_020a8700(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear, s32* a, s32* b);
};

// The recordings (src/unk_0209d598.cpp); only what this file uses.
struct Unk_020ffc60 {
    Unk_Ptr<Unk_0209f3d8> func_0209d858();
};

extern "C" {
extern Unk_020ffca8* data_020ffca8;
extern Unk_020ffc60* data_020ffc60;

const char* func_02094c00(Unk_020ffc58* p);
const char* func_02094bb4(Unk_020ffc58* p);
const char* func_02094b90(Unk_020ffc58* p, s32 n);
void func_ov002_0210c270(Unk_ov002_02110e00_Car* car, int a);
}

// ---- the unit ----

Unk_ov002_0211171c::Unk_ov002_0211171c(s32 a)
    : Unk_ov002_02110e00(a), unk_B4(0), unk_B5(0), unk_D0(-1), unk_D8(0) {
}

Unk_ov002_0211171c::~Unk_ov002_0211171c() {
}

void Unk_ov002_0211171c::vf2() {
    Unk_ov002_02110e00::vf2();
    if (unk_D0 != -1 && unk_D0 != 4 && unk_D0 != 3) {
        Unk_020ffc58* s = data_020ffc58;
        s32 n = s->unk_2C;
        char path[0x60];
        snprintf(path, sizeof(path), "ghosts/%s/%s/%d/%s.bin", func_02094c00(s), func_02094bb4(s), n,
                 func_02094b90(s, getD0()));
        unk_D4 = data_020ffc60->func_0209d858();
        unk_D4.ptr->func_0209e254(path);
        unk_D4.ptr->func_0209f148(1, 0, 0);
    }
    s32 a = 0;
    s32 b = 0;
    data_020ffca8->func_020a8700(unk_04, &unk_B8, &unk_C4, &a, &b);
}

void Unk_ov002_0211171c::vf4(int a) {
    Unk_ov002_02110e00::vf4(a);
    func_ov002_0210c270(unk_4C, a);
}
