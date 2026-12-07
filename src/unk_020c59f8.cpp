// 0x020c59f8..0x020c5d20 (.text), 0x020e40e4..0x020e4104 (.data): one translation unit, all ARM code.
//
// Unk_020c5cdc, one of the objects of the save tables (src/unk_02042600.h; Unk_02042600's constructor makes three):
// three tables of flags (3 x 64, 48 and 49 bytes). vf2 sets them all, vf3 reads them one bit each, vf4 writes them
// so, vf5 gives 12; the setters mark the object changed (unk_04). The functions come in the reverse of their order
// here, after the copies of the destructor the vtable needs.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_02042600.h"

#include <nitro/code32.h>

Unk_020c5cdc::Unk_020c5cdc() {
    vf2();
}

void Unk_020c5cdc::vf2() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 64; j++) {
            unk_06[i][j] = 1;
        }
    }
    for (int i = 0; i < 48; i++) {
        unk_C6[i] = 1;
    }
    for (int i = 0; i < 49; i++) {
        unk_F6[i] = 1;
    }
}

void Unk_020c5cdc::vf3(Unk_0204228c* r) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 64; j++) {
            unk_06[i][j] = r->func_0204228c(1) ? 1 : 0;
        }
    }
    for (int i = 0; i < 48; i++) {
        unk_C6[i] = r->func_0204228c(1) ? 1 : 0;
    }
    for (int i = 0; i < 49; i++) {
        unk_F6[i] = r->func_0204228c(1) ? 1 : 0;
    }
}

void Unk_020c5cdc::vf4(Unk_02041e40* w) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 64; j++) {
            w->func_02041fcc(unk_06[i][j] != 0, 1);
        }
    }
    for (int i = 0; i < 48; i++) {
        w->func_02041fcc(unk_C6[i] != 0, 1);
    }
    for (int i = 0; i < 49; i++) {
        w->func_02041fcc(unk_F6[i] != 0, 1);
    }
}

u8 Unk_020c5cdc::func_020c5aa0(u32 i, u32 j) {
    return unk_06[i][j];
}

void Unk_020c5cdc::func_020c5a88(u32 i, u32 j, u8 v) {
    unk_06[i][j] = v;
    unk_04 = 1;
}

u8 Unk_020c5cdc::func_020c5a7c(u32 i) {
    return unk_C6[i];
}

void Unk_020c5cdc::func_020c5a68(u32 i, u8 v) {
    unk_C6[i] = v;
    unk_04 = 1;
}

u8 Unk_020c5cdc::func_020c5a5c(u32 i) {
    return unk_F6[i];
}

void Unk_020c5cdc::func_020c5a48(u32 i, u8 v) {
    unk_F6[i] = v;
    unk_04 = 1;
}

u32 Unk_020c5cdc::vf5() {
    return 12;
}
