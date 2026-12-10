// Overlay 2, 0x02111d04..0x02111f44 (.text): ARM code.
//
// Unk_ov002_02112538 (src/unk_ov002_02112538.h), the player another console drives in a network race:
// func_ov002_02111d54 puts each state the network game's state (src/unk_0203ff90.cpp) receives into a ring of 16,
// vf13 does nothing, func_ov002_02111d04 puts the player at its start place.
// REVISIT: this file and src/unk_ov002_021123b0.cpp are one object in the ROM (0x02111d04..0x021125a8), split around
// func_ov002_02111f44 (0x02111f44), which is still the ROM's code (its draft, docs/drafts/unk_ov002_02111f44.cpp.txt,
// moves the player once a frame: to this frame's state, else towards the next one received).
// The functions come in the reverse of their order here. See docs/2026-12-10_object_ov002_02111d04_notes.md. Names
// are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_ov002_02110e00.h"
#include "unk_0203ff90.h"
#include <nitro/code32.h>

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {};

#include "unk_ov002_02112538.h"

// ---- the unit ----

// Sign-extends the 16-bit value in v.
#define UNK_OV002_02112538_SEXT16(v)     if ((v) & 0x8000) {                      (v) |= 0xffff0000;               }

void func_ov002_02111d54(Unk_ov002_02112538* p, const Unk_020f3618_14* s) {
    u32 seq = s->unk_18 & 0xff;
    if (p->unk_DC == p->unk_E0) {
        p->unk_D8 = seq - 1;
    }
    s32 d;
    if ((p->unk_D8 & 0x80) && !(seq & 0x80)) {
        d = (seq | 0x100) - (p->unk_D8 & 0xff);
    } else {
        d = seq - (p->unk_D8 & 0xff);
    }
    if (d < 0) {
        return;
    }
    if (p->unk_DC != 0) {
        p->unk_DC -= d;
    }
    if (p->unk_DC < 0) {
        p->unk_DC = 0;
    }
    Unk_ov002_02112538_State* e = &p->unk_E8[(p->unk_D4 + d) % 16];
    e->unk_00 = s->unk_00;
    e->unk_04 = s->unk_04;
    e->unk_08 = s->unk_08;
    e->unk_0C = s->unk_0C.unk_00 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_0C);
    e->unk_10 = (s->unk_0C.unk_00 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_10);
    e->unk_14 = s->unk_0C.unk_04 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_14);
    e->unk_18 = (s->unk_0C.unk_04 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_18);
    e->unk_1C = s->unk_0C.unk_08 & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_1C);
    e->unk_20 = (s->unk_0C.unk_08 >> 16) & 0xffff;
    UNK_OV002_02112538_SEXT16(e->unk_20);
    e->unk_28 = 1;
    e->unk_29 = 1;
    e->unk_24 = s->unk_18;
    u32 f = s->unk_18;
    u16 h = s->unk_1C;
    u32 a = h | ((f & 0x20000) >> 1);
    p->unk_AD = (f & 0x10000) != 0;
    p->vf10(a << 5);
}

void Unk_ov002_02112538::vf13() {}

void func_ov002_02111d04(Unk_ov002_02112538* p) {
    MtxFx43 m;
    MTX_Identity43(&m);
    m.m[3][0] = -0x7cffff + p->unk_50 * 0x4000;
    m.m[3][1] = -0x27fff;
    m.m[3][2] = -0x7cffff;
    p->func_ov002_02110bd8(&m);
}
