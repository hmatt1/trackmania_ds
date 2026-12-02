// data_020f5720: opens files by path (vf0, giving an Unk_020dd150, defined in src/unk_0203df5c.cpp) and tells
// whether one exists (vf1); vf8 takes an id (src/unk_02054d08.cpp). Only its vtable is known.
#ifndef UNK_020F5720_H
#define UNK_020F5720_H

#include <nitro/types.h>

struct Unk_020dd150;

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
};

extern "C" Unk_020f5720* data_020f5720;

#endif
