// A file (0x020dd150 is its vtable, with no functions of its own but the destructor): what data_020f5720's vf0
// opens (src/unk_020f5720.h). Its constructor (inlined in the derived ones, src/unk_02076d24.cpp and
// src/unk_02076fec.cpp) clears unk_04 and unk_08.
// REVISIT: src/unk_0203df5c.cpp includes this after its first classes, where it defined the class: included with
// the other headers, the class changes that object's code. Find which order of declarations the original had.
#ifndef UNK_020DD150_H
#define UNK_020DD150_H

#include <nitro/types.h>

struct Unk_020dd150 {
    u32 unk_04;
    u8 unk_08;

    Unk_020dd150() : unk_04(0), unk_08(0) {}
    virtual ~Unk_020dd150() {}
    virtual BOOL vf2() = 0;  // open
    virtual s32 vf3(void* buf, s32 size) = 0;  // read
    virtual s32 vf4(const void* buf, u32 size) = 0;  // write
    virtual void vf5() = 0;  // close
    virtual s32 vf6() = 0;  // size
};

#endif
