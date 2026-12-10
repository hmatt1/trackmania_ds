// Unk_020f35e0 (data_020f35e0): the singleton src/unk_0203df5c.cpp has the functions of, with its base and the
// classes of its members. The inline functions here (and the template copies the classes need) are ARM code in the
// ROM: the classes are read in ARM mode.
#ifndef UNK_0203DF5C_H
#define UNK_0203DF5C_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_0205d1ac.h"

struct Unk_020578d4;  // src/unk_020578d4.h

#include <nitro/code32.h>

// A camera: the ITCM code (Unk_020dd464::func_01ff8484) makes the projection from unk_04..unk_0C, unk_5C/unk_60
// (MTX_PerspectiveW's aspect, near, far, sine and cosine of the field of view) and the view from unk_28 (rows 1 and 3
// are the up vector and the position, row 2 + row 3 the target), and writes unk_10 from unk_58 and a layer's slope.
struct Unk_020538ec : virtual Unk_020065f0 {
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;
    VecFx32 unk_10[2];
    MtxFx43 unk_28;
    s32 unk_58;
    fx32 unk_5C;
    fx32 unk_60;
    Unk_020538ec();
    void func_0205383c(s32 v);
};

// A layer of things to draw: unk_04 its elements (func_02057a0c, func_02057a08: their array and count; func_020578f0
// sorts them by their unk_08), with its camera (unk_28) and viewport (unk_14..unk_20: x1, y1, x2, y2; the ITCM frame
// code puts them in NNS_G3dGlb.prmViewPort). Every layer is in data_020f5724's list. src/unk_020578f0.cpp has its
// functions.
struct Unk_02057d90 : virtual Unk_020065f0 {
    std::vector<Unk_0203fb84_T<Unk_020578d4> > unk_04;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    Unk_0203fb84_T<Unk_020538ec> unk_28;
    u8 unk_2C;
    Unk_02057d90(const Unk_020069b8_T<Unk_020f35f8>& name, int a, u32 b);
    virtual ~Unk_02057d90();
    void func_020578f0();
    void func_02057a10(Unk_020578d4* e);
    void func_02057ba4(Unk_020578d4* e);
    void func_01ff9950();  // ITCM, src/unk_020578f0.cpp
    void setUnk28(Unk_020538ec* p) { unk_28 = p; }
};


struct Unk_020f35e4 {
    s32 unk_00;
};

// The abstract base of Unk_020f35e0 (0x020dd174 is its vtable). It is defined before Unk_020dd150: the order of
// the two classes decides the order of their vtables in .data and of their functions' copies.
struct Unk_020dd174 {
    virtual void vf0() = 0;
    virtual void vf1(u32 frames) = 0;
    virtual Unk_020f35e4* vf2() { return 0; }
    virtual u8 vf3() = 0;
    virtual ~Unk_020dd174() {}
};

#include <nitro/codereset.h>

struct Unk_020f35e0 : Unk_020dd174 {
    Unk_0203fb84_T<Unk_02057d90> unk_04;
    Unk_0203fb84_T<Unk_02057d90> unk_08;
    Unk_0205d3d4 unk_0C;
    Unk_0205d338 unk_20;
    s32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u8 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;  // 1: overlay 3 is loaded, 2: overlay 2 is (anded with Unk_02042aa4::unk_04[i])
    s32 unk_40;  // from raw:sku.bin: 0 "eu", 1 "us"
    u8 unk_44;

    Unk_020f35e0();
    virtual void vf0();
    virtual void vf1(u32 frames);
    virtual Unk_020f35e4* vf2();
    virtual u8 vf3();
    virtual ~Unk_020f35e0();

    static Unk_020f35e0* getInstance();

    void func_0203df64();
    s32 func_0203e0a0();
    void func_0203e0a8();
    void func_0203e0f4();
    void func_0203e140();
    void func_0203e164();
    void func_0203e19c(BOOL show, int a, u8 b);
    void func_0203e490(BOOL a, Unk_02057d90* b, Unk_02057d90* c);
    void func_0203e970();

    Unk_0203fb84_T<Unk_02057d90> func_0203dc64(s32 idx);
};

extern "C" Unk_020f35e0* data_020f35e0;

#include <nitro/code32.h>
inline Unk_020f35e0::Unk_020f35e0()
    : unk_0C(0), unk_24(0), unk_28(0), unk_30(0), unk_34(0), unk_38(0), unk_40(0), unk_44(0) {
    unk_40 = 1;
    func_0203e164();
}
inline u8 Unk_020f35e0::vf3() { return unk_44; }
inline Unk_0203fb84_T<Unk_02057d90> Unk_020f35e0::func_0203dc64(s32 idx) {
    if (idx != 0) {
        return unk_08;
    }
    return unk_04;
}
#include <nitro/codereset.h>

#endif
