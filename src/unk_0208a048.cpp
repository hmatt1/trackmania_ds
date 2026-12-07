// 0x0208a048..0x0208a1b4 (.text), 0x020d3fb4..0x020d3fd4 (.init), 0x020db648 (.ctor), 0x020e100c..0x020e1044
// (.data), 0x020ffadc..0x020ffbe0 (.bss): one translation unit, Thumb.
//
// The network layer's second backend, data_020ffadc (src/unk_020ffadc.h), whose functions all do nothing; the file
// in memory Unk_0208a190 (src/unk_0208a190.h); and data_020ffae0, 64 entries nothing else refers to.
#include <nitro.h>
#include <string.h>

#include "unk_020ffadc.h"
#include "unk_0208a190.h"

Unk_0208a190::Unk_0208a190(void* buf, u32 size, int own) : unk_0C((u8*)buf), unk_10(size), unk_14(0), unk_18(own) {}

Unk_0208a190::~Unk_0208a190() {
    if (unk_18) {
        delete[] unk_0C;
        unk_0C = 0;
    }
}

void Unk_0208a190::vf5() { unk_14 = 0; }

s32 Unk_0208a190::vf3(void* buf, s32 size) {
    if (size + unk_14 > unk_10) {
        size = unk_10 - unk_14;
    }
    if (size > 0) {
        memcpy(buf, unk_0C + unk_14, size);
    }
    unk_14 += size;
    return size;
}

s32 Unk_0208a190::vf4(const void* buf, u32 size) {
    if (unk_14 + size > unk_10) {
        size = unk_10 - unk_14;
    }
    if (size != 0) {
        memcpy(unk_0C + unk_14, buf, size);
    }
    unk_14 += size;
    return size;
}

s32 Unk_0208a190::vf6() { return unk_10; }

BOOL Unk_0208a190::vf2() { return TRUE; }

struct Unk_020ffae0 {
    u16 unk_00;
    u16 unk_02;

    Unk_020ffae0();
};

Unk_020ffae0::Unk_020ffae0() : unk_00(0) {}

Unk_020ffae0 data_020ffae0[64];

Unk_020ffadc* data_020ffadc;

Unk_020ffadc::Unk_020ffadc() : Unk_0207a984(16) { unk_2B53 = 0; }

Unk_020ffadc::~Unk_020ffadc() {}

extern "C" void func_0208a06c(Unk_020ffadc* p) {}

int Unk_020ffadc::run() { return 0; }

extern "C" {
void func_0208a064(Unk_020ffadc* p) {}
void func_0208a060(Unk_020ffadc* p) {}
void func_0208a05c(Unk_020ffadc* p) {}
u32 func_0208a058(Unk_020ffadc* p) { return 0; }
void func_0208a054(Unk_020ffadc* p, void* buf, u32 size, int a) {}
void func_0208a050(Unk_020ffadc* p, void* buf, u32 size, int a) {}
void* func_0208a04c(Unk_020ffadc* p, u32* size, u8* aid) { return 0; }
int func_0208a048(Unk_020ffadc* p) { return 0; }
}
