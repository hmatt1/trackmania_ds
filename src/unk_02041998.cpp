// 0x02041998..0x02041c40 (.text), 0x020dd2c4..0x020dd2e0 (.data): Unk_02041ab0, a table of 0x16 Unk_020418d0
// (Unk_020f3618::unk_A4). All of it is ARM code.
#include <nitro/types.h>

#include <vector>

#include "unk_020416bc.h"

#include <nitro/code32.h>

Unk_02041ab0::Unk_02041ab0() : unk_00(0x16) {
}

void Unk_02041ab0::func_02041a08(int i) {
    unk_00[i] = new Unk_020418d0(i);
}

void Unk_02041ab0::func_020419f4(int i) {
    unk_00[i]->func_020418b8();
}

BOOL Unk_02041ab0::func_020419dc(int i) {
    return unk_00[i] != 0;
}

BOOL Unk_02041ab0::func_020419c0(int i, void* msg, u32 from) {
    return unk_00[i]->func_020416bc(msg, from);
}

void Unk_02041ab0::func_020419ac(int i) {
    unk_00[i]->func_0204182c();
}

u8 Unk_02041ab0::func_02041998(int i) {
    return unk_00[i]->func_02041704();
}
