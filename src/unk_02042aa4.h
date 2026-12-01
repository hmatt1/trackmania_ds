// Unk_02042aa4 (src/unk_0204288c.cpp, src/unk_02042a10.cpp) keeps 0x99 objects derived from Unk_02042750 in a
// table, each at the index in its unk_04; Unk_02042858 (src/unk_0204279c.cpp) is the one at index 0.
// src/unk_020052cc.cpp calls func_020429e8 on data_020f3634. No instruction-mode pragmas: the including file
// chooses.
#ifndef UNK_02042AA4_H
#define UNK_02042AA4_H

#include <nitro/types.h>
#include <vector>

#include "unk_02042750.h"

struct Unk_02042858 : Unk_02042750 {
    Unk_02042858();
    virtual ~Unk_02042858();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
};

struct Unk_02042aa4 {
    Unk_02042aa4();
    virtual ~Unk_02042aa4();
    void func_0204288c(u32 flags);
    void func_020428f0(u32 flags);
    void func_02042954(int arg);
    void func_020429e8(int i);
    Unk_02042750* func_020429f4(int i);
    void func_020429fc(Unk_02042750* obj);
    void func_02042b70();

    std::vector<u32> unk_04;            // per index: the object's unk_08
    std::vector<Unk_02042750*> unk_10;  // per index: the object
    Unk_02042750* unk_1C;
    Unk_02042750* unk_20;
    s32 unk_24;
    s32 unk_28;
};

extern Unk_02042aa4* data_020f3634;

#endif
