// Overlay 2, 0x021123b0..0x021125a8 (.text), 0x0212d3ac..0x0212d3f0 (.data): ARM code.
//
// Unk_ov002_02112538 (src/unk_ov002_02112538.h), the player another console drives in a network race: vf9 turns the
// car's wheels by unk_D0 (the state's bits 8..14), vf8 resets the ring, vf2 reads the wheels' places, the destructor,
// the constructor and the vtable.
// REVISIT: this file and src/unk_ov002_02111d04.cpp are one object in the ROM (0x02111d04..0x021125a8), split around
// func_ov002_02111f44 (0x02111f44), which is still the ROM's code (its draft is docs/drafts/unk_ov002_02111f44.cpp.txt).
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02111d04_notes.md. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"

#include <nitro/code32.h>

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {};

#include "unk_ov002_02112538.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The vehicles' settings (src/unk_020a863c.cpp); only func_020a8700 is called here.
struct Unk_020ffca8 {
    void func_020a8700(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear, s32* a, s32* b);
};

extern "C" {
extern Unk_020ffca8* data_020ffca8;

MtxFx43* func_ov002_021108fc(Unk_ov002_02110e00* p);
}

// ---- the unit ----

Unk_ov002_02112538::Unk_ov002_02112538(s32 a)
    : Unk_ov002_02110e00(a), unk_CC(0), unk_D0(0), unk_D4(0), unk_D8(0), unk_DC(2), unk_E0(2), unk_E4(1) {
    unk_3A8.x = 0;
    unk_3A8.y = 0;
    unk_3A8.z = 0;
}

Unk_ov002_02112538::~Unk_ov002_02112538() {}

void Unk_ov002_02112538::vf2() {
    Unk_ov002_02110e00::vf2();
    s32 a = 0;
    s32 b = 0;
    data_020ffca8->func_020a8700(unk_04, &unk_B4, &unk_C0, &a, &b);
}

void Unk_ov002_02112538::vf8() {
    Unk_ov002_02110e00::vf8();
    unk_D8 = 0;
    unk_E4 = 1;
    unk_E0 = data_020ffc5c->unk_00 ? 11 : 2;
    unk_DC = 0;
    unk_D4 = 0;
    unk_CC = 0;
    unk_D0 = 0;
    unk_3A8.x = 0;
    unk_3A8.y = 0;
    unk_3A8.z = 0;
    for (s32 i = 0; i < 16; i++) {
        unk_E8[i].unk_28 = 0;
    }
}

void Unk_ov002_02112538::vf9(int a) {
    Unk_ov002_02110e00::vf9(a);
    Unk_ov002_02110e00_Car* car = unk_4C;
    if (car->unk_084 != 0) {
        return;
    }
    func_ov002_021108fc(this);
    unk_CC += unk_D0;
    while (unk_CC > 0x6488) {
        unk_CC -= 0x6488;
    }
    car->unk_2B4 = unk_CC;
}

