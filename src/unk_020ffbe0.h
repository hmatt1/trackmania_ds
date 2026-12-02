// data_020ffbe0: an object (0x438 bytes) created by Unk_020f35e0::vf0, which gives it the region (func_0208a7c0:
// 0 "eu", 1 "us"). func_0208a4c8 gives the number of a text by its name and func_0208a4a4 the text of a number
// (src/unk_0203ff90.cpp reads "NetErrorLeft" so). Its functions are elsewhere.
#ifndef UNK_020FFBE0_H
#define UNK_020FFBE0_H

#include <nitro/types.h>

struct Unk_020ffbe0 {
    u8 unk_00[0x438];

    Unk_020ffbe0();
    void func_0208a7c0(int region);
};

extern "C" {
extern Unk_020ffbe0* data_020ffbe0;

int func_0208a2b0(Unk_020ffbe0* p);
const char* func_0208a4a4(Unk_020ffbe0* p, int id);
int func_0208a4c8(Unk_020ffbe0* p, const char* name);
void func_0208a6dc(Unk_020ffbe0* p, int a);
}

#endif
