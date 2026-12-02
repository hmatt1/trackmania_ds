// data_020e54c0: an object defined in src/unk_020052cc.cpp's .bss, set by Unk_020dd970_T's constructor and cleared
// by its destructor. Unk_020e54c0 is its interface (vtable 0x020dd92c: the destructors and 13 pure slots); the class
// src/unk_02053314.cpp defines (Unk_02053780, vtable 0x020dd8e8) implements it with the pad and the touch panel.
#ifndef UNK_020E54C0_H
#define UNK_020E54C0_H

#include <nitro/types.h>

struct Unk_020e54c0;

extern "C" Unk_020e54c0* data_020e54c0;

// Vtable 0x020dd970: the destructors only. A class template: as a plain class its destructor's two copies come in
// the other order (src/unk_02053314.cpp has the order).
// REVISIT: the template is only known to give the ROM's order of the destructor copies; check whether the original
// had a template base (other classes deriving from it would show it).
template <class T>
struct Unk_020dd970_T {
    Unk_020dd970_T() { data_020e54c0 = static_cast<T*>(this); }
    virtual ~Unk_020dd970_T() { data_020e54c0 = 0; }
};

struct Unk_020e54c0 : Unk_020dd970_T<Unk_020e54c0> {
    virtual BOOL vf2(int arg) = 0;
    virtual void vf3(int arg) = 0;
    virtual BOOL vf4(int arg) = 0;
    virtual BOOL vf5(int arg) = 0;
    virtual u16 vf6() = 0;
    virtual u16 vf7() = 0;
    virtual void vf8(int a, int b) = 0;
    virtual u8 vf9() = 0;
    virtual void vf10(int i, s32* x, s32* y) = 0;
    virtual s32 vf11() = 0;
    virtual BOOL vf12() = 0;
    virtual BOOL vf13() = 0;
    virtual void vf14() = 0;
};

#endif
