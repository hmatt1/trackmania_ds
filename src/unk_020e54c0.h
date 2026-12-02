// data_020e54c0: an object defined in src/unk_020052cc.cpp's .bss. Only its vtable is known: the slots the game
// calls.
#ifndef UNK_020E54C0_H
#define UNK_020E54C0_H

#include <nitro/types.h>

struct Unk_020e54c0 {
    virtual void vf0();
    virtual void vf1();
    virtual BOOL vf2(int arg);
    virtual void vf3();
    virtual BOOL vf4(int arg);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(int a, int b);
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};

extern "C" Unk_020e54c0* data_020e54c0;

#endif
