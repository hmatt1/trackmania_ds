// Unk_020a6154 (vtable 0x020e1f48, src/unk_020a6050.cpp): a base class with a name and two matrices, the one in use
// (unk_10) and a copy to go back to (unk_40), and flag bits at 0x7e. Seven of its twelve slots are pure; the class at
// vtable 0x020e1fac (src/unk_020a6b5c.cpp) implements them.
#ifndef UNK_020A6154_H
#define UNK_020A6154_H

#include <nitro.h>
#include <string>

struct Unk_020a6154 {
    std::string unk_04;
    MtxFx43 unk_10;
    MtxFx43 unk_40;
    s32 unk_70;
    u16 unk_74;
    s32 unk_78;
    u16 unk_7C;
    u8 unk_7E_0 : 1;
    u8 unk_7E_1 : 1;
    u8 unk_7E_2 : 1;
    u8 unk_7E_3 : 1;
    u8 unk_7E_4 : 1;

    Unk_020a6154(const char* name, const MtxFx43* m);
    virtual ~Unk_020a6154();
    virtual void vf2(const VecFx32* v);
    virtual void vf3(const MtxFx43* m);
    // REVISIT: the parameter is read from the box trigger's (overlay 2), which passes it on to a scale.
    virtual void vf4(fx32 s) = 0;
    virtual void vf5(int i, const VecFx32* v) = 0;
    virtual void vf6(int i, const VecFx32* v) = 0;
    virtual void vf7() = 0;
    virtual void vf8();
    virtual void vf9(const MtxFx43* m) = 0;
    virtual u8 vf10() = 0;
    virtual void vf11(u8 v) = 0;

    void func_020a60a0(u16 v);
    void func_020a60ec(u8 b);
    void func_020a6104(u8 b);
};

// ARM code in the ROM (copies in src/unk_020a6050.cpp, inlined in src/unk_020a6b5c.cpp).
#include <nitro/code32.h>
inline Unk_020a6154::~Unk_020a6154() {}
#include <nitro/codereset.h>

#endif
