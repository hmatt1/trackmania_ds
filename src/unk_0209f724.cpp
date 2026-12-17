// 0x0209f724..0x0209f8cc (.text), 0x01ffeddc..0x01fff258 (ITCM), 0x020db45c..0x020db480 (.rodata),
// 0x020e1d48..0x020e1dd0 (.data): one translation unit, all ARM code.
//
// HudBacking, a particle system (ParticleSystem, src/unk_02077390.h) that has no particles: under an
// orthographic projection it draws up to four textured quads, one for each of its flags. The functions come in the
// reverse of their order here. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "unk_02077390.h"
#include "unk_02046e5c.h"
#include "nns_g3d_glb.h"

#include <nitro/code32.h>

// EVIDENCE: RaceHud's backing, made with "HUD/Backing" (raceHudCreateBacking, src/unk_ov002_0211a91c.cpp); RaceHud
//   turns its quads on with the panels they are behind (laps, split times, the network countdown). Was Unk_0209f7ec.
struct HudBacking : ParticleSystem {
    u8 showCountdown;  // EVIDENCE: the quad at the top centre (106, -7); the network panel's countdown sets it (raceHudShowCountdownBacking). Was unk_14.
    u8 showLaps;  // EVIDENCE: the lap panel's quad at lapsX; RaceHud copies its lapsShown here. Was unk_15.
    u8 showSplit;  // EVIDENCE: the split-time quad at (48, 132/154); RaceHud copies its splitShown here. Was unk_16.
    u8 splitTimeOnly;  // EVIDENCE: the split quad is the short one (35 high): set when RaceHud shows no split difference. Was unk_17.
    s32 lapsX;  // EVIDENCE: x of the lap panel's quad, -21 for one-digit lap counts and -6 for two (setSingleDigitLaps). Was unk_18.

    HudBacking(const char* name);
    virtual ~HudBacking();
    virtual void update(u32 frame);
    virtual BOOL hasCustomDraw();
    virtual BOOL setupOwnMatrix();
    virtual void draw(VecFx32* right, VecFx32* up);
    void setSingleDigitLaps(BOOL b);
};

HudBacking::HudBacking(const char* name) : showCountdown(0), showLaps(0), showSplit(0), splitTimeOnly(0), lapsX(-21) {
    graphicsManager->loadModel(NameId<GraphicsNames>(name), 0);
}

HudBacking::~HudBacking() {}

BOOL HudBacking::hasCustomDraw() {
    return TRUE;
}

#include <nitro/itcm_begin.h>

// EVIDENCE: one textured quad at screen x, y, width, height (256 by 192 mapped onto the orthographic projection's
//   -1..1). Was func_01fff0f8.
static void drawScreenQuad(int x, int y, int w, int h, fx32 s0, fx32 t0, fx32 s1, fx32 t1) {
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

void HudBacking::update(u32 frame) {}

BOOL HudBacking::setupOwnMatrix() {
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

void HudBacking::draw(VecFx32* right, VecFx32* up) {
    G3_PushMtx();
    G3_PolygonAttr(GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, 0);
    G3_Begin(GX_BEGIN_QUADS);
    G3_Color(GX_RGB(15, 15, 15));
    drawScreenQuad(197, 6, 64, 32, 0, 0, 0x40000, 0x20000);
    if (showLaps) {
        drawScreenQuad(lapsX, 6, 79, 32, 0x40000, 0, 0, 0x20000);
    }
    if (showSplit) {
        if (splitTimeOnly) {
            drawScreenQuad(48, 154, 132, 35, 0, 0, 0x40000, 0x20000);
        } else {
            drawScreenQuad(48, 132, 132, 60, 0, 0, 0x40000, 0x20000);
        }
    }
    if (showCountdown) {
        drawScreenQuad(106, -7, 40, 34, 0, 0x20000, 0x40000, 0);
    }
    G3_End();
}

// EVIDENCE: RaceHud's setLaps calls it with 1 for up to 9 laps and 0 for more; it moves the lap panel's quad
//   (lapsX -21 or -6). Was func_01ffeddc.
void HudBacking::setSingleDigitLaps(BOOL b) {
    if (b) {
        lapsX = -21;
    } else {
        lapsX = -6;
    }
}

#include <nitro/itcm_end.h>
