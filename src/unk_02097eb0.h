// Unk_020e1afc, a camera: its unk_38 is the matrix func_01ff9748 builds (see Unk_020e1b34 in src/unk_02098040.cpp);
// unk_2C starts at 55.0 and is moved by unk_30 for unk_34 frames. Its functions are in src/unk_02097eb0.cpp; its
// constructor is inline (0x020abae4 and others have it inlined), as is the destructor. unk_04 is the kind the
// constructor is given: overlay 2's Unk_027e0bac makes one of each (1 Unk_020abae4, 2 Unk_020ac75c, 3 ov002
// 0x0211f8b4, 4 Unk_020e2b7c, 5 Unk_020e1b34) and keeps it at that index.
#ifndef UNK_02097EB0_H
#define UNK_02097EB0_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_mtx43.h>

#include <nitro/code32.h>

// What Unk_020e1afc::vf7 is given: a matrix (the car's, by how the cameras use it: unk_18 is the forward row, unk_0C
// the up row, unk_24 the position).
struct Unk_020e1afc_Target {
    VecFx32 unk_00;
    VecFx32 unk_0C;
    VecFx32 unk_18;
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

    Unk_020e1afc(s32 kind) : unk_04(kind), unk_08(0), unk_0C(0), unk_10(0) {
        unk_14.x = 0;
        unk_14.y = 0;
        unk_14.z = 0;
        unk_20 = 0;
        unk_24 = 0;
        unk_28 = 1;
        unk_2C = FX32_CONST(55);
        unk_30 = 0;
        unk_34 = 0;
        MTX_Identity43(&unk_38);
    }
    virtual ~Unk_020e1afc() {}
    virtual u8 vf2();
    virtual int vf3() { return 0; }
    virtual void vf4(fx32 speed);
    virtual void vf5(BOOL on);
    virtual void vf6();
    // vel: a speed (Unk_020abae4 and Unk_020ac75c take its length and its dot product with the forward row); flag:
    // set in the air (those two pick their "DirectionDampInAir" with it). Neither is used here; Unk_020e1b34 and
    // Unk_020e2b7c pass 0 as the flag.
    virtual void vf7(const Unk_020e1afc_Target* target, const VecFx32* vel, int flag);
    virtual MtxFx43* vf8();
    virtual fx32 vf9();
    virtual void vf10(const Unk_020e1afc* other);
    // Pure: the vtable's last slot holds 0 (0x020e1b30); Unk_020e1b34 (src/unk_02098040.cpp) returns 0 from it.
    virtual int vf11() = 0;
    fx32 func_02098018();
};

#include <nitro/codereset.h>

#endif
