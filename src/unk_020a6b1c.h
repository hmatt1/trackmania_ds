// Unk_020a6b1c (src/unk_020a6acc.cpp): a part of gaTrigger (at 0xf4, src/unk_020a6b5c.cpp) that keeps the trigger's
// base (unk_00), an id (unk_04), a kind (unk_08: 0 with an id, 1..7, 8 with two numbers in unk_0C/unk_10). Its
// other functions are empty; gaTrigger's slots call them with what they were given.
#ifndef UNK_020A6B1C_H
#define UNK_020A6B1C_H

#include <nitro.h>

#include "unk_020069b8.h"
#include "unk_020a6154.h"

struct Unk_020a6b1c {
    Unk_020a6154* unk_00;
    Unk_020069b8_T<Unk_020f35fc> unk_04;
    s32 unk_08;
    fx32 unk_0C;
    fx32 unk_10;

    Unk_020a6b1c(Unk_020a6154* base, const char* name, const MtxFx43* m);
    void func_020a6acc(const MtxFx43* m);
    void func_020a6ad0(const VecFx32* v);
    void func_020a6ad4(const MtxFx43* m);
    void func_020a6ad8();
    void func_020a6adc(int i);
    void func_020a6ae0(int i);
    void func_020a6ae4(int i);
    void func_020a6ae8(s32 kind);
    void func_020a6af0(fx32 a, fx32 b);
    void func_020a6b04(const Unk_020069b8_T<Unk_020f35fc>& id);
};

#endif
