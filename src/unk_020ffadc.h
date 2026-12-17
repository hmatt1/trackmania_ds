// data_020ffadc: the object behind the network layer's second backend (see src/unk_02095370.cpp), a thread
// (0x2c78 bytes, priority 16) that NitroMain makes. Its functions (src/unk_0208a048.cpp: 0x0208a048..0x0208a06c,
// each a few bytes) do nothing; the network layer also reads two of its bytes.
// NOTE: kept as a placeholder (batch 19): its functions are empty in this build, so no SDK call names it. From
//   NetworkLink's use their roles are: 0x0208a04c receive (size, aid), 0x0208a050/0x0208a054 send (a == 0 / else),
//   0x0208a058 player mask, 0x0208a05c/0x0208a064 end (a != 0 / else), 0x0208a048 link level - 9. NitroMain reads
//   unk_2B53 when the lid closes (screens off instead of sleep) and calls 0x0208a060 every frame.
#ifndef UNK_020FFADC_H
#define UNK_020FFADC_H

#include <nitro/types.h>

#include "unk_0207a984.h"

struct Unk_020ffadc : Unk_0207a984 {
    u8 unk_1CC8[0x2b53 - 0x1cc8];
    u8 unk_2B53;
    u8 unk_2B54;
    u8 unk_2B55;
    u8 unk_2B56[2];
    u32 unk_2B58;  // 0x02095320 tests bits of it, inverted in the low 16
    u8 unk_2B5C[0x2c78 - 0x2b5c];

    Unk_020ffadc();
    virtual ~Unk_020ffadc();
    virtual int run();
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
void func_0208a06c(Unk_020ffadc* p);
}

#endif
