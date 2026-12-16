// 0x0209d598..0x0209e1e4 (.text), 0x020e1c40..0x020e1c74 (.data), 0x020ffc60 (.bss): one translation unit, ARM.
//
// Unk_020ffc60 (data_020ffc60; src/unk_02091efc.cpp creates it): keeps counted pointers to objects of the class
// Unk_0209f3d8 (src/unk_0209f3d8.h, 0xbc bytes, src/unk_0209e1e4.cpp): a vector of them (unk_00), the current one
// (unk_10) and the one before (unk_14), and a buffer of data_020e1c40 bytes (unk_0C). The vector's template code
// comes after the constructor. The functions come in the reverse of their order here. Names are placeholders
// except where the code shows what a thing is.
#include <nitro/types.h>

#include <vector>

#include "unk_020065f0.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_027e0bb4.h"

#include <nitro/code32.h>

// ---- the unit ----

u32 data_020e1c40 = 0x1e000;

struct Unk_020ffc60 {
    std::vector<Unk_Ptr<Unk_0209f3d8> > unk_00;
    u8* unk_0C;
    Unk_Ptr<Unk_0209f3d8> unk_10;
    Unk_Ptr<Unk_0209f3d8> unk_14;

    Unk_020ffc60();
    ~Unk_020ffc60();
    void func_0209d984();
    Unk_Ptr<Unk_0209f3d8> func_0209d858();
    void func_0209d79c(int a, int b);
    void func_0209d690(BOOL keep, BOOL b);
    void func_0209d5dc();
    void func_0209d5a0();
    u8* func_0209d598(Unk_0209f3d8* p);
};

extern "C" {
Unk_020ffc60* data_020ffc60;
}

Unk_020ffc60::Unk_020ffc60() : unk_0C(0) {
    unk_00.reserve(8);
}

Unk_020ffc60::~Unk_020ffc60() {
    delete[] unk_0C;
}

void Unk_020ffc60::func_0209d984() {
    unk_0C = new u8[data_020e1c40];
}

Unk_Ptr<Unk_0209f3d8> Unk_020ffc60::func_0209d858() {
    unk_00.push_back(Unk_Ptr<Unk_0209f3d8>(new Unk_0209f3d8()));
    return unk_00.back();
}

// REVISIT: `a` is declared int and passed on as the buffer through a cast; its real type (and so this function's
// mangled name) is probably a pointer.
void Unk_020ffc60::func_0209d79c(int a, int b) {
    if (unk_10.ptr == 0) {
        unk_10 = new Unk_0209f3d8();
        unk_10.ptr->func_0209f148(0, (u8*)a, b);
    }
    unk_10.ptr->func_0209f2e4();
    unk_10.ptr->func_0209f2c8();
}

void Unk_020ffc60::func_0209d690(BOOL keep, BOOL b) {
    if (unk_10.ptr == 0) {
        return;
    }
    unk_10.ptr->func_0209f2e4();
    if (b) {
        unk_10.ptr->func_0209e46c();
    }
    unk_10.ptr->func_0209f148(1, 0, 0);
    if (keep) {
        unk_14 = unk_10;
    }
    unk_10 = 0;
}

void Unk_020ffc60::func_0209d5dc() {
    if (unk_10.ptr == 0) {
        unk_10 = new Unk_0209f3d8();
        unk_10.ptr->func_0209f148(0, 0, 0);
    }
    unk_10.ptr->func_0209f2e4();
    unk_10.ptr->func_0209f2c8();
}

void Unk_020ffc60::func_0209d5a0() {
    Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
    if (unk_10.ptr != 0 && e->unk_E6) {
        unk_10.ptr->func_0209f10c();
    }
}

u8* Unk_020ffc60::func_0209d598(Unk_0209f3d8* p) {
    return unk_0C;
}
