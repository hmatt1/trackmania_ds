// 0x0204288c..0x02042a10 (.text): one translation unit, Thumb with an ARM region.
//
// Unk_02042aa4's functions other than its constructor and destructor (src/unk_02042aa4.h; those, with 0x02042b70,
// are in src/unk_02042a10.cpp). The object's functions come in the reverse of their order here.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020ffc44.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// src/unk_0203df5c.cpp has the class.
struct Unk_020f35e0 {
    u8 unk_00[0x3c];
    u32 unk_3C;  // anded with Unk_02042aa4::unk_04[i]
    void func_0203e0a8();
    void func_0203e0f4();
};

extern Unk_020f35e0* data_020f35e0;

extern "C" {
void func_02091a74(Unk_020ffc44* p);
}

void Unk_02042aa4::func_020429fc(Unk_02042750* obj) {
    unk_10[obj->unk_04] = obj;
    unk_04[obj->unk_04] = obj->unk_08;
}

Unk_02042750* Unk_02042aa4::func_020429f4(int i) {
    return unk_10[i];
}

void Unk_02042aa4::func_020429e8(int i) {
    unk_20 = unk_10[i];
}

#include <nitro/code32.h>

void Unk_02042aa4::func_02042954(int arg) {
    if (unk_20 != NULL) {
        Unk_02042750* next = unk_20;
        unk_20 = NULL;
        u32 id = next->unk_04;
        int prev = 0x98;
        if (unk_1C != NULL) {
            unk_1C->vf5(id);
            prev = unk_1C->unk_04;
        }
        next->vf3(prev);
        unk_1C = next;
    }
    if (unk_20 == NULL) {
        unk_1C->vf4(arg);
    }
    func_02091a74(data_020ffc44);
}

#include <nitro/codereset.h>

void Unk_02042aa4::func_020428f0(u32 flags) {
    if (flags & 1) {
        unk_24++;
    }
    if (flags & 2) {
        unk_28++;
    }
    u32 mask = data_020f35e0->unk_3C;
    for (int i = 0; i < unk_10.size(); i++) {
        Unk_02042750* obj = unk_10[i];
        if (obj != NULL && (mask & unk_04[i]) != 0) {
            obj->vf2(flags);
        }
    }
}

void Unk_02042aa4::func_0204288c(u32 flags) {
    if (flags & 1) {
        unk_24--;
    }
    if (flags & 2) {
        unk_28--;
    }
    u32 mask = data_020f35e0->unk_3C;
    for (int i = 0; i < unk_10.size(); i++) {
        Unk_02042750* obj = unk_10[i];
        if (obj != NULL && (mask & unk_04[i]) != 0) {
            obj->vf6(flags);
        }
    }
}
