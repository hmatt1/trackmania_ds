// The tables' objects of Unk_020f56d8 (tag Unk_020f3600): Unk_0207179c, a screen loaded by name from
// "graphics/2dmaps/<region>/<name>.nsc" (or ".../common/<name>.nsc"), or made empty (func_020714c8: the graphics
// manager's). src/unk_0207139c.cpp has the functions. Included by src/unk_02046e5c.h, after src/unk_020711d4.h.
#ifndef UNK_0207179C_H
#define UNK_0207179C_H

#include <nitro/types.h>

// What the screen is: unk_00 its size in bytes, unk_04/unk_08 its width and height in pixels, unk_0C 1 when its
// entries are words ("ESCR"), unk_18 0x3ff, unk_1C its entries.
struct Unk_0207179c_18 {
    u32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    void* unk_1C;
};

struct Unk_0207179c : Unk_020ddadc_T<Unk_020f3600> {
    u8 unk_11;
    u8* unk_14;
    Unk_0207179c_18 unk_18;

    Unk_0207179c();
    virtual ~Unk_0207179c();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();
    BOOL func_020714c8(int w, int h);
};

#endif
