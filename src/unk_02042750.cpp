// 0x02042750..0x0204279c (.text), 0x020dd310..0x020dd334 (.data): one translation unit, ARM.
//
// Unk_02042750 (src/unk_02042750.h) has its vtable here, where its first non-inline virtual function is: the object
// starts with the copies of the inline functions the vtable needs (its destructors, vf3; vf5's copy is dropped for
// the one in src/unk_020052cc.cpp), then vf6 and vf2, in the reverse of their order here.
#include <nitro/types.h>

#include <nitro/code32.h>

#include "unk_02042750.h"

void Unk_02042750::vf2(u32 flags) {
    unk_0C = 1;
}

void Unk_02042750::vf6(u32 flags) {
    unk_0C = 0;
}

#include <nitro/codereset.h>
