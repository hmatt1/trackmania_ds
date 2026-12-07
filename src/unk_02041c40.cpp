// 0x02041c40..0x02041e40 (.text): one translation unit, Thumb.
//
// The save tables' save and checks (src/unk_02042600.h). It is a file of its own: 0x02041d50 calls the writer's
// 0x02041f34 (src/unk_02041e40.cpp), which the compiler would inline if they were in one file. The object's functions
// come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <string.h>

#include "unk_02042600.h"

int Unk_02042600::func_02041d50() {
    if (data_020ffdc8->func_020d147c() == 1) {
        return 1;
    }
    if (data_020ffd2c->unk_04 != 0) {
        return 0;
    }
    for (u32 i = 0; i < 10; i++) {
        Unk_02042710* p = unk_04[i].unk_00;
        if (p != NULL && p->unk_05 && p->unk_04) {
            Unk_02041e40 w(unk_04[i].unk_04, unk_04[i].unk_08);
            p->vf4(&w);
            w.func_02041f34(w.unk_24, 32);
            w.func_02041e40();
            if (w.unk_20) {
                delete[] w.unk_00;
                return 1;
            }
            p->unk_04 = 0;
            delete[] w.unk_00;
        }
    }
    return 0;
}

BOOL Unk_02042600::func_02041cf0() {
    u32 size = data_020f362c->vf2();
    u8* buf = new u8[size];
    memset(buf, 0, size);
    if (data_020f362c->vf4(0, buf, size) == 0) {
        delete[] buf;
        return TRUE;
    }
    delete[] buf;
    for (u32 i = 0; i < 10; i++) {
        if (unk_04[i].unk_00 != NULL) {
            unk_04[i].unk_00->unk_04 = 1;
        }
    }
    return FALSE;
}

BOOL Unk_02042600::func_02041cc8() {
    u8 b;
    if (data_020f362c->vf3(0, &b, 1) == 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02042600::func_02041c78() {
    u32 n = 0;
    if (data_020ffd2c->unk_04 != 0) {
        return FALSE;
    }
    for (u32 i = 0; i < 10; i++) {
        Unk_02042710* p = unk_04[i].unk_00;
        if (p != NULL && p->unk_05 && p->unk_04) {
            n += p->vf5();
        }
    }
    if (n >= 400) {
        return TRUE;
    }
    return FALSE;
}

BOOL Unk_02042600::func_02041c40() {
    if (data_020ffd2c->unk_04 != 0) {
        return FALSE;
    }
    for (u32 i = 0; i < 10; i++) {
        Unk_02042710* p = unk_04[i].unk_00;
        if (p != NULL && p->unk_05 && p->unk_04) {
            return TRUE;
        }
    }
    return FALSE;
}
