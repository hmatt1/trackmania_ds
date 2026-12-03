// elVisualParticle: the layer elements of type 4 (0x40 bytes, from the pool data_020fc0ec, which its file names
// "elVisualParticle" and makes room for 0x40 of). src/unk_02077390.cpp has its functions; the ITCM frame code
// hands the ones with unk_34 set to func_01ffb7c0 (src/unk_02046e5c.cpp, Unk_02057a08_E4).
#ifndef UNK_02077390_H
#define UNK_02077390_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fc0ec;

struct elVisualParticle : Unk_020578d4 {
    Unk_020069b8_T<Unk_020f35f0> unk_14;  // a model handle
    Unk_0203fb84_T<Unk_020578d4> unk_18;  // func_02077374 (another object's copy) returns it
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    fx32 unk_28;
    fx32 unk_2C;
    fx32 unk_30;
    u8 unk_34;  // drawn by func_01ffb7c0 when set

    elVisualParticle();
    virtual ~elVisualParticle();

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc0ec, p, size, size); }
};

#endif
