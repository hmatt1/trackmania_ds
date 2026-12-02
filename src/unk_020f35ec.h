// data_020f35ec: the object behind the network layer's first backend (see src/unk_02095370.cpp). Only its vtable
// is known: the slots the game calls.
#ifndef UNK_020F35EC_H
#define UNK_020F35EC_H

#include <nitro/types.h>

struct Unk_020f35ec {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(u32 flags);
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual BOOL vf15();
    virtual int vf16();
    virtual int vf17();
    virtual void vf18();
    virtual void vf19(void* buf, u16 size, int a);
    virtual void* vf20(u32* size);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual int vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual u32 vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual int vf39();
};

extern "C" Unk_020f35ec* data_020f35ec;

#endif
