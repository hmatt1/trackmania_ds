// 0x0204279c..0x0204288c (.text), 0x020dd334..0x020dd35c (.data): one translation unit, ARM.
//
// Unk_02042858 is the object at index 0 of Unk_02042aa4's table (src/unk_0204288c.cpp creates it first). The
// object's functions come in the reverse of their order here. Its .data is sorted by size: data_020dd334 (used
// elsewhere), then the vtable.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>

#include <nitro/code32.h>

#include "unk_02042750.h"

struct Unk_020ffc44 {
    u8 unk_00[0x1d];
    u8 unk_1D;
};

extern Unk_020ffc44* data_020ffc44;
extern void* data_020ffbe0;

extern "C" {
int func_0208a2b0(void* p);
void func_0208a6dc(void* p, int a);
void func_02091a18(Unk_020ffc44* p, int a, int b, int c);
void func_020935ac(int a, int b, int c);
}

struct Unk_02042858 : Unk_02042750 {
    Unk_02042858();
    virtual ~Unk_02042858();
    virtual void vf3(int arg);
    virtual void vf4(int arg);
};

s32 data_020dd334 = 1;

Unk_02042858::Unk_02042858() : Unk_02042750(0, -1) {
}

Unk_02042858::~Unk_02042858() {
}

void Unk_02042858::vf3(int arg) {
    func_02091a18(data_020ffc44, 0x3f, 0x3f, 0xf6);
}

void Unk_02042858::vf4(int arg) {
    if (data_020ffc44->unk_1D) {
        return;
    }
    void* p = data_020ffbe0;
    func_0208a6dc(p, func_0208a2b0(p));
    func_020935ac(0, 3, 1);
}

#include <nitro/codereset.h>
