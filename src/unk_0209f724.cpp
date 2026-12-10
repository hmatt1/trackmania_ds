// 0x0209f724..0x0209f8cc (.text), 0x01ffeddc..0x01fff258 (ITCM), 0x020db45c..0x020db480 (.rodata),
// 0x020e1d48..0x020e1dd0 (.data): one translation unit, all ARM code.
//
// Unk_0209f7ec, a particle system (Unk_02077374_Sys, src/unk_02077390.h) that has no particles: under an
// orthographic projection it draws up to four textured quads, one for each of its flags. The functions come in the
// reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02077390.h"
#include "unk_02046e5c.h"
#include "nns_g3d_glb.h"

#include <nitro/code32.h>

struct Unk_0209f7ec : Unk_02077374_Sys {
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    s32 unk_18;

    Unk_0209f7ec(const char* name);
    virtual ~Unk_0209f7ec();
    virtual void vf0(u32 frame);
    virtual BOOL vf1();
    virtual BOOL vf2();
    virtual void vf3(VecFx32* right, VecFx32* up);
    void func_01ffeddc(BOOL b);
};

Unk_0209f7ec::Unk_0209f7ec(const char* name) : unk_14(0), unk_15(0), unk_16(0), unk_17(0), unk_18(-21) {
    data_020e54c4->vf33(Unk_020069b8_T<Unk_020f35f0>(name), 0);
}

Unk_0209f7ec::~Unk_0209f7ec() {}

BOOL Unk_0209f7ec::vf1() {
    return TRUE;
}

#include <nitro/itcm_begin.h>

static void func_01fff0f8(int x, int y, int w, int h, fx32 s0, fx32 t0, fx32 s1, fx32 t1) {
    G3_Begin(GX_BEGIN_QUADS);
    u16 x0 = x * 32 - 0x1000;
    u16 y0 = (y - 96) * 43;
    u16 y1 = h * 43 + y0;
    u16 x1 = x0 + w * 32;
    G3_TexCoord(s0, t1);
    G3_Vtx(x0, y1, 1);
    G3_TexCoord(s1, t1);
    G3_Vtx(x1, y1, 1);
    G3_TexCoord(s1, t0);
    G3_Vtx(x1, y0, 1);
    G3_TexCoord(s0, t0);
    G3_Vtx(x0, y0, 1);
    G3_End();
}

void Unk_0209f7ec::vf0(u32 frame) {}

BOOL Unk_0209f7ec::vf2() {
    G3_PopMtx(1);
    MtxFx33 rot;
    MTX_Identity33(&rot);
    NNS_G3dGlbSetBaseRot(&rot);
    VecFx32 scale = {FX32_ONE, FX32_ONE, FX32_ONE};
    NNS_G3dGlbSetBaseScale(&scale);
    VecFx32 pos = {0, 0, 0};
    NNS_G3dGlbSetBaseTrans(&pos);
    VecFx32 up = {0, FX32_ONE, 0};
    VecFx32 target = {0, 0, FX32_ONE};
    NNS_G3dGlbLookAt(&pos, &up, &target);
    NNS_G3dGlbOrthoW(FX32_ONE, -FX32_ONE + 1, FX32_ONE, -FX32_ONE + 1, 0, 100 * FX32_ONE, FX32_ONE);
    NNS_G3dGlbFlushP();
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    return TRUE;
}

void Unk_0209f7ec::vf3(VecFx32* right, VecFx32* up) {
    G3_PushMtx();
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, 0);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(GX_RGB(15, 15, 15));
    func_01fff0f8(197, 6, 64, 32, 0, 0, 0x40000, 0x20000);
    if (unk_15) {
        func_01fff0f8(unk_18, 6, 79, 32, 0x40000, 0, 0, 0x20000);
    }
    if (unk_16) {
        if (unk_17) {
            func_01fff0f8(48, 154, 132, 35, 0, 0, 0x40000, 0x20000);
        } else {
            func_01fff0f8(48, 132, 132, 60, 0, 0, 0x40000, 0x20000);
        }
    }
    if (unk_14) {
        func_01fff0f8(106, -7, 40, 34, 0, 0x20000, 0x40000, 0);
    }
    G3_End();
}

void Unk_0209f7ec::func_01ffeddc(BOOL b) {
    if (b) {
        unk_18 = -21;
    } else {
        unk_18 = -6;
    }
}

#include <nitro/itcm_end.h>
