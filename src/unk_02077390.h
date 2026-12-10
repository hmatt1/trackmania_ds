// elVisualParticle: the layer elements of type 4 (0x40 bytes, from the pool data_020fc0ec, which its file names
// "elVisualParticle" and makes room for 0x40 of). src/unk_02077390.cpp has its functions; the ITCM frame code
// hands the ones with unk_34 set to func_01ffb7c0 (src/unk_02046e5c.cpp, Unk_02057a08_E4).
#ifndef UNK_02077390_H
#define UNK_02077390_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/gx/gxcommon.h>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_020578d4.h"

extern "C" Unk_020fbef4 data_020fc0ec;

// A particle (0x22 bytes) of the particle system an elVisualParticle points to.
struct Unk_02077374_P {
    s16 x, y, z;
    s16 u0, v0, u1, v1;  // texture coordinates, in texels / 0x1000 of the texture
    s16 size;
    s16 angle;  // fx32 radians
    GXRgb color;
    u8 visible;
    u8 trail;  // drawn from (px, py, pz) to the position
    s16 px, py, pz;
    u8 stretched;
    s16 stretch;
    u8 alpha;
    u8 polyid;
};

// The particle system (elVisualParticle::unk_18, a counted object): vtables 0x020e1cdc, 0x020e1d18 (slots vf0..vf4,
// then the destructors 0x0209f4b4 and 0x0209f470).
// vf0 is pure and vf1 to vf4 are inline: their copies (0x02077364: vf3, vf2, vf1, vf4, Thumb) are at the start of
// src/unk_02077390.cpp's object (from virtual calls in a function the link dropped), and the class's own vtable
// (0x020e1d0c) is not next to them but in src/unk_0209f470.cpp,
// the first object in link order with a class derived from it, with the destructor's copies (0x0209f4b4,
// 0x0209f470, ARM) and the vector's destructor (0x0209f6a0).
// The destructor is implicit: the classes derived from it have its code inline
// (src/unk_020cf094.cpp). There is no interface class under it: a derived class's constructor stores no vtable
// between the virtual base's and the construction vtable's.
struct Unk_02077374_Sys : virtual Unk_020065f0 {
    std::vector<Unk_02077374_P> unk_04;  // the particles
    u32 unk_10;
    Unk_02077374_Sys() : unk_10(0) {}
    virtual void vf0(u32 frame) = 0;
    virtual BOOL vf1() { return FALSE; }  // 0x0207736c
    virtual BOOL vf2() { return FALSE; }  // 0x02077368
    virtual void vf3(VecFx32* right, VecFx32* up) {}  // 0x02077364
    virtual BOOL vf4() { return FALSE; }  // 0x02077370
};

struct elVisualParticle : Unk_020578d4 {
    Unk_020069b8_T<Unk_020f35f0> unk_14;  // a model handle
    Unk_0203fb84_T<Unk_02077374_Sys> unk_18;  // func_02077374 returns it
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    fx32 unk_28;
    fx32 unk_2C;
    fx32 unk_30;
    u8 unk_34;  // drawn by func_01ffb7c0 when set

    elVisualParticle();
    virtual ~elVisualParticle();

    static void* operator new(size_t size) { return func_0207a784(&data_020fc0ec, size, size); }
    static void operator delete(void* p, size_t size) { func_0207a6e4(&data_020fc0ec, p, size, size); }
};

// Returns a copy of e->unk_18 (src/unk_02077390.cpp); the ITCM particle drawing calls it.
extern "C" Unk_0203fb84_T<Unk_02077374_Sys> func_02077374(elVisualParticle* e);

#endif
