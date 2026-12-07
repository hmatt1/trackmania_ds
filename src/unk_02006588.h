// Unk_02006588: derived from Unk_02042750; src/unk_020052cc.cpp has its functions and vtable. Classes that
// 0x02042b70 creates derive from it (src/unk_02042a10.cpp). No instruction-mode pragmas: the including file chooses.
#ifndef UNK_02006588_H
#define UNK_02006588_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02042750.h"

struct Unk_ov002_0212e598_Elem;

struct Unk_02006588 : Unk_02042750 {
    Unk_02006588(u32 a);
    virtual ~Unk_02006588();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
    virtual void vf7() {}
    virtual void vf8(BOOL arg);
    virtual void vf9(int arg);
    virtual void vf10(int index, int arg);
    virtual BOOL vf11() { return TRUE; }
    virtual void vf12() {}

    void func_020052e0(const VecFx32* src, int rot, Unk_ov002_0212e598_Elem* elem);
    void func_020056b0();

    s32 unk_10;
    u8 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;  // Unk_020b104c::vf11 returns it (src/unk_020986dc.cpp)
    VecFx32 unk_24;
    VecFx32 unk_30;
    s32 unk_3C;
    u32 unk_40;
    u8 unk_44;
    u8 unk_45;
};

#endif
