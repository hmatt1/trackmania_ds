// Unk_ov002_0212426c: one of overlay 2's classes on RaceState (index 0x98; constructors 0x0212426c C1 and
// 0x021242c0 C2, destructors 0x02124204 D2, 0x02124224 D0, 0x0212424c D1, vtable 0x0212dcd0; its code is
// src/unk_ov002_02123a88.cpp). The puzzle editor (0x020986dc) creates it or the derived Unk_020b1410
// (src/unk_020b1070.cpp) as its unk_54 for a test drive. Its fields start in
// RaceState's tail padding (0x46). vf3 and vf7 are empty inlines whose copies the ROM has at 0x020b1070 and
// 0x020b1074; vf11 (return unk_23) is 0x020986fc. No instruction-mode pragmas: the including file chooses.
#ifndef UNK_OV002_0212426C_H
#define UNK_OV002_0212426C_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02006588.h"

struct Unk_ov002_0212426c : RaceState {
    Unk_ov002_0212426c();
    virtual ~Unk_ov002_0212426c();
    virtual void enter(int arg) {}
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void vf7() {}
    virtual void restart(BOOL arg);
    virtual void onFinishLine(int arg);
    virtual void onCheckpoint(int index, int arg);
    virtual BOOL canRestart();
    virtual void vf13();

    u8 unk_46;  // set: restarted
    u8 unk_47;  // set: the end of the race was handled
    u8 unk_48;  // set: unk_4C holds a place to start from (func_ov002_02123db0)
    VecFx32 unk_4C;
    u8 unk_58;  // the direction to start in
    u8 unk_59;
};

#endif
