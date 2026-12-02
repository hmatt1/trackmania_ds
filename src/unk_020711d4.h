// The tables' objects of Unk_020f56e0 (tag Unk_020f3600): Unk_020711d4, a palette loaded by name from
// "graphics/2dmaps/<region>/<name>.nclr" (or ".../common/<name>.nclr"), and the palette's data as NitroSystem's
// unpacked palette gives it. src/unk_02070d3c.cpp has the functions. Included by src/unk_02046e5c.h, after
// src/unk_02054d08.h (Unk_020ddadc_T).
#ifndef UNK_020711D4_H
#define UNK_020711D4_H

#include <nitro/types.h>

// NitroSystem's NNSG2dPaletteData, the part used: unk_0C is its colours (pRawData).
struct Unk_0204701c_Data {
    u8 unk_00[0xc];
    u16* unk_0C;
};

// unk_14 the file, unk_18 its palette data, unk_1C its compress info (both point into it), unk_20 how many of the
// 16 palettes are used (the last ones whose 15 colours are all 0 do not count), unk_11 set once it is loaded.
struct Unk_020711d4 : Unk_020ddadc_T<Unk_020f3600> {
    u8 unk_11;
    u8* unk_14;
    Unk_0204701c_Data* unk_18;
    void* unk_1C;
    s32 unk_20;
    s32 unk_24[2][16];  // by screen and palette (the graphics manager stores at [j][7])

    Unk_020711d4();
    virtual ~Unk_020711d4();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();
    BOOL func_02070f2c(u32 data);
    inline BOOL func_init();
};

#endif
