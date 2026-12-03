// Unk_020fc1b4 (0x0207cce0..0x0207d01c, src/unk_0207cce0.cpp): an object that plays from a file opened with
// FS_OpenFile, showing frames from VRAM A or B (GX_SetGraphicsMode with GX_DISPMODE_VRAM_A/_B, swapped each frame) and
// streaming sound on channels 4 and 5. data_020fc1b4 is the one the graphics manager makes on first use; its
// interface Unk_020f363c has slots 2..8 pure, and Unk_020e0dc8_T under it keeps data_020f363c pointing at the one
// object, as the owner settings' base does (src/unk_0207a998.cpp).
#ifndef UNK_020FC1B4_H
#define UNK_020FC1B4_H

#include <nitro.h>

struct Unk_020f363c;
extern "C" Unk_020f363c* data_020f363c;

// REVISIT: a class template only as the owner settings' base is one (for the order of its destructor copies).
template <class T>
struct Unk_020e0dc8_T {
    Unk_020e0dc8_T() { data_020f363c = (T*)this; }
    virtual ~Unk_020e0dc8_T() { data_020f363c = 0; }
};

struct Unk_020f363c : Unk_020e0dc8_T<Unk_020f363c> {
    virtual int vf2(const char* path) = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual BOOL vf6() = 0;
    virtual BOOL vf7() = 0;
    virtual BOOL vf8() = 0;
};

struct Unk_020fc1b4 : Unk_020f363c {
    u32 unk_04;
    u32 unk_08;  // 0 or 1: the frames are shown (GX_SetGraphicsMode) and the LCDs swapped back on stop
    u32 unk_0C;
    u32 unk_10;  // which of VRAM A/B shows
    u8 unk_14;
    u8 unk_15[3];
    u32 unk_18;
    u32 unk_1C[4];
    u32 unk_2C;  // 1 or 2: sound is playing on channels 4 and 5
    u32 unk_30;
    u32 unk_34;
    u8* unk_38;
    u32 unk_3C[2];
    u32 unk_44;
    u32 unk_48;
    u32 unk_4C;
    u8 unk_50;  // 1: the sound has started
    u8 unk_51;  // set on hardware (OS_CONSOLE_ISDEBUGGER or OS_CONSOLE_NITRO)
    u8 unk_52[2];
    FSFile unk_54;
    s32 unk_9C;  // -1: nothing open; 1, 2 (vf6)
    OSAlarm unk_A0;

    Unk_020fc1b4();
    virtual ~Unk_020fc1b4();
    virtual int vf2(const char* path);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual BOOL vf6();
    virtual BOOL vf7();
    virtual BOOL vf8();
    void func_0207cd10();
    BOOL func_0207cd60();
};

extern "C" Unk_020fc1b4* data_020fc1b4;

#endif
