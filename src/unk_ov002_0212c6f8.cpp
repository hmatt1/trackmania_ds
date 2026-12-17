// Overlay 2, 0x0212c6f8..0x0212c718 (.init, Thumb), 0x0212c734..0x0212c738 (.ctor), 0x0212e668..0x0212e670 (.bss): a
// translation unit with no code of its own, only two statics whose constructors the __sinit runs: 0x1922 and 0x4b66,
// a quarter and three quarters of a turn in fx32 radians (FX32 pi/2 and 3pi/2, as in src/unk_ov002_02106a20.cpp's
// rotation tables), kept in 16 bits. Nothing reads them. It links between src/unk_ov002_0211e7ac.cpp and
// src/unk_ov002_021231bc.cpp (.init, .ctor and .bss order); with no `code32` the file is Thumb, like its __sinit.
// Names still in placeholder form (an address, a vtable slot or an offset) say nothing about what a thing is for.
#include <nitro/types.h>

// REVISIT: a 16-bit value with a constructor (the __sinit stores it with strh); the original type is unknown.
struct Unk_ov002_0212c6f8_Angle {
    u16 v;
    u16 unk_02;  // REVISIT: 4 bytes apart in .bss; what the other half was is unknown
    Unk_ov002_0212c6f8_Angle(u16 a) : v(a) {}
};

static Unk_ov002_0212c6f8_Angle s_angle_0212e66c(0x1922);
static Unk_ov002_0212c6f8_Angle s_angle_0212e668(0x4b66);

// REVISIT: unused (the link drops it); only puts the two statics in the ROM's .bss order (0x4b66's first) through
// the size sort (docs/2026-11-30_mwcc_compiler_behaviour.md, "The .bss order is the size sort's heapsort").
static u8 s_pad[8];
