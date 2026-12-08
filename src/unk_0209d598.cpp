// 0x0209d598..0x0209e1e4 (.text), 0x020e1c40..0x020e1c74 (.data): one translation unit, ARM.
//
// Unk_020ffc60 (data_020ffc60; src/unk_02091efc.cpp creates it): keeps counted pointers to objects of the class
// with constructor 0x0209f3d8 (0xbc bytes, in the code after this file): a vector of them (unk_00), the current one
// (unk_10) and the one before (unk_14), and a buffer of data_020e1c40 bytes (unk_0C). The vector's template code
// comes after the constructor. The functions come in the reverse of their order here. Names are placeholders
// except where the code shows what a thing is.
#include <nitro/types.h>

#include <vector>

#include "unk_020065f0.h"
#include "unk_0208a960.h"
#include "unk_027e0bb4.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// The class after this file (constructor 0x0209f3d8); only its size and base are known here.
struct Unk_0209f3d8 : Unk_020065f0 {
    u8 unk_08[0xbc - 8];
    Unk_0209f3d8();
};

extern "C" {
void func_0209f10c(Unk_0209f3d8* p);
void func_0209f148(Unk_0209f3d8* p, int a, int b, int c);
void func_0209f2e4(Unk_0209f3d8* p);
void func_0209f2c8(Unk_0209f3d8* p);
void func_0209e46c(Unk_0209f3d8* p);
}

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
    u8* func_0209d598();
};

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

void Unk_020ffc60::func_0209d79c(int a, int b) {
    if (unk_10.ptr == 0) {
        unk_10 = new Unk_0209f3d8();
        func_0209f148(unk_10.ptr, 0, a, b);
    }
    func_0209f2e4(unk_10.ptr);
    func_0209f2c8(unk_10.ptr);
}

void Unk_020ffc60::func_0209d690(BOOL keep, BOOL b) {
    if (unk_10.ptr == 0) {
        return;
    }
    func_0209f2e4(unk_10.ptr);
    if (b) {
        func_0209e46c(unk_10.ptr);
    }
    func_0209f148(unk_10.ptr, 1, 0, 0);
    if (keep) {
        unk_14 = unk_10;
    }
    unk_10 = 0;
}

void Unk_020ffc60::func_0209d5dc() {
    if (unk_10.ptr == 0) {
        unk_10 = new Unk_0209f3d8();
        func_0209f148(unk_10.ptr, 0, 0, 0);
    }
    func_0209f2e4(unk_10.ptr);
    func_0209f2c8(unk_10.ptr);
}

void Unk_020ffc60::func_0209d5a0() {
    Unk_027e0bb4_Elem* e = func_ov002_02120074(data_027e0bb4);
    if (unk_10.ptr != 0 && e->unk_E6) {
        func_0209f10c(unk_10.ptr);
    }
}

u8* Unk_020ffc60::func_0209d598() {
    return unk_0C;
}
