// 0x020416bc..0x02041998 (.text), 0x020dd29c..0x020dd2c4 (.data, the vtable): Unk_020418d0, which sends a
// message (Unk_020418d0_Msg) and waits until every player has answered it. All of it is ARM code.
#include <nitro/types.h>

#include "unk_020416bc.h"

#include <nitro/code32.h>

// What it sends: built as type 0x17, then given the waiting object's own value.
struct Unk_020418d0_Msg {
    s32 unk_00;
    Unk_020418d0_Msg() : unk_00(0x17) {}
};

Unk_020418d0::Unk_020418d0(s32 a) : unk_08(a), unk_10(0) {
    func_020418b8();
}

void Unk_020418d0::func_020418b8() {
    unk_0C = 0;
    unk_0D = 0;
    unk_04 = 0;
    unk_10 = 0;
}

void Unk_020418d0::func_0204182c() {
    unk_0C = 0;
    unk_0D = 0;
    if (!data_020ffc5c->func_02095580()) {
        Unk_020418d0_Msg msg;
        msg.unk_00 = unk_08;
        data_020ffc5c->func_020955d8(&msg, sizeof(msg), 0);
    } else {
        unk_04 |= 1;
    }
    if (data_020ffc5c->unk_00 != 0) {
        unk_10 = 0x78;
    } else {
        unk_10 = 0x3c;
    }
}

u8 Unk_020418d0::func_02041704() {
    if (unk_0D != 0) {
        unk_0D = 0;
        unk_0C = 1;
        return 0;
    }
    if (unk_0C == 0 && data_020ffc5c->func_02095580()) {
        u32 mask = data_020ffc5c->func_02095428();
        if (mask == (mask & unk_04)) {
            unk_0D = 1;
            Unk_020418d0_Msg msg;
            msg.unk_00 = unk_08;
            data_020ffc5c->func_020955d8(&msg, sizeof(msg), 0);
        }
    }
    if (unk_0C == 0 && !data_020ffc5c->func_02095580() && --unk_10 == 0) {
        if (data_020ffc5c->unk_00 != 0) {
            unk_10 = 0x78;
        } else {
            unk_10 = 0x3c;
        }
        Unk_020418d0_Msg msg;
        msg.unk_00 = unk_08;
        data_020ffc5c->func_020955d8(&msg, sizeof(msg), 0);
    }
    return unk_0C;
}

BOOL Unk_020418d0::func_020416bc(void* msg, u32 from) {
    if (data_020ffc5c->func_02095580()) {
        unk_04 |= 1 << from;
    } else {
        unk_0C = 1;
    }
    return TRUE;
}
