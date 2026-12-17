// The tables' objects of MapCharTable (tag MapNames): MapCharacters, characters (tiles) loaded by name from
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
// EVIDENCE: load reads "graphics/2dmaps/<region>/<name>.ncgr" (NNS_G2dGetUnpackedBGCharacterData);
//   MapCharTable's object. Was Unk_02071cc4.
struct MapCharacters : FileResource<MapNames> {
    u8 unk_11;
    u8* unk_14;
    Unk_02071cc4_18* unk_18;
    void* unk_1C;
    u16* unk_20[2];
    u16 unk_28[2][0x400];
    s32 unk_1028;
    s32 unk_102C;

    MapCharacters();
    virtual ~MapCharacters();
    virtual void onFirstUser();
    virtual void onLastUser();
    virtual void onLoaded();
    virtual BOOL load(const char* name);
    virtual void freeFileData();
    BOOL loadFromMemory(void* data);
    void func_02071868(int s, int g);
    void func_02071898(int s, int a, int b);
};

#endif
