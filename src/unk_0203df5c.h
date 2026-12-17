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

// A camera: the ITCM code (GraphicsManager::func_01ff8484) makes the projection from aspect..farClip, fovSin/fovCos
// (NNS_G3dGlbPerspectiveW's aspect, near, far, sine and cosine of the field of view) and the view from matrix (rows 1
// and 3 are the up vector and the position, row 2 + row 3 the target), and writes unk_10 from fov and a layer's slope.
// EVIDENCE: the projection's parameters and the view matrix, as above (src/unk_02046e5c.cpp func_01ff8484); the
//   layers hold one each (Layer::camera). Was Unk_020538ec.
struct Camera : virtual Unk_020065f0 {
    fx32 aspect;    // EVIDENCE: NNS_G3dGlbPerspectiveW's aspect; 0x1555 (4/3) by default. Was unk_04.
    fx32 nearClip;  // EVIDENCE: its near plane; 0x19a (0.1) by default. Was unk_08.
    fx32 farClip;   // EVIDENCE: its far plane; 0x190000 (400) by default. Was unk_0C.
    VecFx32 unk_10[2];
    MtxFx43 matrix;  // EVIDENCE: the view: func_01ff8484 builds the look-at from its rows. Was unk_28.
    s32 fov;         // EVIDENCE: the field of view in fx32 degrees (0x3c000: 60), set by setFov. Was unk_58.
    fx32 fovSin;     // EVIDENCE: the sine of fov / 2, NNS_G3dGlbPerspectiveW's fovySin. Was unk_5C.
    fx32 fovCos;     // EVIDENCE: the cosine of fov / 2, its fovyCos. Was unk_60.
    Camera();
    // EVIDENCE: sets fov and its half angle's sine and cosine; the camera managers pass their blended FOV
    //   (src/unk_ov002_0211d9b0.cpp). Was func_0205383c.
    void setFov(s32 v);
};

// A layer of things to draw: elements (func_02057a0c, func_02057a08: their array and count; func_020578f0 sorts them
// by their unk_08), with its camera and viewport (viewportX1..viewportY2; the ITCM frame code puts them in
// NNS_G3dGlb.prmViewPort). Every layer is in data_020f5724's list. src/unk_020578f0.cpp has its functions.
// EVIDENCE: the frame code draws each layer's elements with its camera and viewport, as above (src/unk_02046e5c.cpp
//   func_01ff897c). Was Unk_02057d90.
struct Layer : virtual Unk_020065f0 {
    // EVIDENCE: the things drawn (func_02057ba4 adds). Was unk_04.
    std::vector<Unk_0203fb84_T<Unk_020578d4> > elements;
    s32 unk_10;
    s32 viewportX1;  // EVIDENCE: prmViewPort's bits 0-7 (0 by default). Was unk_14.
    s32 viewportY1;  // EVIDENCE: prmViewPort's bits 8-15 (0). Was unk_18.
    s32 viewportX2;  // EVIDENCE: prmViewPort's bits 16-23 (255). Was unk_1C.
    s32 viewportY2;  // EVIDENCE: prmViewPort's bits 24-31 (191). Was unk_20.
    s32 unk_24;
    Unk_0203fb84_T<Camera> camera;  // EVIDENCE: given to func_01ff8484 for the projection and view. Was unk_28.
    u8 unk_2C;
    Layer(const NameId<Unk_020f35f8>& name, int a, u32 b);
    virtual ~Layer();
    void func_020578f0();
    void func_02057a10(Unk_020578d4* e);
    void func_02057ba4(Unk_020578d4* e);
    void func_01ff9950();  // ITCM, src/unk_020578f0.cpp
    void setCamera(Camera* p) { camera = p; }  // EVIDENCE: sets camera. Was setUnk28.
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
    Unk_0203fb84_T<Layer> unk_04;
    Unk_0203fb84_T<Layer> unk_08;
    Unk_0205d3d4 unk_0C;
    Unk_0205d338 unk_20;
    s32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u8 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;  // 1: overlay 3 is loaded, 2: overlay 2 is (anded with StateMachine::unk_04[i])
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
    void func_0203e490(BOOL a, Layer* b, Layer* c);
    void func_0203e970();

    Unk_0203fb84_T<Layer> func_0203dc64(s32 idx);
};

extern "C" Unk_020f35e0* data_020f35e0;

#include <nitro/code32.h>
inline Unk_020f35e0::Unk_020f35e0()
    : unk_0C(0), unk_24(0), unk_28(0), unk_30(0), unk_34(0), unk_38(0), unk_40(0), unk_44(0) {
    unk_40 = 1;
    func_0203e164();
}
inline u8 Unk_020f35e0::vf3() { return unk_44; }
inline Unk_0203fb84_T<Layer> Unk_020f35e0::func_0203dc64(s32 idx) {
    if (idx != 0) {
        return unk_08;
    }
    return unk_04;
}
#include <nitro/codereset.h>

#endif
