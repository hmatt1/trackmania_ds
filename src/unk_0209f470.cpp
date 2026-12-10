// 0x0209f470..0x0209f724 (.text), 0x01ffeb58..0x01ffeddc (ITCM), 0x020e1c84..0x020e1d48 (.data): one translation
// unit, all ARM code.
//
// Unk_0209f5b8, a particle system (Unk_02077374_Sys, src/unk_02077390.h) that has no particles: it draws 5 by 5
// textured quads in a plane whose height follows the camera of view 0's, in the color data_027e0bb8 has at 0x5c. It is the first object in link order with a class derived from Unk_02077374_Sys, so the
// link keeps its copies of that class's destructors, their thunks, its vtable and the destructor of its vector.
// The functions come in the reverse of their order here. Names are placeholders except where the code shows what
// a thing is.
#include <nitro.h>

#include "unk_02077390.h"
#include "unk_0203df5c.h"
#include "unk_02046e5c.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// Four fx32, each FX32_ONE at first.
struct Unk_0209f5b8_Col {
    fx32 r;
    fx32 g;
    fx32 b;
    fx32 a;
    Unk_0209f5b8_Col() : r(FX32_ONE), g(FX32_ONE), b(FX32_ONE), a(FX32_ONE) {}
};

// REVISIT: a view of data_027e0bb8 (src/unk_02091efc.cpp and others declare parts of the class; no header). The
// constructor loads the four words and then stores them, which only an inline function returning the value gives
// (an assignment of the member, or of a reference to it, loads and stores word by word).
struct Unk_0209f470_027e0bb8 {
    u8 unk_00[0x5c];
    Unk_0209f5b8_Col unk_5C;
    Unk_0209f5b8_Col getUnk5C() { return unk_5C; }
};
extern Unk_0209f470_027e0bb8* data_027e0bb8;

// ---- the unit ----

struct Unk_0209f5b8 : Unk_02077374_Sys {
    Unk_0209f5b8_Col unk_14;

    Unk_0209f5b8(const char* name);
    virtual ~Unk_0209f5b8();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual void vf3(VecFx32* right, VecFx32* up);
};

Unk_0209f5b8::Unk_0209f5b8(const char* name) {
    data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>(name), 0);
    unk_14 = data_027e0bb8->getUnk5C();
}

Unk_0209f5b8::~Unk_0209f5b8() {}

BOOL Unk_0209f5b8::vf1() {
    return TRUE;
}

#include <nitro/itcm_begin.h>

void Unk_0209f5b8::vf0(u32 frame) {}

void Unk_0209f5b8::vf3(VecFx32* right, VecFx32* up) {
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, GX_POLYGON_ATTR_MISC_FOG);
    // REVISIT: one variable and two compound assignments: "(y - 0x2666) >> 2" adds a negative literal, the ROM
    // subtracts a positive one.
    fx32 h = data_020f35e0->func_0203dc64(0)->unk_28->unk_28.m[3][1];
    h -= 0x2666;
    h >>= 2;
    if (h < 0) {
        h = 0;
    }
    if (h > 0x2000) {
        h = 0x2000;
    }
    fx32 y = 0xf9a - h;
    GXRgb c = GX_RGB(unk_14.r / 132, unk_14.g / 132, unk_14.b / 132);
    G3_PopMtx(1);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            G3_PushMtx();
            G3_Scale(0x10002, FX32_ONE, 0x10002);
            G3_Translate(i * 0xfffc - 0xc000, y, j * 0xfffc - 0xc000);
            G3_Begin(GX_BEGIN_QUADS);
            G3_Color(c);
            G3_TexCoord(0x900000, 0);
            G3_Vtx(-0x7ffe, -0xf32, 0x7ffe);
            G3_TexCoord(0x900000, 0x900000);
            G3_Vtx(-0x7ffe, -0xf32, -0x7ffe);
            G3_TexCoord(0, 0x900000);
            G3_Vtx(0x7ffe, -0xf32, -0x7ffe);
            G3_TexCoord(0, 0);
            G3_Vtx(0x7ffe, -0xf32, 0x7ffe);
            G3_End();
            G3_PopMtx(1);
        }
    }
    G3_PushMtx();
}

#include <nitro/itcm_end.h>
