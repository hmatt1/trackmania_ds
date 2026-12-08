// Unk_020a6a88 (src/unk_020a65c8.cpp, which describes it): a plane through a matrix's position and the sides of it
// eight points were last on. gaTrigger (src/unk_020a6b5c.cpp) holds one at 0x80.
#ifndef UNK_020A6A88_H
#define UNK_020A6A88_H

#include <nitro.h>

struct Unk_020a6a88 {
    fx32 unk_04;
    VecFx32 unk_08;
    VecFx32 unk_14;
    fx32 unk_20;
    MtxFx43 unk_24;
    fx32 unk_54[8];

    Unk_020a6a88(const MtxFx43* m);
    virtual void vf0(const MtxFx43* m);
    void func_020a674c(const MtxFx43* m);
    void func_020a68b4(const VecFx32* v);
    void func_020a68d0();
    // REVISIT: gaTrigger passes a pointer to a 0 byte as a third argument that nothing here reads.
    BOOL func_020a68d4(const VecFx32* v, int i, u8* unused);
    void func_020a6a18(int i, const VecFx32* v);
};

#endif
