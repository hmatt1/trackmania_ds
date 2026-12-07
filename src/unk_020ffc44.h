// data_020ffc44 (src/unk_02091904.cpp): the screens' brightness fade, which NitroMain makes. Each screen has a
// brightness (fx32, -0x0fff..0x1000) moved by a step a frame towards a target (func_02091a74, once a frame), and
// the planes the brightness is set for (the graphics manager's vf46).
#ifndef UNK_020FFC44_H
#define UNK_020FFC44_H

#include <nitro/types.h>

struct Unk_020ffc44 {
    u8 unk_00;   // the main screen's planes
    u8 unk_01;   // the sub screen's
    s32 unk_04;  // the main screen's step
    s32 unk_08;  // brightness
    s32 unk_0C;  // and target
    s32 unk_10;  // the sub screen's step
    s32 unk_14;  // brightness
    s32 unk_18;  // and target
    u8 unk_1C;   // the brightness is not set
    u8 unk_1D;   // fading

    Unk_020ffc44();
};

extern Unk_020ffc44* data_020ffc44;

extern "C" {
void func_02091904(Unk_020ffc44* p, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes);
void func_02091954(Unk_020ffc44* p, s32 main, s32 sub, u8 mainPlanes, u8 subPlanes, s32 mainStep, s32 subStep);
void func_020919fc(Unk_020ffc44* p, s32 target, u8 mainPlanes, u8 subPlanes, s32 step);
void func_02091a18(Unk_020ffc44* p, u8 mainPlanes, u8 subPlanes, s32 step);
void func_02091a38(Unk_020ffc44* p, u8 mainPlanes, u8 subPlanes, s32 step);
void func_02091a58(Unk_020ffc44* p, u8 mainPlanes, u8 subPlanes, s32 step);
void func_02091a74(Unk_020ffc44* p);
}

#endif
