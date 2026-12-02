// The tables' objects of Unk_020f56e4 (tag Unk_020f3600): Unk_02071cc4, characters (tiles) loaded by name from
// "graphics/2dmaps/<region>/<name>.ncgr" (or ".../common/<name>.ncgr"); the graphics manager's font is one, made
// from the characters built into the program (func_0207197c). src/unk_0207185c.cpp has the functions. Included by
// src/unk_02046e5c.h, after src/unk_0207179c.h.
#ifndef UNK_02071CC4_H
#define UNK_02071CC4_H

#include <nitro/types.h>

// NitroSystem's NNSG2dCharacterData, the parts used: its height and width in characters, its pixel format (3: 16
// colours, 4: 256) and its characters (unk_14, pRawData).
struct Unk_02071cc4_18 {
    u16 unk_00;
    u16 unk_02;
    u32 unk_04;
    u8 unk_08[0xc];
    u8* unk_14;
};

// unk_14 the file, unk_18 its characters, unk_1C their position info; unk_20[screen] the slot of each character
// (0xffff: none) and unk_28[screen] the character in each slot, unk_1028 how many characters, unk_102C the bytes
// of one.
struct Unk_02071cc4 : Unk_020ddadc_T<Unk_020f3600> {
    u8 unk_11;
    u8* unk_14;
    Unk_02071cc4_18* unk_18;
    void* unk_1C;
    u16* unk_20[2];
    u16 unk_28[2][0x400];
    s32 unk_1028;
    s32 unk_102C;

    Unk_02071cc4();
    virtual ~Unk_02071cc4();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual BOOL vf7(const char* name);
    virtual void vf10();
    BOOL func_0207197c(void* data);
    void func_02071868(int s, int g);
    void func_02071898(int s, int a, int b);
};

#endif
