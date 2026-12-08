// Unk_ov002_0212426c: one of overlay 2's classes on Unk_02006588 (index 0x98; constructors 0x0212426c C1 and
// 0x021242c0 C2, destructors 0x02124204 D2, 0x02124224 D0, 0x0212424c D1, vtable 0x0212dcd8). The puzzle editor
// (0x020986dc) creates it or the derived Unk_020b1410 (src/unk_020b1070.cpp) as its unk_54. Its fields start in
// Unk_02006588's tail padding (0x46). vf3 and vf7 are empty inlines whose copies the ROM has at 0x020b1070 and
// 0x020b1074; vf11 (return unk_23) is 0x020986fc. No instruction-mode pragmas: the including file chooses.
#ifndef UNK_OV002_0212426C_H
#define UNK_OV002_0212426C_H

#include <nitro/types.h>

#include "unk_02006588.h"

struct Unk_ov002_0212426c : Unk_02006588 {
    Unk_ov002_0212426c();
    virtual ~Unk_ov002_0212426c();
    virtual void vf3(int arg) {}
    virtual void vf4(int arg);
    virtual void vf5(int arg);
    virtual void vf7() {}
    virtual void vf8(BOOL arg);
    virtual void vf9(int arg);
    virtual void vf10(int index, int arg);
    virtual BOOL vf11();
    virtual void vf13();

    u8 unk_46;
    u8 unk_47[0x59 - 0x47];
    u8 unk_59;
};

#endif
