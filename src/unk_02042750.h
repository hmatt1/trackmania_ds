// Unk_02042750: the base of the classes 0x02042b70 creates (src/unk_02042a10.cpp) and of Unk_02006588
// (src/unk_020052cc.cpp); src/unk_02042750.cpp has its vtable. No instruction-mode pragmas: the including file
// chooses.
#ifndef UNK_02042750_H
#define UNK_02042750_H

#include <nitro/types.h>

struct Unk_02042750 {
    Unk_02042750(u32 a, s32 b) : unk_04(a), unk_08(b), unk_0C(0), unk_0D(0) {}
    virtual ~Unk_02042750() {}
    virtual void vf2(u32 flags);
    virtual void vf3(int arg) {}
    virtual void vf4(int arg) = 0;
    virtual void vf5(int arg) {}
    virtual void vf6(u32 flags);

    u32 unk_04;  // index of the object in Unk_02042aa4's tables
    s32 unk_08;  // Unk_02042aa4 stores it beside the object and ands it with a mask before calling vf2 and vf6
    u8 unk_0C;
    u8 unk_0D;
};

#endif
