// 0x020a0350..0x020a0444: Unk_020a58ac_244 (the wheels, src/unk_020a58ac.h) and four small functions on
// Unk_020a58ac that overlay 2 and the ITCM code call. No .data.
// 0x01fff258..0x01fff43c (.itcm): a word (0x333) and the wheels' five per-frame methods, at the end.
// See docs/2026-12-09_object_020a0330_notes.md.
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

// ======== ITCM (0x01fff258 .. 0x01fff43c) ========
// A word of data, then five functions; they come in the reverse of their order here.
#include <nitro/itcm_begin.h>

// 0x01fff258: the cap of the turn func_01fff25c adds to unk_38 (src/unk_020a58ac.cpp has its own 0x333 for the same
// cap, data_020e1e68).
static fx32 data_01fff258 = 0x333;

// v kept between lo and hi.
// REVISIT: the three copies (lo first) only give the ROM's loads and registers; func_01fff384 has the same code
// inline, which is why this is a helper and not a call to func_01fff35c (that is defined after it). What the
// original wrote is not known.
static inline s32 Unk_020a58ac_244_clamp(s32 v_, s32 lo_, s32 hi_) {
    s32 lo = lo_;
    s32 v = v_;
    s32 hi = hi_;
    s32 r;
    if (v < lo) {
        r = lo;
    } else if (v < hi) {
        r = v;
    } else {
        r = hi;
    }
    return r;
}

// 0x01fff404 (called twice a frame for each wheel by func_020a5320, and by func_020a1550): unk_28 kept within
// +-unk_30 / 2.
void Unk_020a58ac_244::func_01fff404() {
    if (unk_28 > unk_30 / 2) {
        unk_28 = unk_30 / 2;
    }
    if (unk_28 < -unk_30 / 2) {
        unk_28 = -unk_30 / 2;
    }
}

// 0x01fff384: unk_10 raised by func_01fff35c's value, through m.
Unk_020738a0_Vec Unk_020a58ac_244::func_01fff384(const Unk_020a58ac_Mtx& m) {
    Unk_020738a0_Vec v(unk_10);
    v.y += Unk_020a58ac_244_clamp(unk_28, unk_3C, unk_40);
    MTX_MultVec43(&v, (const MtxFx43*)&m, &v);
    Unk_020738a0_Vec r(v);
    return r;
}

// 0x01fff35c: unk_28 kept between unk_3C and unk_40.
s32 Unk_020a58ac_244::func_01fff35c() {
    return Unk_020a58ac_244_clamp(unk_28, unk_3C, unk_40);
}

// 0x01fff308: unk_1C through m.
// REVISIT: the copy into r is only for the ROM's code (the product made in a local and copied out; returning v
// itself writes the result in place).
Unk_020738a0_Vec Unk_020a58ac_244::func_01fff308(const Unk_020a58ac_Mtx& m) {
    Unk_020738a0_Vec v(unk_1C);
    MTX_MultVec43(&v, (const MtxFx43*)&m, &v);
    Unk_020738a0_Vec r(v);
    return r;
}

// 0x01fff25c: the wheel's turn this frame (speed * 0x44 / unk_34, capped) added to unk_38, kept within 0..2 pi
// (0x6488).
void Unk_020a58ac_244::func_01fff25c(fx32 speed) {
    fx32 a = FX_Mul(speed, 0x44);
    fx32 b = unk_34;
    fx32 turn = b == 0 ? 0 : FX_Div(a, b);
    fx32 v;
    if (turn < -data_01fff258) {
        v = -data_01fff258;
    } else if (turn < data_01fff258) {
        v = turn;
    } else {
        v = data_01fff258;
    }
    fx32 r = unk_38 + v;
    BOOL neg = r < 0 ? TRUE : FALSE;
    if (neg) {
        r = -r;
    }
    r = FX_ModS32(r, 0x6488);
    if (neg) {
        r = 0x6488 - r;
    }
    unk_38 = r;
}

#include <nitro/itcm_end.h>
