// Unk_020e1afc, a camera: its unk_38 is the matrix func_01ff9748 builds (see Unk_020e1b34 in src/unk_02098040.cpp);
// unk_2C starts at 55.0 and is moved by unk_30 for unk_34 frames. Its functions are in src/unk_02097eb0.cpp; its
// constructor is inline (0x020abae4 and others have it inlined), as is the destructor.
#ifndef UNK_02097EB0_H
#define UNK_02097EB0_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <nitro/code32.h>

// What Unk_020e1afc::vf7 is given.
struct Unk_020e1afc_Target {
    u8 unk_00[0x24];
    VecFx32 unk_24;
};

struct Unk_020e1afc {
    s32 unk_04;
    u8 unk_08;  // set while unk_0C is above 0
    fx32 unk_0C;  // 0..1
    fx32 unk_10;  // added to unk_0C each second
    VecFx32 unk_14;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    fx32 unk_2C;
    fx32 unk_30;  // added to unk_2C each frame while unk_34 counts down
    s32 unk_34;
    MtxFx43 unk_38;

    virtual ~Unk_020e1afc() {}
    virtual u8 vf2();
    virtual int vf3() { return 0; }
    virtual void vf4(fx32 speed);
    virtual void vf5(BOOL on);
    virtual void vf6();
    // REVISIT: a and b are not used here; Unk_020e1b34::vf7 passes its own a and 0 as b, which is all that shows them.
    virtual void vf7(const Unk_020e1afc_Target* target, int a, int b);
    virtual MtxFx43* vf8();
    virtual fx32 vf9();
    virtual void vf10(const Unk_020e1afc* other);
    // Pure: the vtable's last slot holds 0 (0x020e1b30); Unk_020e1b34 (src/unk_02098040.cpp) returns 0 from it.
    virtual int vf11() = 0;
    fx32 func_02098018();
};

#include <nitro/codereset.h>

#endif
