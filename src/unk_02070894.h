// Unk_02070894 (its constructor is 0x02070894, elsewhere): the objects the graphics manager draws
// (Unk_020dd464::unk_87C, set by vf50) and Unk_020f35e0::func_0203e19c shows. 0x58 bytes, from the pool
// data_020fbef4; counted (0x020ce538 keeps one in a counted pointer). src/unk_0203df5c.cpp has func_0203e434..46c;
// src/unk_02046e5c.h has getUnk0C, which needs the graphics manager's classes.
#ifndef UNK_02070894_H
#define UNK_02070894_H

#include <nitro/types.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"

struct Unk_02084368;

struct Unk_02070894 : virtual Unk_020065f0 {
    typedef Unk_020069b8_T<Unk_020f3610> H;

    u8 unk_04[8];
    Unk_02084368* unk_0C;  // made on first use (getUnk0C) from unk_14 and the object
    u8 unk_10;
    H unk_14;
    H unk_18;
    H unk_1C;
    u8 unk_20[0xc];
    s32 unk_2C;
    s32 unk_30;
    u8 unk_34[0x12];
    s16 unk_46;
    u8 unk_48[2];
    u8 unk_4A;  // the order the graphics manager sorts them in
    u8 unk_4B;
    u8 unk_4C;
    u8 unk_4D;
    u8 unk_4E_0 : 1;
    u8 unk_4E_1 : 1;
    u8 unk_4E_2 : 1;
    u8 unk_4E_3 : 3;
    u8 unk_4E_6 : 1;
    u8 unk_4F;

    Unk_02070894();
    void func_0203e434(const H& h);
    void func_0203e450(const H& h);
    void func_0203e46c(const H& h);
    int getUnk4A() const { return unk_4A; }
    Unk_02084368* getUnk0C();
};

#endif
