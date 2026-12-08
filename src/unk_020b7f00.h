// Unk_020b86ec (src/unk_020b7f00.cpp): the "Retries", "TargetText" and "BestTriesText" texts and their numbers,
// data_ov002_0212e5c0's unk_264. No instruction-mode pragmas: the including file chooses.
#ifndef UNK_020B7F00_H
#define UNK_020B7F00_H

#include <nitro/types.h>

#include "unk_0208a960.h"

struct Unk_020b86ec {
    u8 unk_00;
    u8 unk_01;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    Unk_Ptr<Unk_0208fd8c> unk_18;
    Unk_Ptr<Unk_0208fd8c> unk_1C;
    Unk_Ptr<Unk_0208fd8c> unk_20;
    Unk_Ptr<Unk_0208fd8c> unk_24;
    Unk_Ptr<Unk_0208fd8c> unk_28;
    Unk_Ptr<Unk_0208fd8c> unk_2C;

    Unk_020b86ec();
    ~Unk_020b86ec();
    void func_020b7f00(s32 v);
    void func_020b7f3c(s32 v);
    void func_020b7f40(s32 v);
    void func_020b7f7c(s32 v);
    s32 func_020b7f80();
    void func_020b7f84(s32 v);
    void func_020b7fb0(u8 v);
    void func_020b7ff8();
    void func_020b809c();
    void func_020b80a4();
    void func_020b81cc(int mode);
};

#endif
