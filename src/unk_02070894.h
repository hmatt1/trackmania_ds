// Unk_02070894: the layer elements of type 2 (0x58 bytes, from the pool data_020fbef4, which src/unk_02070678.cpp
// names "elVisual2dSprite" and makes room for 0x1d6 of): the objects the graphics manager draws
// (Unk_020dd464::unk_87C, set by vf50) and Unk_020f35e0::func_0203e19c shows. Counted (0x020ce538 keeps one in a
// counted pointer). src/unk_02070678.cpp has its constructors and destructors; src/unk_0203df5c.cpp has
// func_0203e434..46c; src/unk_02046e5c.h has getUnk0C, which needs the graphics manager's classes.
#ifndef UNK_02070894_H
#define UNK_02070894_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

struct Unk_02084368;

extern "C" Unk_020fbef4 data_020fbef4;

struct Unk_02070894 : Unk_020578d4 {
    typedef Unk_020069b8_T<Unk_020f3610> H;

    H unk_14;
    H unk_18;
    H unk_1C;
    H unk_20;
    fx32 unk_24;
    fx32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    u16 unk_34;
    s32 unk_38;
    s32 unk_3C;
    u16 unk_40;
    u16 unk_42;
    u16 unk_44;
    u16 unk_46;
    u8 unk_48[2];
    u8 unk_4A : 8;  // the order the graphics manager sorts them in
    u8 unk_4B : 8;
    u8 unk_4C : 8;
    u8 unk_4D : 8;
    u8 unk_4E_0 : 1;  // bit fields are allocated from bit 0 up
    u8 unk_4E_1 : 1;
    u8 unk_4E_2 : 1;
    u8 unk_4E_3 : 1;
    u8 unk_4E_4 : 1;
    u8 unk_4E_5 : 1;
    u8 unk_4E_6 : 1;
    u8 unk_4E_7 : 1;

    Unk_02070894();
    Unk_02070894(const H& a, const H& b, int c, u8 d, int e);
    virtual ~Unk_02070894();
    void func_0203e434(const H& h);
    void func_0203e450(const H& h);
    void func_0203e46c(const H& h);
    int getUnk4A() const { return unk_4A; }
    // REVISIT: inline setters, from the order of the stores in src/unk_020cdfec.cpp (the values are read before the
    // object is); their real form is not known.
    void setUnk2C(s32 a, s32 b) {
        unk_2C = a;
        unk_30 = b;
    }
    void setUnk46(u16 v) {
        unk_4E_6 = 0;
        unk_46 = v;
    }
    Unk_02084368* getUnk0C();

    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fbef4, p, size, size); }
};

#endif
