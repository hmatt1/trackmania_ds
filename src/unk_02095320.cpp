// 0x02095320..0x02095370 (.text, no data): one translation unit, ARM code.
//
// func_02095320 (called from 0x020a7c20): whether its object is set (unk_00) and none of the bits in both unk_08
// and unk_0C is clear in the low 16 of data_020ffadc's unk_2B58.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_020ffadc.h"

#include <nitro/code32.h>

// What 0x020a7c20 passes; only what this file reads.
struct Unk_02095320 {
    u8 unk_00;
    u8 unk_01[7];
    u32 unk_08;
    u32 unk_0C;
};

extern "C" BOOL func_02095320(Unk_02095320* p) {
    if (p->unk_00) {
        return ((data_020ffadc->unk_2B58 ^ 0xffff) & (p->unk_0C & p->unk_08)) == 0;
    }
    return FALSE;
}
