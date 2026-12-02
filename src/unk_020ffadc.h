// data_020ffadc: the object behind the network layer's second backend (see src/unk_02095370.cpp). Its functions
// (0x0208a048..0x0208a064, each a few bytes) are elsewhere; the network layer also reads two of its bytes.
#ifndef UNK_020FFADC_H
#define UNK_020FFADC_H

#include <nitro/types.h>

struct Unk_020ffadc {
    u8 unk_0000[0x2b53];
    u8 unk_2B53;
    u8 unk_2B54;
    u8 unk_2B55;
};

extern "C" {
extern Unk_020ffadc* data_020ffadc;

int func_0208a048(Unk_020ffadc* p);
void* func_0208a04c(Unk_020ffadc* p, u32* size, u8* aid);
void func_0208a050(Unk_020ffadc* p, void* buf, u32 size, int a);
void func_0208a054(Unk_020ffadc* p, void* buf, u32 size, int a);
u32 func_0208a058(Unk_020ffadc* p);
void func_0208a05c(Unk_020ffadc* p);
void func_0208a060(Unk_020ffadc* p);
void func_0208a064(Unk_020ffadc* p);
}

#endif
