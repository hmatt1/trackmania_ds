// brightnessFade (src/graphics/brightness_fade.cpp): the screens' brightness fade, which NitroMain makes. Each screen has a
// brightness (fx32, -0x0fff..0x1000) moved by a step a frame towards a target (brightnessFadeUpdate, once a frame), and
// the planes the brightness is set for (the graphics manager's setBrightness, which G2_SetBlendBrightness / G2S_ apply: above 0
// towards white, below 0 towards black).
#ifndef UNK_020FFC44_H
#define UNK_020FFC44_H

#include <nitro/types.h>

// EVIDENCE: the brightness of each screen, stepped towards a target once a frame and given to the graphics manager's
//   vf46 (blend brightness); the screens wait for `fading` to clear before they switch. Was Unk_020ffc44.
struct BrightnessFade {
    u8 mainPlanes;       // EVIDENCE: the main screen's planes (vf46's first argument, sub FALSE). Was unk_00.
    u8 subPlanes;        // EVIDENCE: the sub screen's (vf46 with sub TRUE). Was unk_01.
    s32 mainStep;        // EVIDENCE: added to mainBrightness each update. Was unk_04.
    s32 mainBrightness;  // EVIDENCE: the main screen's brightness given to vf46. Was unk_08.
    s32 mainTarget;      // EVIDENCE: where brightnessFadeUpdate stops mainBrightness. Was unk_0C.
    s32 subStep;         // EVIDENCE: as mainStep, for the sub screen. Was unk_10.
    s32 subBrightness;   // EVIDENCE: as mainBrightness. Was unk_14.
    s32 subTarget;       // EVIDENCE: as mainTarget. Was unk_18.
    u8 unk_1C;   // the brightness is not set
    u8 fading;   // EVIDENCE: brightnessFadeUpdate: either brightness not at its target yet. Was unk_1D.

    BrightnessFade();
};

extern BrightnessFade* brightnessFade;

extern "C" {
void brightnessFadeSet(BrightnessFade* self, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes);
void brightnessFadeStart(BrightnessFade* self, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes, s32 mainStep, s32 subStep);
void brightnessFadeTo(BrightnessFade* self, s32 target, u8 mainPlanes, u8 subPlanes, s32 step);
void brightnessFadeToWhite(BrightnessFade* self, u8 mainPlanes, u8 subPlanes, s32 step);
void brightnessFadeToBlack(BrightnessFade* self, u8 mainPlanes, u8 subPlanes, s32 step);
void brightnessFadeToNormal(BrightnessFade* self, u8 mainPlanes, u8 subPlanes, s32 step);
void brightnessFadeUpdate(BrightnessFade* self);
}

#endif
