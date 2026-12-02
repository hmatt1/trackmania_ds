// A file (0x020dd150 is its vtable, with no functions of its own but the destructor): what data_020f5720's vf0
// opens (src/unk_020f5720.h).
// REVISIT: src/unk_0203df5c.cpp includes this after its first classes, where it defined the class: included with
// the other headers, the class changes that object's code. Find which order of declarations the original had.
#ifndef UNK_020DD150_H
#define UNK_020DD150_H

#include <nitro/types.h>

struct Unk_020dd150 {
    virtual ~Unk_020dd150() {}
    virtual BOOL vf2() = 0;
    virtual s32 vf3(void* buf, s32 size) = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual s32 vf6() = 0;
};

#endif
