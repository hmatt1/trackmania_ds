// Overlay 3, 0x0211bc88..0x0211bd7c (.text), DTCM .bss 0x027e0c00 (data_027e0c00; the block's ALIGN(32) pads it
// to 0x027e0c20): one translation unit, ARM code.
//
// The menu state Unk_027e0c00 (0x44 bytes, in DTCM: data_027e0c00, which the main module's 0x02092e38 creates): what
// the front end's screens remember between them (the challenge mode at 0x00, the environment at 0x0c, the difficulty
// at 0x10, the chosen challenges at 0x30, ...), its constructor and its getters and setters. The screens call the
// accessors (src/unk_020c5d20.cpp, src/unk_ov003_020ffe00.cpp, ...); the functions come in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0211bc88_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>

#include <nitro/code32.h>

// ---- the unit ----

struct Unk_027e0c00 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;  // the environment
    s32 unk_10;  // the difficulty
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30[5];

    Unk_027e0c00();
};

// The one Unk_027e0c00 (the main module's src/unk_02092e38.cpp makes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order and the constructor's place (docs/
// 2026-12-10_dtcm_notes.md), not shown.
#include <nitro/dtcm_begin.h>
Unk_027e0c00* data_027e0c00;
#include <nitro/dtcm_end.h>

Unk_027e0c00::Unk_027e0c00() {
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = 0;
    unk_0C = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1C = 0;
    unk_20 = 0;
    unk_24 = 0;
    unk_28 = 2;
    unk_2C = 0;
}

// REVISIT: probably the class's member functions; C functions with dsd's names here because the units that call
// them declare them so (each with the types it uses).
extern "C" {
void func_ov003_0211bd38(Unk_027e0c00* o, s32 v) { o->unk_00 = v; }
s32 func_ov003_0211bd30(Unk_027e0c00* o) { return o->unk_00; }
void func_ov003_0211bd28(Unk_027e0c00* o, s32 v) { o->unk_08 = v; }
s32 func_ov003_0211bd20(Unk_027e0c00* o) { return o->unk_08; }
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v) { o->unk_0C = v; }
s32 func_ov003_0211bd10(Unk_027e0c00* o) { return o->unk_0C; }
void func_ov003_0211bd08(Unk_027e0c00* o, s32 v) { o->unk_10 = v; }
s32 func_ov003_0211bd00(Unk_027e0c00* o) { return o->unk_10; }
void func_ov003_0211bcf8(Unk_027e0c00* o, s32 v) { o->unk_14 = v; }
s32 func_ov003_0211bcf0(Unk_027e0c00* o) { return o->unk_14; }
void func_ov003_0211bce8(Unk_027e0c00* o, s32 v) { o->unk_18 = v; }
s32 func_ov003_0211bce0(Unk_027e0c00* o) { return o->unk_18; }
void func_ov003_0211bcd8(Unk_027e0c00* o, s32 v) { o->unk_1C = v; }
s32 func_ov003_0211bcd0(Unk_027e0c00* o) { return o->unk_1C; }
s32 func_ov003_0211bcc8(Unk_027e0c00* o) { return o->unk_2C; }
void func_ov003_0211bcc0(Unk_027e0c00* o, s32 v) { o->unk_2C = v; }
s32 func_ov003_0211bcb4(Unk_027e0c00* o, int i) { return o->unk_30[i]; }
void func_ov003_0211bca8(Unk_027e0c00* o, int i, s32 v) { o->unk_30[i] = v; }
void func_ov003_0211bca0(Unk_027e0c00* o, s32 v) { o->unk_24 = v; }
s32 func_ov003_0211bc98(Unk_027e0c00* o) { return o->unk_24; }
void func_ov003_0211bc90(Unk_027e0c00* o, s32 v) { o->unk_28 = v; }
s32 func_ov003_0211bc88(Unk_027e0c00* o) { return o->unk_28; }
}
