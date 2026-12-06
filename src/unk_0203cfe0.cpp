// 0x0203cfe0..0x0203d010 (.text): ARM getter returning a counted pointer from offset 0x5c.
#include <nitro/types.h>

#include "unk_020065f0.h"

#include <nitro/code32.h>

struct Unk_0203cfe0_Target : virtual Unk_020065f0 {};

struct Unk_0203cfe0_Holder {
    u8 unk_00[0x5c];
    Unk_0203fb84_T<Unk_0203cfe0_Target> unk_5C;
};

extern "C" Unk_0203fb84_T<Unk_0203cfe0_Target> func_0203cfe0(Unk_0203cfe0_Holder* v) {
    return v->unk_5C;
}
