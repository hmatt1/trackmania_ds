// data_020f5720: opens files by path (vf0, giving an Unk_020dd150) and tells
// whether one exists (vf1); vf8 takes an id (src/unk_02054d08.cpp). Its own object (0x02075508..) is not
// decompiled yet; the packed files (src/unk_02076d24.cpp) use the members below.
#ifndef UNK_020F5720_H
#define UNK_020F5720_H

#include <nitro/types.h>

struct Unk_020dd150;  // src/unk_020dd150.h

struct Unk_020f5720 {
    virtual Unk_020dd150* vf0(const char* path, int mode);
    virtual BOOL vf1(const char* path);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(s32 id);

    u8 unk_04[0x1d48];
    void* unk_1D4C;  // the packed files' zip (an unzFile)

    u32* func_02075f18(const char* name);  // a packed file's entry: its central directory offset
    u32* func_02075ef8();                  // the first entry
    void func_0207586c();                  // waits while the loading thread works
};

extern "C" Unk_020f5720* data_020f5720;

#endif
