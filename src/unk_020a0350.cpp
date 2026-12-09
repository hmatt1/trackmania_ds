// 0x020a0350..0x020a0444: Unk_020a58ac_244 (the wheels, src/unk_020a58ac.h) and four small functions on
// Unk_020a58ac that overlay 2 and the ITCM code call. No data. See docs/2026-12-09_object_020a0330_notes.md.
//
// Why a file of its own: 0x020a2f1c (the physics file after it) calls the constructor 0x020a037c and the empty
// destructor 0x020a0378, which the compiler inlines when they are in the same file (tested); with them elsewhere
// 0x020a2f1c matches.
#include <nitro.h>

#define UNK_020069B8_NO_FUNC_02044DB4
#include "unk_020a58ac.h"

#include <nitro/code32.h>

// Three words and a byte (0x020a0420 copies one to unk_2E8..unk_2F4).
struct Unk_020a58ac_2E8 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 unk_0C;
};

// 0x020a0420 (called from overlay 2).
void func_020a0420(Unk_020a58ac* p, const Unk_020a58ac_2E8* s) {
    p->unk_2E8 = s->unk_00;
    p->unk_2EC = s->unk_04;
    p->unk_2F0 = s->unk_08;
    p->unk_2F4 = s->unk_0C;
}

// 0x020a0410 (called from the ITCM code 0x01fff580).
s32 func_020a0410(Unk_020a58ac* p, int i) {
    return p->unk_244[i]->unk_44;
}

// 0x020a0408 (called from overlay 2).
void func_020a0408(Unk_020a58ac* p, u8 v) {
    p->unk_315 = v;
}

// 0x020a03fc (called from overlay 2).
void func_020a03fc(Unk_020a58ac* p) {
    p->unk_369 = 0;
}

// 0x020a037c: Unk_020a58ac_244's constructor (0x020a2f1c makes the four with new).
Unk_020a58ac_244::Unk_020a58ac_244(const Unk_020738a0_Vec& a, const Unk_020738a0_Vec& b, s32 v30, s32 v34, s32 v3C,
                                   s32 v40)
    : unk_00(0), unk_04(0, 0, 0), unk_10(a), unk_1C(b), unk_28(0), unk_2C(0), unk_30(v30),
      unk_34(v34), unk_38(0), unk_3C(v3C), unk_40(v40), unk_44(0) {}

// 0x020a0378 (empty, kept out of line).
Unk_020a58ac_244::~Unk_020a58ac_244() {}

// 0x020a0350.
void Unk_020a58ac_244::func_020a0350() {
    unk_28 = 0;
    unk_2C = 0;
    unk_00 = 0;
    unk_04.x = 0;
    unk_04.y = 0;
    unk_04.z = 0;
    unk_38 = 0;
    unk_44 = 0;
}
